/* See LICENSE file for copyright and license details. */
#include <sys/klog.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

enum { READ_ALL = 3, CLEAR = 5, CONSOLE_LEVEL = 8, SIZE_BUFFER = 10 };

static int
klog(int what, char *buf, int n)
{
	if ((n = klogctl(what, buf, n)) < 0)
		eprintf("klogctl:");
	return n;
}

static void
usage(void)
{
	eprintf("usage: %s [-Ccr] [-n level]\n", argv0);
}

int
main(int argc, char *argv[])
{
	char *buf, *p, *end;
	int n, cflag = 0, rflag = 0;

	ARGBEGIN {
	case 'C':
		klog(CLEAR, NULL, 0);
		return 0;
	case 'c':
		cflag = 1;
		break;
	case 'r':
		rflag = 1;
		break;
	case 'n':
		klog(CONSOLE_LEVEL, NULL, estrtol(EARGF(usage()), 10));
		return 0;
	default:
		usage();
	} ARGEND

	n = klog(SIZE_BUFFER, NULL, 0);
	if (!(buf = malloc(n + 1)))
		eprintf("malloc:");
	n = klog(READ_ALL, buf, n);
	buf[n] = '\0';
	/* each line has its level before it, as <6> */
	for (p = strtok_r(buf, "\n", &end); p; p = strtok_r(NULL, "\n", &end)) {
		if (!rflag && *p == '<')
			p += strcspn(p, ">") + 1;
		puts(p);
	}
	if (cflag)
		klog(CLEAR, NULL, 0);
	return 0;
}
