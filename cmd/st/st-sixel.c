/* See LICENSE for license details. */
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <Imlib2.h>

#define MAX(a, b)	((a) < (b) ? (b) : (a))
#define REGISTERS	1024

/*
 * A color in percent, as sixels have it, seven bits per channel; 0 if it is
 * transparent. Percents are 2.55 times coarser than the picture's colors, which
 * shows in gradients unless t, from 0 to 254, varies what gets rounded up.
 */
static uint32_t
percent(uint32_t c, int t)
{
	uint32_t a = c >> 24, p = a > 0;
	int i;

	for (i = 16; i >= 0; i -= 8)
		p = p << 7 | ((c >> i & 255) * a / 255 * 100 + t) / 255;
	return p;
}

/*
 * Whether the pixels 3 away from x, y in all eight directions, if any, have its
 * color: it is then in a flat area, not in a gentle gradient's run of a color.
 */
static int
flat(uint32_t *data, int w, int h, int x, int y)
{
	int i, j;

	for (i = x - 3; i <= x + 3; i += 3)
		for (j = y - 3; j <= y + 3; j += 3)
			if (i >= 0 && j >= 0 && i < w && j < h &&
			    data[j * w + i] != data[y * w + x])
				return 0;
	return 1;
}

/*
 * st-sixel file cols rows: print a picture as sixels, shrunk to fit the cells.
 *
 * Sixels come in bands six pixels high, drawn in passes from left to right. The
 * usual encoders choose 256 colors for the whole picture and draw one per pass.
 * But st draws with a color as soon as it is set, so a pass can change it at
 * any column, and six passes are enough for all the colors a band has.
 */
int
main(int argc, char *argv[])
{
	/* the number of each color's last definition, if any */
	static int def[1 << 22];
	struct winsize ws;
	uint32_t *data, *band, *p, c = 0, next;
	int w, h, maxw, maxh, top, x, y, i, left, bits;
	/* definitions, counted from here so that 0 is too long ago */
	int n = REGISTERS;

	if (argc != 4 || ioctl(open("/dev/tty", O_RDONLY), TIOCGWINSZ, &ws) < 0)
		return 1;
	imlib_context_set_image(imlib_load_image_immediately(argv[1]));
	if (!imlib_context_get_image())
		return 1;

	x = w = imlib_image_get_width();
	y = h = imlib_image_get_height();
	maxw = atoi(argv[2]) * (ws.ws_xpixel / ws.ws_col);
	maxh = atoi(argv[3]) * (ws.ws_ypixel / ws.ws_row);
	if (w > maxw)
		h = MAX(h * maxw / w, 1), w = maxw;
	if (h > maxh)
		w = MAX(w * maxh / h, 1), h = maxh;
	imlib_context_set_image(imlib_create_cropped_scaled_image(0, 0, x, y,
	                                                          w, h));
	data = imlib_image_get_data_for_reading_only();
	band = malloc(w * 6 * sizeof(*band));

	printf("\033Pq\"1;1;%d;%d", w, h);
	for (top = 0; top < h; top += 6, putchar('-')) {
		/*
		 * The band column by column, 0 where there is nothing (left) to
		 * draw. 63 and 109 (the quasi-random sequence R2) vary the
		 * rounding without a visible pattern. In flat areas that would
		 * only add grain, so their colors are rounded to the nearest.
		 */
		for (left = i = 0; i < w * 6; i++) {
			x = i / 6;
			y = top + i % 6;
			band[i] = y < h ? percent(data[y * w + x],
			                          flat(data, w, h, x, y) ? 127 :
			                          (x * 63 + y * 109) % 255) : 0;
			left += band[i] > 0;
		}
		for (; left; putchar('$'))
			for (p = band; p < band + w * 6; p += 6) {
				/* stay with the color if the column has it */
				for (next = i = 0; i < 6; i++)
					if (p[i] && (!next || p[i] == c))
						next = p[i];
				if (next && next != c) {
					c = next;
					/* still in its register */
					if (n - def[c] < REGISTERS) {
						printf("#%d",
						       def[c] % REGISTERS);
					} else {
						def[c] = ++n;
						printf("#%d;2;%d;%d;%d",
						       n % REGISTERS,
						       c >> 14 & 127,
						       c >> 7 & 127, c & 127);
					}
				}
				for (bits = i = 0; next && i < 6; i++)
					if (p[i] == c) {
						bits |= 1 << i;
						p[i] = 0;
						left--;
					}
				putchar('?' + bits);
			}
	}
	printf("\033\\");
	return 0;
}
