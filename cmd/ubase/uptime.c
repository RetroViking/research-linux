/* See LICENSE file for copyright and license details. */
#include <sys/sysinfo.h>

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <utmp.h>

#include "util.h"

static void
usage(void)
{
	eprintf("usage: %s\n", argv0);
}

int
main(int argc, char *argv[])
{
	struct sysinfo info;
	struct utmp usr;
	struct tm *now;
	long days, hours, minutes;
	int users = 0;
	time_t t;
	FILE *fp;

	ARGBEGIN {
	default:
		usage();
	} ARGEND

	if (sysinfo(&info) < 0)
		eprintf("sysinfo:");
	time(&t);
	now = localtime(&t);
	printf(" %02d:%02d:%02d up ", now->tm_hour, now->tm_min, now->tm_sec);
	minutes = info.uptime / 60 % 60;
	hours = info.uptime / 3600 % 24;
	days = info.uptime / 86400;
	if (days)
		printf("%ld day%s, ", days, days != 1 ? "s" : "");
	if (hours)
		printf("%2ld:%02ld, ", hours, minutes);
	else
		printf("%ld min, ", minutes);

	if ((fp = fopen(UTMP, "r"))) {
		while (fread(&usr, sizeof(usr), 1, fp) == 1)
			users += usr.ut_type == USER_PROCESS;
		printf(" %d user%s, ", users, users != 1 ? "s" : "");
	}

	printf(" load average: %.2f, %.2f, %.2f\n",
	       info.loads[0] / 65536.0, info.loads[1] / 65536.0,
	       info.loads[2] / 65536.0);
	return 0;
}
