/* See LICENSE file for copyright and license details. */
#include <sys/ioctl.h>
#include <sys/stat.h>

#include <fcntl.h>
#include <limits.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>
#include <utmp.h>

#include "util.h"

static int
opentty(const char *tty)
{
	int fd;

	if ((fd = open(tty, O_RDWR)) < 0)
		eprintf("open %s:", tty);
	return fd;
}

/* the entry of who has left, by the name that login writes */
static void
clearutmp(const char *tty)
{
	struct utmp usr;
	FILE *fp;

	if (!(fp = fopen(UTMP, "r+")))
		return;
	while (fread(&usr, sizeof(usr), 1, fp) == 1) {
		if (strcmp(usr.ut_line, tty))
			continue;
		memset(&usr, 0, sizeof(usr));
		fseek(fp, -(long)sizeof(usr), SEEK_CUR);
		fwrite(&usr, sizeof(usr), 1, fp);
		/* before the next read, as C wants it */
		fflush(fp);
	}
	if (ferror(fp))
		weprintf("%s:", UTMP);
	fclose(fp);
}

static void
usage(void)
{
	eprintf("usage: %s [tty] [term] [cmd] [args...]\n", argv0);
}

int
main(int argc, char *argv[])
{
	char name[LOGIN_NAME_MAX] = "", host[HOST_NAME_MAX + 1] = "", c;
	char *tty = "/dev/tty1";
	unsigned i = 0;
	ssize_t n;
	int fd;

	ARGBEGIN {
	default:
		usage();
	} ARGEND

	if (argc > 0)
		tty = argv[0];
	setenv("TERM", argc > 1 ? argv[1] : "linux", 1);

	/* vhangup takes the terminal from all who have it, this one too */
	signal(SIGHUP, SIG_IGN);
	setsid();
	fd = opentty(tty);
	if (!isatty(fd))
		eprintf("%s is not a tty\n", tty);
	if (ioctl(fd, TIOCSCTTY, 1) < 0)
		weprintf("TIOCSCTTY: could not set controlling tty\n");
	vhangup();
	close(fd);

	fd = opentty(tty);
	dup2(fd, 0);
	dup2(fd, 1);
	dup2(fd, 2);
	if (fchown(fd, 0, 0) < 0 || fchmod(fd, 0600) < 0)
		weprintf("%s:", tty);
	if (fd > 2)
		close(fd);
	signal(SIGHUP, SIG_DFL);

	clearutmp(strncmp(tty, "/dev/", 5) ? tty : tty + 5);

	if (argc > 2) {
		execvp(argv[2], argv + 2);
		eprintf("%s:", argv[2]);
	}

	gethostname(host, sizeof(host));
	ioctl(0, TCFLSH, TCIFLUSH);
	do {
		printf("%s login: ", host);
		fflush(stdout);
		while ((n = read(0, &c, 1)) == 1 && c != '\n' && c != '\r') {
			if (i >= sizeof(name) - 1)
				eprintf("login name too long\n");
			name[i++] = c;
		}
	} while (n == 1 && !i);
	if (n < 0)
		eprintf("read:");
	if (*name == '-')
		eprintf("login name cannot start with '-'\n");
	/* init starts it again */
	if (n == 0)
		return 1;
	execl("/bin/login", "login", "-p", name, NULL);
	eprintf("/bin/login:");
}
