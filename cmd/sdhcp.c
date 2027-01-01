/* See LICENSE file for copyright and license details. */
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/timerfd.h>

#include <arpa/inet.h>
#include <net/if.h>
#include <net/route.h>
#include <netinet/in.h>

#include <linux/rtnetlink.h>

#include <limits.h>
#include <poll.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "util.h"

/* the kinds of messages, by the names of RFC 2131, and then what else wakes us,
 * by numbers that no message can have: three timers, and the link that is back
 */
enum {
	Discover = 1, Offer, Request, Ack = 5, Nak, Release,
	Again = 256, Rebinding, Expired, Link
};

/* options */
enum {
	Mask = 1, Router = 3, Dns = 6, Hostname = 12, Ip = 50, Lease = 51,
	Type = 53, Server = 54, Params = 55, Renew = 58, Rebind = 59,
	Client = 61, End = 255
};

/* a message, both ways, in bytes, as they go over the network */
static struct {
	unsigned char op, htype, hlen, hops, xid[4], secs[2], flags[2];
	unsigned char ciaddr[4], yiaddr[4], siaddr[4], giaddr[4];
	unsigned char chaddr[16], sname[64], file[128], magic[4], opt[308];
} bp;
static const unsigned char magic[] = { 99, 130, 83, 99 };
static const unsigned char all[] = { 255, 255, 255, 255 }, none[4];

/* this lease */
static unsigned char server[4], client[4], mask[4], router[4], dns[4];

static unsigned char xid[4], hwaddr[16], cid[16];
static char hostname[HOST_NAME_MAX + 1];
static char *ifname = "eth0", *program;
static int dflag, fflag, iflag, metric;
static int sock, nl, timers[3], ifindex, running;
static time_t start;

static struct sockaddr *
addr(const unsigned char ip[4], int port)
{
	static struct sockaddr_in a = { .sin_family = AF_INET };

	a.sin_port = htons(port);
	memcpy(&a.sin_addr, ip, 4);
	return (struct sockaddr *)&a;
}

static unsigned char *
put(unsigned char *p, int opt, const void *data, size_t n)
{
	*p++ = opt;
	*p++ = n;
	return (unsigned char *)memcpy(p, data, n) + n;
}

/* the n bytes of an option, if it is there */
static void
get(int opt, void *data, size_t n)
{
	unsigned char *p = bp.opt, *end = bp.opt + sizeof(bp.opt);

	while (end - p > 2 && *p != End) {
		/* 0 fills a gap */
		if (!*p) {
			p++;
			continue;
		}
		if (p[1] > end - p - 2)
			return;
		if (*p == opt) {
			memcpy(data, p + 2, p[1] < n ? p[1] : n);
			return;
		}
		p += p[1] + 2;
	}
}

static void
ask(int kind, const unsigned char to[4])
{
	static const unsigned char params[] = { Mask, Router, Dns };
	unsigned char *p = bp.opt, type = kind;
	uint16_t secs = htons(time(NULL) - start);

	memset(&bp, 0, sizeof(bp));
	bp.op = bp.htype = 1;
	bp.hlen = 6;
	/* the answer comes by broadcast, as we may have no address */
	bp.flags[0] = 0x80;
	memcpy(bp.xid, xid, sizeof(xid));
	memcpy(bp.secs, &secs, sizeof(secs));
	memcpy(bp.chaddr, hwaddr, sizeof(hwaddr));
	memcpy(bp.magic, magic, sizeof(magic));
	p = put(p, Type, &type, 1);
	p = put(p, Client, cid, sizeof(cid));
	p = put(p, Hostname, hostname, strlen(hostname));
	if (kind != Discover) {
		p = put(p, Ip, client, sizeof(client));
		p = put(p, Server, server, sizeof(server));
	}
	if (kind == Request)
		p = put(p, Params, params, sizeof(params));
	if (kind == Release)
		memcpy(bp.ciaddr, client, sizeof(client));
	*p++ = End;
	/* what is lost, as without a link, the timers send again */
	sendto(sock, &bp, p - (unsigned char *)&bp, 0, addr(to, 67),
	       sizeof(struct sockaddr_in));
}

/* waits for what comes: a message for us, a timer, the link, or 0 */
static int
next(void)
{
	struct pollfd fd[] = {
		{ .fd = sock, .events = POLLIN },
		{ .fd = nl, .events = POLLIN },
		{ .fd = timers[0], .events = POLLIN },
		{ .fd = timers[1], .events = POLLIN },
		{ .fd = timers[2], .events = POLLIN },
	};
	struct nlmsghdr buf[512], *h;
	struct ifinfomsg *ifi;
	unsigned char type = 0;
	int was = running, i, len;
	uint64_t n;

	if (poll(fd, 5, -1) < 0)
		eprintf("poll:");
	if (fd[0].revents) {
		memset(&bp, 0, sizeof(bp));
		/* those of other clients come here too */
		if (recv(sock, &bp, sizeof(bp), 0) > 0 &&
		    !memcmp(bp.xid, xid, sizeof(xid)))
			get(Type, &type, 1);
		return type;
	}
	if (fd[1].revents) {
		len = recv(nl, buf, sizeof(buf), 0);
		for (h = buf; NLMSG_OK(h, len); h = NLMSG_NEXT(h, len)) {
			ifi = NLMSG_DATA(h);
			if (ifi->ifi_index == ifindex)
				running = ifi->ifi_flags & IFF_RUNNING;
		}
		return running && !was ? Link : 0;
	}
	/* the last counts, if more are due */
	for (i = 2; i > 0 && !fd[i + 2].revents; i--)
		;
	read(timers[i], &n, sizeof(n));
	return Again + i;
}

static void
after(int i, time_t secs)
{
	struct itimerspec t = { .it_value.tv_sec = secs };

	if (timerfd_settime(timers[i], 0, &t, NULL) < 0)
		eprintf("timerfd_settime:");
}

/* half of what is left of timer i, but a minute at least */
static time_t
half(int i)
{
	struct itimerspec t;

	if (timerfd_gettime(timers[i], &t) < 0)
		eprintf("timerfd_gettime:");
	return t.it_value.tv_sec > 120 ? t.it_value.tv_sec / 2 : 60;
}

static void
setip(void)
{
	struct rtentry rt = { .rt_flags = RTF_UP | RTF_GATEWAY };
	struct ifreq ifr = { 0 };

	strlcpy(ifr.ifr_name, ifname, sizeof(ifr.ifr_name));
	ifr.ifr_addr = *addr(client, 0);
	ioctl(sock, SIOCSIFADDR, &ifr);
	if (memcmp(mask, none, sizeof(mask))) {
		ifr.ifr_netmask = *addr(mask, 0);
		ioctl(sock, SIOCSIFNETMASK, &ifr);
	}
	ifr.ifr_flags = IFF_UP | IFF_RUNNING | IFF_BROADCAST | IFF_MULTICAST;
	ioctl(sock, SIOCSIFFLAGS, &ifr);

	if (!memcmp(router, none, sizeof(router)))
		return;
	/* by this interface, though another may be on the same network */
	rt.rt_dev = ifname;
	rt.rt_metric = metric + 1;
	rt.rt_gateway = *addr(router, 0);
	rt.rt_dst = rt.rt_genmask = *addr(none, 0);
	ioctl(sock, SIOCADDRT, &rt);
}

/* a file after the other, those that are there */
static void
copy(FILE *to, const char *name)
{
	FILE *fp;
	int c;

	if (!(fp = fopen(name, "r")))
		return;
	while ((c = getc(fp)) != EOF)
		putc(c, to);
	fclose(fp);
}

static void
setdns(void)
{
	FILE *fp;

	if (!memcmp(dns, none, sizeof(dns)))
		return;
	if (!(fp = fopen("/etc/resolv.conf", "w"))) {
		weprintf("/etc/resolv.conf:");
		return;
	}
	copy(fp, "/etc/resolv.conf.head");
	fprintf(fp, "\nnameserver %d.%d.%d.%d\n",
	        dns[0], dns[1], dns[2], dns[3]);
	copy(fp, "/etc/resolv.conf.tail");
	fclose(fp);
}

static void
tell(const char *name, const unsigned char ip[4])
{
	char buf[INET_ADDRSTRLEN];

	setenv(name, inet_ntop(AF_INET, ip, buf, sizeof(buf)), 1);
}

static void
run(void)
{
	uint32_t lease, renew, rebind;
	int state, event, t;

Init:
	for (t = 1;; t = t < 16 ? 2 * t : t) {
		ask(Discover, all);
		/* 0 is never: without a link, that one wakes us */
		after(0, running ? t : 0);
		while ((event = next()) != Offer && event != Again)
			if (event == Link)
				goto Init;
		if (event == Offer)
			break;
	}
	memcpy(client, bp.yiaddr, sizeof(client));
	get(Server, server, sizeof(server));
	for (t = 4; t <= 64; t *= 2) {
		ask(Request, all);
		after(0, t);
		while ((event = next()) != Ack && event != Again)
			if (event == Nak || event == Link)
				goto Init;
		if (event == Ack)
			goto Bound;
	}
	goto Init;

Bound:
	/* what this server does not say is not that of the last one */
	memset(mask, 0, sizeof(mask));
	memset(router, 0, sizeof(router));
	memset(dns, 0, sizeof(dns));
	get(Mask, mask, sizeof(mask));
	get(Router, router, sizeof(router));
	get(Dns, dns, sizeof(dns));
	lease = -1;
	get(Lease, &lease, sizeof(lease));
	lease = ntohl(lease);
	/* those of the RFC, for a server that gives none */
	renew = htonl(lease / 2);
	rebind = htonl(lease - lease / 8);
	get(Renew, &renew, sizeof(renew));
	get(Rebind, &rebind, sizeof(rebind));

	if (!iflag)
		setip();
	if (!dflag)
		setdns();
	if (program) {
		tell("SERVER", server);
		tell("CLIENT", client);
		tell("MASK", mask);
		tell("ROUTER", router);
		tell("DNS", dns);
		system(program);
	}
	if (!fflag && fork())
		exit(0);
	fflag = 1;

	after(0, ntohl(renew));
	after(1, ntohl(rebind));
	after(2, lease);
	/* 0 while there is time, 1 asks our server for more, 2 any server */
	for (state = 0;;) {
		switch (next()) {
		case Again:
			state = state ? state : 1;
			break;
		case Rebinding:
			state = 2;
			break;
		case Ack:
			if (state)
				goto Bound;
			continue;
		case Nak:
			if (state)
				goto Init;
			continue;
		case Expired:
		case Link:
			goto Init;
		default:
			continue;
		}
		ask(Request, state == 1 ? server : all);
		after(0, half(state));
	}
}

static void
leave(int sig)
{
	(void)sig;
	ask(Release, server);
	_exit(0);
}

static void
usage(void)
{
	eprintf("usage: %s [-dfi] [-e program] [-m metric] "
	        "[interface] [client-id]\n", argv0);
}

int
main(int argc, char *argv[])
{
	struct sockaddr_nl link = {
		.nl_family = AF_NETLINK, .nl_groups = RTMGRP_LINK
	};
	struct ifreq ifr = { 0 };
	int on = 1, i;

	ARGBEGIN {
	case 'd':
		dflag = 1;
		break;
	case 'e':
		program = EARGF(usage());
		break;
	case 'f':
		fflag = 1;
		break;
	case 'i':
		iflag = 1;
		break;
	case 'm':
		metric = estrtol(EARGF(usage()), 10);
		break;
	default:
		usage();
	} ARGEND

	if (argc > 2)
		usage();
	if (argc)
		ifname = argv[0];
	if (gethostname(hostname, sizeof(hostname)) < 0)
		eprintf("gethostname:");
	if (getentropy(xid, sizeof(xid)) < 0)
		eprintf("getentropy:");

	if ((sock = socket(AF_INET, SOCK_DGRAM, 0)) < 0)
		eprintf("socket:");
	strlcpy(ifr.ifr_name, ifname, sizeof(ifr.ifr_name));
	if (ioctl(sock, SIOCGIFINDEX, &ifr) < 0)
		eprintf("%s:", ifname);
	ifindex = ifr.ifr_ifindex;
	if (setsockopt(sock, SOL_SOCKET, SO_BROADCAST, &on,
	               sizeof(on)) < 0 ||
	    setsockopt(sock, SOL_SOCKET, SO_BINDTODEVICE, &ifr,
	               sizeof(ifr)) < 0)
		eprintf("setsockopt:");
	if (bind(sock, addr(all, 68), sizeof(struct sockaddr_in)) < 0)
		eprintf("bind:");
	if (ioctl(sock, SIOCGIFHWADDR, &ifr) < 0)
		eprintf("%s:", ifname);
	memcpy(hwaddr, ifr.ifr_hwaddr.sa_data, sizeof(ifr.ifr_hwaddr.sa_data));
	memcpy(cid, hwaddr, sizeof(cid));
	if (argc > 1) {
		memset(cid, 0, sizeof(cid));
		strlcpy((char *)cid, argv[1], sizeof(cid));
	}

	if ((nl = socket(AF_NETLINK, SOCK_RAW, NETLINK_ROUTE)) < 0 ||
	    bind(nl, (struct sockaddr *)&link, sizeof(link)) < 0)
		eprintf("netlink:");
	ioctl(sock, SIOCGIFFLAGS, &ifr);
	running = ifr.ifr_flags & IFF_RUNNING;
	for (i = 0; i < 3; i++)
		if ((timers[i] = timerfd_create(CLOCK_BOOTTIME,
		                                TFD_CLOEXEC)) < 0)
			eprintf("timerfd_create:");
	start = time(NULL);
	signal(SIGTERM, leave);
	run();
}
