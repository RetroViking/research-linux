/* See LICENSE file for copyright and license details. */
#include <sys/ioctl.h>
#include <sys/socket.h>

#include <arpa/inet.h>
#include <net/if.h>
#include <netinet/in.h>

#include <ifaddrs.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

static void
usage(void)
{
	eprintf("usage: %s [interface [address/bits] [up | down]]\n", argv0);
}

/* up, down, or an address with the number of bits that are the network's */
static void
set(const char *name, char *word)
{
	struct ifreq r = { 0 };
	struct sockaddr_in *a = (struct sockaddr_in *)&r.ifr_addr;
	char *slash;
	long bits;
	int s, up = !strcmp(word, "up");

	strlcpy(r.ifr_name, name, sizeof(r.ifr_name));
	if ((s = socket(AF_INET, SOCK_DGRAM, 0)) < 0 ||
	    ioctl(s, SIOCGIFFLAGS, &r) < 0)
		eprintf("%s:", name);
	if (up || !strcmp(word, "down")) {
		r.ifr_flags = up ? r.ifr_flags | IFF_UP :
		                   r.ifr_flags & ~IFF_UP;
		if (ioctl(s, SIOCSIFFLAGS, &r) < 0)
			eprintf("%s:", name);
		return;
	}
	if (!(slash = strchr(word, '/')))
		usage();
	*slash = '\0';
	bits = estrtol(slash + 1, 10);
	a->sin_family = AF_INET;
	if (bits < 1 || bits > 32 ||
	    inet_pton(AF_INET, word, &a->sin_addr) != 1)
		usage();
	if (ioctl(s, SIOCSIFADDR, &r) < 0)
		eprintf("%s:", name);
	a->sin_addr.s_addr = htonl(~0U << (32 - bits));
	if (ioctl(s, SIOCSIFNETMASK, &r) < 0)
		eprintf("%s:", name);
}

static void
show(const struct ifaddrs *a)
{
	char s[INET6_ADDRSTRLEN];
	const unsigned char *mask = (unsigned char *)a->ifa_netmask;
	int kind = a->ifa_addr->sa_family, bits = 0;
	size_t i, n = 4, at = offsetof(struct sockaddr_in, sin_addr);

	if (kind == AF_INET6) {
		n = 16;
		at = offsetof(struct sockaddr_in6, sin6_addr);
	}
	for (i = 0; i < n; i++)
		bits += __builtin_popcount(mask[at + i]);
	inet_ntop(kind, (char *)a->ifa_addr + at, s, sizeof(s));
	printf(" %s/%d", s, bits);
}

int
main(int argc, char *argv[])
{
	struct ifaddrs *all, *i, *a;
	int n, found = 0;

	ARGBEGIN {
	default:
		usage();
	} ARGEND

	for (n = 1; n < argc; n++)
		set(argv[0], argv[n]);
	if (argc > 1)
		return 0;
	if (getifaddrs(&all) < 0)
		eprintf("getifaddrs:");
	/* first come the interfaces themselves, and then their addresses */
	for (i = all; i; i = i->ifa_next) {
		if ((i->ifa_addr && i->ifa_addr->sa_family != AF_PACKET) ||
		    (argc && strcmp(argv[0], i->ifa_name)))
			continue;
		found = 1;
		printf("%s\t%s", i->ifa_name,
		       !(i->ifa_flags & IFF_UP) ? "down" :
		       i->ifa_flags & IFF_RUNNING ? "up" : "no link");
		for (a = i->ifa_next; a; a = a->ifa_next)
			if (!strcmp(a->ifa_name, i->ifa_name))
				show(a);
		putchar('\n');
	}
	if (argc && !found)
		eprintf("%s: no such interface\n", argv[0]);
	return 0;
}
