/* See LICENSE file for copyright and license details.
 *
 * plays on Bluetooth headphones: to sndiod it is a sound device, snd,1/0
 * the kernel does the radio, the pairing and the ciphers; this keeps the keys
 * and speaks A2DP (AVDTP and SBC), AVRCP for their buttons, HFP for their
 * battery, and SDP
 */
#define _GNU_SOURCE /* memmem, accept4 */
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/un.h>

#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <grp.h>
#include <linux/rfkill.h>
#include <linux/uinput.h>
#include <poll.h>
#include <sched.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include <sbc/sbc.h>

#define KEYS    "/etc/btkeys"
#define SNDDIR  "/tmp/sndio"
#define SNDSOCK SNDDIR "/sock1"

#define RATE    48000
#define FRAME   4               /* bytes: 16 bits, stereo */
#define ROUND   480             /* frames in a tick of sndio's clock, 10 ms */
#define BLOCK   128             /* frames that SBC takes at once */
#define BLOCKS  8               /* at most in a packet, or it waits too long */
#define WAIT    (BLOCKS * BLOCK + 2 * ROUND) /* frames held, for lateness */
#define RING    (1 << 17)       /* bytes, 0.7 s */
#define DELAY   125             /* ms, of headphones that do not say */
#define IDLE    5000            /* ms without sound, and the radio rests */
#define LOUD    84              /* of 127, the most they may begin with */

#define MIN(a, b)       ((a) < (b) ? (a) : (b))
#define MAX(a, b)       ((a) > (b) ? (a) : (b))
#define LEN(a)          (int)(sizeof(a) / sizeof((a)[0]))
#define BE16(p)         ((p)[0] << 8 | (p)[1])
#define LE16(p)         ((p)[1] << 8 | (p)[0])

/* what is polled, in this order: L is who listens for the one without it
 * bt and sndiod: the old one leaves before the new one comes
 * the headphones: their call comes before we see how our own went */
enum { MGMT, RFKILL, CMD, LCMD, SOUND, LEVEL, LSOUND, LSDP, LAVC, LAVD, SDP,
	AVC, WHERE, PHONE, SIG, MEDIA, NFD };

/* the kernel's Bluetooth, for which there is no header; it is little-endian */
#define SOL_L2CAP 6
enum { PSMSDP = 1, PSMAVC = 23, PSMAVD = 25 };
#ifndef SO_PEERPIDFD
#define SO_PEERPIDFD 77
#endif
struct sockl2 {
	unsigned short family, psm;
	unsigned char addr[6];
	unsigned short cid;
	unsigned char type;
};
struct sockrc {
	unsigned short family;
	unsigned char addr[6], channel;
};
struct sockhci {
	unsigned short family, dev, channel;
};
struct l2opts {
	unsigned short omtu, imtu, flush;
	unsigned char mode, fcs, maxtx;
	unsigned short txwin;
};

/* its management: commands, then events */
enum { INDEXES = 3, POWER = 5, CONNECTABLE = 7, BONDABLE = 9, SSP = 0xb,
	CLASS = 0xe, TITLE, LOADKEYS = 0x12, DISCONNECT = 0x14, IOCAP = 0x18,
	PAIR, UNPAIR = 0x1b, CONFIRM, SCAN = 0x23, NAME = 0x25, ALLOW = 0x33,
	DISALLOW };
enum { DONE = 1, STATUS, ADDED = 4, REMOVED, NEWKEY = 9, ASKED = 0xf,
	FOUND = 0x12, SCANNING };

/* AVDTP: signals, kinds of message, and the one endpoint that we are */
enum { DISCOVER = 1, GETCAPS, SETCONF, GETCONF, RECONF, OPEN, START, CLOSE,
	SUSPEND, ABORT, SECURITY, ALLCAPS, DELAYED };
enum { COMMAND, UNKNOWN, ACCEPT, REJECT };
enum { US = 1 };

/* sndio's messages, as in its amsg.h: what is not set is ~0 */
enum { SACK, SGETPAR, SSETPAR, SSTART, SSTOP, SDATA, SFLOW, SMOVE,
	SHELLO = 10, SBYE, SAUTH, SSET = 14, SSYNC, SSUB };
struct msg {
	uint32_t cmd, pad;
	union {
		struct {
			uint8_t mode, xrun, bps, bits, msb, le, sig, pad;
			uint16_t pchan, rchan;
			uint32_t rate, bufsz, round, appbufsz, pad1;
		} par;
		struct {
			uint16_t mode;
			uint8_t version, dev;
			uint32_t id;
			char opt[12], who[12];
		} hello;
		struct {
			uint16_t addr, val;
		} set;
		int32_t n;
	} u;
};
/* a control: ours is the volume, output.level */
struct desc {
	char node[16];
	uint16_t unit, pad;
	char node1[16];
	uint16_t unit1, pad1;
	char func[16], group[16];
	uint8_t type, pad2;
	uint16_t addr, max, val;
	char pad3[16], display[32];
};

struct dev {
	unsigned char addr[6], type, pin, key[16];
	char name[64];
};

static struct pollfd fds[NFD];
static struct dev devs[16], seen[32];
static int ndevs, nseen;
static int hci = -1;            /* the adapter */
static int uinput, held;        /* the button that is down */
static int sndiod = -1;         /* a pidfd, to tell it that we can play */
static char wants;              /* the command that waits: c p s */
static unsigned char mate[6];   /* whom p is to pair with */

static unsigned char peer[6];
static int stage;               /* the last signal in force, theirs or ours */
static int asked, label;        /* our signal that has no answer yet */
static unsigned char seps[16];  /* their endpoints that play */
static int nseps, sep;
static unsigned char conf[4];   /* of SBC, as A2DP writes it */
static int reports, delay;      /* whether they tell their delay; ms */
static int level = -1;          /* their volume, to 127, if they have one */
static int battery = -1;        /* what is left of theirs, in %, if they say */

static sbc_t sbc;
static int mtu;
static unsigned short seq;      /* of the packets, and the frame they are at */
static uint32_t stamp;

static struct msg msg;
static int got, left;           /* bytes of msg, and of samples to come */
static int playing;             /* sndio has started us */
static int bufsz = 16 * ROUND;  /* frames from its write to your ear */
static unsigned char ring[RING];
static long long wr, rd;        /* bytes of the stream, come and gone */
static long long start;         /* us, when its clock began */
static long long moved;         /* frames that it has been told of */

/* ms, when each is due, or 0: our move, rest, a call of ours, more bits */
static long long acts, rests, calls, faster;

static void drop(int);
static void hangup(void);
static void louder(int);

static long long
us(void)
{
	struct timespec t;

	clock_gettime(CLOCK_MONOTONIC, &t);
	return t.tv_sec * 1000000LL + t.tv_nsec / 1000;
}

static long long
in(int ms)
{
	return us() / 1000 + ms;
}

static void
die(const char *s)
{
	fprintf(stderr, "btd: %s: %s\n", s, strerror(errno));
	exit(1);
}

#ifdef DEBUG
static void
trace(const char *s, const unsigned char *b, int n)
{
	char l[8192];
	int k = sprintf(l, "%lld %s", us() / 1000, s);

	for (; n-- > 0; b++)
		k += sprintf(l + k, " %02x", *b);
	l[k++] = '\n';
	write(2, l, k);
}
#else
#define trace(s, b, n)
#endif

static void
shut(int i)
{
	if (fds[i].fd >= 0)
		close(fds[i].fd);
	fds[i].fd = -1;
}

static void
use(int i, int fd)
{
	shut(i);
	fds[i].fd = fd;
	fds[i].events = POLLIN;
	fds[i].revents = 0;
}

static struct dev *
find(struct dev *d, int n, const unsigned char *a)
{
	for (; n--; d++)
		if (!memcmp(d->addr, a, 6))
			return d;
	return NULL;
}

/* addresses are written from their last byte on */
static int
address(const char *s, unsigned char *a)
{
	return sscanf(s, "%2hhx:%2hhx:%2hhx:%2hhx:%2hhx:%2hhx", a + 5, a + 4,
	              a + 3, a + 2, a + 1, a) == 6;
}

static char *
text(const unsigned char *a)
{
	static char s[18];

	snprintf(s, sizeof(s), "%02X:%02X:%02X:%02X:%02X:%02X",
	         a[5], a[4], a[3], a[2], a[1], a[0]);
	return s;
}

/* ends the command that waits: bt exits with status, and prints s
 * after a 1, s is the reason why it failed */
static void
answer(int status, const char *s)
{
	dprintf(fds[CMD].fd, "%d%s", status, s);
	shut(CMD);
	wants = 0;
}

/* The kernel */

static void
mgmt(int op, const void *data, int len)
{
	unsigned char b[512] = { op, op >> 8, hci, hci >> 8, len, len >> 8 };

	memcpy(b + 6, data, len);
	trace("asks", b, 6 + len);
	/* EEXIST: a btd before us has allowed that device already */
	if (write(fds[MGMT].fd, b, 6 + len) < 0 && errno != EEXIST)
		perror("btd: mgmt");
}

static void
set(int op, int v)
{
	unsigned char b = v;

	mgmt(op, &b, 1);
}

/* what concerns a device: its address, type 0, and for most a byte */
static void
mgmtdev(int op, const unsigned char *a, int v)
{
	unsigned char b[8] = { 0 };

	memcpy(b, a, 6);
	b[7] = v;
	mgmt(op, b, v < 0 ? 7 : 8);
}

/* a line for each device: address, key's type, PIN's length, key, name */
static void
load(void)
{
	struct dev *d;
	FILE *f;
	char l[256];
	int i, n;

	if (!(f = fopen(KEYS, "r")))
		return;
	while (ndevs < LEN(devs) && fgets(l, sizeof(l), f)) {
		d = &devs[ndevs];
		if (!address(l, d->addr) || sscanf(l + 17, "%hhu %hhu %n",
		    &d->type, &d->pin, &n) != 2)
			continue;
		for (i = 0; i < 16; i++, n += 2)
			if (sscanf(l + 17 + n, "%2hhx", &d->key[i]) != 1)
				break;
		if (i == 16 && sscanf(l + 17 + n, " %63[^\n]", d->name) == 1)
			ndevs++;
	}
	fclose(f);
}

static void
save(void)
{
	struct dev *d;
	FILE *f;
	int i;

	if (!(f = fopen(KEYS ".new", "w"))) {
		perror("btd: " KEYS);
		return;
	}
	for (d = devs; d < devs + ndevs; d++) {
		fprintf(f, "%s %d %d ", text(d->addr), d->type, d->pin);
		for (i = 0; i < 16; i++)
			fprintf(f, "%02x", d->key[i]);
		fprintf(f, " %s\n", d->name);
	}
	if (fflush(f) || fsync(fileno(f)) || fclose(f) ||
	    rename(KEYS ".new", KEYS) < 0)
		perror("btd: " KEYS);
}

/* only those we have a key of may call: the kernel refuses the rest */
static void
adapter(int i)
{
	static const unsigned char laptop[] = { 1, 0xc };
	char name[249 + 11] = "";       /* a long one and a short one */
	unsigned char b[3 + 25 * LEN(devs)] = { 0, ndevs }, *p = b + 3;
	struct dev *d;

	hci = i;
	for (d = devs; d < devs + ndevs; d++, p += 25) {
		memcpy(p, d->addr, 6);
		p[7] = d->type;
		memcpy(p + 8, d->key, 16);
		p[24] = d->pin;
	}
	set(CONNECTABLE, 0);
	set(BONDABLE, 0);
	set(SSP, 1);
	set(IOCAP, 3);  /* neither screen nor keys, as headphones */
	mgmt(CLASS, laptop, sizeof(laptop));
	gethostname(name, 248);
	mgmt(TITLE, name, sizeof(name));
	mgmt(LOADKEYS, b, p - b);
	for (d = devs; d < devs + ndevs; d++)
		mgmtdev(ALLOW, d->addr, 1);
	set(POWER, 1);
}

static void
newkey(const unsigned char *p)
{
	struct dev *d, *s;

	if (!(d = find(devs, ndevs, p + 1))) {
		if (ndevs == LEN(devs))
			return;
		d = &devs[ndevs++];
		s = find(seen, nseen, p + 1);
		strcpy(d->name, s && *s->name ? s->name : text(p + 1));
	}
	memcpy(d->addr, p + 1, 6);
	d->type = p[8];
	memcpy(d->key, p + 9, 16);
	d->pin = p[25];
	save();
}

/* one that answers the scan: of what it says of itself, its name, and its
 * class, which is 4 for what has to do with sound */
static void
found(const unsigned char *p, int n)
{
	const unsigned char *e = p + 14, *name = (unsigned char *)"\1";
	struct dev *d = find(seen, nseen, p);
	int i, class = 4;

	for (; e + 1 < p + n && *e && e + *e < p + n; e += 1 + *e)
		if (e[1] == 0xd && *e >= 4)
			class = e[3] & 0x1f;
		else if (e[1] == 8 || e[1] == 9)
			name = e;
	if (p[6] || class != 4 || (!d && nseen == LEN(seen)))
		return;
	if (!d) {
		d = &seen[nseen++];
		memcpy(d->addr, p, 6);
		*d->name = '\0';
	}
	for (i = 0; i < *name - 1 && i < LEN(d->name) - 1; i++) {
		d->name[i] = MAX(name[2 + i], ' ');
		d->name[i + 1] = '\0';
	}
	/* the kernel asks for the name, if we say that it has not come */
	if (p[8] & 1)
		mgmtdev(NAME, p, *d->name != '\0');
}

static void
scanned(void)
{
	char b[LEN(seen) * 84] = "", *p = b;
	struct dev *d;

	for (d = seen; d < seen + nseen; d++)
		if (*d->name && !find(devs, ndevs, d->addr))
			p += sprintf(p, "%s %s\n", text(d->addr), d->name);
	answer(0, b);
}

static void
event(int fd)
{
	unsigned char b[2048], *p = b + 6;
	int n, op;

	if ((n = read(fds[fd].fd, b, sizeof(b)) - 6) < 0)
		return;
	trace("mgmt", b, n + 6);
	op = LE16(p);
	/* what is about devices comes for each adapter there is */
	if (LE16(b) >= NEWKEY && hci != LE16(b + 2))
		return;
	switch (LE16(b)) {
	case DONE:
		if (op == INDEXES && n >= 7)
			adapter(LE16(p + 5));
		/* FALLTHROUGH */
	case STATUS:
		if (op == PAIR) {
			set(BONDABLE, 0);
			if (!p[2])
				mgmtdev(ALLOW, p + 3, 1);
			if (wants == 'p')
				answer(p[2] != 0, p[2] ? strerror(EACCES) : "");
		} else if (op == SCAN && p[2] && wants == 's')
			answer(1, strerror(ENETDOWN));
		break;
	case ADDED:
		if (hci < 0)
			adapter(LE16(b + 2));
		break;
	case REMOVED:
		if (hci == LE16(b + 2)) {
			hci = -1;
			drop(ENODEV);
		}
		break;
	case NEWKEY:
		if (n >= 26 && *p)
			newkey(p);
		break;
	case ASKED:
		if (wants == 'p' && !memcmp(p, mate, 6))
			mgmtdev(CONFIRM, p, -1);
		break;
	case FOUND:
		if (n >= 14 && wants == 's')
			found(p, n);
		break;
	case SCANNING:
		if (!p[1] && wants == 's')
			scanned();
	}
}

/* the switch for the radio: on again, it leaves the adapter off */
static void
rfkill(int fd)
{
	struct rfkill_event e;

	if (read(fds[fd].fd, &e, RFKILL_EVENT_SIZE_V1) > 0 &&
	    e.type == RFKILL_TYPE_BLUETOOTH && e.op != RFKILL_OP_DEL &&
	    !e.soft && !e.hard && hci >= 0)
		set(POWER, 1);
}

/* encrypted, with a key of ours, or the kernel does not let it through
 * and we lead, so that the radio has one clock */
static int
l2cap(void)
{
	static const unsigned char medium[] = { 2, 0 };
	int s, lead = 1;

	s = socket(AF_BLUETOOTH, SOCK_SEQPACKET | SOCK_NONBLOCK | SOCK_CLOEXEC,
	           0);
	if (s < 0 || setsockopt(s, SOL_BLUETOOTH, 4, medium, 2) < 0 ||
	    setsockopt(s, SOL_L2CAP, 3, &lead, sizeof(lead)) < 0)
		die("bluetooth");
	return s;
}

static int
listener(int psm)
{
	struct sockl2 a = { AF_BLUETOOTH, psm };
	int s = l2cap();

	if (bind(s, (struct sockaddr *)&a, sizeof(a)) < 0 || listen(s, 4) < 0)
		die("bluetooth");
	return s;
}

/* POLLOUT says when it is through */
static void
call(int i, int psm)
{
	struct sockl2 a = { AF_BLUETOOTH, psm };

	memcpy(a.addr, peer, 6);
	use(i, l2cap());
	fds[i].events = POLLOUT;
	connect(fds[i].fd, (struct sockaddr *)&a, sizeof(a));
}

/* SDP: what they may ask about us */

/* a source of sound; a player that their buttons command, no more than play
 * and stop; and one who sets their volume, or they would not let us */
static const unsigned char records[3][80] = { {
	0x09, 0, 0, 0x0a, 0, 1, 0, 0,
	0x09, 0, 1, 0x35, 3, 0x19, 0x11, 0x0a,
	0x09, 0, 4, 0x35, 16, 0x35, 6, 0x19, 1, 0, 0x09, 0, 25,
		0x35, 6, 0x19, 0, 25, 0x09, 1, 3,
	0x09, 0, 5, 0x35, 3, 0x19, 0x10, 2,
	0x09, 0, 9, 0x35, 8, 0x35, 6, 0x19, 0x11, 0x0d, 0x09, 1, 3,
}, {
	0x09, 0, 0, 0x0a, 0, 1, 0, 1,
	0x09, 0, 1, 0x35, 3, 0x19, 0x11, 0x0c,
	0x09, 0, 4, 0x35, 16, 0x35, 6, 0x19, 1, 0, 0x09, 0, 23,
		0x35, 6, 0x19, 0, 23, 0x09, 1, 0,
	0x09, 0, 5, 0x35, 3, 0x19, 0x10, 2,
	0x09, 0, 9, 0x35, 8, 0x35, 6, 0x19, 0x11, 0x0e, 0x09, 1, 0,
}, {
	0x09, 0, 0, 0x0a, 0, 1, 0, 2,
	0x09, 0, 1, 0x35, 6, 0x19, 0x11, 0x0e, 0x19, 0x11, 0x0f,
	0x09, 0, 4, 0x35, 16, 0x35, 6, 0x19, 1, 0, 0x09, 0, 23,
		0x35, 6, 0x19, 0, 23, 0x09, 1, 4,
	0x09, 0, 5, 0x35, 3, 0x19, 0x10, 2,
	0x09, 0, 9, 0x35, 8, 0x35, 6, 0x19, 0x11, 0x0e, 0x09, 1, 5,
	0x09, 3, 0x11, 0x09, 0, 2,
} };

/* the element at p: where its data is, and in *end where that ends */
static const unsigned char *
element(const unsigned char *p, const unsigned char **end)
{
	const unsigned char *e = *end;
	unsigned long n;
	int k, l;

	if (p >= e)
		return NULL;
	k = *p++ & 7;
	if (k < 5)
		n = 1 << k;
	else {
		l = 1 << (k - 5);
		if (e - p < l)
			return NULL;
		for (n = 0; l--; p++)
			n = n << 8 | *p;
	}
	if (n > (unsigned long)(e - p))
		return NULL;
	*end = p + n;
	return p;
}

/* whether record r has each UUID of the list from p to end */
static int
matches(const unsigned char *r, const unsigned char *p,
        const unsigned char *end)
{
	const unsigned char *q, *e;
	unsigned char u[3] = { 0x19 };

	for (; p < end; p = e) {
		e = end;
		if (!(q = element(p, &e)) || *p >> 3 != 3 || e - q < 2)
			return 0;
		/* in the long ones, the short one is bytes 2 and 3 */
		memcpy(u + 1, e - q > 2 ? q + 2 : q, 2);
		if (!memmem(r, sizeof(*records), u, 3))
			return 0;
	}
	return 1;
}

/* whether the list from p to end names attribute id, alone or in a range */
static int
named(int id, const unsigned char *p, const unsigned char *end)
{
	const unsigned char *q, *e;

	for (; p < end; p = e) {
		e = end;
		if (!(q = element(p, &e)) || e - q < 2)
			return 0;
		if (id == BE16(q) || (e - q == 4 && id >= BE16(q) &&
		    id <= BE16(q + 2)))
			return 1;
	}
	return 0;
}

/* a request: 2 asks for records with some UUIDs, 4 for one's attributes, 6 for
 * both at once; what does not fit goes in parts, each asked for by its place */
static void
sdp(int fd)
{
	unsigned char b[1024], r[256], *o = r, *list;
	const unsigned char *p = b + 5, *end, *next, *a;
	const unsigned char *uuids = NULL, *uend, *ids = NULL, *iend;
	int n, i, op, most, from;

	if ((n = read(fds[fd].fd, b, sizeof(b))) <= 0) {
		shut(fd);
		return;
	}
	end = b + n;
	op = *b;
	if (op == 4)
		p += 4;
	else {
		uend = end;
		if (n < 7 || !(uuids = element(p, &uend)))
			goto bad;
		p = uend;
	}
	if (end - p < 3 || (op != 2 && op != 4 && op != 6))
		goto bad;
	most = BE16(p);
	p += 2;
	if (op != 2) {
		iend = end;
		if (!(ids = element(p, &iend)))
			goto bad;
		p = iend;
	}
	from = op != 2 && end - p >= 3 && *p == 2 ? BE16(p + 1) : 0;
	if (op == 6)
		o += 2;
	for (i = 0; i < LEN(records); i++) {
		if (op == 4 ? memcmp(b + 5, records[i] + 4, 4) :
		    !matches(records[i], uuids, uend))
			continue;
		if (op == 2) {
			memcpy(o, records[i] + 4, 4);
			o += 4;
			continue;
		}
		list = o;
		o += 2;
		for (a = records[i]; *a; a = next) {
			next = records[i] + sizeof(*records);
			element(a + 3, &next);
			if (named(BE16(a + 1), ids, iend)) {
				memcpy(o, a, next - a);
				o += next - a;
			}
		}
		list[0] = 0x35;
		list[1] = o - list - 2;
	}
	if (op == 6) {
		r[0] = 0x35;
		r[1] = o - r - 2;
	}
	n = o - r;
	if (from > n)
		goto bad;
	/* its own number, one higher, and the two bytes after it come back */
	++*b;
	o = b + 5;
	if (op == 2) {          /* how many there are, and how many come */
		*o++ = 0;
		*o++ = n / 4;
		most = 4 * MIN(most, LEN(records));
	}
	i = MIN(n - from, most);
	*o++ = 0;
	*o++ = op == 2 ? i / 4 : i;
	memcpy(o, r + from, i);
	o += i;
	if (op != 2 && from + i < n) {
		*o++ = 2;
		*o++ = (from + i) >> 8;
		*o++ = from + i;
	} else
		*o++ = 0;
	b[3] = 0;
	b[4] = o - b - 5;
	write(fds[fd].fd, b, o - b);
	return;
bad:
	memcpy(b, (unsigned char []){ 1, b[1], b[2], 0, 2, 0, 3 }, 7);
	write(fds[fd].fd, b, 7);
}

/* AVRCP: their buttons are keys of a keyboard of ours */

static const struct {
	unsigned char button;
	unsigned short key;
} buttons[] = {
	{ 0x41, KEY_VOLUMEUP }, { 0x42, KEY_VOLUMEDOWN }, { 0x43, KEY_MUTE },
	{ 0x44, KEY_PLAYCD }, { 0x45, KEY_STOPCD }, { 0x46, KEY_PAUSECD },
	{ 0x48, KEY_REWIND }, { 0x49, KEY_FASTFORWARD },
	{ 0x4b, KEY_NEXTSONG }, { 0x4c, KEY_PREVIOUSSONG },
};

static void
keyboard(void)
{
	struct uinput_setup s = { { BUS_BLUETOOTH }, "Bluetooth headphones" };
	int i;

	if ((uinput = open("/dev/uinput", O_WRONLY | O_CLOEXEC)) < 0)
		die("/dev/uinput");
	ioctl(uinput, UI_SET_EVBIT, EV_KEY);
	for (i = 0; i < LEN(buttons); i++)
		ioctl(uinput, UI_SET_KEYBIT, buttons[i].key);
	if (ioctl(uinput, UI_DEV_SETUP, &s) < 0 ||
	    ioctl(uinput, UI_DEV_CREATE) < 0)
		die("/dev/uinput");
}

static void
press(int key, int down)
{
	struct input_event e[2] = { { .type = EV_KEY, .code = key,
		.value = down }, { .type = EV_SYN } };

	write(uinput, e, sizeof(e));
	held = down ? key : 0;
}

/* a command to them, of those that AVRCP added to AV/C
 * a notice is answered twice: at once, and when there is something new */
enum { CONTROL, NOTIFY = 3, ACCEPTED = 9, CHANGED = 0xd, INTERIM = 0xf };
enum { REGISTER = 0x31, SETVOLUME = 0x50 };

static void
order(int kind, int what, const unsigned char *data, int n)
{
	unsigned char b[32] = { (kind + 1) << 4, 0x11, 0x0e, kind, 9 << 3, 0,
		0, 0x19, 0x58, what, 0, 0, n };

	memcpy(b + 13, data, n);
	write(fds[AVC].fd, b, 13 + n);
}

/* tell us of your volume, now, and when it changes */
static void
notice(void)
{
	order(NOTIFY, REGISTER, (unsigned char []){ 0xd, 0, 0, 0, 0 }, 5);
}

/* a frame of AV/C behind 3 bytes: whose answer it is, and what for
 * it comes back with the answer in it */
static void
avrcp(int fd)
{
	unsigned char b[1024];
	int n, i;

	if ((n = read(fds[fd].fd, b, sizeof(b))) <= 0) {
		if (held)
			press(held, 0);
		shut(fd);
		return;
	}
	/* in parts, which only what we lack needs */
	if (n < 6 || *b & 0xc)
		return;
	if (*b & 2) {
		/* that they obeyed says nothing new, and may come late */
		if (n < 15 || b[5] || b[9] != REGISTER || b[13] != 0xd ||
		    (b[3] != INTERIM && b[3] != CHANGED))
			return;
		louder(b[14] & 0x7f);
		if (b[3] == CHANGED)
			notice();
		return;
	}
	*b |= 2;
	b[3] = 8;                       /* not implemented */
	if (b[5] == 0x7c && n >= 8) {   /* a button */
		for (i = 0; i < LEN(buttons); i++)
			if (buttons[i].button == (b[6] & 0x7f)) {
				press(buttons[i].key, !(b[6] & 0x80));
				b[3] = ACCEPTED;
			}
	} else if (b[5] == 0x30 || b[5] == 0x31) {
		/* what kind of device: 9 is a panel, of buttons */
		b[3] = 0xc;
		if (b[5] == 0x30 && n >= 7)
			b[6] = 7;
		if (n >= 8)
			b[7] = 9 << 3;
	}
	write(fds[fd].fd, b, n);
}

/* HFP: they tell their battery to a telephone, so to them we are one, that has
 * no service, and can neither call nor listen; our records do not say so, or
 * who looks for one as it comes would begin with that, not with the sound */

/* SDP: on which channel of RFCOMM does your end of it, 0x111e, listen? */
static const unsigned char query[] = { 6, 0, 1, 0, 13,
	0x35, 3, 0x19, 0x11, 0x1e, 1, 0, 0x35, 3, 0x09, 0, 4, 0 };

/* what we answer: a line with a +, then OK, or ERROR; to all others, OK */
static const struct {
	const char *ask, *reply;
} phrases[] = {
	{ "AT+BRSF=", "+BRSF: 1024" },  /* of all we could do, BIND */
	{ "AT+CIND=?", "+CIND: (\"service\",(0-1)),(\"call\",(0-1)),"
	  "(\"callsetup\",(0-3)),(\"callheld\",(0-2)),(\"signal\",(0-5)),"
	  "(\"roam\",(0-1)),(\"battchg\",(0-5))" },
	{ "AT+CIND?", "+CIND: 0,0,0,0,0,0,5" },
	{ "AT+BIND=?", "+BIND: (2)" },  /* 2 is their battery */
	{ "AT+BIND?", "+BIND: 2,1" },
	{ "AT+XAPL=", "+XAPL=iPhone,2" },       /* and Apple's way to it */
	{ "ATD", "ERROR" }, { "AT+BLDN", "ERROR" }, { "AT+BVRA", "ERROR" },
};

/* the answer to our query: RFCOMM is 3, and its channel comes behind it */
static void
where(int fd)
{
	struct sockrc a = { AF_BLUETOOTH };
	unsigned char b[1024], *p;
	int n = read(fds[fd].fd, b, sizeof(b));

	shut(fd);
	if (n < 2 || !(p = memmem(b, n - 1, "\x19\0\3\x08", 4)))
		return;
	memcpy(a.addr, peer, 6);
	a.channel = p[4];
	use(PHONE, socket(AF_BLUETOOTH, SOCK_STREAM | SOCK_NONBLOCK |
	    SOCK_CLOEXEC, 3));
	fds[PHONE].events = POLLOUT;
	connect(fds[PHONE].fd, (struct sockaddr *)&a, sizeof(a));
}

static void
say(const char *s)
{
	char b[160];

	write(fds[PHONE].fd, b, snprintf(b, sizeof(b), "\r\n%s\r\n", s));
}

static void
phone(int fd)
{
	char b[512], *l;
	const char *r;
	int n, i;

	if ((n = read(fds[fd].fd, b, sizeof(b) - 1)) <= 0) {
		shut(fd);
		battery = -1;
		return;
	}
	trace("hfp", (unsigned char *)b, n);
	b[n] = '\0';
	for (l = strtok(b, "\r\n"); l; l = strtok(NULL, "\r\n")) {
		sscanf(l, "AT+BIEV=2,%d", &battery);
		/* Apple's: 1 is the battery, 0 to 9, and 2 if it charges */
		if (sscanf(l, "AT+IPHONEACCEV=%*d,1,%1d", &n) == 1 ||
		    sscanf(l, "AT+IPHONEACCEV=%*d,2,%*d,1,%1d", &n) == 1)
			battery = 10 * (n + 1);
		r = "OK";
		for (i = 0; i < LEN(phrases); i++)
			if (!strncmp(l, phrases[i].ask, strlen(phrases[i].ask)))
				r = phrases[i].reply;
		if (*r == '+')
			say(r);
		say(*r == 'E' ? r : "OK");
	}
}

/* sndio: we are a device of sndiod's, whose clock says what you have heard */

static void
tell(int i, int cmd, struct msg *m)
{
	m->cmd = htonl(cmd);
	write(fds[i].fd, m, sizeof(*m));
}

static void
count(int i, int cmd, int n)
{
	struct msg m;

	memset(&m, 0xff, sizeof(m));
	m.u.n = htonl(n);
	tell(i, cmd, &m);
}

static void
hush(void)
{
	shut(SOUND);
	got = left = playing = 0;
	rests = in(IDLE);
}

/* sndiod tries us first each time a program plays: without headphones we
 * hang up, and it takes the speakers; it is also what we call when they come
 * a second connection of its is for the volume */
static void
sounded(int fd)
{
	struct msg m[2];
	struct timeval t = { 0, 100000 };
	socklen_t n = sizeof(int);
	int s, pid, to;

	if ((s = accept4(fds[fd].fd, NULL, NULL, SOCK_CLOEXEC)) < 0)
		return;
	setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &t, sizeof(t));
	if (recv(s, m, sizeof(m), MSG_WAITALL) != sizeof(m) ||
	    ntohl(m[0].cmd) != SAUTH || ntohl(m[1].cmd) != SHELLO) {
		close(s);
		return;
	}
	if (!strncmp(m[1].u.hello.who, "sndiod", sizeof(m->u.hello.who)) &&
	    !getsockopt(s, SOL_SOCKET, SO_PEERPIDFD, &pid, &n)) {
		if (sndiod >= 0)
			close(sndiod);
		sndiod = pid;
	}
	to = ntohs(m[1].u.hello.mode);
	to = to == 1 ? SOUND : to & 0x300 ? LEVEL : -1;
	if (to < 0 || stage < OPEN || fds[MEDIA].fd < 0 || fds[to].fd >= 0) {
		close(s);
		return;
	}
	fcntl(s, F_SETFL, O_NONBLOCK);
	use(to, s);
	count(to, SACK, 0);
}

/* the volume that they have themselves; with none, sndiod does it */
static void
describe(void)
{
	struct desc d = { .node = "output", .unit = 0xffff, .unit1 = 0xffff,
		.func = "level", .type = 2, .addr = htons(1),
		.max = htons(127), .val = htons(level) };

	if (level >= 0) {
		count(LEVEL, SDATA, sizeof(d));
		write(fds[LEVEL].fd, &d, sizeof(d));
	}
	count(LEVEL, SSYNC, 0);
}

/* they tell their volume: once we ask, and when their buttons change it */
static void
louder(int v)
{
	struct msg m;
	unsigned char b = LOUD;

	if (level < 0) {
		/* a phone may have left them at the top: not into your ears */
		if (v > LOUD)
			order(CONTROL, SETVOLUME, &b, 1);
		level = MIN(v, LOUD);
		describe();
		return;
	}
	level = v;
	memset(&m, 0xff, sizeof(m));
	m.u.set.addr = htons(1);
	m.u.set.val = htons(v);
	tell(LEVEL, SSET, &m);
}

static void
volume(int fd)
{
	struct msg m;
	unsigned char v;

	if (read(fds[fd].fd, &m, sizeof(m)) != sizeof(m))
		m.cmd = htonl(SBYE);
	switch (ntohl(m.cmd)) {
	case SSUB:
		describe();
		break;
	case SSET:
		level = v = MIN(ntohs(m.u.set.val), 127);
		order(CONTROL, SETVOLUME, &v, 1);
		break;
	default:
		shut(fd);
	}
}

static void
message(void)
{
	int n = ntohl(msg.u.n);

	switch (ntohl(msg.cmd)) {
	case SSETPAR:
		n = ntohl(msg.u.par.appbufsz);
		if (n > 0)
			bufsz = MIN(MAX(n / ROUND, 10), 25) * ROUND;
		break;
	case SGETPAR:
		memset(&msg, 0xff, sizeof(msg));
		msg.u.par.bits = 16;
		msg.u.par.bps = 2;
		msg.u.par.sig = msg.u.par.le = msg.u.par.msb = 1;
		msg.u.par.pchan = htons(2);
		msg.u.par.rate = htonl(RATE);
		msg.u.par.round = htonl(ROUND);
		msg.u.par.bufsz = msg.u.par.appbufsz = htonl(bufsz);
		tell(SOUND, SGETPAR, &msg);
		break;
	case SSTART:
		playing = 1;
		rests = start = moved = wr = rd = 0;
		count(SOUND, SFLOW, bufsz);
		break;
	case SSTOP:
		playing = 0;
		rests = in(IDLE);
		count(SOUND, SSTOP, 0);
		break;
	case SDATA:
		if (playing && n > 0 && wr + n - rd <= RING) {
			left = n;
			break;
		}
		/* FALLTHROUGH */
	default:
		hush();
	}
}

static void
sound(int fd)
{
	int n;

	if (left)
		n = read(fds[fd].fd, ring + wr % RING,
		         MIN(left, RING - wr % RING));
	else
		n = read(fds[fd].fd, (char *)&msg + got, sizeof(msg) - got);
	if (n <= 0) {
		hush();
	} else if (left) {
		left -= n;
		wr += n;
	} else if ((got += n) == sizeof(msg)) {
		got = 0;
		message();
	}
}

/* n blocks behind a header of RTP; what has not come in time is silence */
static void
packet(int n)
{
	unsigned char b[2048] = { 0x80, 96, seq >> 8, seq, stamp >> 24,
		stamp >> 16, stamp >> 8, stamp, 0, 0, 0, 1, n };
	unsigned char pcm[BLOCK * FRAME];
	ssize_t w;
	int i, len = 13;

	seq++;
	stamp += n * BLOCK;
	while (n--) {
		for (i = 0; i < (int)sizeof(pcm); i++, rd++)
			pcm[i] = rd < wr ? ring[rd % RING] : 0;
		if (sbc_encode(&sbc, pcm, sizeof(pcm), b + len,
		    sizeof(b) - len, &w) > 0)
			len += w;
	}
	trace("sound >", b, len);
	if (stage != START || write(fds[MEDIA].fd, b, len) >= 0 ||
	    errno != EAGAIN)
		return;
	/* the radio is slow: less to send, for a while; one stall, one step */
	if (faster < in(500)) {
		sbc.bitpool = MAX(sbc.bitpool - 2, MAX(conf[2], 12));
		faster = in(1000);
	}
}

/* each 10 ms: what has been heard by now, and what is due to go
 * what goes now is heard delay later, so that much is always gone ahead */
static void
tick(void)
{
	long long now = us(), heard;
	int ahead = MIN(bufsz - WAIT, delay * RATE / 1000), n;

	if (!start) {
		if (stage != START || wr < bufsz * FRAME)
			return;
		/* sndiod begins with silence, which we need not send */
		while (rd < ahead * FRAME && !ring[rd])
			rd++;
		rd -= rd % FRAME;
		start = now + (ahead - rd / FRAME) * 1000000LL / RATE;
	}
	heard = (now - start) * RATE / 1000000;
	for (; moved + ROUND <= heard; moved += ROUND) {
		count(SOUND, SFLOW, ROUND);
		count(SOUND, SMOVE, ROUND);
	}
	while (rd / FRAME <= heard + ahead) {
		n = (mtu - 13) / (int)sbc_get_frame_length(&sbc);
		packet(MAX(1, MIN(n, BLOCKS)));
	}
}

/* AVDTP: which endpoint of theirs plays what we send, and when */

static void
avdtp(int kind, int lab, int sig, const void *data, int n)
{
	unsigned char b[32] = { lab << 4 | kind, sig };

	memcpy(b + 2, data, n);
	trace("avdtp >", b, 2 + n);
	write(fds[SIG].fd, b, 2 + n);
}

static void
ask(int sig)
{
	unsigned char b[] = { seps[sep] << 2, US << 2, 1, 0, 7, 6, 0, 0,
		conf[0], conf[1], conf[2], conf[3], 8, 0 };

	asked = sig;
	acts = in(5000);
	label = (label + 1) & 0xf;
	avdtp(COMMAND, label, sig, b, sig == DISCOVER ? 0 :
	      sig != SETCONF ? 1 : reports ? 14 : 12);
}

/* from the services in p, those of SBC, whose every bit is a choice: joint
 * stereo if it can be, 48 kHz, 16 blocks, 8 bands, by loudness, as all can */
static int
choose(const unsigned char *p, int n)
{
	const unsigned char *c = NULL;
	int i;

	reports = 0;
	for (i = 0; i + 2 <= n && i + 2 + p[i + 1] <= n; i += 2 + p[i + 1])
		if (p[i] == 8)
			reports = 1;
		else if (p[i] == 7 && p[i + 1] >= 6 && !p[i + 2] && !p[i + 3])
			c = p + i + 4;
	if (!c || !(c[0] & 0x10) || !(c[0] & 3) || (c[1] & 0x15) != 0x15)
		return 0;
	conf[0] = 0x10 | (c[0] & 1 ? 1 : 2);
	conf[1] = 0x15;
	conf[2] = c[2];
	conf[3] = MIN(c[3], 58);
	return conf[3] >= conf[2];
}

/* the channel for the sound is through: programs that play may come over */
static void
opened(void)
{
	struct l2opts o = { 0 };
	socklen_t n = sizeof(o);
	int v = 6;

	getsockopt(fds[MEDIA].fd, SOL_L2CAP, 1, &o, &n);
	mtu = o.omtu;
	setsockopt(fds[MEDIA].fd, SOL_SOCKET, SO_PRIORITY, &v, sizeof(v));
	/* late sound is of no use: the kernel holds no more than some 50 ms */
	v = 4 * mtu;
	setsockopt(fds[MEDIA].fd, SOL_SOCKET, SO_SNDBUF, &v, sizeof(v));
	sbc_finish(&sbc);
	sbc_init_a2dp(&sbc, 0, conf, sizeof(conf));
	sbc.bitpool = conf[3];
	acts = 0;
	calls = in(2000);
	if (wants == 'c')
		answer(0, "");
	if (sndiod >= 0)
		syscall(SYS_pidfd_send_signal, sndiod, SIGHUP, NULL, 0);
}

static void
answered(int kind, const unsigned char *p, int n)
{
	int sig = asked, i;

	asked = 0;
	acts = 0;
	if (kind != ACCEPT) {
		if (sig == ALLCAPS)
			ask(GETCAPS);           /* older than AVDTP 1.3 */
		else if (sig == START || sig == SUSPEND)
			acts = in(2000);        /* again, then */
		else
			drop(EPROTO);
		return;
	}
	switch (sig) {
	case DISCOVER:
		/* for sound, that they play, and not in use */
		for (sep = nseps = i = 0; i + 2 <= n && nseps < LEN(seps);
		     i += 2)
			if (p[i + 1] >> 3 == 1 && !(p[i] & 2))
				seps[nseps++] = p[i] >> 2;
		if (nseps)
			ask(ALLCAPS);
		else
			drop(EPROTO);
		break;
	case GETCAPS:
	case ALLCAPS:
		if (choose(p, n))
			ask(SETCONF);
		else if (++sep < nseps)
			ask(ALLCAPS);
		else
			drop(EPROTO);
		break;
	case SETCONF:
		stage = SETCONF;
		ask(OPEN);
		break;
	case OPEN:
		stage = OPEN;
		call(MEDIA, PSMAVD);
		break;
	case START:
		stage = START;
		break;
	case SUSPEND:
		stage = OPEN;
	}
}

static void
commanded(int lab, int sig, const unsigned char *p, int n)
{
	static const unsigned char can[] = { 1, 0, 7, 6, 0, 0,
		0x13, 0x15, 2, 58, 8, 0 };
	unsigned char us[] = { US << 2 | (stage ? 2 : 0), 0 };
	unsigned char no[] = { n ? *p : 0, 0x31 };      /* not now */

	/* they lead; but if they stop half way, we go on */
	if (!asked && !stage)
		acts = in(1000);
	switch (sig) {
	case DISCOVER:
		avdtp(ACCEPT, lab, sig, us, sizeof(us));
		return;
	case GETCAPS:
	case ALLCAPS:
		avdtp(ACCEPT, lab, sig, can, sig == ALLCAPS ? 12 : 10);
		return;
	case SETCONF:
		if (stage || n < 2 || !choose(p + 2, n - 2)) {
			avdtp(REJECT, lab, sig, "\7\x29", 2);
			return;
		}
		sep = 0;
		seps[0] = p[1] >> 2;
		stage = SETCONF;
		acts = in(5000);
		break;
	case OPEN:
	case START:
	case SUSPEND:
		if (stage < (sig == OPEN ? SETCONF : OPEN)) {
			avdtp(REJECT, lab, sig, no, 2);
			return;
		}
		stage = sig == START ? START : OPEN;
		if (sig == START && !playing)
			rests = in(IDLE);
		break;
	case CLOSE:
	case ABORT:
		avdtp(ACCEPT, lab, sig, NULL, 0);
		stage = 0;
		shut(MEDIA);
		hush();
		return;
	case DELAYED:
		if (n >= 3 && BE16(p + 1))
			delay = BE16(p + 1) / 10;
		break;
	default:
		avdtp(UNKNOWN, lab, sig, NULL, 0);
		return;
	}
	avdtp(ACCEPT, lab, sig, NULL, 0);
}

static void
signals(int fd)
{
	unsigned char b[1024];
	int n;

	n = read(fds[fd].fd, b, sizeof(b));
	trace("avdtp <", b, n);
	if (n <= 0)
		drop(ECONNRESET);
	else if (n < 2 || *b & 0xc)
		;                       /* in parts, which none of ours needs */
	else if (!(*b & 3))
		commanded(*b >> 4, b[1] & 0x3f, b + 2, n - 2);
	else if (asked && *b >> 4 == label)
		answered(*b & 3, b + 2, n - 2);
}

/* The program bt */

static void
list(int s)
{
	struct dev *d;
	char here[16] = "+";

	if (battery >= 0)
		snprintf(here, sizeof(here), "+%d%%", battery);
	dprintf(s, "0");
	for (d = devs; d < devs + ndevs; d++)
		dprintf(s, "%s %s %s\n", fds[MEDIA].fd >= 0 &&
		        !memcmp(d->addr, peer, 6) ? here : "-",
		        text(d->addr), d->name);
}

/* one that waits for the radio is CMD, and the others need not wait for it */
static void
command(int fd)
{
	struct timeval t = { 0, 100000 };
	unsigned char a[6];
	char l[64], *arg;
	struct dev *d;
	int s, n;

	if ((s = accept4(fds[fd].fd, NULL, NULL, SOCK_CLOEXEC)) < 0)
		return;
	setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &t, sizeof(t));
	n = read(s, l, sizeof(l) - 1);
	l[MAX(n, 0)] = '\0';
	l[strcspn(l, "\n")] = '\0';
	if ((arg = strchr(l, ' ')))
		*arg++ = '\0';
	if (!*l || wants || hci < 0) {
		if (*l)
			dprintf(s, "1%s", strerror(wants ? EBUSY : ENODEV));
		else
			list(s);
		close(s);
		return;
	}
	use(CMD, s);
	if (!strcmp(l, "scan")) {
		nseen = 0;
		wants = 's';
		set(SCAN, 1);
	} else if (!arg || !address(arg, a)) {
		answer(2, "");
	} else if (!strcmp(l, "pair") && find(devs, ndevs, a)) {
		answer(1, "It is paired: forget it first");
	} else if (!strcmp(l, "pair")) {
		wants = 'p';
		memcpy(mate, a, 6);
		set(BONDABLE, 1);
		mgmtdev(PAIR, a, 3);
	} else if (!(d = find(devs, ndevs, a))) {
		answer(1, strerror(ENODEV));
	} else if (!strcmp(l, "connect")) {
		wants = 'c';
		if (memcmp(peer, a, 6) || fds[SIG].fd < 0 ||
		    fds[SIG].events == POLLOUT) {
			hangup();
			memcpy(peer, a, 6);
			asked = DISCOVER;
			acts = in(12000);
			call(SIG, PSMAVD);
		} else if (fds[MEDIA].fd >= 0)
			answer(0, "");
		else if (!stage && !asked && !acts)
			ask(DISCOVER);
		/* or it is they who call, and we are about to be through */
	} else if (!strcmp(l, "disconnect")) {
		mgmtdev(DISCONNECT, a, -1);
		answer(0, "");
	} else if (!strcmp(l, "forget")) {
		mgmtdev(UNPAIR, a, 1);
		mgmtdev(DISALLOW, a, -1);
		*d = devs[--ndevs];
		save();
		answer(0, "");
	} else
		answer(2, "");
}

/* it was interrupted */
static void
quits(int fd)
{
	shut(fd);
	wants = 0;
}

/* What is polled */

static void
hangup(void)
{
	if (held)
		press(held, 0);
	shut(SIG);
	shut(MEDIA);
	shut(AVC);
	shut(WHERE);
	shut(PHONE);
	shut(LEVEL);
	hush();
	stage = asked = 0;
	level = battery = -1;
	delay = DELAY;
	acts = rests = calls = faster = 0;
}

/* the headphones are gone, or did not come */
static void
drop(int why)
{
	hangup();
	if (wants == 'c')
		answer(1, strerror(why));
}

/* a device that is not the one we have takes over with a channel for AVDTP, but
 * not while you wait for another; a second such channel is for the sound */
static void
called(int fd)
{
	struct sockl2 a;
	socklen_t n = sizeof(a);
	int s, to = fd == LSDP ? SDP : AVC;

	if ((s = accept4(fds[fd].fd, (struct sockaddr *)&a, &n,
	    SOCK_NONBLOCK | SOCK_CLOEXEC)) < 0)
		return;
	if (fd == LSDP && !wants && fds[SIG].fd < 0) {
		/* some look only for a telephone, and go: so we call them,
		 * unless they speak of sound first */
		memcpy(peer, a.addr, 6);
		calls = in(500);
	} else if (fd != LSDP && memcmp(peer, a.addr, 6)) {
		if (wants == 'c' || (fd == LAVC && fds[SIG].fd >= 0)) {
			close(s);
			return;
		}
		hangup();
		memcpy(peer, a.addr, 6);
	}
	if (fd == LAVD && stage == OPEN) {
		to = MEDIA;
	} else if (fd == LAVD) {
		if (stage)
			hangup();
		/* our own call to it may be on its way, but this one will do */
		asked = calls = 0;
		acts = in(1000);
		to = SIG;
	}
	use(to, s);
	if (to == MEDIA)
		opened();
	else if (to == AVC)
		notice();
}

/* our own call has an answer */
static void
through(int i)
{
	socklen_t n = sizeof(int);
	int e = 0;

	getsockopt(fds[i].fd, SOL_SOCKET, SO_ERROR, &e, &n);
	/* or it failed at once, which is no error of the socket's */
	if (!e && fds[i].revents & POLLHUP)
		e = EHOSTUNREACH;
	fds[i].events = POLLIN;
	if (e && i < SIG)
		shut(i);        /* their buttons or battery: not the sound */
	else if (e && i == SIG && acts > in(1000)) {
		/* it may be calling another, or us: again, until acts */
		shut(SIG);
		calls = in(1000);
	} else if (e)
		drop(e);
	else if (i == SIG)
		ask(DISCOVER);
	else if (i == MEDIA)
		opened();
	else if (i == AVC)
		notice();
	else if (i == WHERE)
		write(fds[i].fd, query, sizeof(query));
}

/* nothing is said on it, so it was closed */
static void
media(int fd)
{
	char c;

	if (read(fds[fd].fd, &c, 1) > 0)
		return;
	stage = 0;
	shut(fd);
	hush();
}

static int
due(long long *t)
{
	if (!*t || *t > in(0))
		return 0;
	*t = 0;
	return 1;
}

static void
timers(void)
{
	int ready = fds[MEDIA].fd >= 0 && fds[MEDIA].events == POLLIN;

	if (due(&acts)) {
		if (asked || (stage && fds[MEDIA].fd < 0))
			drop(ETIMEDOUT);
		else if (!stage)
			ask(DISCOVER);
	}
	if (playing && ready && stage == OPEN && !asked && !acts)
		ask(START);
	if (due(&rests) && stage == START && !asked)
		ask(SUSPEND);
	if (due(&calls)) {
		if (fds[SIG].fd < 0)
			call(SIG, PSMAVD);
		else {
			if (fds[AVC].fd < 0)
				call(AVC, PSMAVC);
			if (fds[PHONE].fd < 0)
				call(WHERE, PSMSDP);
		}
	}
	if (due(&faster) && ++sbc.bitpool < conf[3])
		faster = in(1000);
	if (playing)
		tick();
}

/* ms until the next is due */
static int
wait(void)
{
	long long t[] = { acts, rests, calls, faster }, n = in(0), least = -1;
	int i;

	/* below 0, poll would wait for ever: we may be late already */
	if (playing && start) {
		least = start + (moved + ROUND) * 1000000 / RATE - us();
		least = MIN(10, MAX(0, least / 1000 + 1));
	}
	for (i = 0; i < LEN(t); i++)
		if (t[i] && (least < 0 || t[i] - n < least))
			least = MAX(t[i] - n, 0);
	return least;
}

static int
unixsock(const char *path)
{
	struct sockaddr_un a = { AF_UNIX };
	struct group *g = getgrnam("wheel");
	int s;

	strcpy(a.sun_path, path);
	unlink(path);
	if (!g || (s = socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0)) < 0 ||
	    bind(s, (struct sockaddr *)&a, sizeof(a)) < 0 ||
	    chown(path, 0, g->gr_gid) < 0 || chmod(path, 0660) < 0 ||
	    listen(s, 4) < 0)
		die(path);
	return s;
}

int
main(void)
{
	static void (*const handle[NFD])(int) = {
		[MGMT] = event, [RFKILL] = rfkill, [CMD] = quits,
		[LCMD] = command, [SOUND] = sound, [LEVEL] = volume,
		[LSOUND] = sounded, [LSDP] = called, [LAVC] = called,
		[LAVD] = called, [SDP] = sdp, [AVC] = avrcp,
		[WHERE] = where, [PHONE] = phone, [SIG] = signals,
		[MEDIA] = media,
	};
	struct sockhci a = { AF_BLUETOOTH, 0xffff, 3 };
	struct sched_param rt = { .sched_priority = 50 };
	int i, s;

	signal(SIGPIPE, SIG_IGN);
	umask(077);
	for (i = 0; i < NFD; i++)
		fds[i].fd = -1;
	delay = DELAY;
	load();
	keyboard();
	if ((s = socket(AF_BLUETOOTH, SOCK_RAW | SOCK_CLOEXEC, 1)) < 0 ||
	    bind(s, (struct sockaddr *)&a, sizeof(a)) < 0)
		die("bluetooth");
	use(MGMT, s);
	use(LSDP, listener(PSMSDP));
	use(LAVC, listener(PSMAVC));
	use(LAVD, listener(PSMAVD));
	use(LCMD, unixsock(BTSOCK));
	mkdir(SNDDIR, 0755);
	chmod(SNDDIR, 0755);
	use(LSOUND, unixsock(SNDSOCK));
	use(RFKILL, open("/dev/rfkill", O_RDONLY | O_NONBLOCK | O_CLOEXEC));
	/* musl has no more than a stub of it */
	syscall(SYS_sched_setscheduler, 0, SCHED_FIFO, &rt);
	mgmt(INDEXES, NULL, 0);
	for (;;) {
		poll(fds, NFD, wait());
		for (i = 0; i < NFD; i++) {
			if (fds[i].fd < 0 || !fds[i].revents)
				continue;
			if (fds[i].events == POLLOUT)
				through(i);
			else
				handle[i](i);
		}
		timers();
	}
}
