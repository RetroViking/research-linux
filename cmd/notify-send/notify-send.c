/* See LICENSE file for copyright and license details.
 *
 * shows a message in the corner of the screen, for some seconds
 * the first one stays behind, and shows those of the next ones too, which
 * append them to a property of its window; it ends when none is left
 */
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <math.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include <Imlib2.h>
#include <X11/Xft/Xft.h>
#include <X11/Xlib.h>
#include <X11/extensions/Xinerama.h>
#include <X11/extensions/scrnsaver.h>
#include <X11/extensions/shape.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define LEN(a)    (sizeof(a) / sizeof(*(a)))

enum { LOW, NORMAL, CRITICAL };
enum { FG, BG };

typedef struct {
	char icon[PATH_MAX], title[1024], text[4096];
	int id, urgency, bar;
	long long ms, end;      /* how long, and until when */
	Window from;            /* who waits for a click */
	Imlib_Image pic;
	int y, h;
} Msg;

/* the look, in pixels */
static const int width = 250, corner = 48, pad = 15, line = 2, radius = 10;
static const int barh = 8, minpic = 50, maxpic = 60, tall = 300;
static const char *fonts[] = {
	"Monospace:size=10", "Monospace:bold:size=12", "emoji:size=10"
};
static const char *between = "#11111b";
static const char *colors[][2] = {
	[LOW]      = { "#cdd6f4", "#181825" },
	[NORMAL]   = { "#000000", "#c8a2c8" },
	[CRITICAL] = { "#cdd6f4", "#181825" },
};
static const long long times[] = { 5000, 5000, 1000000 };
static const unsigned long away = 120000;       /* then all wait but low ones */

static Display *dpy;
static Window root, win;
static int screen;
static Atom prop;
static Msg q[20];               /* the most urgent first, then the oldest */
static int n;

static void
die(const char *s)
{
	fprintf(stderr, "notify-send: %s\n", s);
	exit(1);
}

static void
usage(void)
{
	fputs("usage: notify-send [-A answer] [-h int:value:percent] "
	      "[-i picture] [-r number]\n"
	      "                   [-t ms] [-u low|normal|critical] "
	      "title [text]\n", stderr);
	exit(1);
}

static long long
now(void)
{
	struct timespec t;

	clock_gettime(CLOCK_MONOTONIC, &t);
	return t.tv_sec * 1000LL + t.tv_nsec / 1000000;
}

/* the first font that has c: ours, that of the emoji, or any other */
static XftFont *
font(int bold, FcChar32 c)
{
	static XftFont *f[2][16];
	const char *name;
	FcCharSet *set;
	FcPattern *p;
	FcResult r;
	size_t i;

	for (i = 0; i < LEN(f[0]); i++) {
		if (!f[bold][i]) {
			name = fonts[i == 1 ? 2 : bold];
			p = FcNameParse((const FcChar8 *)name);
			if (i > 1) {
				set = FcCharSetCreate();
				FcCharSetAddChar(set, c);
				FcPatternAddCharSet(p, FC_CHARSET, set);
			}
			p = XftFontMatch(dpy, screen, p, &r);
			f[bold][i] = XftFontOpenPattern(dpy, p);
			if (i > 1 && !XftCharExists(dpy, f[bold][i], c)) {
				XftFontClose(dpy, f[bold][i]);
				f[bold][i] = NULL;
				break;
			}
		}
		if (XftCharExists(dpy, f[bold][i], c))
			return f[bold][i];
	}
	return NULL;
}

/* writes s in lines of w at most, or without d only says how high it is */
static int
text(XftDraw *d, XftColor *col, int bold, const char *s, int x, int y, int w)
{
	static XftCharFontSpec g[sizeof(q->text)];
	XftFont *base = font(bold, ' ');
	XGlyphInfo e;
	FcChar32 c;
	int high = base->height + 1, at = 0, top = y, word = 0, k = 0;
	int i, dx, len;

	if (!*s)
		return 0;
	for (y += base->ascent; *s && y - top < tall; s += len) {
		len = FcUtf8ToUcs4((const FcChar8 *)s, &c, strlen(s));
		if (len < 1) {
			len = 1;
			c = '?';
		}
		if (c == '\t')
			c = ' ';
		if (c == '\n' || c == '\r') {
			at = 0;
			word = k;
			y += high;
		}
		if (c < ' ' || !(g[k].font = font(bold, c)))
			continue;
		XftTextExtents32(dpy, g[k].font, &c, 1, &e);
		if (at + e.xOff > w && c != ' ') {
			/* the word moves down, or is cut if it is too long */
			if (word < k && g[word].x == x)
				word = k;
			dx = word < k ? g[word].x - x : at;
			at -= dx;
			y += high;
			for (i = word; i < k; i++) {
				g[i].x -= dx;
				g[i].y = y;
			}
		}
		g[k].ucs4 = c;
		g[k].x = x + at;
		g[k].y = y;
		at += e.xOff;
		k++;
		if (c == ' ' || c == '-' || c == '/' || c == '?')
			word = k;
	}
	if (d)
		XftDrawCharFontSpec(d, col, g, k);
	return y - base->ascent + high - top;
}

/* a box with round corners, as rectangles: its middle, and a row each */
static int
box(XRectangle *r, int x, int y, int w, int h, int k)
{
	int i, in;

	if (w < 1)
		return 0;
	k = MIN(k, w / 2);
	*r++ = (XRectangle){ x, y + k, w, h - 2 * k };
	for (i = 0; i < k; i++) {
		in = k - lround(sqrt(k * k - (k - i - .5) * (k - i - .5)));
		*r++ = (XRectangle){ x + in, y + i, w - 2 * in, 1 };
		*r++ = (XRectangle){ x + in, y + h - 1 - i, w - 2 * in, 1 };
	}
	return 1 + 2 * k;
}

/* the picture in file, if it is one, with its longer side as the look says */
static Imlib_Image
picture(const char *file)
{
	Imlib_Image big, pic;
	int w, h, k, to;

	if (!(big = imlib_load_image(file)))
		return NULL;
	imlib_context_set_image(big);
	imlib_context_set_anti_alias(1);
	w = imlib_image_get_width();
	h = imlib_image_get_height();
	k = MAX(w, h);
	to = MIN(MAX(k, minpic), maxpic);
	pic = imlib_create_cropped_scaled_image(0, 0, w, h,
		MAX(w * to / k, 1), MAX(h * to / k, 1));
	imlib_free_image();
	return pic;
}

/* draws m at m->y, or without d only finds m->h */
static void
card(Msg *m, Drawable p, GC gc, XftDraw *d, XftColor *c)
{
	XRectangle r[1 + 2 * 8];
	int x = pad, h = 0, k, th, tw, y;

	/* only now, as many are replaced before they are seen */
	if (*m->icon)
		m->pic = picture(m->icon);
	*m->icon = '\0';
	if (m->pic) {
		imlib_context_set_image(m->pic);
		h = imlib_image_get_height();
		x += imlib_image_get_width() + pad;
	}
	tw = width - pad - x;
	th = text(NULL, NULL, 1, m->title, 0, 0, tw) +
	     text(NULL, NULL, 0, m->text, 0, 0, tw);
	k = MAX(h, th);
	m->h = k + 2 * pad + (m->bar < 0 ? 0 : pad + barh + 2);
	if (d) {
		y = m->y + pad;
		XSetForeground(dpy, gc, c[BG].pixel);
		XFillRectangle(dpy, p, gc, 0, m->y, width, m->h);
		if (m->pic) {
			imlib_context_set_drawable(p);
			imlib_render_image_on_drawable(pad, y + (k - h) / 2);
		}
		y += (k - th) / 2;
		y += text(d, &c[FG], 1, m->title, x, y, tw);
		text(d, &c[FG], 0, m->text, x, y, tw);
		XSetForeground(dpy, gc, c[FG].pixel);
		XFillRectangles(dpy, p, gc, r, box(r, pad + 2,
			m->y + m->h - pad - barh - 2,
			(width - 2 * pad) * m->bar / 100 - 2, barh, barh / 2));
	}
}

/* all in one window, on the monitor with the pointer */
static void
draw(void)
{
	static XftColor c[3][2], sep;
	static GC gc;
	Visual *v = DefaultVisual(dpy, screen);
	Colormap map = DefaultColormap(dpy, screen);
	XRectangle r[1 + 2 * 10];
	XineramaScreenInfo *s;
	XftDraw *d;
	Pixmap p;
	Window w;
	int i, k, x = 0, y = 0, h = 0;
	unsigned int mask;

	if (!gc) {
		gc = XCreateGC(dpy, win, 0, NULL);
		for (i = 0; i < 6; i++)
			XftColorAllocName(dpy, v, map, colors[i / 2][i % 2],
				&c[i / 2][i % 2]);
		XftColorAllocName(dpy, v, map, between, &sep);
		imlib_context_set_display(dpy);
		imlib_context_set_visual(v);
		imlib_context_set_colormap(map);
		imlib_context_set_blend(1);
	}
	for (i = 0; i < n; i++) {
		card(&q[i], None, gc, NULL, NULL);
		q[i].y = h;
		h += q[i].h + line;
	}
	h -= line;
	p = XCreatePixmap(dpy, win, width, h, DefaultDepth(dpy, screen));
	d = XftDrawCreate(dpy, p, v, map);
	XSetForeground(dpy, gc, sep.pixel);
	XFillRectangle(dpy, p, gc, 0, 0, width, h);
	for (i = 0; i < n; i++)
		card(&q[i], p, gc, d, c[q[i].urgency]);
	XftDrawDestroy(d);
	XSetWindowBackgroundPixmap(dpy, win, p);
	XFreePixmap(dpy, p);

	XQueryPointer(dpy, root, &w, &w, &x, &y, &i, &i, &mask);
	if ((s = XineramaQueryScreens(dpy, &k))) {
		for (i = k - 1; i > 0; i--)
			if (x >= s[i].x_org && x < s[i].x_org + s[i].width &&
			    y >= s[i].y_org && y < s[i].y_org + s[i].height)
				break;
		x = s[i].x_org + s[i].width;
		y = s[i].y_org;
		XFree(s);
	} else {
		x = DisplayWidth(dpy, screen);
		y = 0;
	}
	XMoveResizeWindow(dpy, win, x - corner - width, y + corner, width, h);
	XShapeCombineRectangles(dpy, win, ShapeBounding, 0, 0, r,
		box(r, 0, 0, width, h, radius), ShapeSet, Unsorted);
	XClearWindow(dpy, win);
	XMapRaised(dpy, win);
}

/* i goes, and who waits for it hears whether it was clicked */
static void
done(int i, int clicked)
{
	if (q[i].from && clicked)
		XChangeProperty(dpy, q[i].from, prop, prop, 8, PropModeReplace,
			(unsigned char *)"", 1);
	else if (q[i].from)
		XDestroyWindow(dpy, q[i].from);
	if (q[i].pic) {
		imlib_context_set_image(q[i].pic);
		imlib_free_image();
	}
	memmove(&q[i], &q[i + 1], (--n - i) * sizeof(*q));
}

/* takes what the others appended, and says how many there were */
static int
receive(void)
{
	Msg *m;
	Atom type;
	unsigned char *p = NULL;
	unsigned long len = 0, left;
	int i, j, fmt;

	XGetWindowProperty(dpy, win, prop, 0, 1 << 24, True, prop, &type, &fmt,
		&len, &left, &p);
	len /= sizeof(*m);
	for (m = (Msg *)p, j = 0; j < (int)len; j++, m++) {
		for (i = 0; i < n; i++)
			if (m->id && m->id == q[i].id)
				done(i--, 0);
		if (n == LEN(q))
			done(n - 1, 0);
		for (i = n++; i && q[i - 1].urgency < m->urgency; i--)
			q[i] = q[i - 1];
		q[i] = *m;
		q[i].end = now() + m->ms;
	}
	if (p)
		XFree(p);
	return len;
}

/* what is over goes, but not while nobody is here, or the pointer is on it */
static int
expire(void)
{
	static XScreenSaverInfo s;
	Window w;
	int i, x, y, gone = 0;
	unsigned int mask;

	for (i = 0; i < n; i++) {
		if (!q[i].ms || q[i].end > now())
			continue;
		XScreenSaverQueryInfo(dpy, root, &s);
		XQueryPointer(dpy, win, &w, &w, &x, &x, &x, &y, &mask);
		if ((s.idle >= away && q[i].urgency > LOW) ||
		    (x >= 0 && x < width && y >= 0 &&
		    y < q[n - 1].y + q[n - 1].h)) {
			q[i].end = now() + q[i].ms;
		} else {
			done(i--, 0);
			gone = 1;
		}
	}
	return gone;
}

/* a window of those who wait may be gone */
static int
ignore(Display *d, XErrorEvent *e)
{
	return 0;
}

static void
serve(void)
{
	XSetWindowAttributes a = { .override_redirect = True,
		.event_mask = ButtonPressMask | PropertyChangeMask };
	struct pollfd fd;
	XEvent e;
	long long t;
	int i, new;

	if (!(dpy = XOpenDisplay(NULL)))
		exit(1);
	XSetErrorHandler(ignore);
	screen = DefaultScreen(dpy);
	root = RootWindow(dpy, screen);
	prop = XInternAtom(dpy, "_NOTIFY_SEND", False);
	/* a screen that goes takes its messages with it */
	XSelectInput(dpy, root, StructureNotifyMask);
	XGrabServer(dpy);
	if (XGetSelectionOwner(dpy, prop) == None) {
		win = XCreateWindow(dpy, root, 0, 0, 1, 1, 0, CopyFromParent,
			CopyFromParent, CopyFromParent,
			CWOverrideRedirect | CWEventMask, &a);
		XSetSelectionOwner(dpy, prop, win, CurrentTime);
	}
	XUngrabServer(dpy);
	XSync(dpy, False);
	write(0, "", 1);
	dup2(1, 0);
	if (!win)
		exit(0);

	fd.fd = ConnectionNumber(dpy);
	fd.events = POLLIN;
	poll(&fd, 1, 1000);     /* the message of who started this */
	for (;;) {
		for (new = 0; XPending(dpy); ) {
			XNextEvent(dpy, &e);
			new |= e.type == ConfigureNotify;
			/* the wheel is a button too */
			if (e.type != ButtonPress || e.xbutton.button > Button3)
				continue;
			new = 1;
			while (n && e.xbutton.button == Button3)
				done(0, 0);
			for (i = 0; i < n; i++)
				if (e.xbutton.y < q[i].y + q[i].h) {
					done(i, 1);
					break;
				}
		}
		new |= receive() | expire();
		if (!n) {
			/* one may come just as the last goes */
			XGrabServer(dpy);
			if (!(new = receive()))
				exit(0);
			XUngrabServer(dpy);
		}
		if (new)
			draw();
		for (t = INT_MAX, i = 0; i < n; i++)
			if (q[i].ms)
				t = MIN(t, MAX(q[i].end - now(), 0));
		if (!XPending(dpy))
			poll(&fd, 1, t);
	}
}

/* serves from the background, and holds on to nothing of who called */
static void
start(void)
{
	int p[2], pid, i;
	char c;

	if (pipe(p) < 0 || (pid = fork()) < 0)
		die(strerror(errno));
	if (!pid) {
		setsid();
		chdir("/");
		dup2(p[1], 0);
		for (i = sysconf(_SC_OPEN_MAX); --i; )
			close(i);
		open("/dev/null", O_RDWR);
		dup2(1, 2);
		serve();
	}
	close(p[1]);
	if (read(p[0], &c, 1) != 1)
		die("no display");
	close(p[0]);
}

int
main(int argc, char *argv[])
{
	static Msg m = { .urgency = NORMAL, .ms = -1, .bar = -1 };
	char *action = NULL;
	Window w;
	XEvent e;
	char ours[PATH_MAX];
	int c;

	while ((c = getopt(argc, argv, "A:h:i:r:t:u:")) != -1)
		switch (c) {
		case 'A':
			action = optarg;
			break;
		case 'h':
			sscanf(optarg, "int:value:%d", &m.bar);
			break;
		case 'i':
			snprintf(ours, sizeof(ours),
			         "/usr/lib/notify-send/%s.png", optarg);
			if (!realpath(ours, m.icon) &&
			    !realpath(optarg, m.icon))
				*m.icon = '\0';
			break;
		case 'r':
			m.id = atoi(optarg);
			break;
		case 't':
			m.ms = atoi(optarg);
			break;
		case 'u':
			m.urgency = *optarg == 'l' ? LOW :
			            *optarg == 'c' ? CRITICAL : NORMAL;
			break;
		default:
			usage();
		}
	argc -= optind;
	argv += optind;
	if (argc != 1 && argc != 2)
		usage();
	snprintf(m.title, sizeof(m.title), "%s", argv[0]);
	snprintf(m.text, sizeof(m.text), "%s", argc > 1 ? argv[1] : "");
	m.bar = MIN(m.bar, 100);
	if (m.ms < 0)
		m.ms = times[m.urgency];

	if (!(dpy = XOpenDisplay(NULL)))
		die("no display");
	prop = XInternAtom(dpy, "_NOTIFY_SEND", False);
	/* who shows cannot leave between the question and the message */
	while (XGrabServer(dpy), !(w = XGetSelectionOwner(dpy, prop))) {
		XUngrabServer(dpy);
		XSync(dpy, False);
		start();
	}
	if (action) {
		m.from = XCreateSimpleWindow(dpy, DefaultRootWindow(dpy),
			0, 0, 1, 1, 0, 0, 0);
		XSelectInput(dpy, m.from,
			PropertyChangeMask | StructureNotifyMask);
		XSelectInput(dpy, w, StructureNotifyMask);
	}
	XChangeProperty(dpy, w, prop, prop, 8, PropModeAppend,
		(unsigned char *)&m, sizeof(m));
	XUngrabServer(dpy);
	XSync(dpy, False);
	while (action) {
		XNextEvent(dpy, &e);
		if (e.type == PropertyNotify)
			puts(action);
		if (e.type == PropertyNotify || e.type == DestroyNotify)
			break;
	}
	return 0;
}
