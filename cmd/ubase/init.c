/* See LICENSE file for copyright and license details. */
#include <sys/reboot.h>
#include <sys/wait.h>

#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define NTTY	16

/* the lines of ttys that have a getty, its pid, when it began, and how many
 * before it ended as soon as they had begun */
static struct {
	char name[16];
	pid_t pid;
	time_t when;
	int quick;
} tty[NTTY];
static sigset_t all;
static pid_t rc;

/* becomes argv, and returns only if it cannot */
static void
become(char *const argv[])
{
	sigprocmask(SIG_UNBLOCK, &all, NULL);
	setsid();
	execv(*argv, argv);
	perror(*argv);
	sigprocmask(SIG_BLOCK, &all, NULL);
}

static pid_t
spawn(char *const argv[], unsigned wait)
{
	pid_t pid;

	if (!(pid = fork())) {
		sleep(wait);
		become(argv);
		_exit(1);
	}
	return pid;
}

/* one that cannot work must not have us fork without end: 4.2BSD waited too */
static void
getty(int i)
{
	char dev[sizeof("/dev/") + sizeof(tty->name)];
	char *argv[] = { "/etc/getty", dev, "linux", NULL };
	struct timespec now;

	snprintf(dev, sizeof(dev), "/dev/%s", tty[i].name);
	clock_gettime(CLOCK_MONOTONIC, &now);
	if (now.tv_sec >= tty[i].when + 2)
		tty[i].quick = 0;
	tty[i].pid = spawn(argv, tty[i].quick++ < 5 ? 0 : 5);
	tty[i].when = now.tv_sec;
}

/* as v7's merge: a line marked 1 whose terminal is there gets a getty, or keeps
 * the one that it has, and what had one and is no such line now loses it */
static void
ttys(void)
{
	char line[64], dev[sizeof("/dev/") + sizeof(line)], *name = line + 1;
	int keep[NTTY] = { 0 }, i, empty;
	FILE *fp;

	/* rc has not mounted all yet */
	if (rc || !(fp = fopen("/etc/ttys", "r")))
		return;
	while (fgets(line, sizeof(line), fp)) {
		line[strcspn(line, "\n")] = '\0';
		if (*line != '1' || !*name || strlen(name) >= sizeof(tty->name))
			continue;
		snprintf(dev, sizeof(dev), "/dev/%s", name);
		if (access(dev, R_OK | W_OK) < 0)
			continue;
		empty = NTTY;
		for (i = 0; i < NTTY && strcmp(tty[i].name, name); i++)
			if (empty == NTTY && !*tty[i].name)
				empty = i;
		if (i == NTTY && (i = empty) == NTTY)
			break;
		strcpy(tty[i].name, name);
		keep[i] = 1;
	}
	fclose(fp);
	for (i = 0; i < NTTY; i++)
		if (keep[i] && !tty[i].pid) {
			getty(i);
		} else if (!keep[i] && *tty[i].name) {
			if (tty[i].pid > 0)
				kill(tty[i].pid, SIGKILL);
			memset(&tty[i], 0, sizeof(tty[i]));
		}
}

static void
reap(void)
{
	pid_t pid;
	int i;

	while ((pid = waitpid(-1, NULL, WNOHANG)) > 0) {
		if (pid == rc) {
			rc = 0;
			ttys();
		}
		/* or a fork had failed */
		for (i = 0; i < NTTY; i++)
			if (tty[i].pid == pid || tty[i].pid < 0)
				getty(i);
	}
}

int
main(void)
{
	char *start[] = { "/bin/sh", "/etc/rc", NULL };
	char *stop[] = { "/etc/shutdown", NULL, NULL };
	int sig;

	if (getpid() != 1)
		return 1;
	chdir("/");
	sigfillset(&all);
	sigprocmask(SIG_BLOCK, &all, NULL);
	/* Ctrl-Alt-Del is SIGINT then, and not the kernel's own reset */
	reboot(RB_DISABLE_CAD);
	rc = spawn(start, 0);
	for (;;) {
		sigwait(&all, &sig);
		switch (sig) {
		case SIGCHLD:
			reap();
			break;
		case SIGHUP:
			ttys();
			break;
		case SIGINT:
		case SIGUSR1:
			/* or its file, if replaced since the start, would
			 * keep the root from being read alone */
			stop[1] = sig == SIGINT ? "reboot" : "poweroff";
			become(stop);
		}
	}
}
