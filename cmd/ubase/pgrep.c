/* See LICENSE file for copyright and license details. */
#include <ctype.h>
#include <dirent.h>
#include <errno.h>
#include <libgen.h>
#include <pwd.h>
#include <regex.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>

#include "util.h"

/* by their numbers on x86, from 1 */
static const char *const names[] = {
	"HUP", "INT", "QUIT", "ILL", "TRAP", "ABRT", "BUS", "FPE", "KILL",
	"USR1", "SEGV", "USR2", "PIPE", "ALRM", "TERM", "STKFLT", "CHLD",
	"CONT", "STOP", "TSTP", "TTIN", "TTOU", "URG", "XCPU", "XFSZ",
	"VTALRM", "PROF", "WINCH", "IO", "PWR", "SYS",
};

/* the signal to send, or -1 to print */
static int sig = -1;
static int aflag, lflag;

static void
usage(void)
{
	eprintf("usage: pgrep [-aflnox] [-u user] pattern\n"
	        "       pkill [-signal] [-fnox] [-u user] pattern\n");
}

static int
number(const char *s)
{
	size_t i;

	if (isdigit(*s))
		return estrtol(s, 10);
	if (!strncasecmp(s, "SIG", 3))
		s += 3;
	for (i = 0; i < sizeof(names) / sizeof(*names); i++)
		if (!strcasecmp(s, names[i]))
			return i + 1;
	eprintf("%s: no such signal\n", s);
	return 0;
}

/* a thread of the kernel has only a name */
static const char *
text(const struct proc *p, int whole)
{
	return whole && *p->cmd ? p->cmd : p->name;
}

/* prints it, or signals it: is that done */
static int
take(const struct proc *p)
{
	if (sig < 0) {
		printf(aflag || lflag ? "%d %s\n" : "%d\n", p->pid,
		       text(p, aflag));
		return 1;
	}
	if (!kill(p->pid, sig))
		return 1;
	/* or it ended meanwhile */
	if (errno != ESRCH)
		weprintf("kill %d:", p->pid);
	return 0;
}

/* whether this process comes from p: the shell that runs it has the pattern in
 * its command too, and so has the copy of it at the other end of a pipe */
static int
asks(const struct proc *p)
{
	struct proc q = { .ppid = getppid() };
	char pid[16];

	while (q.ppid) {
		snprintf(pid, sizeof(pid), "%d", q.ppid);
		if (readproc(pid, &q) < 0)
			break;
		if (q.pid == p->pid ||
		    (q.pid == p->ppid && !strcmp(q.cmd, p->cmd)))
			return 1;
	}
	return 0;
}

int
main(int argc, char *argv[])
{
	int fflag = 0, xflag = 0, only = 0, found = 0;
	struct proc p, best = { 0 };
	struct passwd *pw = NULL;
	uid_t uid, euid;
	struct dirent *d;
	const char *s;
	regmatch_t m;
	regex_t re;
	DIR *dp;

	if (!strcmp(basename(*argv), "pkill")) {
		sig = SIGTERM;
		if (argc > 1 && *argv[1] == '-' &&
		    (isdigit(argv[1][1]) || isupper(argv[1][1]))) {
			sig = number(argv[1] + 1);
			argv[1] = argv[0];
			argv++, argc--;
		}
	}
	ARGBEGIN {
	case 'a':
		aflag = 1;
		break;
	case 'f':
		fflag = 1;
		break;
	case 'l':
		lflag = 1;
		break;
	case 'n':
	case 'o':
		only = ARGC();
		break;
	case 'u':
		s = EARGF(usage());
		if (!(pw = getpwnam(s)))
			eprintf("unknown user id: %s\n", s);
		break;
	case 'x':
		xflag = 1;
		break;
	default:
		usage();
	} ARGEND

	if (argc > 1 || (!argc && !pw))
		usage();
	if (regcomp(&re, argc ? *argv : "", REG_EXTENDED))
		eprintf("%s: not a regular expression\n", *argv);

	if (!(dp = opendir("/proc")))
		eprintf("/proc:");
	while ((d = readdir(dp))) {
		if (readproc(d->d_name, &p) < 0 || p.pid == getpid())
			continue;
		if (pw && (uids(p.pid, &uid, &euid) < 0 || euid != pw->pw_uid))
			continue;
		s = text(&p, fflag);
		if (regexec(&re, s, 1, &m, 0) ||
		    (xflag && (m.rm_so || s[m.rm_eo])))
			continue;
		p.cmd = estrdup(p.cmd);
		if (fflag && asks(&p))
			continue;
		if (!only)
			found |= take(&p);
		else if (!best.pid || (only == 'n' ? p.start >= best.start :
		         p.start < best.start))
			best = p;
	}
	if (best.pid)
		found = take(&best);
	return !found;
}
