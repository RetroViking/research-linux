/* See LICENSE file for copyright and license details. */
#include <errno.h>
#include <grp.h>
#include <libgen.h>
#include <pwd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "util.h"

static void
usage(void)
{
	eprintf("usage: %s [-lp] [username]\n", argv0);
}

int
main(int argc, char *argv[])
{
	char *shell, *name, *pass, *s;
	int lflag = 0, pflag = 0;
	struct passwd *pw;

	ARGBEGIN {
	case 'l':
		lflag = 1;
		break;
	case 'p':
		pflag = 1;
		break;
	default:
		usage();
	} ARGEND

	if (argc > 1)
		usage();
	pw = epwnam(argc ? argv[0] : "root");
	if (getuid()) {
		if (!(pass = getpass("Password: ")))
			eprintf("getpass:");
		checkpass(pw, pass);
	}

	if (initgroups(pw->pw_name, pw->pw_gid) < 0)
		eprintf("initgroups:");
	if (setgid(pw->pw_gid) < 0)
		eprintf("setgid:");
	if (setuid(pw->pw_uid) < 0)
		eprintf("setuid:");

	shell = name = *pw->pw_shell ? pw->pw_shell : "/bin/sh";
	if (lflag) {
		s = getenv("TERM");
		clearenv();
		setenv("TERM", s ? s : "linux", 1);
		if (chdir(pw->pw_dir) < 0)
			eprintf("%s:", pw->pw_dir);
		if (asprintf(&name, "-%s", basename(estrdup(shell))) < 0)
			eprintf("asprintf:");
	} else if (pflag && (s = getenv("SHELL")) && *s)
		shell = name = s;
	if (lflag || !pflag) {
		setenv("HOME", pw->pw_dir, 1);
		setenv("SHELL", shell, 1);
	}
	if (lflag || (!pflag && strcmp(pw->pw_name, "root"))) {
		setenv("USER", pw->pw_name, 1);
		setenv("LOGNAME", pw->pw_name, 1);
	}
	execl(shell, name, NULL);
	weprintf("%s:", shell);
	return errno == ENOENT ? 127 : 126;
}
