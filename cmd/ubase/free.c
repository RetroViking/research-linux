/* See LICENSE file for copyright and license details. */
#include <sys/sysinfo.h>

#include <stdio.h>
#include <stdlib.h>

#include "util.h"

static unsigned long long unit = 1;
static int shift;

static unsigned long long
scale(unsigned long long n)
{
	return (n * unit) >> shift;
}

/* what programs can still have: sysinfo leaves out the page cache */
static unsigned long long
available(void)
{
	unsigned long long kb = 0;
	char buf[BUFSIZ];
	FILE *fp;

	if (!(fp = fopen("/proc/meminfo", "r")))
		eprintf("/proc/meminfo:");
	while (fgets(buf, sizeof(buf), fp))
		if (sscanf(buf, "MemAvailable: %llu", &kb) == 1)
			break;
	return kb * 1024 / unit;
}

static void
usage(void)
{
	eprintf("usage: %s [-bkmg]\n", argv0);
}

int
main(int argc, char *argv[])
{
	unsigned long long avail;
	struct sysinfo info;

	ARGBEGIN {
	case 'b':
		shift = 0;
		break;
	case 'k':
		shift = 10;
		break;
	case 'm':
		shift = 20;
		break;
	case 'g':
		shift = 30;
		break;
	default:
		usage();
	} ARGEND

	if (sysinfo(&info) < 0)
		eprintf("sysinfo:");
	unit = info.mem_unit;
	avail = available();

	printf("     %13s%13s%13s%13s%13s\n",
	       "total", "used", "free", "shared", "buffers");
	printf("Mem: %13llu%13llu%13llu%13llu%13llu\n",
	       scale(info.totalram), scale(info.totalram - info.freeram),
	       scale(info.freeram), scale(info.sharedram),
	       scale(info.bufferram));
	printf("-/+ buffers/cache:%13llu%13llu\n",
	       scale(info.totalram - avail), scale(avail));
	printf("Swap:%13llu%13llu%13llu\n",
	       scale(info.totalswap), scale(info.totalswap - info.freeswap),
	       scale(info.freeswap));
	return 0;
}
