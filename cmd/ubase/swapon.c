/* See LICENSE file for copyright and license details. */
#include <sys/swap.h>

#include <mntent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

static int flags;

static int
on(const char *file)
{
	if (swapon(file, flags) == 0)
		return 0;
	weprintf("%s:", file);
	return 1;
}

static void
usage(void)
{
	eprintf("usage: %s [-dp] -a | file ...\n", argv0);
}

int
main(int argc, char *argv[])
{
	struct mntent *me;
	int aflag = 0, ret = 0;
	FILE *fp;

	ARGBEGIN {
	case 'a':
		aflag = 1;
		break;
	case 'd':
		flags |= SWAP_FLAG_DISCARD;
		break;
	case 'p':
		flags |= SWAP_FLAG_PREFER;
		break;
	default:
		usage();
	} ARGEND

	if (!aflag == !argc)
		usage();
	for (; *argv; argv++)
		ret |= on(*argv);
	if (!aflag)
		return ret;

	if (!(fp = setmntent("/etc/fstab", "r")))
		eprintf("/etc/fstab:");
	while ((me = getmntent(fp)))
		if (!strcmp(me->mnt_type, MNTTYPE_SWAP) &&
		    !hasmntopt(me, MNTOPT_NOAUTO))
			ret |= on(me->mnt_fsname);
	return ret;
}
