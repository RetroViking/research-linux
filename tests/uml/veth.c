/* veth name other [pid]: a cable with two ends, each a network card: name, and
 * other, which is in the network of the process pid, if there is one
 * veth name: takes the cable away */
#include <sys/socket.h>

#include <linux/rtnetlink.h>
#include <linux/veth.h>

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static struct {
	struct nlmsghdr h;
	struct ifinfomsg i;
	char more[400];
} m;

/* one more word of the message, which can have others inside, until end */
static struct rtattr *
put(int kind, const void *data, size_t n)
{
	struct rtattr *a;

	a = (struct rtattr *)((char *)&m + NLMSG_ALIGN(m.h.nlmsg_len));
	a->rta_type = kind;
	a->rta_len = RTA_LENGTH(n);
	memcpy(RTA_DATA(a), data, n);
	m.h.nlmsg_len = (char *)a + RTA_ALIGN(a->rta_len) - (char *)&m;
	return a;
}

static void
end(struct rtattr *a)
{
	a->rta_len = (char *)&m + m.h.nlmsg_len - (char *)a;
}

int
main(int argc, char *argv[])
{
	struct rtattr *info, *data, *other;
	struct { struct nlmsghdr h; struct nlmsgerr e; } answer;
	int s, pid;

	m.h.nlmsg_len = NLMSG_LENGTH(sizeof(m.i));
	m.h.nlmsg_flags = NLM_F_REQUEST | NLM_F_ACK;
	m.h.nlmsg_type = RTM_DELLINK;
	put(IFLA_IFNAME, argv[1], strlen(argv[1]) + 1);
	if (argc > 2) {
		m.h.nlmsg_type = RTM_NEWLINK;
		m.h.nlmsg_flags |= NLM_F_CREATE | NLM_F_EXCL;
		info = put(IFLA_LINKINFO, "", 0);
		put(IFLA_INFO_KIND, "veth", 4);
		data = put(IFLA_INFO_DATA, "", 0);
		other = put(VETH_INFO_PEER, &m.i, sizeof(m.i));
		put(IFLA_IFNAME, argv[2], strlen(argv[2]) + 1);
		/* always the same, so that what it sends is too */
		put(IFLA_ADDRESS, "\2\0\0\0\0\1", 6);
		if (argc > 3) {
			pid = atoi(argv[3]);
			put(IFLA_NET_NS_PID, &pid, sizeof(pid));
		}
		end(other);
		end(data);
		end(info);
	}
	s = socket(AF_NETLINK, SOCK_RAW, NETLINK_ROUTE);
	send(s, &m, m.h.nlmsg_len, 0);
	if (recv(s, &answer, sizeof(answer), 0) > 0 && !answer.e.error)
		return 0;
	fprintf(stderr, "veth: %s: %s\n", argv[1], strerror(-answer.e.error));
	return 1;
}
