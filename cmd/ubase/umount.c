/* See LICENSE file for copyright and license details. */
#include <sys/mount.h>
#include <sys/stat.h>

#include <mntent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

static int flags;

static int
off(const char *dir)
{
	if (umount2(dir, flags) == 0)
		return 0;
	weprintf("%s:", dir);
	return 1;
}

/* the last one first, and proc never, as it has the list */
static int
all(void)
{
	struct mntent *me;
	char **dirs = NULL;
	int n = 0, ret = 0;
	FILE *fp;

	if (!(fp = setmntent("/proc/mounts", "r")))
		eprintf("/proc/mounts:");
	while ((me = getmntent(fp))) {
		if (!strcmp(me->mnt_type, "proc"))
			continue;
		if (!(dirs = realloc(dirs, (n + 1) * sizeof(*dirs))))
			eprintf("realloc:");
		dirs[n++] = estrdup(me->mnt_dir);
	}
	endmntent(fp);
	while (n--)
		ret |= off(dirs[n]);
	return ret;
}

static void
usage(void)
{
	eprintf("usage: %s [-fln] -a | name ...\n", argv0);
}

int
main(int argc, char *argv[])
{
	int aflag = 0, ret = 0;
	char *dir, *disk;
	struct stat st;

	ARGBEGIN {
	case 'a':
		aflag = 1;
		break;
	case 'f':
		flags |= MNT_FORCE;
		break;
	case 'l':
		flags |= MNT_DETACH;
		break;
	case 'n':
		break;
	default:
		usage();
	} ARGEND

	if (aflag)
		return all();
	if (!argc)
		usage();
	for (; *argv; argv++) {
		dir = *argv;
		/* v7's took the disk alone */
		if (!stat(dir, &st) && S_ISBLK(st.st_mode) &&
		    !(dir = mountof(&st, &disk)))
			eprintf("%s: not mounted\n", *argv);
		ret |= off(dir);
	}
	return ret;
}
