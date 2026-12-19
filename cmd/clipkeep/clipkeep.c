/* See LICENSE file for copyright and license details.
 *
 * clipkeep keeps the clipboard's text once the program it was copied from
 * exits, where X would lose it: it reads the text of each copy while that
 * program runs, and serves it itself once the program lets the clipboard go.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <X11/Xatom.h>
#include <X11/Xlib.h>
#include <X11/extensions/Xfixes.h>

static Display *dpy;
static Window win;
static Atom clip, utf8, targets, incr, prop;
static unsigned char *text;
static unsigned long len;
static int parts; /* a large text, coming in parts (INCR) */

/* X's errors aren't fatal: a program that asked for the text may have exited
 * before it's answered, and a text of over 16 MB is more than one request
 * can hold, so it isn't served */
static int
ignore(Display *d, XErrorEvent *e)
{
	return 0;
}

/* adds the text in prop to text, or notes that it comes in parts; deleting
 * prop asks for the next part. Returns prop's length: 0 ends the parts */
static unsigned long
take(void)
{
	Atom type;
	unsigned char *p, *t;
	unsigned long n, left;
	int fmt;

	if (XGetWindowProperty(dpy, win, prop, 0, 0x1fffffff, True,
	                       AnyPropertyType, &type, &fmt, &n, &left,
	                       &p) != Success)
		return 0;
	if (type == incr)
		parts = 1;
	else if (type == utf8 && n && (t = realloc(text, len + n))) {
		memcpy(t + len, p, n);
		text = t;
		len += n;
	}
	XFree(p);
	return n;
}

/* the text of the latest copy, which XConvertSelection asked for */
static void
keep(XSelectionEvent *e)
{
	free(text);
	text = NULL;
	len = parts = 0;
	if (e->property != None)
		take();
}

static void
serve(XSelectionRequestEvent *r)
{
	XSelectionEvent e;
	Atom t[2];

	e.type = SelectionNotify;
	e.requestor = r->requestor;
	e.selection = r->selection;
	e.target = r->target;
	e.property = r->property;
	e.time = r->time;
	t[0] = targets;
	t[1] = utf8;
	if (r->target == targets)
		XChangeProperty(dpy, r->requestor, r->property, XA_ATOM, 32,
		                PropModeReplace, (unsigned char *)t, 2);
	else if (r->target == utf8 && text)
		XChangeProperty(dpy, r->requestor, r->property, utf8, 8,
		                PropModeReplace, text, len);
	else
		e.property = None;
	XSendEvent(dpy, r->requestor, False, 0, (XEvent *)&e);
}

/* a copy, read while its program runs; else the clipboard was let go, or its
 * program exited, and its text is served from here */
static void
owner(XFixesSelectionNotifyEvent *e)
{
	if (e->owner == win)
		return;
	if (e->subtype == XFixesSetSelectionOwnerNotify && e->owner != None)
		XConvertSelection(dpy, clip, utf8, prop, win,
		                  e->selection_timestamp);
	else if (text && !parts)
		XSetSelectionOwner(dpy, clip, win, CurrentTime);
}

int
main(void)
{
	XEvent ev;
	int fixes, err;

	if (!(dpy = XOpenDisplay(NULL)) ||
	    !XFixesQueryExtension(dpy, &fixes, &err)) {
		fputs("clipkeep: cannot open display\n", stderr);
		return 1;
	}
	XSetErrorHandler(ignore);
	win = XCreateSimpleWindow(dpy, DefaultRootWindow(dpy),
	                          0, 0, 1, 1, 0, 0, 0);
	clip = XInternAtom(dpy, "CLIPBOARD", False);
	utf8 = XInternAtom(dpy, "UTF8_STRING", False);
	targets = XInternAtom(dpy, "TARGETS", False);
	incr = XInternAtom(dpy, "INCR", False);
	prop = XInternAtom(dpy, "CLIPKEEP", False);
	XFixesSelectSelectionInput(dpy, win, clip,
	                           XFixesSetSelectionOwnerNotifyMask |
	                           XFixesSelectionWindowDestroyNotifyMask |
	                           XFixesSelectionClientCloseNotifyMask);
	XSelectInput(dpy, win, PropertyChangeMask);
	for (;;) {
		XNextEvent(dpy, &ev);
		if (ev.type == SelectionNotify)
			keep(&ev.xselection);
		else if (ev.type == SelectionRequest)
			serve(&ev.xselectionrequest);
		else if (ev.type == fixes + XFixesSelectionNotify)
			owner((XFixesSelectionNotifyEvent *)&ev);
		else if (ev.type == PropertyNotify && parts &&
		         ev.xproperty.state == PropertyNewValue && !take())
			parts = 0;
	}
}
