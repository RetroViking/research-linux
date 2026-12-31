/* See LICENSE file for copyright and license details. */
#include <sys/ioctl.h>

#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

#include "util.h"

#define LEN(x)	(sizeof(x) / sizeof(*(x)))
#define CTRL	&mode.c_cflag
#define IN	&mode.c_iflag
#define OUT	&mode.c_oflag
#define LOCAL	&mode.c_lflag

static struct termios mode;
static struct winsize size;
static int when = TCSADRAIN;
static char **w;	/* the words that are left */

/* a bit, which a - before its name clears, or one value of those in a mask */
static const struct {
	const char *name;
	tcflag_t *in, bits, mask;
} modes[] = {
	{ "clocal",	CTRL,	CLOCAL },
	{ "cmspar",	CTRL,	CMSPAR },
	{ "cread",	CTRL,	CREAD },
	{ "crtscts",	CTRL,	CRTSCTS },
	{ "cs5",	CTRL,	CS5,	CSIZE },
	{ "cs6",	CTRL,	CS6,	CSIZE },
	{ "cs7",	CTRL,	CS7,	CSIZE },
	{ "cs8",	CTRL,	CS8,	CSIZE },
	{ "cstopb",	CTRL,	CSTOPB },
	{ "hupcl",	CTRL,	HUPCL },
	{ "parenb",	CTRL,	PARENB },
	{ "parodd",	CTRL,	PARODD },

	{ "brkint",	IN,	BRKINT },
	{ "icrnl",	IN,	ICRNL },
	{ "ignbrk",	IN,	IGNBRK },
	{ "igncr",	IN,	IGNCR },
	{ "ignpar",	IN,	IGNPAR },
	{ "imaxbel",	IN,	IMAXBEL },
	{ "inlcr",	IN,	INLCR },
	{ "inpck",	IN,	INPCK },
	{ "istrip",	IN,	ISTRIP },
	{ "iuclc",	IN,	IUCLC },
	{ "iutf8",	IN,	IUTF8 },
	{ "ixany",	IN,	IXANY },
	{ "ixoff",	IN,	IXOFF },
	{ "ixon",	IN,	IXON },
	{ "parmrk",	IN,	PARMRK },

	{ "bs0",	OUT,	BS0,	BSDLY },
	{ "bs1",	OUT,	BS1,	BSDLY },
	{ "cr0",	OUT,	CR0,	CRDLY },
	{ "cr1",	OUT,	CR1,	CRDLY },
	{ "cr2",	OUT,	CR2,	CRDLY },
	{ "cr3",	OUT,	CR3,	CRDLY },
	{ "ff0",	OUT,	FF0,	FFDLY },
	{ "ff1",	OUT,	FF1,	FFDLY },
	{ "nl0",	OUT,	NL0,	NLDLY },
	{ "nl1",	OUT,	NL1,	NLDLY },
	{ "ocrnl",	OUT,	OCRNL },
	{ "ofdel",	OUT,	OFDEL },
	{ "ofill",	OUT,	OFILL },
	{ "olcuc",	OUT,	OLCUC },
	{ "onlcr",	OUT,	ONLCR },
	{ "onlret",	OUT,	ONLRET },
	{ "onocr",	OUT,	ONOCR },
	{ "opost",	OUT,	OPOST },
	{ "tab0",	OUT,	TAB0,	TABDLY },
	{ "tab1",	OUT,	TAB1,	TABDLY },
	{ "tab2",	OUT,	TAB2,	TABDLY },
	{ "tab3",	OUT,	TAB3,	TABDLY },
	{ "vt0",	OUT,	VT0,	VTDLY },
	{ "vt1",	OUT,	VT1,	VTDLY },

	{ "echo",	LOCAL,	ECHO },
	{ "echoctl",	LOCAL,	ECHOCTL },
	{ "echoe",	LOCAL,	ECHOE },
	{ "echok",	LOCAL,	ECHOK },
	{ "echoke",	LOCAL,	ECHOKE },
	{ "echonl",	LOCAL,	ECHONL },
	{ "echoprt",	LOCAL,	ECHOPRT },
	{ "extproc",	LOCAL,	EXTPROC },
	{ "flusho",	LOCAL,	FLUSHO },
	{ "icanon",	LOCAL,	ICANON },
	{ "iexten",	LOCAL,	IEXTEN },
	{ "isig",	LOCAL,	ISIG },
	{ "noflsh",	LOCAL,	NOFLSH },
	{ "tostop",	LOCAL,	TOSTOP },
	{ "xcase",	LOCAL,	XCASE },
};

static const struct {
	const char *name;
	int at;
} keys[] = {
	{ "discard",	VDISCARD },
	{ "eof",	VEOF },
	{ "eol",	VEOL },
	{ "eol2",	VEOL2 },
	{ "erase",	VERASE },
	{ "intr",	VINTR },
	{ "kill",	VKILL },
	{ "lnext",	VLNEXT },
	{ "quit",	VQUIT },
	{ "rprnt",	VREPRINT },
	{ "start",	VSTART },
	{ "stop",	VSTOP },
	{ "susp",	VSUSP },
	{ "swtch",	VSWTC },
	{ "werase",	VWERASE },
};

/* a word for others */
static const struct {
	const char *name, *words;
} same[] = {
	{ "LCASE",	"lcase" },
	{ "-LCASE",	"-lcase" },
	{ "cbreak",	"-icanon" },
	{ "-cbreak",	"icanon" },
	{ "cooked",	"brkint icrnl ignpar istrip ixon icanon isig opost" },
	{ "-cooked",	"raw" },
	{ "crt",	"echoctl echoe echoke" },
	{ "crterase",	"echoe" },
	{ "-crterase",	"-echoe" },
	{ "crtkill",	"echoke" },
	{ "-crtkill",	"-echoke" },
	{ "ctlecho",	"echoctl" },
	{ "-ctlecho",	"-echoctl" },
	{ "dec",	"crt decctlq ek intr ^C" },
	{ "decctlq",	"-ixany" },
	{ "-decctlq",	"ixany" },
	{ "ek",		"erase ^? kill ^U" },
	{ "evenp",	"parenb -parodd cs7" },
	{ "-evenp",	"-parenb cs8" },
	{ "hup",	"hupcl" },
	{ "-hup",	"-hupcl" },
	{ "lcase",	"iuclc olcuc xcase" },
	{ "-lcase",	"-iuclc -olcuc -xcase" },
	{ "litout",	"pass8 -opost" },
	{ "-litout",	"-pass8 opost" },
	{ "nl",		"-icrnl -onlcr" },
	{ "-nl",	"icrnl -igncr -inlcr onlcr -ocrnl -onlret" },
	{ "oddp",	"parenb parodd cs7" },
	{ "-oddp",	"-parenb cs8" },
	{ "parity",	"evenp" },
	{ "-parity",	"-evenp" },
	{ "pass8",	"-parenb -istrip cs8" },
	{ "-pass8",	"parenb istrip cs7" },
	{ "prterase",	"echoprt" },
	{ "-prterase",	"-echoprt" },
	{ "raw",	"-brkint -icrnl -ignbrk -igncr -ignpar -imaxbel -inlcr "
			"-inpck -istrip -iuclc -iutf8 -ixany -ixoff -ixon "
			"-parmrk -opost -icanon -isig -xcase min 1 time 0" },
	{ "-raw",	"cooked" },
	{ "sane",	"cread brkint icrnl -ignbrk -igncr imaxbel -inlcr "
			"-iuclc iutf8 -ixany -ixoff bs0 cr0 ff0 nl0 tab0 vt0 "
			"-ocrnl -ofdel -ofill -olcuc onlcr -onlret -onocr "
			"opost echo echoctl echoe echok echoke -echonl "
			"-echoprt -extproc -flusho icanon iexten isig -noflsh "
			"-tostop -xcase discard ^O eof ^D eol undef eol2 undef "
			"erase ^? intr ^C kill ^U lnext ^V quit ^\\ rprnt ^R "
			"start ^Q stop ^S susp ^Z swtch undef werase ^W "
			"min 1 time 0" },
	{ "tabs",	"tab0" },
	{ "-tabs",	"tab3" },
	{ "tandem",	"ixoff" },
	{ "-tandem",	"-ixoff" },
};

#define B(n)	{ #n, B##n }
static const struct {
	const char *name;
	speed_t speed;
} speeds[] = {
	B(0), B(50), B(75), B(110), B(134), B(150), B(200), B(300), B(600),
	B(1200), B(1800), B(2400), B(4800), B(9600), B(19200), B(38400),
	B(57600), B(115200), B(230400), B(460800), B(500000), B(576000),
	B(921600), B(1000000), B(1152000), B(1500000), B(2000000), B(2500000),
	B(3000000), B(3500000), B(4000000),
	{ "134.5", B134 }, { "exta", B19200 }, { "extb", B38400 },
};

/* by their numbers */
static const char *const lines[] = {
	"tty", "slip", "mouse", "ppp", "strip", "ax25", "x25", "6pack", "masc",
	"r3964", "profibus", "irda", "smsblock", "hdlc", "syncppp", "hci",
};

/* as v7's: whether the next word is s, which then goes */
static int
eq(const char *s)
{
	if (strcmp(*w, s))
		return 0;
	w++;
	return 1;
}

/* the word that belongs to the one before it */
static char *
value(void)
{
	if (!*w)
		eprintf("missing argument for operand: %s\n", w[-1]);
	return *w++;
}

static long
number(const char *s, int base, long max)
{
	long n = estrtol(s, base);

	if (n < 0 || n > max)
		eprintf("%s: not from 0 to %ld\n", s, max);
	return n;
}

/* a key, as c, ^c or its number */
static cc_t
key(const char *s)
{
	if (!strcmp(s, "^-") || !strcmp(s, "undef"))
		return _POSIX_VDISABLE;
	if (!strcmp(s, "^?"))
		return 127;
	if (!s[0] || !s[1])
		return s[0];
	if (s[0] == '^')
		return s[1] & ~0x60;
	return number(s, 0, 255);
}

static const char *
keyname(cc_t c)
{
	static char s[5];
	int low = c & 127, ctl = low < ' ' || low == 127;

	if (c == _POSIX_VDISABLE)
		return "undef";
	snprintf(s, sizeof(s), "%s%s%c", c > 127 ? "M-" : "", ctl ? "^" : "",
	         ctl ? low ^ 64 : low);
	return s;
}

/* the speed of that name, or -1 */
static int
baud(const char *s)
{
	size_t i;

	for (i = 0; i < LEN(speeds); i++)
		if (!strcmp(s, speeds[i].name))
			return speeds[i].speed;
	return -1;
}

static int
ebaud(void)
{
	int n = baud(value());

	if (n < 0)
		eprintf("invalid speed parameter: %s\n", w[-1]);
	return n;
}

static const char *
baudname(speed_t n)
{
	size_t i;

	for (i = 0; i < LEN(speeds); i++)
		if (speeds[i].speed == n)
			return speeds[i].name;
	return "0";
}

static void
window(int how)
{
	if (ioctl(0, how, &size) < 0)
		eprintf("%s <stdin>:",
		        how == TIOCGWINSZ ? "TIOCGWINSZ" : "TIOCSWINSZ");
}

/* what -g wrote; not by sscanf, which is a third of a small program */
static int
restore(const char *s)
{
	char two[3] = "", *end;
	size_t i;

	if (*s++ != '=' || strlen(s) != 2 * sizeof(mode))
		return 0;
	for (i = 0; i < sizeof(mode); i++, s += 2) {
		memcpy(two, s, 2);
		((unsigned char *)&mode)[i] = strtol(two, &end, 16);
		if (*end)
			return 0;
	}
	return 1;
}

static void operands(char **);

/* the next word, and its value if it has one */
static void
operand(void)
{
	char text[512], *v[80], *s, **rest;
	size_t i, n;

	for (i = 0; i < LEN(modes); i++)
		if (eq(modes[i].name)) {
			*modes[i].in &= ~modes[i].mask;
			*modes[i].in |= modes[i].bits;
			return;
		} else if (**w == '-' && !modes[i].mask &&
		           !strcmp(*w + 1, modes[i].name)) {
			*modes[i].in &= ~modes[i].bits;
			w++;
			return;
		}
	for (i = 0; i < LEN(keys); i++)
		if (eq(keys[i].name)) {
			mode.c_cc[keys[i].at] = key(value());
			return;
		}
	for (i = 0; i < LEN(same); i++)
		if (eq(same[i].name)) {
			strlcpy(text, same[i].words, sizeof(text));
			n = 0;
			for (s = strtok(text, " "); s; s = strtok(NULL, " "))
				v[n++] = s;
			v[n] = NULL;
			rest = w;
			operands(v);
			w = rest;
			return;
		}

	if (baud(*w) >= 0) {
		cfsetispeed(&mode, baud(*w));
		cfsetospeed(&mode, baud(*w++));
	} else if (eq("ispeed")) {
		cfsetispeed(&mode, ebaud());
	} else if (eq("ospeed")) {
		cfsetospeed(&mode, ebaud());
	} else if (eq("speed")) {
		if (cfgetispeed(&mode) &&
		    cfgetispeed(&mode) != cfgetospeed(&mode))
			printf("%s ", baudname(cfgetispeed(&mode)));
		puts(baudname(cfgetospeed(&mode)));
	} else if (eq("min")) {
		mode.c_cc[VMIN] = number(value(), 10, 255);
	} else if (eq("time")) {
		mode.c_cc[VTIME] = number(value(), 10, 255);
	} else if (eq("rows")) {
		window(TIOCGWINSZ);
		size.ws_row = number(value(), 10, USHRT_MAX);
		window(TIOCSWINSZ);
	} else if (eq("cols") || eq("columns")) {
		window(TIOCGWINSZ);
		size.ws_col = number(value(), 10, USHRT_MAX);
		window(TIOCSWINSZ);
	} else if (eq("size")) {
		window(TIOCGWINSZ);
		printf("%u %u\n", size.ws_row, size.ws_col);
	} else if (eq("line")) {
		s = value();
		for (i = 0; i < LEN(lines) && strcmp(s, lines[i]); i++)
			;
		if (i == LEN(lines))
			i = number(s, 10, 255);
		mode.c_line = i;
	} else if (eq("drain")) {
		when = TCSADRAIN;
	} else if (eq("-drain")) {
		when = TCSANOW;
	} else if (restore(*w)) {
		w++;
	} else {
		eprintf("invalid operand: %s\n", *w);
	}
}

static void
operands(char **words)
{
	for (w = words; *w; )
		operand();
}

/* what v7's printed, and in its words */
static void
prmodes(void)
{
	printf("speed %s baud\nerase = '%s'; ", baudname(cfgetospeed(&mode)),
	       keyname(mode.c_cc[VERASE]));
	printf("kill = '%s'\n", keyname(mode.c_cc[VKILL]));
	if (mode.c_cflag & PARENB)
		printf(mode.c_cflag & PARODD ? "odd " : "even ");
	if (!(mode.c_lflag & ICANON))
		printf(mode.c_lflag & ISIG ? "cbreak " : "raw ");
	if (mode.c_iflag & ICRNL)
		printf("-nl ");
	if (mode.c_lflag & ECHO)
		printf("echo ");
	if (mode.c_iflag & IUCLC)
		printf("lcase ");
	if ((mode.c_oflag & TABDLY) == TAB3)
		printf("-tabs ");
	printf("\n");
}

/* one of a list, on a new line where it would not fit; "\n" ends the list */
static void
item(const char *fmt, ...)
{
	static int at, width;
	struct winsize out;
	char s[64];
	va_list ap;
	int n;

	if (!width)
		width = !ioctl(1, TIOCGWINSZ, &out) && out.ws_col > 40 ?
		        out.ws_col : INT_MAX;
	va_start(ap, fmt);
	n = vsnprintf(s, sizeof(s), fmt, ap);
	va_end(ap);
	if (*s == '\n' || (at && at + 1 + n > width)) {
		putchar('\n');
		at = 0;
	}
	if (*s != '\n')
		at += printf("%s%s", at ? " " : "", s);
}

static void
display(void)
{
	speed_t in = cfgetispeed(&mode), out = cfgetospeed(&mode);
	tcflag_t mask;
	size_t i;

	if (in && in != out) {
		item("ispeed %s baud;", baudname(in));
		item("ospeed %s baud;", baudname(out));
	} else
		item("speed %s baud;", baudname(out));
	window(TIOCGWINSZ);
	item("rows %u;", size.ws_row);
	item("columns %u;", size.ws_col);
	item("\n");

	if (mode.c_line < LEN(lines))
		item("line = %s;", lines[mode.c_line]);
	else
		item("line = %u;", mode.c_line);
	item("min = %u;", mode.c_cc[VMIN]);
	item("time = %u;", mode.c_cc[VTIME]);
	item("\n");

	for (i = 0; i < LEN(keys); i++)
		item("%s = %s;", keys[i].name, keyname(mode.c_cc[keys[i].at]));
	item("\n");

	for (i = 0; i < LEN(modes); i++) {
		mask = modes[i].mask ? modes[i].mask : modes[i].bits;
		if ((*modes[i].in & mask) == modes[i].bits)
			item("%s", modes[i].name);
		else if (!modes[i].mask)
			item("-%s", modes[i].name);
	}
	item("\n");
}

static void
usage(void)
{
	eprintf("usage: %s [-a | -g] [operand ...]\n", argv0);
}

int
main(int argc, char *argv[])
{
	/* the kernel fills only a part of it, and all is compared */
	static struct termios was;
	int aflag = 0, gflag = 0;
	size_t i;

	argv0 = *argv;
	for (argv++; *argv; argv++)
		if (!strcmp(*argv, "-a"))
			aflag = 1;
		else if (!strcmp(*argv, "-g"))
			gflag = 1;
		else if (strcmp(*argv, "--"))
			break;
	if (aflag && gflag)
		usage();

	if (tcgetattr(0, &mode) < 0)
		eprintf("tcgetattr <stdin>:");
	was = mode;
	operands(argv);
	if (memcmp(&mode, &was, sizeof(mode))) {
		if (tcsetattr(0, when, &mode) < 0 || tcgetattr(0, &was) < 0)
			eprintf("tcsetattr <stdin>:");
		if (memcmp(&mode, &was, sizeof(mode)))
			eprintf("tcsetattr <stdin>: "
			        "unable to apply all operands\n");
	}

	if (gflag) {
		putchar('=');
		for (i = 0; i < sizeof(mode); i++)
			printf("%02x", ((unsigned char *)&mode)[i]);
		putchar('\n');
	} else if (aflag)
		display();
	else if (!*argv)
		prmodes();
	return 0;
}
