/* See LICENSE file for copyright and license details. */
#include <sys/stat.h>

#include <ctype.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "util.h"

static int
number(char **s)
{
	int n;

	if (!isdigit(**s))
		return -1;
	for (n = 0; isdigit(**s); ++*s)
		n = n * 10 + **s - '0';
	return n;
}

/* whether now is in the field at *s: numbers and ranges, or * for all, and
 * /n for each n-th of them. *s goes on to the next one; -1 if this is none */
static int
match(char **s, int now)
{
	int from, to, step, yes = 0;

	do {
		from = 0;
		to = now;
		step = 1;
		if (**s == '*')
			++*s;
		else
			from = to = number(s);
		if (**s == '-' && ++*s)
			to = number(s);
		if (**s == '/' && ++*s)
			step = number(s);
		if (from < 0 || to < 0 || step < 1)
			return -1;
		yes |= from <= now && now <= to && (now - from) % step == 0;
	} while (**s == ',' && ++*s);
	if (!isblank(**s))
		return -1;
	*s += strspn(*s, " \t");
	return yes;
}

/* the same for the whole line, which leaves *s at its command */
static int
due(char **s, const struct tm *t)
{
	int now[] = { t->tm_min, t->tm_hour, t->tm_mday, t->tm_mon + 1,
	              t->tm_wday }, i, m, yes = 1;
	char *was;

	for (i = 0; i < 5; i++) {
		was = *s;
		if ((m = match(s, now[i])) < 0)
			return -1;
		/* Sunday is 7 too */
		if (i == 4 && !t->tm_wday)
			m |= match(&was, 7);
		yes &= m;
	}
	return yes;
}

int
main(int argc, char *argv[])
{
	char *line = NULL, *s;
	time_t now, last, seen = 0;
	size_t size = 0;
	struct stat st;
	FILE *fp;
	int n, yes;

	argv0 = *argv;
	if (argc > 1)
		eprintf("usage: %s\n", argv0);
	if (fork())
		return 0;
	setsid();
	chdir("/");
	close(0);
	open("/dev/null", O_RDONLY);
	/* nobody waits for a job */
	sigaction(SIGCHLD, &(struct sigaction){ .sa_flags = SA_NOCLDWAIT },
	          NULL);

	for (last = time(NULL) / 60;; last = now / 60) {
		/* again, where the clock was set back as it slept */
		do {
			sleep(60 - time(NULL) % 60);
			now = time(NULL);
		} while (now / 60 == last);

		if (!(fp = fopen("/etc/crontab", "re")))
			continue;
		fstat(fileno(fp), &st);
		for (n = 1; getline(&line, &size, fp) > 0; n++) {
			line[strcspn(line, "\n")] = '\0';
			s = line;
			if (!*s || *s == '#')
				continue;
			yes = due(&s, localtime(&now));
			/* once, and not each minute */
			if (yes < 0 && st.st_mtime != seen)
				weprintf("/etc/crontab: line %d is wrong\n", n);
			if (yes > 0 && !fork()) {
				execl("/bin/sh", "sh", "-c", s, NULL);
				eprintf("/bin/sh:");
			}
		}
		fclose(fp);
		seen = st.st_mtime;
	}
}
