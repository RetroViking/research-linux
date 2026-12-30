/* See LICENSE file for copyright and license details. */
#include <glob.h>
#include <stdio.h>
#include <stdlib.h>

#include "util.h"

static void
usage(void)
{
	eprintf("usage: %s\n", argv0);
}

int
main(int argc, char *argv[])
{
	unsigned bus, dev, maker, kind;
	char buf[BUFSIZ];
	glob_t g;
	size_t i;
	FILE *fp;
	int n;

	ARGBEGIN {
	default:
		usage();
	} ARGEND

	if (glob("/sys/bus/usb/devices/*/uevent", GLOB_NOSORT, NULL, &g))
		return 0;
	for (i = 0; i < g.gl_pathc; i++) {
		if (!(fp = fopen(g.gl_pathv[i], "r")))
			continue;
		n = 0;
		while (fgets(buf, sizeof(buf), fp))
			n += sscanf(buf, "BUSNUM=%u", &bus) == 1 ||
			     sscanf(buf, "DEVNUM=%u", &dev) == 1 ||
			     sscanf(buf, "PRODUCT=%x/%x/", &maker, &kind) == 2;
		fclose(fp);
		/* a part of a device has no numbers of its own */
		if (n == 3)
			printf("Bus %03u Device %03u: ID %04x:%04x\n",
			       bus, dev, maker, kind);
	}
	return 0;
}
