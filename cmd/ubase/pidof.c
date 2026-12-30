/* See LICENSE file for copyright and license details. */
#include <dirent.h>
#include <libgen.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "util.h"

static void
usage(void)
{
	eprintf("usage: %s [-s] [-o id,...] program ...\n", argv0);
}

/* is pid in a list as 12,34,%PPID */
static int
omitted(const char *list, int pid)
{
	char ids[BUFSIZ], *p;

	strlcpy(ids, list, sizeof(ids));
	for (p = strtok(ids, ","); p; p = strtok(NULL, ","))
		if (pid == (strcmp(p, "%PPID") ? estrtol(p, 10) : getppid()))
			return 1;
	return 0;
}

int
main(int argc, char *argv[])
{
	struct dirent *d;
	struct proc ps;
	char *omit = "", *cmd, *base;
	int i, sflag = 0, found = 0;
	DIR *dp;

	ARGBEGIN {
	case 's':
		sflag = 1;
		break;
	case 'o':
		omit = EARGF(usage());
		break;
	default:
		usage();
	} ARGEND

	if (!(dp = opendir("/proc")))
		eprintf("/proc:");
	while (!(sflag && found) && (d = readdir(dp))) {
		if (readproc(d->d_name, &ps) < 0 || omitted(omit, ps.pid))
			continue;
		cmd = base = ps.name;
		if (*ps.cmd) {
			ps.cmd[strcspn(ps.cmd, " ")] = '\0';
			cmd = ps.cmd;
			base = basename(cmd);
		}
		/* a login's shell */
		if (*cmd == '-')
			cmd++;
		for (i = 0; i < argc; i++)
			if (!strcmp(cmd, argv[i]) || !strcmp(base, argv[i])) {
				printf(found++ ? " %d" : "%d", ps.pid);
				break;
			}
	}
	if (found)
		putchar('\n');
	return !found;
}
