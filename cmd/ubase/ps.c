/* See LICENSE file for copyright and license details. */
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/sysinfo.h>
#include <sys/sysmacros.h>

#include <dirent.h>
#include <limits.h>
#include <pwd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "util.h"

static int aflag, Aflag, dflag, fflag, lflag, xflag;
static long hz, uptime;
static char *mytty;

/* the name of a terminal in /dev, by its number */
static void
ttystr(dev_t dev, char *s, size_t n)
{
	char path[sizeof("/dev/") + NAME_MAX];
	struct dirent *d;
	struct stat st;
	DIR *dp;

	if (major(dev) == 136)
		snprintf(s, n, "pts/%u", minor(dev));
	else if (major(dev) == 4)
		snprintf(s, n, "tty%u", minor(dev));
	else
		strlcpy(s, "?", n);
	if (*s != '?' || !dev || !(dp = opendir("/dev")))
		return;
	while ((d = readdir(dp))) {
		snprintf(path, sizeof(path), "/dev/%s", d->d_name);
		if (!stat(path, &st) && S_ISCHR(st.st_mode) &&
		    st.st_rdev == dev) {
			strlcpy(s, d->d_name, n);
			break;
		}
	}
	closedir(dp);
}

/* the user that a process is, and the one it acts as */
static int
uids(int pid, uid_t *uid, uid_t *euid)
{
	char buf[BUFSIZ];
	int n = 0;
	FILE *fp;

	snprintf(buf, sizeof(buf), "/proc/%d/status", pid);
	if (!(fp = fopen(buf, "r")))
		return -1;
	while (n != 2 && fgets(buf, sizeof(buf), fp))
		n = sscanf(buf, "Uid: %u %u", uid, euid);
	fclose(fp);
	return n == 2 ? 0 : -1;
}

static void
show(struct proc *p)
{
	char buf[2 * BUFSIZ], tty[32], wchan[64] = "", user[32], when[6];
	char *cmd = *p->cmd ? p->cmd : p->name;
	struct winsize w = { 0 };
	struct passwd *pw;
	uid_t uid, euid;
	unsigned secs;
	time_t start;
	FILE *fp;

	/* v7's x lists the processes without a terminal too, but not the
	 * kernel's threads, which it did not have: 2 is their parent */
	if (xflag && p->ppid == 2)
		return;
	if (dflag && p->pid == p->sid)
		return;
	ttystr(p->tty, tty, sizeof(tty));
	if (aflag && !xflag && (p->pid == p->sid || *tty == '?'))
		return;
	if (uids(p->pid, &uid, &euid) < 0)
		return;
	/* one's own, of this terminal */
	if (!aflag && !Aflag && !dflag) {
		if (!xflag && mytty && strcmp(mytty, tty))
			return;
		if (!xflag && !mytty)
			strcpy(tty, "?");
		if (euid != geteuid())
			return;
	}

	secs = (p->utime + p->stime) / hz;
	if (lflag) {
		/* what the process waits in, not its address, which Linux
		 * does not show, and its size in core, in kilobytes */
		snprintf(buf, sizeof(buf), "/proc/%d/wchan", p->pid);
		if ((fp = fopen(buf, "r"))) {
			if (!fgets(wchan, sizeof(wchan), fp) ||
			    !strcmp(wchan, "0"))
				*wchan = '\0';
			fclose(fp);
		}
		start = uptime - p->start / hz;
		snprintf(buf, sizeof(buf), "%2u %c %5u %5d %5d %3lu %3ld "
		         "%4ld %5ld %-9.9s %-6s %3u:%02u %s",
		         p->flags >> 6 & 5, p->state, uid, p->pid, p->ppid,
		         start > 0 ? secs * 100UL / start : 0, p->priority,
		         p->nice, p->rss * sysconf(_SC_PAGESIZE) / 1024,
		         wchan, tty, secs / 60, secs % 60, cmd);
	} else if (fflag) {
		if ((pw = getpwuid(uid)))
			strlcpy(user, pw->pw_name, sizeof(user));
		else
			snprintf(user, sizeof(user), "%u", uid);
		start = time(NULL) - uptime + p->start / hz;
		strftime(when, sizeof(when), "%H:%M", localtime(&start));
		snprintf(buf, sizeof(buf), "%-8s %5d %5d  ? %5s %-5s    "
		         "%02u:%02u:%02u %s%s%s", user, p->pid, p->ppid, when,
		         tty, secs / 3600, secs / 60 % 60, secs % 60,
		         *p->cmd ? "" : "[", cmd, *p->cmd ? "" : "]");
	} else
		snprintf(buf, sizeof(buf), "%5d %-6s   %02u:%02u:%02u %s",
		         p->pid, tty, secs / 3600, secs / 60 % 60, secs % 60,
		         p->name);
	ioctl(1, TIOCGWINSZ, &w);
	printf("%.*s\n", w.ws_col ? w.ws_col : (int)sizeof(buf), buf);
}

static void
usage(void)
{
	eprintf("usage: %s [-aAdeflx]\n", argv0);
}

int
main(int argc, char *argv[])
{
	struct sysinfo info;
	struct dirent *d;
	struct proc p;
	DIR *dp;

	/* v7's options have no dash */
	if (argc > 1 && *argv[1] != '-' &&
	    asprintf(&argv[1], "-%s", argv[1]) < 0)
		eprintf("asprintf:");

	ARGBEGIN {
	case 'a':
		aflag = 1;
		break;
	case 'A':
	case 'e':
		Aflag = 1;
		break;
	case 'd':
		dflag = 1;
		break;
	case 'f':
		fflag = 1;
		break;
	case 'l':
		lflag = 1;
		break;
	case 'x':
		xflag = 1;
		break;
	default:
		usage();
	} ARGEND

	if (sysinfo(&info) < 0)
		eprintf("sysinfo:");
	uptime = info.uptime;
	hz = sysconf(_SC_CLK_TCK);
	if ((mytty = ttyname(0)))
		mytty += strlen("/dev/");

	if (lflag)
		printf(" F S   UID   PID  PPID CPU PRI NICE    SZ "
		       "WCHAN     TTY      TIME CMD\n");
	else if (fflag)
		printf("UID        PID  PPID  C STIME TTY          TIME CMD\n");
	else
		printf("  PID TTY          TIME CMD\n");
	if (!(dp = opendir("/proc")))
		eprintf("/proc:");
	while ((d = readdir(dp)))
		if (!readproc(d->d_name, &p))
			show(&p);
	return 0;
}
