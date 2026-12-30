/* v7's, but not seeded by the time: two calls in a second would agree */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static char line[8192];

int
main(int argc, char *argv[])
{
	double n = 2;
	unsigned s;
	int e = 0;

	while (--argc)
		if (**++argv != '-')
			n = atof(*argv);
		else if ((*argv)[1] == 'e')
			e = 1;
	getentropy(&s, sizeof(s));
	srand(s);
	if (e)
		return rand() / (RAND_MAX + 1.) * n;
	while (fgets(line, sizeof(line), stdin))
		if (rand() / (RAND_MAX + 1.) * n < 1)
			fputs(line, stdout);
	return 0;
}
