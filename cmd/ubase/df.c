/* See LICENSE file for copyright and license details. */
#include <sys/stat.h>
#include <sys/statvfs.h>

#include <mntent.h>
#include <stdio.h>
#include <stdlib.h>

#include "util.h"

static long blksize = 512;
static int hflag;

/* with -h, in the unit that leaves 1024 of it at most */
static void
size(unsigned long long n)
{
	unsigned long long power = 1;
	char *unit = "BKMGTPE";

	if (hflag) {
		for (n *= blksize; n > power * 1024; power *= 1024)
			unit++;
		printf(" %9llu%c", n / power, *unit);
	} else
		printf(" %9llu", n);
}

static int
show(const char *name, const char *dir)
{
	unsigned long long total, used, avail, all;
	struct statvfs s;

	if (statvfs(dir, &s) < 0) {
		weprintf("%s:", dir);
		return 1;
	}
	total = s.f_blocks * s.f_frsize / blksize;
	avail = s.f_bavail * s.f_frsize / blksize;
	used = total - s.f_bfree * s.f_frsize / blksize;
	all = used + avail;

	printf("%-12s", name);
	size(total);
	size(used);
	size(avail);
	/* rounded up, as POSIX says */
	printf(" %7llu%%  %s\n", all ? (used * 100 + all - 1) / all : 0, dir);
	return 0;
}

/* the file system that has path in it, or on it if path is a disk */
static int
file(const char *path)
{
	struct stat st;
	char *name, *dir;

	if (stat(path, &st) < 0) {
		weprintf("%s:", path);
		return 1;
	}
	if (!(dir = mountof(&st, &name))) {
		weprintf("%s: not mounted\n", path);
		return 1;
	}
	return show(name, dir);
}

static void
usage(void)
{
	eprintf("usage: %s [-ahk] [file ...]\n", argv0);
}

int
main(int argc, char *argv[])
{
	struct mntent *me;
	FILE *fp;
	int ret = 0;

	ARGBEGIN {
	case 'a':
		break;
	case 'h':
		hflag = 1;
		break;
	case 'k':
		hflag = 0;
		blksize = 1024;
		break;
	default:
		usage();
	} ARGEND

	if (hflag)
		printf("Filesystem         Size       Used      "
		       "Avail Capacity   Mounted on\n");
	else
		printf("Filesystem  %ld-blocks      Used     "
		       "Avail Capacity  Mounted on\n", blksize);

	if (argc) {
		for (; *argv; argv++)
			ret |= file(*argv);
		return ret;
	}
	if (!(fp = setmntent("/proc/mounts", "r")))
		eprintf("/proc/mounts:");
	while ((me = getmntent(fp)))
		ret |= show(me->mnt_fsname, me->mnt_dir);
	return ret;
}
