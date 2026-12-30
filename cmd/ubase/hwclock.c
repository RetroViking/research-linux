/* See LICENSE file for copyright and license details. */
#include <sys/ioctl.h>
#include <sys/time.h>

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "util.h"

/* the kernel's struct rtc_time is the first nine ints of a struct tm */
#define RTC_RD_TIME	_IOR('p', 0x09, int[9])
#define RTC_SET_TIME	_IOW('p', 0x0a, int[9])

static void
usage(void)
{
	eprintf("usage: %s -r | -s | -w [-u] [dev]\n", argv0);
}

int
main(int argc, char *argv[])
{
	char *dev = "/dev/rtc0";
	struct timeval tv = { 0 };
	struct tm tm = { 0 };
	int fd, what = 0;

	ARGBEGIN {
	case 'r':
	case 's':
	case 'w':
		if (what)
			usage();
		what = ARGC();
		break;
	case 'u':
		break;
	default:
		usage();
	} ARGEND

	if (!what || argc > 1)
		usage();
	if (argc)
		dev = argv[0];
	if ((fd = open(dev, what == 'w' ? O_WRONLY : O_RDONLY)) < 0)
		eprintf("open %s:", dev);

	if (what == 'w') {
		tv.tv_sec = time(NULL);
		if (ioctl(fd, RTC_SET_TIME, gmtime_r(&tv.tv_sec, &tm)) < 0)
			eprintf("RTC_SET_TIME:");
		return 0;
	}
	if (ioctl(fd, RTC_RD_TIME, &tm) < 0)
		eprintf("RTC_RD_TIME:");
	tv.tv_sec = timegm(&tm);
	if (what == 'r')
		fputs(asctime(&tm), stdout);
	else if (settimeofday(&tv, NULL) < 0)
		eprintf("settimeofday:");
	return 0;
}
