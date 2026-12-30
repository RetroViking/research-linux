/* See LICENSE file for copyright and license details. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <utmp.h>

#include "util.h"

static void
usage(void)
{
	eprintf("usage: %s [-m] [file | am i]\n", argv0);
}

int
main(int argc, char *argv[])
{
	char when[sizeof("Mmm dd hh:mm")], *file = UTMP, *tty = NULL;
	struct utmp usr;
	int mflag = 0;
	time_t t;
	FILE *fp;

	ARGBEGIN {
	case 'm':
		mflag = 1;
		break;
	default:
		usage();
	} ARGEND

	if (argc > 2)
		usage();
	if (argc == 1)
		file = argv[0];
	/* any two words, as v7's */
	if (mflag || argc == 2) {
		if (!(tty = ttyname(0)))
			eprintf("ttyname: stdin:");
		if (!strncmp(tty, "/dev/", 5))
			tty += 5;
	}

	if (!(fp = fopen(file, "r")))
		eprintf("%s:", file);
	while (fread(&usr, sizeof(usr), 1, fp) == 1) {
		if (!*usr.ut_name || !*usr.ut_line || *usr.ut_line == '~' ||
		    (tty && strcmp(usr.ut_line, tty)))
			continue;
		t = usr.ut_time;
		strftime(when, sizeof(when), "%b %e %H:%M", localtime(&t));
		printf("%-8.8s %-8.8s%s\n", usr.ut_name, usr.ut_line, when);
	}
	return 0;
}
