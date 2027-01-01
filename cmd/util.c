/* See LICENSE file for copyright and license details. */
#include <sys/stat.h>

#include <errno.h>
#include <fcntl.h>
#include <grp.h>
#include <mntent.h>
#include <pwd.h>
#include <shadow.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "util.h"

char *argv0;

/* a message that ends with : asks for the reason too */
static void
say(const char *fmt, va_list ap)
{
	if (strncmp(fmt, "usage", 5))
		fprintf(stderr, "%s: ", argv0);
	vfprintf(stderr, fmt, ap);
	if (fmt[strlen(fmt) - 1] == ':') {
		fputc(' ', stderr);
		perror(NULL);
	}
}

void
weprintf(const char *fmt, ...)
{
	va_list ap;

	va_start(ap, fmt);
	say(fmt, ap);
	va_end(ap);
}

void
eprintf(const char *fmt, ...)
{
	va_list ap;

	va_start(ap, fmt);
	say(fmt, ap);
	va_end(ap);
	exit(1);
}

char *
estrdup(const char *s)
{
	char *p;

	if (!(p = strdup(s)))
		eprintf("strdup:");
	return p;
}

long
estrtol(const char *s, int base)
{
	char *end;
	long n;

	errno = 0;
	n = strtol(s, &end, base);
	if (*end)
		eprintf("%s: not a number\n", s);
	if (errno)
		eprintf("%s:", s);
	return n;
}

struct passwd *
epwnam(const char *name)
{
	struct passwd *pw;

	errno = 0;
	if (!(pw = getpwnam(name))) {
		if (errno)
			eprintf("getpwnam %s:", name);
		eprintf("who are you?\n");
	}
	return pw;
}

/* asks for the password of pw, and returns only if it is right */
void
password(const struct passwd *pw)
{
	const char *hash = pw->pw_passwd, *pass, *p;
	struct spwd *spw;

	if (!(pass = getpass("Password: ")))
		eprintf("getpass:");
	if (!*hash && !*pass)
		return;
	if (!strcmp(hash, "x")) {
		errno = 0;
		if (!(spw = getspnam(pw->pw_name))) {
			if (errno)
				eprintf("getspnam %s:", pw->pw_name);
			eprintf("who are you?\n");
		}
		hash = spw->sp_pwdp;
	}
	if (*hash == '!' || *hash == '*')
		eprintf("denied\n");
	if (!(p = crypt(pass, hash)))
		eprintf("crypt:");
	if (strcmp(p, hash))
		eprintf("incorrect password\n");
}

void
become(const struct passwd *pw)
{
	if (initgroups(pw->pw_name, pw->pw_gid) < 0)
		eprintf("initgroups:");
	if (setgid(pw->pw_gid) < 0)
		eprintf("setgid:");
	if (setuid(pw->pw_uid) < 0)
		eprintf("setuid:");
}

/* the process that is name in /proc: -1 if it is none, or no more
 * the command of the last one asked for is the only one that is kept */
int
readproc(const char *name, struct proc *p)
{
	/* as long as one word of it can be */
	static char cmd[1 << 17];
	char path[64], buf[BUFSIZ], *l, *r;
	ssize_t n, i;
	int fd;

	if (name[strspn(name, "0123456789")])
		return -1;
	snprintf(path, sizeof(path), "/proc/%s/stat", name);
	if ((fd = open(path, O_RDONLY)) < 0)
		return -1;
	n = read(fd, buf, sizeof(buf) - 1);
	close(fd);
	if (n < 0)
		return -1;
	buf[n] = '\0';
	/* the name may have blanks and ) in it: it ends at the last one */
	if (!(l = strchr(buf, '(')) || !(r = strrchr(buf, ')')))
		return -1;
	*r = '\0';
	p->pid = atoi(buf);
	strlcpy(p->name, l + 1, sizeof(p->name));
	sscanf(r + 1, " %c %d %*d %d %d %*d %u %*u %*u %*u %*u %lu %lu"
	       " %*d %*d %ld %ld %*d %*d %llu %*u %ld",
	       &p->state, &p->ppid, &p->sid, &p->tty, &p->flags,
	       &p->utime, &p->stime, &p->priority, &p->nice,
	       &p->start, &p->rss);

	p->cmd = cmd;
	*cmd = '\0';
	snprintf(path, sizeof(path), "/proc/%s/cmdline", name);
	if ((fd = open(path, O_RDONLY)) < 0)
		return 0;
	n = read(fd, cmd, sizeof(cmd) - 1);
	close(fd);
	while (n > 0 && !cmd[n - 1])
		n--;
	if (n > 0)
		cmd[n] = '\0';
	/* the kernel cuts the name at 15 letters, but the program has it whole,
	 * or the script that is the word after it */
	for (i = 0, l = cmd; i < 2 && l < cmd + n; i++, l += strlen(l) + 1) {
		r = (r = strrchr(l, '/')) ? r + 1 : l;
		if (strlen(p->name) == 15 && !strncmp(r, p->name, 15))
			strlcpy(p->name, r, sizeof(p->name));
	}
	for (i = 0; i < n; i++)
		if (!cmd[i])
			cmd[i] = ' ';
	return 0;
}

/* the user that a process is, and the one it acts as */
int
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

/* where the disk of a file is mounted, or the file itself, if it is a disk:
 * the last place, if there are more, or NULL, and its name there, /dev/root */
char *
mountof(const struct stat *of, char **name)
{
	dev_t disk = S_ISBLK(of->st_mode) ? of->st_rdev : of->st_dev;
	struct mntent *me;
	struct stat st;
	char *dir = NULL;
	FILE *fp;

	if (!(fp = setmntent("/proc/mounts", "r")))
		eprintf("/proc/mounts:");
	while ((me = getmntent(fp)))
		if (!stat(me->mnt_dir, &st) && st.st_dev == disk) {
			dir = estrdup(me->mnt_dir);
			*name = estrdup(me->mnt_fsname);
		}
	endmntent(fp);
	return dir;
}
