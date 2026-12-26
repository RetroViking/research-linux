/* See LICENSE file for copyright and license details.
 *
 * mounts an Android phone: the kernel asks for its files by /dev/fuse, and
 * this asks the phone for them, in MTP, on the cable that usbfs opens
 * the kernel remembers what it was told, and the phone tells what it changes
 */
#define _GNU_SOURCE /* daemon */
#include <sys/ioctl.h>
#include <sys/mount.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>
#include <sys/uio.h>
#include <sys/wait.h>

#include <err.h>
#include <errno.h>
#include <fcntl.h>
#include <grp.h>
#include <limits.h>
#include <linux/fuse.h>
#include <linux/usbdevice_fs.h>
#include <locale.h>
#include <poll.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <wchar.h>
#include <wctype.h>

#define LEN(a)          (int)(sizeof(a) / sizeof((a)[0]))
#define LOW(x)          (uint32_t)(x)
#define HIGH(x)         (uint32_t)((uint64_t)(x) >> 32)

/* a node is what the phone knows a thing by: its storage, and its handle,
 * which is 0 for the storage itself; 0 is the directory of the storages */
#define NODE(s, h)      ((uint64_t)(s) << 32 | (h))
#define STORE(n)        HIGH(n)
#define HANDLE(n)       LOW(n)
#define KID(n, id)      ((n) ? NODE(STORE(n), id) : NODE(id, 0))

#define PIECE   (1 << 16)       /* bytes for one call of usbfs */
#define BIG     (1 << 20)       /* the most in one request, to us or to the
                                 * phone, which needs 5 ms for the smallest */
#define KEEP    (1 << 25)       /* left free on the phone's disk */
#define OPENED  16              /* of fuse_open_out, which kernels lengthen */

/* what MTP asks for, the last five as Android added them */
enum { OPEN = 0x1002, CLOSE, STORES, STOREINFO, HANDLES = 0x1007, INFO,
	DELETE = 0x100b, SENDINFO, SEND, MOVE = 0x1019, SETPROP = 0x9804,
	LIST, READ = 0x95c1, WRITE, TRUNCATE, BEGIN, END };
/* properties of a thing, its two kinds, and two events */
enum { PSTORE = 0xdc01, PKIND, PSIZE = 0xdc04, PNAME = 0xdc07,
	PDATE = 0xdc09 };
enum { THING = 0x3000, FOLDER };
enum { ADDED = 0x4002, REMOVED };

/* what goes over the cable, in both directions; little-endian, as we are */
enum { COMMAND = 1, DATA, ANSWER };
#define HEAD 12                 /* bytes of it, before the data */
struct box {
	uint32_t len;
	uint16_t type, code;
	uint32_t id, p[5];
};

/* its answers, as ours: a stale handle makes the kernel look the name up */
static const struct {
	int code, err;
} errs[] = {
	{ 0x2001, 0 },
	{ 0x201e, 0 },          /* a session is open already */
	{ 0x2009, ESTALE }, { 0x201a, ESTALE },
	{ 0x200c, ENOSPC }, { 0x200e, EROFS }, { 0x200f, EACCES },
	{ 0xa809, EFBIG },
};

struct obj {
	uint32_t id;
	int dir;
	int raw;                /* its size and date are not known */
	uint64_t size;
	time_t date;
	char *name;
};
struct list {
	uint64_t node;          /* the directory, or 0: none */
	int n;
	struct obj *o;          /* by handle */
};

static int fuse, usb;
static unsigned int uid, gid;   /* whose the files are */
static int from, to, tell;      /* the phone's endpoints */
static int max;                 /* bytes of a packet */
static int patience;            /* ms for a transfer; once mounted there is
                                 * no limit: a list can take minutes */
static union {
	struct box b;
	unsigned char c[1024];
} ans;
static union {
	struct box b;
	unsigned char c[HEAD + BIG];
} out;
static unsigned char *in, *pos, *end; /* the data that came, and what is left */

static struct list top;         /* the storages */
static struct list lists[16];   /* names, until the phone tells of a change */
static time_t changed;          /* the date of a storage, which has none */

static uint64_t edited;         /* the file that the phone has open */
static uint64_t size;           /* of it there */
static int64_t spare;           /* bytes that it can surely grow */
static uint64_t at;             /* where what is held goes */
static uint32_t held;
static uint64_t loser;          /* whose writing failed, and why */
static int lost;

static int edit(uint64_t, int64_t);

static int64_t
min(int64_t a, int64_t b)
{
	return a < b ? a : b;
}

static void *
grow(void *p, size_t n)
{
	if (!(p = realloc(p, n)))
		err(1, "realloc");
	return p;
}

static int
bulk(int ep, void *p, int n)
{
	struct usbdevfs_bulktransfer b = { ep, n, patience, p };
	int r;

	if ((r = ioctl(usb, USBDEVFS_BULK, &b)) < 0 && errno == EPIPE) {
		/* the phone broke off, and shut both ends */
		ioctl(usb, USBDEVFS_CLEAR_HALT, &from);
		ioctl(usb, USBDEVFS_CLEAR_HALT, &to);
	}
	return r;
}

/* a packet that is not full says that it is the last: it may be empty */
static int
push(void *p, int n)
{
	int k;

	do {
		k = min(n, PIECE);
		if (bulk(to, p, k) != k)
			return -1;
		p = (char *)p + k;
		n -= k;
	} while (n || (k && k % max == 0));
	return 0;
}

/* asks the phone, with n parameters; if len >= 0, len bytes of out go too
 * its data are then between pos and end, and its parameters in ans */
static int
ask(int code, int len, int n, ...)
{
	static uint32_t id, room;
	struct box b;
	va_list ap;
	uint32_t k;
	int i;

	id = code == OPEN ? 0 : id + 1;
	b.len = HEAD + 4 * n;
	b.type = COMMAND;
	b.code = code;
	b.id = id;
	va_start(ap, n);
	for (i = 0; i < n; i++)
		b.p[i] = va_arg(ap, uint32_t);
	va_end(ap);
	if (push(&b, b.len) < 0)
		return EIO;
	if (len >= 0) {
		b.len = HEAD + len;
		b.type = DATA;
		memcpy(&out, &b, HEAD);
		if (push(&out, b.len) < 0)
			return EIO;
	}
	pos = end = NULL;
	for (;;) {
		if ((i = bulk(from, &ans, max)) < 0)
			return EIO;
		k = i;
		if (k < HEAD || ans.b.id != id) {
			/* it took this for the end of a file cut short */
			if (code == OPEN)
				return EIO;
			continue;
		}
		if (ans.b.type == ANSWER && ans.b.len == k)
			break;
		if (ans.b.type != DATA || ans.b.code != code ||
		    ans.b.len < k || pos)
			continue;
		/* the first packet says how long it is: no wait for an end */
		if (ans.b.len > room)
			in = grow(in, room = ans.b.len);
		memcpy(in, &ans, k);
		for (; k < ans.b.len; k += i)
			if ((i = bulk(from, in + k,
			              min(ans.b.len - k, PIECE))) <= 0)
				return EIO;
		pos = in + HEAD;
		end = in + ans.b.len;
	}
	for (i = 0; i < LEN(errs); i++)
		if (errs[i].code == ans.b.code)
			return errs[i].err;
	return EIO;
}

/* the next n bytes of the data, a number; zeros, once there are none left */
static uint64_t
num(int n)
{
	uint64_t v = 0;
	int i;

	if (end - pos < n)
		pos = end;
	else
		for (i = 0; i < n; i++)
			v |= (uint64_t)*pos++ << 8 * i;
	return v;
}

/* a string: how many letters, and they, in UTF-16 */
static char *
text(void)
{
	static char s[UCHAR_MAX * MB_LEN_MAX + 1];
	wchar_t c;
	char *p = s;
	int n, k;

	for (n = num(1); n > 0; n--) {
		c = num(2);
		if (c >> 10 == 0xd800 >> 10) {  /* half of one */
			c = 0x10000 + ((c & 0x3ff) << 10) + (num(2) & 0x3ff);
			n--;
		}
		if ((k = wctomb(p, c)) < 0) {
			*p = '?';
			k = 1;
		}
		p += k;
	}
	*p = '\0';
	return s;
}

/* a copy, or NULL for what cannot be the name of a file */
static char *
legal(const char *s)
{
	return *s && !strchr(s, '/') ? strdup(s) : NULL;
}

/* 20261226T183825, by the clock on the phone's wall */
static time_t
date(const char *s)
{
	struct tm t = { .tm_isdst = -1 };

	if (sscanf(s, "%4d%2d%2dT%2d%2d%2d", &t.tm_year, &t.tm_mon,
	           &t.tm_mday, &t.tm_hour, &t.tm_min, &t.tm_sec) != 6)
		return 0;
	t.tm_year -= 1900;
	t.tm_mon--;
	return mktime(&t);
}

/* puts a name in out, after the first n bytes of the data
 * the size of it all, or 0 for a name that the phone cannot have */
static int
spell(int n, const char *s)
{
	unsigned char *p = out.c + HEAD + n, *q = p + 1;
	wchar_t c;
	int k;

	do {
		if ((k = mbtowc(&c, s, MB_LEN_MAX)) < 0 ||
		    (c && (c < ' ' || c == 0x7f || wcschr(L"\"*:<>?\\|", c))))
			return 0;
		if (c > 0xffff) {
			c -= 0x10000;
			*q++ = c >> 10;
			*q++ = 0xd8 | c >> 18;
			c = 0xdc00 | (c & 0x3ff);
		}
		*q++ = c;
		*q++ = c >> 8;
		s += k;
	} while (k);
	k = (q - p) / 2;
	*p = k;
	return k <= UCHAR_MAX ? q - out.c - HEAD : 0;
}

/* the next letter of s, or its byte, if it is none; and how long it is */
static int
letter(wchar_t *c, const char *s)
{
	int n;

	if ((n = mbtowc(c, s, MB_LEN_MAX)) >= 0)
		return n;
	*c = *s;
	return 1;
}

/* strcmp, as the phone's disk sees it: capitals make no difference */
static int
twin(const char *a, const char *b)
{
	wchar_t c, d;

	do {
		a += letter(&c, a);
		b += letter(&d, b);
	} while (c && towlower(c) == towlower(d));
	return c || d;
}

static struct list *
cached(uint64_t dir)
{
	int i;

	if (!dir)
		return &top;
	for (i = 0; i < LEN(lists); i++)
		if (lists[i].node == dir)
			return &lists[i];
	return NULL;
}

static void
drop(struct list *l)
{
	while (l->n)
		free(l->o[--l->n].name);
	l->node = 0;
}

static void
forget(void)
{
	int i;

	for (i = 0; i < LEN(lists); i++)
		drop(&lists[i]);
	changed = time(NULL);
}

static int
byid(const void *a, const void *b)
{
	uint32_t x = *(const uint32_t *)a, y = *(const uint32_t *)b;

	return (x > y) - (x < y);
}

static struct obj *
pick(struct list *l, uint32_t id)
{
	return bsearch(&id, l->o, l->n, sizeof(*l->o), byid);
}

/* asks for one property of each thing in a directory; the first one makes the
 * list, and what is not in it came meanwhile */
static int
column(struct list *l, uint64_t dir, int prop, int first)
{
	struct obj *o;
	const char *s;
	uint64_t v;
	uint32_t id;
	int n, type, e;

	if ((e = ask(LIST, -1, 5, HANDLE(dir), 0, prop, 0, 1)))
		return e;
	n = min(num(4), (end - pos) / 8);
	if (first)
		l->o = grow(l->o, (n + 1) * sizeof(*l->o));
	while (n-- > 0) {
		id = num(4);
		num(2);
		type = num(2);
		v = type && type <= 8 ? num(1 << (type - 1) / 2) : 0;
		s = type == 0xffff ? text() : "";
		if (!first)
			o = pick(l, id);
		else if (id == HANDLE(dir) ||
		         (prop == PSTORE && v != STORE(dir)))
			o = NULL;       /* itself, or of another storage */
		else
			*(o = &l->o[l->n++]) = (struct obj){ .id = id };
		if (!o)
			continue;
		switch (prop) {
		case PKIND:
			o->dir = v == FOLDER;
			break;
		case PSIZE:
			o->size = v;
			break;
		case PNAME:
			free(o->name);
			o->name = legal(s);
			break;
		case PDATE:
			o->date = date(s);
		}
	}
	if (first)
		qsort(l->o, l->n, sizeof(*l->o), byid);
	return 0;
}

/* lists a directory, a property at a time, as this is what phones do well */
static int
load(uint64_t dir, struct list **ret)
{
	static const int props[] = { PSTORE, PKIND, PSIZE, PNAME, PDATE };
	static int turn;
	struct list *l;
	int i, j, first, e;

	if (!(l = cached(dir)))
		l = &lists[turn++ % LEN(lists)];
	drop(l);
	/* the tops of all its storages come at once: so whose is each? */
	first = HANDLE(dir) ? 1 : 0;
	for (i = first; i < LEN(props); i++)
		if ((e = column(l, dir, props[i], i == first))) {
			drop(l);
			return e;
		}
	/* some may have gone meanwhile */
	for (i = j = 0; i < l->n; i++)
		if (l->o[i].name)
			l->o[j++] = l->o[i];
	l->n = j;
	l->node = dir;
	*ret = l;
	return 0;
}

/* copies to o what a directory has by a name, or by its twin */
static int
find(uint64_t dir, const char *name, int (*cmp)(const char *, const char *),
     struct obj *o)
{
	struct list *l;
	int i, e;

	if (!(l = cached(dir)) && (e = load(dir, &l)))
		return e;
	for (i = 0; i < l->n; i++)
		if (!cmp(l->o[i].name, name)) {
			*o = l->o[i];
			return 0;
		}
	return ENOENT;
}

/* put and cut: our own changes, of which the phone does not tell */
static void
put(uint64_t dir, const struct obj *o, const char *name)
{
	struct list *l;
	int i;

	changed = time(NULL);
	if (!(l = cached(dir)))
		return;
	l->o = grow(l->o, (l->n + 1) * sizeof(*l->o));
	for (i = l->n++; i && l->o[i - 1].id > o->id; i--)
		l->o[i] = l->o[i - 1];
	l->o[i] = *o;
	l->o[i].raw = 1;
	if (!(l->o[i].name = strdup(name)))
		err(1, "strdup");
}

static void
cut(uint64_t dir, uint32_t id)
{
	struct list *l;
	struct obj *o;

	changed = time(NULL);
	if (!(l = cached(dir)) || !(o = pick(l, id)))
		return;
	free(o->name);
	l->n--;
	memmove(o, o + 1, (l->o + l->n - o) * sizeof(*o));
}

/* what the phone says of a node now */
static int
info(uint64_t node, struct obj *o)
{
	int e;

	memset(o, 0, sizeof(*o));
	if (!HANDLE(node)) {
		o->dir = 1;
		o->date = changed;
		return 0;
	}
	if ((e = ask(INFO, -1, 1, HANDLE(node))))
		return e;
	num(4);
	o->dir = num(2) == FOLDER;
	num(2);
	o->size = num(4);
	pos += min(end - pos, 40);      /* of pictures */
	text();
	text();
	o->date = date(text());
	if (o->size == UINT32_MAX) {    /* or more */
		e = ask(LIST, -1, 5, HANDLE(node), 0, PSIZE, 0, 0);
		num(8);
		num(4);
		o->size = num(8);
	}
	return e;
}

/* bytes of a storage, all of them and the free ones */
static int
space(uint32_t store, uint64_t *all, uint64_t *left)
{
	int e;

	if ((e = ask(STOREINFO, -1, 1, store)))
		return e;
	num(6);
	*all = num(8);
	*left = num(8);
	return 0;
}

/* the phone refuses to write past the end, or on a full disk, before it takes
 * the data, and would then read them as commands: so neither may happen */
static int
resize(uint64_t node, uint64_t bytes)
{
	int e;

	if (!(e = edit(node, -1)) &&
	    !(e = ask(TRUNCATE, -1, 3, HANDLE(node), LOW(bytes), HIGH(bytes))))
		size = bytes;
	return e;
}

static int
send_held(void)
{
	uint64_t all, left;
	int64_t more = at + held - size;
	int e;

	if (more > spare) {
		if ((e = space(STORE(edited), &all, &left)))
			return e;
		spare = min((int64_t)left - KEEP, 8 * KEEP);
		if (more > spare)
			return ENOSPC;
	}
	if (at > size && (e = resize(edited, at)))
		return e;
	if ((e = ask(WRITE, held, 4, HANDLE(edited), LOW(at), HIGH(at), held)))
		return e;
	if (more > 0) {
		spare -= more;
		size = at + held;
	}
	return 0;
}

/* an error is told at the next write, or as the file is closed */
static void
flush(void)
{
	int e;

	if (held && (e = send_held())) {
		loser = edited;
		lost = e;
	}
	held = 0;
}

static int
owed(uint64_t node)
{
	if (node != loser)
		return 0;
	loser = 0;
	return lost;
}

/* closes the file on the phone, which then looks what it is */
static void
done(void)
{
	struct obj *o;
	int i;

	flush();
	if (!edited)
		return;
	ask(END, -1, 1, HANDLE(edited));
	for (i = 0; i < LEN(lists); i++)
		if ((o = pick(&lists[i], HANDLE(edited))))
			o->raw = 1;
	edited = 0;
}

/* opens a file there, to write in it: one at a time */
static int
edit(uint64_t node, int64_t bytes)
{
	struct obj o;
	int e;

	if (node == edited)
		return 0;
	done();
	if ((e = ask(BEGIN, -1, 1, HANDLE(node)))) {
		/* it may be open still, since a mount that was killed */
		ask(END, -1, 1, HANDLE(node));
		e = ask(BEGIN, -1, 1, HANDLE(node));
	}
	if (!e && bytes < 0) {
		e = info(node, &o);
		bytes = o.size;
	}
	if (e)
		return e;
	edited = node;
	size = bytes;
	spare = 0;
	return 0;
}

/* keeps what is written until it is worth a request, or another comes */
static int
hold(uint64_t node, uint64_t off, const void *p, uint32_t n)
{
	int e;

	if (node != edited || off != at + held || held + n > BIG)
		flush();
	if ((e = owed(node)) || (e = edit(node, -1)))
		return e;
	if (!held)
		at = off;
	memcpy(out.c + HEAD + held, p, n);
	held += n;
	if (held == BIG)
		flush();
	return owed(node);
}

/* a new thing: a file without a byte in it, or a directory
 * the phone would write into a twin, and lose what is there */
static int
make(uint64_t dir, const char *name, int kind, struct obj *o)
{
	int n, e;

	if (!dir)
		return EPERM;
	if ((e = find(dir, name, twin, o)) != ENOENT)
		return e ? e : EEXIST;
	memset(out.c + HEAD, 0, 52);
	out.c[HEAD + 4] = kind & 0xff;
	out.c[HEAD + 5] = kind >> 8;
	if (!(n = spell(52, name)))
		return EINVAL;
	memset(out.c + HEAD + n, 0, 3); /* no dates, no keywords */
	if ((e = ask(SENDINFO, n + 3, 2, STORE(dir),
	             HANDLE(dir) ? HANDLE(dir) : UINT32_MAX)))
		return e;
	memset(o, 0, sizeof(*o));
	o->id = ans.b.p[2];
	o->dir = kind == FOLDER;
	o->date = time(NULL);
	if (!o->dir && (e = ask(SEND, 0, 0)))
		return e;
	put(dir, o, name);
	return 0;
}

/* the phone deletes a directory with all that is in it */
static int
rid(uint64_t dir, const struct obj *o)
{
	int e;

	if (!dir)
		return EPERM;
	done();
	if (o->dir) {
		if ((e = ask(HANDLES, -1, 3, STORE(dir), 0, o->id)))
			return e;
		if (num(4))
			return ENOTEMPTY;
	}
	if (!(e = ask(DELETE, -1, 2, o->id, 0)))
		cut(dir, o->id);
	return e;
}

static int
call(uint32_t id, const char *name)
{
	int n;

	return (n = spell(0, name)) ? ask(SETPROP, n, 2, id, PNAME) : EINVAL;
}

/* gives a thing another directory, another name or both
 * the phone replaces nothing, and does one of them at a time */
static int
shift(uint64_t a, const char *old, uint64_t b, const char *new)
{
	struct obj o, t;
	char s[32];
	int e, named;

	if (!a || !b)
		return EPERM;
	if (STORE(a) != STORE(b))
		return EXDEV;           /* mv copies it, and shows how far */
	if ((e = find(a, old, strcmp, &o)))
		return e;
	done();
	named = strcmp(old, new);
	if (!find(b, new, strcmp, &t) && (e = rid(b, &t)))
		return e;
	if (!find(b, new, twin, &t) && t.id != o.id)
		return EEXIST;
	/* by a third name, as b may have the old one too; and where only
	 * capitals change, the phone would go on listing both */
	snprintf(s, sizeof(s), ".mtpfs%u", o.id);
	if (named && (a != b || !twin(old, new)))
		e = call(o.id, s);
	if (!e && a != b)
		e = ask(MOVE, -1, 3, o.id, STORE(b), HANDLE(b));
	if (!e && named)
		e = call(o.id, new);
	if (e) {
		forget();
		return e;
	}
	cut(a, o.id);
	put(b, &o, new);
	return 0;
}

static void
attr(struct fuse_attr *a, uint64_t node, const struct obj *o)
{
	a->ino = node;
	a->size = o->size;
	a->blocks = (o->size + 511) / 512;
	a->atime = a->mtime = a->ctime = o->date;
	a->mode = o->dir ? S_IFDIR | 0755 : S_IFREG | 0644;
	a->nlink = 1;
	a->uid = uid;
	a->gid = gid;
}

/* a name holds for a day, as a handle does not come back for another thing */
static void
entry(struct fuse_entry_out *r, uint64_t node, const struct obj *o)
{
	r->nodeid = node;
	r->entry_valid = 24 * 60 * 60;
	r->attr_valid = 1;
	attr(&r->attr, node, o);
}

/* fills s with what is in a directory, after the handle that was last
 * so what goes in the meantime, as with rm -r, moves nothing */
static int
entries(uint64_t dir, uint64_t last, char *s, size_t *len)
{
	struct fuse_direntplus *d;
	struct list *l;
	struct obj *o;
	uint64_t kid;
	size_t n = 0, k;
	int e;

	l = cached(dir);
	if ((!l || (dir && !last)) && (e = load(dir, &l)))
		return e;
	for (o = l->o; o < l->o + l->n; o++) {
		if (o->id <= last)
			continue;
		k = FUSE_DIRENT_ALIGN(sizeof(*d) + strlen(o->name));
		if (n + k > *len)
			break;
		d = (struct fuse_direntplus *)(s + n);
		memset(d, 0, k);
		kid = KID(dir, o->id);
		if (!o->raw && kid != edited)
			entry(&d->entry_out, kid, o);
		d->dirent.ino = kid;
		d->dirent.off = o->id;
		d->dirent.namelen = strlen(o->name);
		d->dirent.type = (o->dir ? S_IFDIR : S_IFREG) >> 12;
		memcpy(d->dirent.name, o->name, d->dirent.namelen);
		n += k;
	}
	*len = n;
	return 0;
}

/* a node of the kernel's: if there is one storage, it is the top */
static uint64_t
home(uint64_t node)
{
	return node != FUSE_ROOT_ID ? node :
	       top.n == 1 ? NODE(top.o[0].id, 0) : 0;
}

/* does what the kernel asks, and answers */
static void
serve(struct fuse_in_header *h)
{
	union {
		char name[1];
		struct fuse_setattr_in set;
		struct fuse_mkdir_in mkdir;
		struct fuse_create_in create;
		struct fuse_rename_in rename;
		struct fuse_read_in read;
		struct fuse_write_in write;
		struct fuse_release_in release;
	} *a = (void *)(h + 1);
	static union {
		struct fuse_init_out init;
		struct fuse_attr_out attr;
		struct {
			struct fuse_entry_out entry;
			char open[OPENED];
		} new;
		struct fuse_write_out write;
		struct fuse_statfs_out statfs;
		uint64_t list[1 << 13];
	} r;
	struct fuse_out_header reply = { sizeof(reply), 0, h->unique };
	struct iovec v[] = { { &reply, sizeof(reply) }, { &r, 0 } };
	uint64_t node, all, left;
	size_t *len = &v[1].iov_len;
	struct obj o;
	char *s;
	int i, e = 0;

	node = home(h->nodeid);
	memset(&r, 0, sizeof(r.new));
	if (h->opcode != FUSE_WRITE)
		flush();
	switch (h->opcode) {
	case FUSE_FORGET:
	case FUSE_BATCH_FORGET:
		return;
	case FUSE_INIT:
		r.init.major = FUSE_KERNEL_VERSION;
		r.init.minor = 28;      /* the first with max_pages */
		r.init.max_readahead = r.init.max_write = BIG;
		r.init.max_pages = BIG / 4096;
		r.init.time_gran = 1000000000;
		r.init.flags = FUSE_ASYNC_READ | FUSE_BIG_WRITES |
		               FUSE_AUTO_INVAL_DATA | FUSE_DO_READDIRPLUS |
		               FUSE_MAX_PAGES;
		*len = sizeof(r.init);
		break;
	case FUSE_LOOKUP:
		if ((e = find(node, a->name, strcmp, &o)))
			break;
		node = KID(node, o.id);
		e = info(node, &o);
		entry(&r.new.entry, node, &o);
		*len = sizeof(r.new.entry);
		break;
	case FUSE_CREATE:
	case FUSE_MKDIR:
		i = h->opcode == FUSE_CREATE;
		s = i ? (char *)(&a->create + 1) : (char *)(&a->mkdir + 1);
		if ((e = make(node, s, i ? THING : FOLDER, &o)))
			break;
		node = KID(node, o.id);
		entry(&r.new.entry, node, &o);
		*len = sizeof(r.new.entry);
		if (i) {
			edit(node, 0);
			*len += OPENED;
		}
		break;
	case FUSE_SETATTR:
		/* modes, owners and dates the phone does not let us set */
		if (a->set.valid & FATTR_SIZE) {
			e = resize(node, a->set.size);
			if (!(a->set.valid & FATTR_FH))
				done();
			if (e)
				break;
		}
		/* FALLTHROUGH */
	case FUSE_GETATTR:
		e = info(node, &o);
		r.attr.attr_valid = 1;
		attr(&r.attr.attr, node, &o);
		*len = sizeof(r.attr);
		break;
	case FUSE_UNLINK:
	case FUSE_RMDIR:
		if (!(e = find(node, a->name, strcmp, &o)))
			e = rid(node, &o);
		break;
	case FUSE_RENAME:
		s = (char *)(&a->rename + 1);
		e = shift(node, s, home(a->rename.newdir), s + strlen(s) + 1);
		break;
	case FUSE_OPEN:
	case FUSE_OPENDIR:
		*len = OPENED;
		break;
	case FUSE_READDIRPLUS:
		*len = min(a->read.size, sizeof(r));
		e = entries(node, a->read.offset, (char *)&r, len);
		break;
	case FUSE_READ:
		e = ask(READ, -1, 4, HANDLE(node), LOW(a->read.offset),
		        HIGH(a->read.offset), a->read.size);
		v[1].iov_base = pos;
		*len = min(end - pos, a->read.size);
		break;
	case FUSE_WRITE:
		e = hold(node, a->write.offset, &a->write + 1, a->write.size);
		r.write.size = a->write.size;
		*len = sizeof(r.write);
		break;
	case FUSE_FLUSH:
	case FUSE_FSYNC:
		e = owed(node);
		break;
	case FUSE_RELEASE:
		if (node == edited && a->release.flags & O_ACCMODE)
			done();
		break;
	case FUSE_RELEASEDIR:
		break;
	case FUSE_STATFS:
		for (i = 0; i < top.n && !e; i++)
			if ((!node || STORE(node) == top.o[i].id) &&
			    !(e = space(top.o[i].id, &all, &left))) {
				r.statfs.st.blocks += all / 4096;
				r.statfs.st.bfree += left / 4096;
			}
		r.statfs.st.bavail = r.statfs.st.bfree;
		r.statfs.st.bsize = r.statfs.st.frsize = 4096;
		r.statfs.st.namelen = UCHAR_MAX - 1;
		*len = sizeof(r.statfs);
		break;
	default:
		e = ENOSYS;
	}
	if (e == ESTALE)
		forget();
	if (e)
		*len = 0;
	reply.error = -e;
	reply.len += *len;
	writev(fuse, v, 2);
}

/* the phone's storages: it shows none while it is locked, or only charges */
static int
count(void)
{
	struct obj *o;
	int i, n;

	drop(&top);
	if (ask(STORES, -1, 0))
		return 0;
	n = min(num(4), (end - pos) / 4);
	top.o = grow(top.o, (n + 1) * sizeof(*top.o));
	for (i = 0; i < n; i++) {
		o = &top.o[i];
		memset(o, 0, sizeof(*o));
		o->id = num(4);
		o->dir = o->raw = 1;
	}
	for (i = 0; i < n; i++) {
		ask(STOREINFO, -1, 1, top.o[i].id);
		pos += min(end - pos, 26);
		if (!(top.o[i].name = legal(text())))
			return 0;
		top.n++;
	}
	return n;
}

/* a number that the kernel tells of what is at a port, or 0 */
static int
number(const char *port, const char *what)
{
	char s[128];
	FILE *f;
	int n = 0;

	snprintf(s, sizeof(s), "/sys/bus/usb/devices/%s/%s", port, what);
	if ((f = fopen(s, "r"))) {
		if (fscanf(f, "%d", &n) != 1)
			n = 0;
		fclose(f);
	}
	return n;
}

/* finds the phone and its files; says why, if it cannot */
static const char *
attach(const char *port)
{
	unsigned char d[4096], *p;
	char s[32];
	int n, i = 0;

	if (usb > 0)
		close(usb);
	snprintf(s, sizeof(s), "/dev/bus/usb/%03d/%03d",
	         number(port, "busnum"), number(port, "devnum"));
	if ((usb = open(s, O_RDWR)) < 0)
		return "nothing is there";
	/* MTP has an interface with two ends for data, and one for events */
	from = to = tell = 0;
	n = read(usb, d, sizeof(d));
	for (p = d; n > 6 && p[0] > 1 && p[0] <= n; n -= p[0], p += p[0]) {
		if (p[1] == 4) {
			if (from && to && tell)
				break;
			from = to = tell = 0;
			i = p[2];
		} else if (p[1] == 5 && (p[3] & 3) == 3) {
			tell = p[2];
		} else if (p[1] == 5 && p[2] & 0x80) {
			from = p[2];
			max = p[4] | p[5] << 8;
		} else if (p[1] == 5) {
			to = p[2];
		}
	}
	if (!from || !to || !tell || max < 64 || max > (int)sizeof(ans))
		return "it is not a phone, or does not say so yet";
	if (ioctl(usb, USBDEVFS_CLAIMINTERFACE, &i) < 0)
		return strerror(errno);
	/* it may still be sending what a mount that was killed had asked */
	patience = 100;
	while (bulk(from, &out, PIECE) >= 0)
		;
	patience = 5000;
	if (ask(OPEN, -1, 1, 1))
		return "it does not answer";
	if (!count())
		return "it shows no files: unlock it, and choose file transfer";
	return NULL;
}

/* an event that came: read, or they would pile up in the phone */
static int
hear(struct usbdevfs_urb *u)
{
	struct box *b = u->buffer;
	void *p;

	if (ioctl(usb, USBDEVFS_REAPURBNDELAY, &p) < 0 || u->status)
		return -1;
	if (b->code == ADDED || b->code == REMOVED)
		forget();
	return ioctl(usb, USBDEVFS_SUBMITURB, u);
}

/* until it is unmounted, 0, or the phone is gone, 1 */
static int
run(void)
{
	static union {
		struct fuse_in_header h;
		char c[BIG + 4096];
	} q;
	struct pollfd p[] = { { fuse, POLLIN, 0 }, { usb, POLLOUT, 0 } };
	struct box b[2];
	struct usbdevfs_urb u = { .type = USBDEVFS_URB_TYPE_INTERRUPT,
		.endpoint = tell, .buffer = b, .buffer_length = sizeof(b) };

	ioctl(usb, USBDEVFS_SUBMITURB, &u);
	for (;;) {
		poll(p, 2, -1);
		if (p[1].revents && hear(&u) < 0)
			return 1;
		if (!p[0].revents)
			continue;
		if (read(fuse, &q, sizeof(q)) > 0)
			serve(&q.h);
		else if (errno == ENODEV)
			break;
	}
	done();
	ask(CLOSE, -1, 0);
	return 0;
}

int
main(int argc, char *argv[])
{
	char opts[128], dir[PATH_MAX];
	const char *why;
	struct stat st;
	time_t start;
	int c, fd, waited = 0;

	while ((c = getopt(argc, argv, "o:")) != -1)
		if (c != 'o' ||
		    sscanf(optarg, "uid=%u,gid=%u", &uid, &gid) != 2)
			optind = argc;
	if (argc - optind != 2) {
		fputs("usage: mtpfs [-o uid=n,gid=n] port directory\n", stderr);
		return 1;
	}
	argv += optind;
	if (!realpath(argv[1], dir))
		err(1, "%s", argv[1]);
	if ((fuse = open("/dev/fuse", O_RDWR)) < 0)
		err(1, "/dev/fuse");
	setlocale(LC_CTYPE, "C.UTF-8");
	start = time(NULL);
	for (; (why = attach(argv[0])); waited = 1) {
		if (!waited)
			warnx("%s: %s", argv[0], why);
		if (time(NULL) > start + 60)
			return 1;
		sleep(1);
	}
	if (waited) {   /* a card can come a moment later */
		sleep(1);
		count();
	}
	patience = 0;
	changed = time(NULL);
	snprintf(opts, sizeof(opts), "fd=%d,rootmode=40000,user_id=%u,"
	         "group_id=%u,allow_other,default_permissions", fuse, uid, gid);
	if (mount(argv[0], dir, "fuse.mtpfs", MS_NOSUID | MS_NODEV, opts) < 0)
		err(1, "%s", dir);
	if (fork()) {
		/* the server has it now: if it dies, so does the wait for it */
		close(fuse);
		/* reading 128 KB ahead makes 20 MB/s, and 1 MB makes 33 */
		if (stat(dir, &st) < 0)
			return 1;
		snprintf(opts, sizeof(opts), "/sys/class/bdi/%u:%u/"
		         "read_ahead_kb", major(st.st_dev), minor(st.st_dev));
		if ((fd = open(opts, O_WRONLY)) >= 0)
			dprintf(fd, "%d", BIG / 1024);
		return 0;
	}
	daemon(0, 0);
	if (!fork()) {
		if (setgroups(0, NULL) < 0 || setgid(gid) < 0 ||
		    setuid(uid) < 0)
			return 1;
		return run();
	}
	/* it ended as the phone went, or by a fault: not as unmounted */
	if (wait(&c) > 0 && c)
		umount2(dir, MNT_DETACH);
	return 0;
}
