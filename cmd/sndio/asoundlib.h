/*
 * what sndio asks of ALSA's library, by the kernel's own calls:
 * hw:card,device as it is, and nothing in between
 */
#include <sys/ioctl.h>

#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <sound/asound.h>

#define RANGE(h, v) \
	((h)->intervals[(v) - SNDRV_PCM_HW_PARAM_FIRST_INTERVAL])
#define KINDS(h, v) \
	((h)->masks[(v) - SNDRV_PCM_HW_PARAM_FIRST_MASK].bits)

#define ACCESS		SNDRV_PCM_HW_PARAM_ACCESS
#define FORMAT		SNDRV_PCM_HW_PARAM_FORMAT
#define CHANNELS	SNDRV_PCM_HW_PARAM_CHANNELS
#define RATE		SNDRV_PCM_HW_PARAM_RATE
#define BLOCK		SNDRV_PCM_HW_PARAM_PERIOD_SIZE
#define BLOCKS		SNDRV_PCM_HW_PARAM_PERIODS
#define BUFFER		SNDRV_PCM_HW_PARAM_BUFFER_SIZE

typedef FILE snd_output_t;
typedef struct snd_pcm_hw_params snd_pcm_hw_params_t;
typedef struct snd_pcm_sw_params snd_pcm_sw_params_t;

typedef struct {
	struct snd_pcm_sw_params sw;
	unsigned int size, block;	/* the buffer, 0 until it has one */
	int fd;
	int events;			/* POLLOUT to play, POLLIN to record */
} snd_pcm_t;

static int
ask(int fd, unsigned long what, void *arg)
{
	return ioctl(fd, what, arg) < 0 ? -errno : 0;
}

static int
snd_pcm_open(snd_pcm_t **pcm, const char *name, int stream, int mode)
{
	char path[64];
	int card, dev = 0, err;
	snd_pcm_t *p;

	if (sscanf(name, "hw:%d,%d", &card, &dev) < 1)
		return -ENODEV;
	snprintf(path, sizeof(path), "/dev/snd/pcmC%dD%d%c", card, dev,
	    "pc"[stream]);
	if (!(p = calloc(1, sizeof(*p))))
		return -ENOMEM;
	if ((p->fd = open(path, O_RDWR | O_NONBLOCK | O_CLOEXEC)) < 0) {
		err = -errno;
		free(p);
		return err;
	}
	p->events = stream == SNDRV_PCM_STREAM_PLAYBACK ? POLLOUT : POLLIN;
	*pcm = p;
	return 0;
}

static int
snd_pcm_close(snd_pcm_t *p)
{
	close(p->fd);
	free(p);
	return 0;
}

static int
snd_pcm_hw_free(snd_pcm_t *p)
{
	if (!p->size)
		return 0;
	p->size = 0;
	return ask(p->fd, SNDRV_PCM_IOCTL_HW_FREE, 0);
}

/* all that the card can do */
static int
snd_pcm_hw_params_any(snd_pcm_t *p, snd_pcm_hw_params_t *h)
{
	int v;

	memset(h, 0, sizeof(*h));
	memset(h->masks, 0xff, sizeof(h->masks));
	for (v = SNDRV_PCM_HW_PARAM_FIRST_INTERVAL;
	    v <= SNDRV_PCM_HW_PARAM_LAST_INTERVAL; v++)
		RANGE(h, v).max = UINT_MAX;
	h->rmask = ~0U;
	return ask(p->fd, SNDRV_PCM_IOCTL_HW_REFINE, h);
}

/*
 * h becomes q, where v is another, as far as the card can do it,
 * or stays as it was
 */
static int
refine(snd_pcm_t *p, snd_pcm_hw_params_t *h, snd_pcm_hw_params_t *q, int v)
{
	int err;

	q->rmask = 1 << v;
	if ((err = ask(p->fd, SNDRV_PCM_IOCTL_HW_REFINE, q)) == 0)
		*h = *q;
	return err;
}

/* of the kinds of v only n */
static int
only(snd_pcm_t *p, snd_pcm_hw_params_t *h, int v, unsigned int n)
{
	snd_pcm_hw_params_t q = *h;
	unsigned int bit = KINDS(h, v)[n / 32] & 1U << n % 32;

	memset(KINDS(&q, v), 0, sizeof(KINDS(&q, v)));
	KINDS(&q, v)[n / 32] = bit;
	return refine(p, h, &q, v);
}

static int
within(snd_pcm_t *p, snd_pcm_hw_params_t *h, int v, unsigned int min,
    unsigned int max)
{
	snd_pcm_hw_params_t q = *h;
	struct snd_interval *i = &RANGE(&q, v);

	if (min > i->min) {
		i->min = min;
		i->openmin = 0;
	}
	if (max < i->max) {
		i->max = max;
		i->openmax = 0;
	}
	return i->min > i->max ? -EINVAL : refine(p, h, &q, v);
}

/* the v nearest to *n that the card has, and of two the larger */
static int
near(snd_pcm_t *p, snd_pcm_hw_params_t *h, int v, unsigned int *n)
{
	snd_pcm_hw_params_t lo = *h, hi = *h;
	int below = within(p, &lo, v, 0, *n) == 0;
	int above = within(p, &hi, v, *n, UINT_MAX) == 0;

	if (above && !(below &&
	    *n - RANGE(&lo, v).max < RANGE(&hi, v).min - *n))
		*n = RANGE(&hi, v).min;
	else if (below)
		*n = RANGE(&lo, v).max;
	return within(p, h, v, *n, *n);
}

static int
whole(snd_pcm_t *p, snd_pcm_hw_params_t *h, int v)
{
	snd_pcm_hw_params_t q = *h;

	RANGE(&q, v).integer = 1;
	return refine(p, h, &q, v);
}

static int
snd_pcm_hw_params_test_format(snd_pcm_t *p, snd_pcm_hw_params_t *h, int n)
{
	snd_pcm_hw_params_t q = *h;

	return only(p, &q, FORMAT, n);
}

static int
test(snd_pcm_t *p, snd_pcm_hw_params_t *h, int v, unsigned int n)
{
	snd_pcm_hw_params_t q = *h;

	return within(p, &q, v, n, n);
}

static int
snd_pcm_hw_params_set_period_size_near(snd_pcm_t *p, snd_pcm_hw_params_t *h,
    snd_pcm_uframes_t *size, int *dir)
{
	unsigned int n = *size;
	int err = near(p, h, BLOCK, &n);

	*size = n;
	return err;
}

static int
snd_pcm_hw_params(snd_pcm_t *p, snd_pcm_hw_params_t *h)
{
	int err;

	if ((err = ask(p->fd, SNDRV_PCM_IOCTL_HW_PARAMS, h)) < 0)
		return err;
	p->size = RANGE(h, BUFFER).min;
	p->block = RANGE(h, BLOCK).min;
	p->sw.period_step = 1;
	return ask(p->fd, SNDRV_PCM_IOCTL_PREPARE, 0);
}

/* the kernel says at which count its two pointers begin again */
static int
snd_pcm_sw_params(snd_pcm_t *p, snd_pcm_sw_params_t *s)
{
	int err = ask(p->fd, SNDRV_PCM_IOCTL_SW_PARAMS, s);

	p->sw = *s;
	return err;
}

static snd_pcm_sframes_t
transfer(snd_pcm_t *p, unsigned long what, const void *buf, size_t n)
{
	struct snd_xferi x = { .buf = (void *)buf, .frames = n };
	int err = ask(p->fd, what, &x);

	return err < 0 ? err : x.result;
}

/* both are only read */
static int
pointers(snd_pcm_t *p, struct snd_pcm_sync_ptr *s)
{
	memset(s, 0, sizeof(*s));
	s->flags = SNDRV_PCM_SYNC_PTR_APPL | SNDRV_PCM_SYNC_PTR_AVAIL_MIN;
	return ask(p->fd, SNDRV_PCM_IOCTL_SYNC_PTR, s);
}

static snd_pcm_state_t
snd_pcm_state(snd_pcm_t *p)
{
	struct snd_pcm_sync_ptr s;

	return pointers(p, &s) < 0 ?
	    SNDRV_PCM_STATE_DISCONNECTED : s.s.status.state;
}

/* the room to write, or what there is to read */
static snd_pcm_sframes_t
snd_pcm_avail_update(snd_pcm_t *p)
{
	struct snd_pcm_sync_ptr s;
	snd_pcm_sframes_t n, end = p->sw.boundary;
	int err;

	if ((err = pointers(p, &s)) < 0)
		return err;
	if (s.s.status.state == SNDRV_PCM_STATE_XRUN)
		return -EPIPE;
	n = s.s.status.hw_ptr - s.c.control.appl_ptr;
	if (p->events == POLLOUT)
		n += p->size;
	return n < 0 ? n + end : n >= end ? n - end : n;
}

static int
snd_pcm_poll_descriptors(snd_pcm_t *p, struct pollfd *pfd, unsigned int n)
{
	pfd->fd = p->fd;
	pfd->events = p->events;
	return 1;
}

static ssize_t
snd_pcm_format_size(int f, size_t n)
{
	switch (f) {
	case SNDRV_PCM_FORMAT_S8:
	case SNDRV_PCM_FORMAT_U8:
		return n;
	case SNDRV_PCM_FORMAT_S16_LE:
	case SNDRV_PCM_FORMAT_S16_BE:
	case SNDRV_PCM_FORMAT_U16_LE:
	case SNDRV_PCM_FORMAT_U16_BE:
		return 2 * n;
	default:
		return 4 * n;
	}
}

#define snd_pcm_hw_params_alloca(h)	(*(h) = alloca(sizeof(**(h))))
#define snd_pcm_sw_params_alloca(s)	(*(s) = alloca(sizeof(**(s))))

#define snd_pcm_start(p)	ask((p)->fd, SNDRV_PCM_IOCTL_START, 0)
#define snd_pcm_drop(p)		ask((p)->fd, SNDRV_PCM_IOCTL_DROP, 0)
#define snd_pcm_prepare(p)	ask((p)->fd, SNDRV_PCM_IOCTL_PREPARE, 0)
#define snd_pcm_unlink(p)	ask((p)->fd, SNDRV_PCM_IOCTL_UNLINK, 0)
#define snd_pcm_link(p, q) \
	ask((p)->fd, SNDRV_PCM_IOCTL_LINK, (void *)(long)(q)->fd)
#define snd_pcm_readi(p, buf, n) \
	transfer(p, SNDRV_PCM_IOCTL_READI_FRAMES, buf, n)
#define snd_pcm_writei(p, buf, n) \
	transfer(p, SNDRV_PCM_IOCTL_WRITEI_FRAMES, buf, n)
#define snd_pcm_poll_descriptors_revents(p, pfd, n, r) \
	(*(r) = (pfd)->revents, 0)

#define snd_pcm_hw_params_set_access(p, h, n)		only(p, h, ACCESS, n)
#define snd_pcm_hw_params_set_format(p, h, n)		only(p, h, FORMAT, n)
#define snd_pcm_hw_params_test_rate(p, h, n, d)		test(p, h, RATE, n)
#define snd_pcm_hw_params_test_channels(p, h, n)	test(p, h, CHANNELS, n)
#define snd_pcm_hw_params_set_rate_near(p, h, n, d)	near(p, h, RATE, n)
#define snd_pcm_hw_params_set_channels_near(p, h, n)	near(p, h, CHANNELS, n)
#define snd_pcm_hw_params_set_periods_near(p, h, n, d)	near(p, h, BLOCKS, n)
#define snd_pcm_hw_params_set_periods_integer(p, h)	whole(p, h, BLOCKS)
#define snd_pcm_hw_params_set_period_size_integer(p, h)	whole(p, h, BLOCK)
#define snd_pcm_hw_params_set_periods_min(p, h, n, d) \
	within(p, h, BLOCKS, *(n), UINT_MAX)

#define snd_pcm_sw_params_current(p, s)			(*(s) = (p)->sw, 0)
#define snd_pcm_sw_params_set_start_threshold(p, s, n) \
	((s)->start_threshold = (n), 0)
#define snd_pcm_sw_params_set_stop_threshold(p, s, n) \
	((s)->stop_threshold = (n), 0)
/* as ALSA's has it, or poll would wake for each frame that has room */
#define snd_pcm_sw_params_set_avail_min(p, s, n) \
	((s)->avail_min = (p)->block, 0)

/* it never changes the rate, and poll wakes at each block without its timer */
#define snd_pcm_hw_params_set_rate_resample(p, h, n)	0
#define snd_pcm_sw_params_set_period_event(p, s, n)	0

#define snd_strerror(err)			strerror(-(err))
#define snd_output_stdio_attach(o, f, c)	(*(o) = (f), 0)
#define snd_pcm_dump(p, o)
#define SNDRV_PCM_NONBLOCK			0
