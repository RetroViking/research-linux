/* See LICENSE file for copyright and license details. */
#include <sys/resource.h>
#include <sys/stat.h>

#include <fcntl.h>
#include <pwd.h>
#include <shadow.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "util.h"

#define SHADOW	"/etc/shadow"
#define TEMP	"/etc/ptmp"	/* v7's */

static char *
ask(const char *prompt)
{
	char *p;

	if (!(p = getpass(prompt)))
		eprintf("getpass:");
	if (!*p)
		eprintf("no password supplied\n");
	return p;
}

/* a new hash of pass */
static char *
hash(const char *pass)
{
	const char *b64 = "./0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"
	                  "abcdefghijklmnopqrstuvwxyz";
	unsigned char r[16];
	char salt[] = "$6$0123456789abcdef", *p;
	int i;

	if (getentropy(r, sizeof(r)) < 0)
		eprintf("getentropy:");
	for (i = 0; i < 16; i++)
		salt[i + 3] = b64[r[i] % 64];
	if (!(p = crypt(pass, salt)))
		eprintf("crypt:");
	return p;
}

/* each other line goes over as it is, and the new file takes the place of the
 * old one once it is on the disk: no cut, no kill and no odd line may lock
 * somebody out */
static void
replace(const char *user, const char *hash)
{
	size_t len = strlen(user), size = 0;
	char *line = NULL, *rest;
	FILE *old, *new;
	int fd;

	signal(SIGHUP, SIG_IGN);
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	signal(SIGXFSZ, SIG_IGN);
	if (!(old = fopen(SHADOW, "r")))
		eprintf("%s:", SHADOW);
	if ((fd = open(TEMP, O_WRONLY | O_CREAT | O_TRUNC, 0600)) < 0 ||
	    fchown(fd, 0, 0) < 0 || !(new = fdopen(fd, "w")))
		eprintf("%s:", TEMP);
	while (getline(&line, &size, old) > 0)
		if (!strncmp(line, user, len) && line[len] == ':' &&
		    (rest = strchr(line + len + 1, ':')))
			fprintf(new, "%s:%s%s", user, hash, rest);
		else
			fputs(line, new);
	if (ferror(old) || ferror(new) || fflush(new) || fsync(fd) < 0 ||
	    fclose(new) || rename(TEMP, SHADOW) < 0) {
		weprintf("%s:", TEMP);
		unlink(TEMP);
		exit(1);
	}
}

static void
usage(void)
{
	eprintf("usage: %s [username]\n", argv0);
}

int
main(int argc, char *argv[])
{
	struct rlimit none = { 0, 0 };
	char *old, *new, *p;
	struct passwd *pw;
	struct spwd *spw;

	ARGBEGIN {
	default:
		usage();
	} ARGEND

	if (argc > 1)
		usage();
	/* no core with a password in it */
	if (setrlimit(RLIMIT_CORE, &none) < 0)
		eprintf("setrlimit:");
	umask(077);

	if (argc)
		pw = epwnam(argv[0]);
	else if (!(pw = getpwuid(getuid())))
		eprintf("who are you?\n");
	if (getuid() && getuid() != pw->pw_uid)
		eprintf("permission denied\n");
	if (!(spw = getspnam(pw->pw_name)))
		eprintf("%s is not in %s\n", pw->pw_name, SHADOW);
	old = estrdup(spw->sp_pwdp);

	if (getuid()) {
		printf("Changing password for %s\n", pw->pw_name);
		p = ask("Old password: ");
		if (!(p = crypt(p, old)))
			eprintf("crypt:");
		if (strcmp(p, old))
			eprintf("incorrect password\n");
	}
	new = estrdup(ask("Enter new password: "));
	if (getuid() && (p = crypt(new, old)) && !strcmp(p, old))
		eprintf("password left unchanged\n");
	if (strcmp(ask("Retype new password: "), new))
		eprintf("passwords don't match\n");
	replace(pw->pw_name, hash(new));
	return 0;
}
