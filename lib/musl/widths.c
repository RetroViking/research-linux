/*
 * widths 0, widths 2: the characters of that width, for musl's wcwidth
 * an index by the high bits, then each block of 256 characters that differs
 */
#define _XOPEN_SOURCE 700
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

int
main(int argc, char *argv[])
{
	/* the index is as long as 16 blocks, so they start at 16, up to 255 */
	static unsigned char t[240][32], b[32];
	int c, i, n = 0;

	/* or every width is wrong */
	if (!setlocale(LC_CTYPE, "en_US.UTF-8"))
		return 1;
	for (i = 0; i < 512; i++) {
		memset(b, 0, sizeof(b));
		for (c = 0; c < 256; c++) {
			if (wcwidth(i * 256 + c) == atoi(argv[1]))
				b[c / 8] |= 1 << c % 8;
		}
		for (c = 0; c < n && memcmp(t[c], b, sizeof(b)); c++)
			;
		if (c == n)
			memcpy(t[n++], b, sizeof(b));
		printf("%d,\n", 16 + c);
	}
	for (i = 0; i < n * 32; i++)
		printf("%d,\n", t[i / 32][i % 32]);
	return 0;
}
