/* v7's; the file is the 8th Edition's */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static char line[8192], bline[8192];

int
main(int argc, char *argv[])
{
	char *name = argc > 1 ? argv[1] : "/usr/games/lib/fortunes";
	FILE *f = fopen(name, "r");
	unsigned s;
	double p;

	getentropy(&s, sizeof(s));
	srand(s);
	/* the pth line takes the place of the one before, once in p times */
	for (p = 1; f && fgets(line, sizeof(line), f); p++)
		if (rand() < (RAND_MAX + 1.) / p)
			strcpy(bline, line);
	if (!f || ferror(f)) {
		perror(name);
		return 1;
	}
	fputs(bline, stdout);
	return 0;
}
