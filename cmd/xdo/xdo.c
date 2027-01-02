/* See LICENSE file for copyright and license details. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include <X11/Xlibint.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>
#include <X11/extensions/xtestproto.h>

#define ROOT	DefaultRootWindow(dpy)

static Display *dpy;
static Window win;      /* that search found last */
static char **arg;

static void
die(char *s)
{
	fprintf(stderr, "xdo: %s\n", s);
	exit(1);
}

static char *
next(void)
{
	if (!*++arg)
		die("what then?");
	return *arg;
}

/* an option of the word */
static int
opt(char *s)
{
	return arg[1] && !strcmp(arg[1], s) && arg++;
}

static void
nap(double s)
{
	XFlush(dpy);
	nanosleep(&(struct timespec){ s, (s - (long)s) * 1e9 }, NULL);
}

/* as from a keyboard or a mouse, so that grabs hold too */
static void
fake(int type, int detail, int x, int y)
{
	static int op;
	int i;
	xXTestFakeInputReq *req;

	if (!op && !XQueryExtension(dpy, XTestExtensionName, &op, &i, &i))
		die("this X cannot");
	LockDisplay(dpy);
	GetReq(XTestFakeInput, req);
	memset((char *)req + 4, 0, sizeof(*req) - 4);
	req->reqType = op;
	req->xtReqType = X_XTestFakeInput;
	req->type = type;
	req->detail = detail;
	req->root = None;
	req->rootX = x;
	req->rootY = y;
	UnlockDisplay(dpy);
	nap(.01);
}

/* the keys that give k: one, or Shift before it; 0 if none does */
static int
keys(KeySym k, KeyCode *c)
{
	XKeyEvent e = { .display = dpy, .keycode = XKeysymToKeycode(dpy, k) };
	int n = 0;

	if (!e.keycode)
		return 0;
	if (XLookupKeysym(&e, 0) != k)
		c[n++] = XKeysymToKeycode(dpy, XK_Shift_L);
	c[n++] = e.keycode;
	return n;
}

/* down in this order, and up in the other */
static void
press(KeyCode *c, int n, int down, int up)
{
	int i;

	for (i = 0; down && i < n; i++)
		fake(KeyPress, c[i], 0, 0);
	while (up && n--)
		fake(KeyRelease, c[n], 0, 0);
}

/* as ctrl+shift+a */
static void
key(char *s, int down, int up)
{
	static struct { char *name; KeySym sym; } mod[] = {
		{ "alt", XK_Alt_L }, { "ctrl", XK_Control_L },
		{ "shift", XK_Shift_L }, { "super", XK_Super_L },
	};
	KeyCode c[16];
	KeySym k;
	int i, n = 0;

	for (s = strtok(strdup(s), "+"); s && n < 14; s = strtok(NULL, "+")) {
		k = XStringToKeysym(s);
		for (i = 0; i < 4; i++)
			if (!strcasecmp(s, mod[i].name))
				k = mod[i].sym;
		if (!(i = keys(k, c + n)))
			die(s);
		n += i;
	}
	press(c, n, down, up);
}

static void
type(char *s)
{
	KeyCode c[2];

	for (; *s; s++)
		press(c, keys(*s == '\n' ? XK_Return : *s, c), 1, 1);
}

/* each below w of this class that is to be seen, or all */
static void
search(Window w, char *class, int seen)
{
	Window r, *l = NULL;
	XClassHint h = { NULL, NULL };
	XWindowAttributes a;
	unsigned n = 0, i;

	if (XGetClassHint(dpy, w, &h) && h.res_class &&
	    !strcasecmp(h.res_class, class) &&
	    XGetWindowAttributes(dpy, w, &a) &&
	    (!seen || a.map_state == IsViewable))
		printf("%lu\n", win = w);
	XQueryTree(dpy, w, &r, &r, &l, &n);
	for (i = 0; i < n; i++)
		search(l[i], class, seen);
	XFree(l);
}

static int
pass(Display *d, XErrorEvent *e)
{
	return 0;
}

int
main(int argc, char *argv[])
{
	char *s, *w;
	int n, x, y, sync, seen, bad = 0;
	Window of;
	XTextProperty t;

	if (!(dpy = XOpenDisplay(NULL)))
		die("no display");
	/* a window can go while it is asked */
	XSetErrorHandler(pass);
	for (arg = argv; (w = *++arg); ) {
		sync = opt("--sync");
		if (!strcmp(w, "sleep")) {
			nap(atof(next()));
		} else if (!strcmp(w, "keydown")) {
			key(next(), 1, 0);
		} else if (!strcmp(w, "keyup")) {
			key(next(), 0, 1);
		} else if (!strcmp(w, "type")) {
			type(next());
		} else if (!strcmp(w, "mousedown")) {
			fake(ButtonPress, atoi(next()), 0, 0);
		} else if (!strcmp(w, "mouseup")) {
			fake(ButtonRelease, atoi(next()), 0, 0);
		} else if (!strcmp(w, "click")) {
			n = opt("--repeat") ? atoi(next()) : 1;
			for (x = atoi(next()); n > 0; n--) {
				fake(ButtonPress, x, 0, 0);
				fake(ButtonRelease, x, 0, 0);
			}
		} else if (!strcmp(w, "mousemove")) {
			of = opt("--window") ? strtoul(next(), NULL, 0) : None;
			x = atoi(next());
			y = atoi(next());
			if (of)
				XTranslateCoordinates(dpy, of, ROOT, x, y,
					&x, &y, &of);
			fake(MotionNotify, 0, x, y);
		} else if (!strcmp(w, "search")) {
			seen = opt("--onlyvisible");
			if (!opt("--class"))
				die("search --class");
			s = next();
			for (win = None; search(ROOT, s, seen), sync && !win; )
				nap(.03);
			bad = !win;
		} else if (!strcmp(w, "windowfocus")) {
			of = strtoul(next(), NULL, 0);
			XSetInputFocus(dpy, of, RevertToParent, CurrentTime);
		} else if (!strcmp(w, "windowsize")) {
			of = strtoul(next(), NULL, 0);
			x = atoi(next());
			XResizeWindow(dpy, of, x, atoi(next()));
			nap(sync ? .05 : 0);
		} else if (!strcmp(w, "getwindowname")) {
			/* in UTF-8, or the old one, which has Latin-1 alone */
			of = strtoul(next(), NULL, 0);
			if (XGetTextProperty(dpy, of, &t,
			        XInternAtom(dpy, "_NET_WM_NAME", 0)) ||
			    XGetWMName(dpy, of, &t))
				puts((char *)t.value);
		} else if (strcmp(w, "key")) {
			/* key a b c */
			key(w, 1, 1);
		}
	}
	XSync(dpy, False);
	return bad;
}
