/* See LICENSE file for copyright and license details. */
#include <sys/socket.h>
#include <sys/wait.h>

#include <linux/netlink.h>

#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <spawn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "util.h"

#define LEN(x)	(sizeof(x) / sizeof(*(x)))

extern char **environ;

/* the kernel sends the event of a device once more, if one asks its file
 * not nftw, which stops as a whole where a device goes meanwhile */
static void
again(int dir, const char *name)
{
	struct dirent *d;
	int fd, file;
	DIR *dp;

	if ((fd = openat(dir, name, O_RDONLY | O_DIRECTORY)) < 0)
		return;
	if (!(dp = fdopendir(fd)))
		eprintf("fdopendir:");
	while ((d = readdir(dp))) {
		if (d->d_type == DT_DIR && *d->d_name != '.')
			again(fd, d->d_name);
		if (strcmp(d->d_name, "uevent") ||
		    (file = openat(fd, "uevent", O_WRONLY)) < 0)
			continue;
		write(file, "add", 3);
		close(file);
	}
	closedir(dp);
}

/* hotplug, with env: does it end well */
static int
hotplug(char *env[])
{
	char *argv[] = { "/etc/hotplug", NULL };
	int err, status;
	pid_t pid;

	if ((err = posix_spawn(&pid, *argv, NULL, NULL, argv, env))) {
		weprintf("%s: %s\n", *argv, strerror(err));
		return 0;
	}
	/* the first child, which asks for the events, can end here too */
	while (wait(&status) != pid)
		;
	return WIFEXITED(status) && !WEXITSTATUS(status);
}

static void
usage(void)
{
	eprintf("usage: %s\n", argv0);
}

int
main(int argc, char *argv[])
{
	struct sockaddr_nl kernel = { .nl_family = AF_NETLINK, .nl_groups = 1 };
	/* those who listen for devices, as X: 2 would be udev */
	struct sockaddr_nl others = { .nl_family = AF_NETLINK, .nl_groups = 4 };
	char buf[8192], *env[256], **e, *p;
	int size = 8 << 20, sock;
	size_t own = 0, i;
	ssize_t n;

	ARGBEGIN {
	default:
		usage();
	} ARGEND
	if (argc)
		usage();

	close(0);
	open("/dev/null", O_RDONLY);
	if ((sock = socket(AF_NETLINK, SOCK_DGRAM | SOCK_CLOEXEC,
	                   NETLINK_KOBJECT_UEVENT)) < 0)
		eprintf("socket:");
	if (setsockopt(sock, SOL_SOCKET, SO_RCVBUFFORCE, &size, sizeof(size)) < 0)
		eprintf("setsockopt:");
	if (bind(sock, (struct sockaddr *)&kernel, sizeof(kernel)) < 0)
		eprintf("bind:");

	/* beside the loop, as all at once could fill the socket */
	if (!fork()) {
		again(AT_FDCWD, "/sys/devices");
		return 0;
	}

	for (e = environ; *e; e++)
		if (!strncmp(*e, "PATH=", 5) || !strncmp(*e, "HOME=", 5))
			env[own++] = *e;
	for (;;) {
		if ((n = recv(sock, buf, sizeof(buf) - 1, 0)) < 0) {
			/* or it was full, and some are lost */
			if (errno != ENOBUFS)
				eprintf("recv:");
			weprintf("recv:");
			continue;
		}
		buf[n] = '\0';
		/* add@/devices/... comes first, and has no = */
		for (i = own, p = buf; p < buf + n; p += strlen(p) + 1)
			if (strchr(p, '=') && i < LEN(env) - 1)
				env[i++] = p;
		env[i] = NULL;
		if (hotplug(env) && sendto(sock, buf, n, 0,
		    (struct sockaddr *)&others, sizeof(others)) < 0)
			weprintf("sendto:");
	}
}
