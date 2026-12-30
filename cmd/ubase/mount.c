/* See LICENSE file for copyright and license details. */
#include <sys/mount.h>
#include <sys/stat.h>

#include <errno.h>
#include <glob.h>
#include <mntent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

/* what the kernel wants as a flag: the word that sets it, and the one that
 * clears it */
static const struct word {
	char *set, *clear;
	unsigned long flag;
} words[] = {
	{ "defaults",	"",		0 },
	{ "remount",	"",		MS_REMOUNT },
	{ "bind",	"",		MS_BIND },
	{ "ro",		"rw",		MS_RDONLY },
	{ "sync",	"async",	MS_SYNCHRONOUS },
	{ "dirsync",	"",		MS_DIRSYNC },
	{ "nodev",	"dev",		MS_NODEV },
	{ "noexec",	"exec",		MS_NOEXEC },
	{ "nosuid",	"suid",		MS_NOSUID },
	{ "noatime",	"atime",	MS_NOATIME },
	{ "nodiratime",	"diratime",	MS_NODIRATIME },
	{ "relatime",	"norelatime",	MS_RELATIME },
	{ "mand",	"nomand",	MS_MANDLOCK },
	{ "noauto",	"auto",		0 },
	{ NULL },
};

/* what the words say, and what the letters do, which stands above them */
static unsigned long flags, letters;
/* the other words, which are the file system's own */
static char data[1024];

/* is s the first n letters of list, a word there */
static int
is(const char *s, const char *list, size_t n)
{
	return strlen(s) == n && !strncmp(s, list, n);
}

static void
options(const char *list)
{
	const struct word *w;
	size_t n, len;

	for (; *list; list += n + (list[n] == ',')) {
		n = strcspn(list, ",");
		w = words;
		while (w->set && !is(w->set, list, n) && !is(w->clear, list, n))
			w++;
		if (w->set) {
			if (is(w->set, list, n))
				flags |= w->flag;
			else
				flags &= ~w->flag;
			continue;
		}
		len = strlen(data);
		if (len + n + 2 > sizeof(data))
			eprintf("too many options\n");
		snprintf(data + len, sizeof(data) - len, "%s%.*s",
		         len ? "," : "", (int)n, list);
	}
}

/* is t in a list as ext4,vfat, or not in it, if no is before it */
static int
wanted(const char *t, const char *list)
{
	size_t n;
	int no;

	if (!list)
		return 1;
	no = !strncmp(list, "no", 2) && strcmp(list, "none");
	for (list += 2 * no; *list; list += n + (list[n] == ',')) {
		n = strcspn(list, ",");
		if (is(t, list, n))
			return !no;
	}
	return no;
}

/* PARTUUID=681bc323-e3c1 is a partition by its own number, as its name depends
 * on what other disks are there: this is its name of now */
static char *
device(char *s)
{
	static char dev[133] = "/dev/";
	char line[128];
	glob_t g;
	size_t i;
	FILE *fp;

	if (strncmp(s, "PARTUUID=", 9) ||
	    glob("/sys/class/block/*/uevent", 0, NULL, &g))
		return s;
	for (i = 0; i < g.gl_pathc && s != dev; i++) {
		if (!(fp = fopen(g.gl_pathv[i], "r")))
			continue;
		while (fgets(line, sizeof(line), fp)) {
			line[strcspn(line, "\n")] = '\0';
			/* this one comes first */
			if (!strncmp(line, "DEVNAME=", 8))
				strcpy(dev + 5, line + 8);
			else if (!strcmp(line, s))
				s = dev;
		}
		fclose(fp);
	}
	return s;
}

static int
mounted(const char *dir)
{
	struct stat st, mst;
	struct mntent *me, ent;
	char buf[2 * BUFSIZ];
	int ret = 0;
	FILE *fp;

	if (stat(dir, &st) < 0)
		return 0;
	if (!(fp = setmntent("/proc/mounts", "r")))
		eprintf("/proc/mounts:");
	while (!ret && (me = getmntent_r(fp, &ent, buf, sizeof(buf))))
		ret = !stat(me->mnt_dir, &mst) &&
		      mst.st_dev == st.st_dev && mst.st_ino == st.st_ino;
	endmntent(fp);
	return ret;
}

/* all of fstab */
static int
all(const char *types)
{
	struct mntent *me;
	int ret = 0;
	FILE *fp;

	if (!(fp = setmntent("/etc/fstab", "r")))
		eprintf("/etc/fstab:");
	while ((me = getmntent(fp))) {
		if (hasmntopt(me, MNTOPT_NOAUTO) ||
		    !strcmp(me->mnt_type, MNTTYPE_SWAP) ||
		    !wanted(me->mnt_type, types) || mounted(me->mnt_dir))
			continue;
		flags = 0;
		*data = '\0';
		options(me->mnt_opts);
		if (mount(device(me->mnt_fsname), me->mnt_dir, me->mnt_type,
		          letters | flags, data) < 0) {
			weprintf("%s:", me->mnt_fsname);
			ret = 1;
		}
	}
	return ret;
}

/* the line in file of source, or, without one, of target, whichever it is */
static struct mntent *
find(const char *file, const char *source, const char *target)
{
	struct mntent *me;
	FILE *fp;

	if (!(fp = setmntent(file, "r")))
		return NULL;
	while ((me = getmntent(fp)))
		if (!strcmp(me->mnt_fsname, source ? source : target) ||
		    (!source && !strcmp(me->mnt_dir, target)))
			break;
	endmntent(fp);
	return me;
}

/* as the kernel finds the type of the root: by trying each that it knows and
 * that wants a disk, silently, in its order. The disk alone decides, so the
 * options wait until the type is found */
static int
guess(const char *source, const char *target)
{
	unsigned long f = letters | flags;
	char line[64], *type = line + 1;
	int err = EINVAL;
	FILE *fp;

	if (!(fp = fopen("/proc/filesystems", "r")))
		eprintf("/proc/filesystems:");
	while (fgets(line, sizeof(line), fp)) {
		/* the others have nodev here */
		if (*line != '\t')
			continue;
		line[strcspn(line, "\n")] = '\0';
		if (mount(source, target, type, f | MS_SILENT, "") == 0) {
			if (!*data)
				return 0;
			umount(target);
			return mount(source, target, type, f, data);
		}
		/* that it is another says nothing: what else is wrong does */
		if (errno != EINVAL)
			err = errno;
	}
	errno = err;
	return -1;
}

static void
usage(void)
{
	eprintf("usage: %s [-BMRnr] [-t type] [-o option,...] "
	        "[[source] target [-r]]\n"
	        "       %s -a [-t type]\n", argv0, argv0);
}

int
main(int argc, char *argv[])
{
	char *type = NULL, *source = NULL, *target;
	int aflag = 0, oflag = 0, ret;
	struct mntent *me;
	FILE *fp;

	ARGBEGIN {
	case 'B':
		letters |= MS_BIND;
		break;
	case 'M':
		letters |= MS_MOVE;
		break;
	case 'R':
		letters |= MS_BIND | MS_REC;
		break;
	case 'a':
		aflag = 1;
		break;
	case 'n':
		break;
	case 'o':
		oflag = 1;
		options(EARGF(usage()));
		break;
	case 'r':
		letters |= MS_RDONLY;
		break;
	case 't':
		type = EARGF(usage());
		break;
	default:
		usage();
	} ARGEND

	/* v7's had it last */
	if (argc > 1 && !strcmp(argv[argc - 1], "-r")) {
		letters |= MS_RDONLY;
		argc--;
	}
	if (argc > 2 || (aflag && argc))
		usage();
	if (aflag)
		return all(type);
	if (!argc) {
		if (!(fp = setmntent("/proc/mounts", "r")))
			eprintf("/proc/mounts:");
		while ((me = getmntent(fp)))
			printf("%s on %s\n", me->mnt_fsname, me->mnt_dir);
		return 0;
	}

	if (argc == 2) {
		source = argv[0];
		target = argv[1];
	} else if (!(target = realpath(argv[0], NULL)))
		eprintf("%s:", argv[0]);
	/* what is mounted already, or can be, says of what type it is */
	if ((me = find("/proc/mounts", source, target)) ||
	    (me = find("/etc/fstab", source, target))) {
		if (!source) {
			source = me->mnt_fsname;
			target = me->mnt_dir;
		}
		if (!oflag)
			options(me->mnt_opts);
		if (!type)
			type = me->mnt_type;
	} else if (!source)
		eprintf("can't find %s in /etc/fstab\n", target);
	source = device(source);
	if (type || (letters | flags) & (MS_BIND | MS_MOVE | MS_REMOUNT))
		ret = mount(source, target, type, letters | flags, data);
	else
		ret = guess(source, target);
	if (ret < 0)
		eprintf("%s:", source);
	return 0;
}
