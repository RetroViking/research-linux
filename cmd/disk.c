/* See LICENSE file for copyright and license details.
 *
 * a disk that turns would put its heads away each few seconds, which wears them
 * out: this has it turn, heads out, until the power goes
 * and it says what the disk has counted of its own faults
 */
#include <sys/ioctl.h>

#include <fcntl.h>
#include <linux/fs.h>
#include <linux/hdreg.h>
#include <stdio.h>

/* by SMART's numbers: three of four disks that died at Backblaze had one */
static const struct {
	int id;
	const char *what;
} faults[] = {
	{ 5,	"sectors went bad, and others took their place" },
	{ 187,	"times it could not read" },
	{ 197,	"sectors cannot be read now" },
	{ 198,	"sectors could not be read as it tried all of them" },
};

int
main(int argc, char *argv[])
{
	/* ATA's command, a count, a feature, and the sectors that come back */
	unsigned char heads[] = {
		WIN_SETFEATURES, 254, SETFEATURES_EN_APM, 0
	};
	unsigned char rest[] = { WIN_SETIDLE1, 0, 0, 0 };
	unsigned char b[4 + 512] = { WIN_SMART, 0, SMART_READ_VALUES, 1 }, *a;
	unsigned short turns = 0;
	unsigned int i, n;
	int fd, bad = 0;

	if (argc != 2 || (fd = open(argv[1], O_RDONLY | O_NONBLOCK)) < 0) {
		fputs("usage: disk /dev/sda\n", stderr);
		return 2;
	}
	ioctl(fd, BLKROTATIONAL, &turns);
	if (turns) {
		ioctl(fd, HDIO_DRIVE_CMD, heads);
		ioctl(fd, HDIO_DRIVE_CMD, rest);
	}
	/* the bridge of a disk on USB may refuse all of them */
	if (ioctl(fd, HDIO_DRIVE_CMD, b) < 0)
		return 0;
	/* 30 entries of 12 bytes: a number, and its count from the sixth on */
	for (a = b + 4 + 2; a < b + 4 + 2 + 30 * 12; a += 12) {
		n = a[5] | a[6] << 8 | a[7] << 16 | (unsigned)a[8] << 24;
		for (i = 0; i < sizeof(faults) / sizeof(*faults); i++)
			if (n && a[0] == faults[i].id) {
				printf("%s: %u %s\n", argv[1], n,
					faults[i].what);
				bad = 1;
			}
	}
	if (bad)
		printf("%s: copy your files to another disk\n", argv[1]);
	return bad;
}
