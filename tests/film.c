/* film [-o directory] seconds command ...: runs it in a window of the real
 * screen that nobody sees, and prints for each time that it looks different
 * the milliseconds since the start, and how many of 100 points have changed
 * %w in the command is the number of the window, and the directory gets a
 * picture for each line, at half its size
 * stdin says what to press meanwhile, a line for each: key NAME, mousemove X Y,
 * mousedown BUTTON, mouseup BUTTON, sleep SECONDS */
#include <poll.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>

#include <X11/XKBlib.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/extensions/XShm.h>
#include <X11/extensions/Xcomposite.h>
#include <X11/extensions/Xdamage.h>

static Display *d;
static Window win;
static int w, h;

static double
now(void)
{
	struct timespec t;

	clock_gettime(CLOCK_MONOTONIC, &t);
	return t.tv_sec * 1e3 + t.tv_nsec / 1e6;
}

/* gives one line of stdin to the window that the program has made in ours, and
 * returns how long to wait after it */
static double
press(char *l)
{
	static int x, y;
	XEvent e = { .xkey = { .display = d, .same_screen = True,
		.root = DefaultRootWindow(d), .window = win } };
	Window r, *c = NULL;
	unsigned n = 0;
	KeySym k;
	char s[32];

	if (XQueryTree(d, win, &r, &r, &c, &n) && n)
		e.xkey.window = *c;
	XFree(c);
	/* a button lies where a key does */
	if (sscanf(l, "key %31s", s) == 1) {
		k = XStringToKeysym(s);
		e.type = KeyPress;
		e.xkey.keycode = XKeysymToKeycode(d, k);
		if (XkbKeycodeToKeysym(d, e.xkey.keycode, 0, 0) != k)
			e.xkey.state = ShiftMask;
	} else if (sscanf(l, "mousedown %u", &e.xbutton.button) == 1) {
		e.type = ButtonPress;
	} else if (sscanf(l, "mouseup %u", &e.xbutton.button) == 1) {
		e.type = ButtonRelease;
	} else if (sscanf(l, "mousemove %d %d", &x, &y) == 2) {
		e.type = MotionNotify;
	} else {
		return sscanf(l, "sleep %31s", s) == 1 ? 1e3 * atof(s) : 0;
	}
	e.xkey.x = x;
	e.xkey.y = y;
	XSendEvent(d, e.xkey.window, False, NoEventMask, &e);
	if (e.type == KeyPress) {
		e.type = KeyRelease;
		XSendEvent(d, e.xkey.window, False, NoEventMask, &e);
	}
	return 0;
}

static void
save(char *dir, double t, unsigned char *p)
{
	char name[256];
	FILE *f;
	int x, y;

	snprintf(name, sizeof(name), "%s/%05.0f.ppm", dir, t);
	if (!(f = fopen(name, "w"))) {
		perror(name);
		exit(1);
	}
	fprintf(f, "P6 %d %d 255\n", w / 2, h / 2);
	for (y = 0; y < h / 2; y++)
		for (x = 0; x < w / 2; x++)
			fwrite((char []){ p[8 * (y * w + x) + 2],
				p[8 * (y * w + x) + 1], p[8 * (y * w + x)] },
				3, 1, f);
	fclose(f);
}

/* the program's window can be gone */
static int
pass(Display *dpy, XErrorEvent *e)
{
	return 0;
}

int
main(int argc, char *argv[])
{
	XSetWindowAttributes a = { .override_redirect = True,
		.background_pixel = 0x400040 };
	XShmSegmentInfo shm = { 0 };
	XImage *im;
	XEvent e;
	Pixmap pix;
	Damage dam;
	double start, end, wake = 0;
	char *dir = NULL, *s, line[256];
	unsigned char *p, *old;
	int ev, i, n, new = 0;
	pid_t pid;

	if (argc > 2 && !strcmp(argv[1], "-o")) {
		dir = argv[2];
		argc -= 2;
		argv += 2;
	}
	if (argc < 3 || !(d = XOpenDisplay(NULL)) ||
	    !XDamageQueryExtension(d, &ev, &i)) {
		fputs("film [-o directory] seconds command ...\n", stderr);
		return 1;
	}
	XSetErrorHandler(pass);
	w = DisplayWidth(d, DefaultScreen(d));
	h = DisplayHeight(d, DefaultScreen(d));

	/* dwm leaves such a window alone, and it lies far outside */
	win = XCreateWindow(d, DefaultRootWindow(d), -3 * w, 0, w, h, 0,
		CopyFromParent, InputOutput, CopyFromParent,
		CWOverrideRedirect | CWBackPixel, &a);
	XCompositeRedirectWindow(d, win, CompositeRedirectAutomatic);
	XMapWindow(d, win);
	XSync(d, False);
	pix = XCompositeNameWindowPixmap(d, win);
	dam = XDamageCreate(d, win, XDamageReportNonEmpty);

	im = XShmCreateImage(d, DefaultVisual(d, DefaultScreen(d)),
		DefaultDepth(d, DefaultScreen(d)), ZPixmap, NULL, &shm, w, h);
	shm.shmid = shmget(IPC_PRIVATE, 4 * w * h, IPC_CREAT | 0600);
	p = shmat(shm.shmid, NULL, 0);
	shm.shmaddr = im->data = (char *)p;
	XShmAttach(d, &shm);
	XSync(d, False);
	shmctl(shm.shmid, IPC_RMID, NULL);
	XShmGetImage(d, pix, im, 0, 0, AllPlanes);
	old = malloc(4 * w * h);
	memcpy(old, p, 4 * w * h);

	if (!(pid = fork())) {
		for (i = 2; i < argc; i++) {
			if (!(s = strstr(argv[i], "%w")))
				continue;
			snprintf(line, sizeof(line), "%.*s%lu%s",
				(int)(s - argv[i]), argv[i], win, s + 2);
			argv[i] = strdup(line);
		}
		freopen("/dev/null", "r", stdin);
		execvp(argv[2], argv + 2);
		perror(argv[2]);
		_exit(127);
	}

	start = now();
	end = start + 1e3 * atof(argv[1]);
	while (now() < end) {
		if (now() >= wake && fgets(line, sizeof(line), stdin))
			wake = now() + press(line);
		for (; XPending(d); new |= e.type == ev + XDamageNotify)
			XNextEvent(d, &e);
		if (!new) {
			poll(&(struct pollfd){ ConnectionNumber(d), POLLIN },
				1, 1);
			continue;
		}
		new = 0;
		XDamageSubtract(d, dam, None, None);
		XShmGetImage(d, pix, im, 0, 0, AllPlanes);
		/* mpv dithers: 1 of 255 more or less is no change */
		for (i = n = 0; i < 4 * w * h; i += 4)
			n += abs(p[i] - old[i]) > 1 ||
				abs(p[i + 1] - old[i + 1]) > 1 ||
				abs(p[i + 2] - old[i + 2]) > 1;
		if (!n)
			continue;
		printf("%.0f %.1f\n", now() - start, 1e2 * n / w / h);
		if (dir)
			save(dir, now() - start, p);
		memcpy(old, p, 4 * w * h);
	}
	kill(pid, SIGTERM);
	waitpid(pid, NULL, 0);
	return 0;
}
