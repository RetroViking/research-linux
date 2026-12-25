/* See LICENSE file for copyright and license details.
 *
 * the kernel starts a sound card muted: this opens what you hear, to the top,
 * and lets the plug of the headphones mute the speakers
 */
#include <sys/ioctl.h>

#include <fcntl.h>
#include <sound/asound.h>
#include <stdio.h>
#include <string.h>

/* not Mic and Beep, which would sound all the time */
static const char *names[] = {
	"Master Playback Volume", "Master Playback Switch",
	"Speaker Playback Volume", "Speaker Playback Switch",
	"Headphone Playback Volume", "Headphone Playback Switch",
	"Auto-Mute Mode",
};

int
main(int argc, char *argv[])
{
	struct snd_ctl_elem_info i;
	struct snd_ctl_elem_value v;
	unsigned int n, c;
	int fd;

	if (argc != 2 || (fd = open(argv[1], O_RDWR)) < 0) {
		fputs("usage: unmute /dev/snd/controlC0\n", stderr);
		return 1;
	}
	for (n = 0; n < sizeof(names) / sizeof(*names); n++) {
		memset(&i, 0, sizeof(i));
		memset(&v, 0, sizeof(v));
		i.id.iface = SNDRV_CTL_ELEM_IFACE_MIXER;
		strcpy((char *)i.id.name, names[n]);
		v.id = i.id;
		if (ioctl(fd, SNDRV_CTL_IOCTL_ELEM_INFO, &i) < 0)
			continue;               /* this card has none */
		for (c = 0; c < i.count; c++)
			if (i.type == SNDRV_CTL_ELEM_TYPE_ENUMERATED)
				v.value.enumerated.item[c] =
					i.value.enumerated.items - 1;
			else
				v.value.integer.value[c] = i.value.integer.max;
		if (ioctl(fd, SNDRV_CTL_IOCTL_ELEM_WRITE, &v) < 0)
			perror(names[n]);
	}
	return 0;
}
