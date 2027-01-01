/* See LICENSE file for copyright and license details. */
#include <sys/swap.h>

#include <libgen.h>
#include <mntent.h>
#include <stdio.h>
#include <string.h>

#include "util.h"

static int off, flags;

static int
swap(const char *file)
{
	if ((off ? swapoff(file) : swapon(file, flags)) == 0)
		return 0;
	weprintf("%s:", file);
	return 1;
}

static void
usage(void)
{
	eprintf("usage: swapon [-dp] -a | file ...\n"
	        "       swapoff -a | file ...\n");
}

int
main(int argc, char *argv[])
{
	struct mntent *me;
	int aflag = 0, ret = 0;
	FILE *fp;

	off = !strcmp(basename(*argv), "swapoff");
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
		ret |= swap(*argv);
	if (!aflag)
		return ret;

	if (!(fp = setmntent("/etc/fstab", "r")))
		eprintf("/etc/fstab:");
	while ((me = getmntent(fp)))
		if (!strcmp(me->mnt_type, MNTTYPE_SWAP) &&
		    (off || !hasmntopt(me, MNTOPT_NOAUTO)))
			ret |= swap(me->mnt_fsname);
	return ret;
}
