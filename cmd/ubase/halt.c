/* See LICENSE file for copyright and license details. */
#include <sys/reboot.h>

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "util.h"

static void
usage(void)
{
	eprintf("usage: %s [-p | -r]\n", argv0);
}

int
main(int argc, char *argv[])
{
	int how = RB_HALT_SYSTEM;

	ARGBEGIN {
	case 'p':
		how = RB_POWER_OFF;
		break;
	case 'r':
		how = RB_AUTOBOOT;
		break;
	default:
		usage();
	} ARGEND

	if (argc)
		usage();
	sync();
	if (reboot(how) < 0)
		eprintf("reboot:");
	return 0;
}
