/* what troff and tbl use of Plan 9's libraries, by stdio */
#include <assert.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define nil NULL
#define OREAD 0
#define OWRITE 1
#define USED(x)
#define exits(s) exit((s) != NULL)
#define fprint dprintf
#define snprint snprintf
#define sprint sprintf
#define seprint(p, e, ...) ((p) + snprintf(p, (e) - (p), __VA_ARGS__))

#define Binit(b, fd, mode) ((b)->f = (fd) ? stdout : stdin)
#define Bgetc(b) getc((b)->f)
#define Bprint(b, ...) fprintf((b)->f, __VA_ARGS__)
#define Bterm(b) fclose((b)->f)
#define Blinelen(b) (b)->len

typedef unsigned char uchar;
typedef uintptr_t uintptr;
typedef struct {
	FILE *f;
	char *line;
	size_t size;
	int len;
} Biobuf;

/* #9, in a name, is where Plan 9 is */
static inline char *
unsharp(char *s)
{
	return s;
}

static inline Biobuf *
Bopen(char *name, int mode)
{
	Biobuf *b = calloc(1, sizeof(*b));

	return b && (b->f = fopen(name, "r")) ? b : NULL;
}

static inline char *
Brdline(Biobuf *b, int end)
{
	b->len = getline(&b->line, &b->size, b->f);
	return b->len > 0 ? b->line : NULL;
}
