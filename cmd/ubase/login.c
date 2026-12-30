/* See LICENSE file for copyright and license details. */
#include <errno.h>
#include <grp.h>
#include <libgen.h>
#include <pwd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <utmp.h>

#include "util.h"

static void
writeutmp(const char *user, const char *tty)
{
	struct utmp usr = { .ut_type = USER_PROCESS, .ut_pid = getpid() };
	FILE *fp;

	/* tty1, and not /dev/tty1, as v7's had it, and who -m looks for */
	if (!strncmp(tty, "/dev/", 5))
		tty += 5;
	strlcpy(usr.ut_line, tty, sizeof(usr.ut_line));
	strlcpy(usr.ut_user, user, sizeof(usr.ut_user));
	usr.ut_tv.tv_sec = time(NULL);
	if (!(fp = fopen(UTMP, "a")) ||
	    fwrite(&usr, sizeof(usr), 1, fp) != 1 || fclose(fp))
		weprintf("%s:", UTMP);
}

static void
usage(void)
{
	eprintf("usage: %s [-p] username\n", argv0);
}

int
main(int argc, char *argv[])
{
	char *shell, *minus, *pass, *tty;
	struct passwd *pw;
	int pflag = 0;

	ARGBEGIN {
	case 'p':
		pflag = 1;
		break;
	default:
		usage();
	} ARGEND

	if (argc != 1)
		usage();
	if (!isatty(0) || !isatty(1) || !isatty(2))
		eprintf("no tty\n");

	pw = epwnam(argv[0]);
	if (!(pass = getpass("Password: ")))
		eprintf("getpass:");
	checkpass(pw, pass);

	/* no name, if rc failed before /proc was there: then mend it */
	if ((tty = ttyname(0))) {
		writeutmp(pw->pw_name, tty);
		if (chown(tty, pw->pw_uid, pw->pw_gid) < 0)
			weprintf("chown %s:", tty);
	} else
		weprintf("ttyname:");

	if (initgroups(pw->pw_name, pw->pw_gid) < 0)
		eprintf("initgroups:");
	if (setgid(pw->pw_gid) < 0)
		eprintf("setgid:");
	if (setuid(pw->pw_uid) < 0)
		eprintf("setuid:");

	shell = *pw->pw_shell ? pw->pw_shell : "/bin/sh";
	if (!pflag)
		clearenv();
	setenv("HOME", pw->pw_dir, 1);
	setenv("SHELL", shell, 1);
	setenv("USER", pw->pw_name, 1);
	setenv("LOGNAME", pw->pw_name, 1);
	setenv("PATH", "/bin", 1);
	if (chdir(pw->pw_dir) < 0)
		eprintf("%s:", pw->pw_dir);
	if (asprintf(&minus, "-%s", basename(estrdup(shell))) < 0)
		eprintf("asprintf:");
	execl(shell, minus, NULL);
	weprintf("%s:", shell);
	return errno == ENOENT ? 127 : 126;
}
