/* See LICENSE file for copyright and license details.
 *
 * v7's mail: shows your letters one by one, or adds one to somebody's
 * from its mail.c, but uux, which took a letter to another computer, is post,
 *	and the dot ends a letter on a terminal alone, as in the 8th Edition
 * setuid root, as the mailbox of somebody else is not yours to write
 */
#include <sys/file.h>
#include <sys/stat.h>
#include <sys/wait.h>

#include <errno.h>
#include <limits.h>
#include <pwd.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define SPOOL "/usr/spool/mail/%s"

/* BODY is without the postmark, and the empty line at the end */
enum { WHOLE, BODY };

typedef struct {
	char *s;
	size_t len;
	int gone;
} Letter;

static const char help[] =
	"q\tquit\n"
	"x\texit without changing mail\n"
	"p\tprint\n"
	"s[file]\tsave (default mbox)\n"
	"w[file]\tsame without header\n"
	"-\tprint previous\n"
	"d\tdelete\n"
	"+\tnext (no delete)\n"
	"m user\tmail to user, or address\n"
	"! cmd\texecute cmd\n";

static const char *me;
static volatile sig_atomic_t stopped;

static void
die(const char *fmt, ...)
{
	va_list ap;

	fputs("mail: ", stderr);
	va_start(ap, fmt);
	vfprintf(stderr, fmt, ap);
	va_end(ap);
	if (errno)
		fprintf(stderr, ": %s", strerror(errno));
	fputc('\n', stderr);
	exit(1);
}

static void
stop(int sig)
{
	(void)sig;
	stopped = 1;
}

/* the rest of the program is the user's */
static void
drop(void)
{
	if (setgid(getgid()) || setuid(getuid()))
		die("cannot become %s", me);
}

/* all of f, whose size is in *len */
static char *
slurp(FILE *f, size_t *len)
{
	struct stat st;
	char *s;

	if (fstat(fileno(f), &st) || !(s = malloc(st.st_size + 1)))
		die("cannot read the mailbox");
	*len = fread(s, 1, st.st_size, f);
	s[*len] = 0;
	return s;
}

static void
put(const Letter *l, int how, FILE *f)
{
	const char *s = l->s, *end = s + l->len, *nl;

	if (how == BODY) {
		s = (nl = memchr(s, '\n', l->len)) ? nl + 1 : end;
		if (end - s > 1 && end[-1] == '\n' && end[-2] == '\n')
			end--;
	}
	/* by lines: an interrupt stops it on the screen, but not in a file */
	stopped = 0;
	for (; s < end && !(stopped && f == stdout); s = nl) {
		nl = memchr(s, '\n', end - s);
		nl = nl ? nl + 1 : end;
		fwrite(s, 1, nl - s, f);
	}
}

static int
save(const Letter *l, int how, const char *file)
{
	FILE *f;

	if (!(f = fopen(file, "a"))) {
		printf("mail: cannot append to %s\n", file);
		return 0;
	}
	put(l, how, f);
	/* on the disk before it is deleted here, but a pipe has none */
	if (fflush(f) || ferror(f) ||
	    (fsync(fileno(f)) && errno != EINVAL)) {
		printf("mail: %s: %s\n", file, strerror(errno));
		return 0;
	}
	fclose(f);
	return 1;
}

/* by another mail, as this one is no longer root */
static int
forward(const Letter *l, const char *name)
{
	char cmd[LINE_MAX + 8];
	const char *nl = memchr(l->s, '\n', l->len);
	FILE *f;

	snprintf(cmd, sizeof(cmd), "mail %s", name);
	if (!nl || !(f = popen(cmd, "w")))
		return 0;
	fprintf(f, "%.*s forwarded\n", (int)(nl - l->s), l->s);
	put(l, BODY, f);
	return !pclose(f);
}

/* the mailbox without the letters that are gone, but with those come since */
static void
rewrite(const char *path, const char *s, size_t len, const Letter *l, size_t n)
{
	size_t i, now, size = 0;
	FILE *f;
	char *t;

	signal(SIGINT, SIG_IGN);
	signal(SIGHUP, SIG_IGN);
	if (!(f = fopen(path, "r+")) || flock(fileno(f), LOCK_EX))
		die("cannot rewrite %s", path);
	t = slurp(f, &now);
	errno = 0;
	if (now < len || memcmp(s, t, len))
		die("%s was changed by another mail: nothing is deleted", path);
	rewind(f);
	for (i = 0; i < n; i++)
		if (!l[i].gone)
			size += fwrite(l[i].s, 1, l[i].len, f);
	size += fwrite(t + len, 1, now - len, f);
	/* in place, and shorter: a full disk cannot lose a letter
	 * nor a power cut, once what moved is on the disk before the end goes */
	if (fflush(f) || fsync(fileno(f)) || ftruncate(fileno(f), size) ||
	    fclose(f))
		die("cannot rewrite %s", path);
	if (now > len)
		puts("new mail arrived");
}

static void
receive(const char *path, int first, int print, int quit)
{
	char resp[LINE_MAX], *s, *p, *w;
	size_t i, n = 0, len;
	Letter *l = NULL, *x;
	struct sigaction act = { .sa_handler = stop };
	int ok, how, changed = 0, show = 1;
	FILE *f;

	if ((f = fopen(path, "r"))) {
		flock(fileno(f), LOCK_SH);
		s = slurp(f, &len);
		fclose(f);
		/* one begins at each postmark */
		for (p = s; p < s + len; p = w ? w + 1 : s + len) {
			w = memchr(p, '\n', s + len - p);
			if (p > s && strncmp(p, "From ", 5))
				continue;
			if (!(l = realloc(l, (n + 1) * sizeof(*l))))
				die("no memory");
			l[n++] = (Letter){ p, s + len - p, 0 };
			if (n > 1)
				l[n - 2].len = p - l[n - 2].s;
		}
	}
	if (!n) {
		puts("No mail.");
		return;
	}
	/* or an interrupt ends it, and changes nothing */
	if (!print && !quit)
		sigaction(SIGINT, &act, NULL);

	for (i = 0; i < n; ) {
		x = &l[first ? i : n - 1 - i];
		if (show)
			put(x, WHOLE, stdout);
		show = 1;
		if (print) {
			i++;
			continue;
		}
		if (stopped)
			putchar('\n');
		fputs("? ", stdout);
		fflush(stdout);
		stopped = 0;
		if (!fgets(resp, sizeof(resp), stdin)) {
			if (!stopped)
				break;
			clearerr(stdin);
			show = 0;
			continue;
		}
		switch (resp[0]) {
		case '\n':
		case '+':
		case 'n':
			i++;
			break;
		case 'p':
			break;
		case '-':
		case '^':
			if (i > 0)
				i--;
			break;
		case 'd':
			x->gone = changed = 1;
			i++;
			if (resp[1] == 'q')
				i = n;
			break;
		case 'q':
			i = n;
			break;
		case 'x':
			return;
		case 's':
		case 'w':
		case 'm':
			if (!strchr(" \t\n", resp[1])) {
				puts("illegal");
				show = 0;
				break;
			}
			how = resp[0] == 'w' ? BODY : WHOLE;
			ok = 1;
			w = strtok(resp + 1, " \t\n");
			do {
				if (resp[0] == 'm')
					ok &= forward(x, w ? w : me);
				else
					ok &= save(x, how, w ? w : "mbox");
			} while (w && (w = strtok(NULL, " \t\n")));
			if ((show = ok)) {
				x->gone = changed = 1;
				i++;
			}
			break;
		case '!':
			if (system(resp + 1) >= 0)
				puts("!");
			show = 0;
			break;
		default:
			fputs("usage\n", stderr);
			/* FALLTHROUGH */
		case '?':
			fputs(help, stderr);
			show = 0;
		}
	}
	if (changed)
		rewrite(path, s, len, l, n);
}

/* 0 if it could not */
static int
deliver(const Letter *l, const char *name)
{
	char path[PATH_MAX];
	struct passwd *pw;
	struct stat st;
	FILE *f;

	if (!(pw = getpwnam(name))) {
		printf("mail: can't send to %s\n", name);
		return 0;
	}
	snprintf(path, sizeof(path), SPOOL, pw->pw_name);
	if (!(f = fopen(path, "a")) || flock(fileno(f), LOCK_EX) ||
	    fchown(fileno(f), pw->pw_uid, pw->pw_gid) ||
	    fstat(fileno(f), &st)) {
		printf("mail: cannot append to %s\n", path);
		return 0;
	}
	fwrite(l->s, 1, l->len, f);
	/* on the disk, as post then tells the server that it is here */
	if (!fflush(f) && !fsync(fileno(f))) {
		/* x: something in it is new. v7 had its lock in such a bit */
		fchmod(fileno(f), st.st_mode | S_IXUSR);
		fclose(f);
		return 1;
	}
	/* half a letter is none */
	printf("mail: %s: %s\n", path, strerror(errno));
	if (ftruncate(fileno(f), st.st_size))
		printf("mail: part of it is in %s\n", path);
	return 0;
}

/* to an address, as whoever sends it, with their password */
static int
post(const Letter *l, const char *name)
{
	char cmd[LINE_MAX];
	int status;
	FILE *f;
	pid_t pid = fork();

	if (!pid) {
		drop();
		snprintf(cmd, sizeof(cmd), "/usr/lib/post '%s'", name);
		if (strchr(name, '\'') || !(f = popen(cmd, "w")))
			_exit(1);
		put(l, BODY, f);
		_exit(pclose(f) != 0);
	}
	if (pid > 0 && waitpid(pid, &status, 0) == pid && !status)
		return 1;
	printf("mail: can't send to %s\n", name);
	return 0;
}

static int
compose(char *names[])
{
	time_t now = time(NULL);
	char *line = NULL;
	size_t size = 0;
	ssize_t n;
	Letter l = { NULL, 0, 0 };
	int any = 0, ended = 0, ok = 1, tty = isatty(0);
	FILE *f;

	if (!(f = open_memstream(&l.s, &l.len)))
		die("no memory");
	fprintf(f, "From %s %s", me, ctime(&now));
	while ((n = getline(&line, &size, stdin)) > 0 &&
	    !(tty && !strcmp(line, ".\n"))) {
		if (!strncmp(line, "From ", 5))
			fputc('>', f);
		fwrite(line, 1, n, f);
		ended = line[n - 1] == '\n';
		any = 1;
	}
	fputs(ended ? "\n" : "\n\n", f);
	if (fclose(f))
		die("no memory");
	if (!any)
		return 0;
	for (; *names; names++)
		ok &= strchr(*names, '@') ? post(&l, *names) :
			deliver(&l, *names);
	if (ok)
		return 0;
	drop();
	unlink("dead.letter");
	if (save(&l, BODY, "dead.letter"))
		puts("Mail saved in dead.letter");
	return 1;
}

int
main(int argc, char *argv[])
{
	struct passwd *pw = getpwuid(getuid());
	struct stat st;
	char path[PATH_MAX], *file = NULL;
	int c, first = 0, print = 0, quit = 0;

	errno = 0;
	if (!pw || !(me = strdup(pw->pw_name)))
		die("who are you?");
	umask(022);
	if (argc > 1 && argv[1][0] != '-')
		return compose(argv + 1);
	drop();
	while ((c = getopt(argc, argv, "f:pqr")) != -1) {
		switch (c) {
		case 'f':
			file = optarg;
			break;
		case 'p':
			print = 1;
			break;
		case 'q':
			quit = 1;
			break;
		case 'r':
			first = 1;
			break;
		default:
			fputs("usage: mail person ...\n"
				"       mail [-pqr] [-f file]\n", stderr);
			return 1;
		}
	}
	if (!file) {
		system("/usr/lib/post </dev/null");
		snprintf(path, sizeof(path), SPOOL, me);
		file = path;
		/* before it is read, as what comes meanwhile is new */
		if (!stat(file, &st))
			chmod(file, st.st_mode & ~S_IXUSR);
		/* or the bar, which looks each 10 s, calls it new still */
		system("pkill -35 status");
	}
	receive(file, first, print, quit);
	return 0;
}
