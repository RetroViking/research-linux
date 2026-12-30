/* See LICENSE file for copyright and license details. */
#include <ctype.h>
#include <errno.h>
#include <grp.h>
#include <limits.h>
#include <pwd.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "util.h"

static int uflag, gflag, Gflag, nflag, self;

static void
group(gid_t gid)
{
	struct group *gr = getgrgid(gid);

	if (nflag && (gflag || Gflag)) {
		if (!gr)
			eprintf("getgrgid %u:", gid);
		printf("%s", gr->gr_name);
		return;
	}
	printf("%u", gid);
	if (gr && !gflag && !Gflag)
		printf("(%s)", gr->gr_name);
}

/* the user's own first; of this process, those that it really has */
static void
groups(struct passwd *pw)
{
	gid_t g[NGROUPS_MAX];
	int i, n = NGROUPS_MAX;

	if (self) {
		if ((n = getgroups(NGROUPS_MAX, g)) < 0)
			eprintf("getgroups:");
	} else
		getgrouplist(pw->pw_name, pw->pw_gid, g, &n);
	group(pw->pw_gid);
	for (i = 0; i < n; i++) {
		if (g[i] == pw->pw_gid)
			continue;
		putchar(Gflag ? ' ' : ',');
		group(g[i]);
	}
}

static void
usage(void)
{
	eprintf("usage: %s [-n] [-g | -u | -G] [user | uid]\n", argv0);
}

int
main(int argc, char *argv[])
{
	struct passwd *pw;

	ARGBEGIN {
	case 'g':
		gflag = 1;
		break;
	case 'u':
		uflag = 1;
		break;
	case 'G':
		Gflag = 1;
		break;
	case 'n':
		nflag = 1;
		break;
	default:
		usage();
	} ARGEND

	if (gflag + uflag + Gflag > 1 || argc > 1)
		usage();

	self = !argc;
	errno = 0;
	if (self)
		pw = getpwuid(getuid());
	else if (isdigit(argv[0][0]))	/* no name begins so */
		pw = getpwuid(estrtol(argv[0], 0));
	else
		pw = getpwnam(argv[0]);
	if (!pw) {
		if (errno)
			eprintf("/etc/passwd:");
		eprintf("%s: no such user\n", self ? "you" : argv[0]);
	}
	if (self)
		pw->pw_gid = getgid();

	if (uflag) {
		if (nflag)
			printf("%s", pw->pw_name);
		else
			printf("%u", pw->pw_uid);
	} else if (gflag)
		group(pw->pw_gid);
	else if (Gflag)
		groups(pw);
	else {
		printf("uid=%u(%s) gid=", pw->pw_uid, pw->pw_name);
		group(pw->pw_gid);
		printf(" groups=");
		groups(pw);
	}
	putchar('\n');
	return 0;
}
