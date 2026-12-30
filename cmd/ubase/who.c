/* See LICENSE file for copyright and license details. */
#include <pwd.h>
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

static void
putline(const char *name, const char *tty, time_t t)
{
	char when[sizeof("Mmm dd hh:mm")];

	strftime(when, sizeof(when), "%b %e %H:%M", localtime(&t));
	printf("%-8.8s %-8.8s%s\n", name, tty, when);
}

int
main(int argc, char *argv[])
{
	char *file = UTMP, *tty = NULL;
	struct passwd *pw;
	struct utmp usr;
	int mflag = 0;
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
		if (!(tty = ttyname(0))) {
			/* v7's best guess */
			pw = getpwuid(getuid());
			putline(pw ? pw->pw_name : "?", "tty??", time(NULL));
			return 0;
		}
		if (!strncmp(tty, "/dev/", 5))
			tty += 5;
	}

	if (!(fp = fopen(file, "r")))
		eprintf("%s:", file);
	while (fread(&usr, sizeof(usr), 1, fp) == 1) {
		if (!*usr.ut_name || !*usr.ut_line || *usr.ut_line == '~' ||
		    (tty && strcmp(usr.ut_line, tty)))
			continue;
		putline(usr.ut_name, usr.ut_line, usr.ut_time);
	}
	return 0;
}
