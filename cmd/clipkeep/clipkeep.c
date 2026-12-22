/* See LICENSE file for copyright and license details.
 *
 * keeps the clipboard's text once the program it was copied from exits:
 * read at each copy, served once the clipboard is let go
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

/* not fatal: who asked for the text may be gone, or a text may be over 16 MB,
 * more than a request holds, and isn't served */
static int
ignore(Display *d, XErrorEvent *e)
{
	return 0;
}

/* adds prop to text, or notes that it comes in parts
 * deleting prop asks for the next; returns prop's length, 0 after the last */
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

/* the answer to owner's XConvertSelection */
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

/* a new copy, to read, or none: its program let go or exited, so serve ours */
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
