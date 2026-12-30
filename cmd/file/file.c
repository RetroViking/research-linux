/* See LICENSE file for copyright and license details.
 *
 * v7's file: what kind each file is, by what it holds
 * its words, and how it tells one language from another, are v7's
 * run as mime, it says the MIME type alone, for scripts and mimeapps.list
 */
#define _GNU_SOURCE
#include <sys/stat.h>
#include <sys/sysmacros.h>

#include <ctype.h>
#include <elf.h>
#include <fcntl.h>
#include <limits.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define LEN(a)		(int)(sizeof(a) / sizeof((a)[0]))
#define AT(o, s, w, t)	{ o, sizeof(s) - 1, s, w, t }
#define ROFF		"roff, nroff, or eqn input text"

/* the first that holds: what begins as another does comes before it */
static const struct {
	int off, len;
	const char *sig, *word, *type;
} kinds[] = {
	AT(0, "\211PNG", "png picture", "image/png"),
	AT(0, "\377\330\377", "jpeg picture", "image/jpeg"),
	AT(0, "GIF8", "gif picture", "image/gif"),
	AT(8, "WEBP", "webp picture", "image/webp"),
	AT(0, "BM", "bmp picture", "image/bmp"),
	AT(0, "II*\0", "tiff picture", "image/tiff"),
	AT(0, "MM\0*", "tiff picture", "image/tiff"),
	AT(0, "P5\n", "pgm picture", "image/x-portable-anymap"),
	AT(0, "P6\n", "ppm picture", "image/x-portable-anymap"),
	AT(4, "ftypavif", "avif picture", "image/avif"),
	AT(4, "ftyphei", "heif picture", "image/heif"),
	AT(4, "ftypmif1", "heif picture", "image/heif"),
	AT(0, "AT&TFORM", "djvu document", "image/vnd.djvu"),

	AT(4, "ftypM4A", "m4a audio", "audio/x-m4a"),
	AT(4, "ftypM4B", "m4a audio", "audio/x-m4a"),
	AT(8, "WAVE", "wav audio", "audio/x-wav"),
	AT(8, "AIFF", "aiff audio", "audio/x-aiff"),
	AT(0, "fLaC", "flac audio", "audio/flac"),
	AT(0, "ID3", "mp3 audio", "audio/mpeg"),
	AT(0, "\377\373", "mp3 audio", "audio/mpeg"),
	AT(0, "\377\372", "mp3 audio", "audio/mpeg"),
	AT(0, "\377\363", "mp3 audio", "audio/mpeg"),
	AT(0, "\377\362", "mp3 audio", "audio/mpeg"),
	AT(0, "\377\361", "aac audio", "audio/aac"),
	AT(0, "\377\371", "aac audio", "audio/aac"),
	AT(0, "#!AMR", "amr audio", "audio/amr"),
	AT(28, "\200theora", "ogg video", "video/ogg"),
	AT(0, "OggS", "ogg audio", "audio/ogg"),

	AT(4, "ftypqt", "quicktime video", "video/quicktime"),
	AT(4, "moov", "quicktime video", "video/quicktime"),
	AT(4, "ftyp", "mp4 video", "video/mp4"),
	AT(0, "\032E\337\243", "matroska video", "video/x-matroska"),
	AT(8, "AVI ", "avi video", "video/x-msvideo"),
	AT(0, "0&\262u", "wmv video", "video/x-ms-asf"),
	AT(0, "FLV", "flv video", "video/x-flv"),
	AT(0, "\0\0\1\272", "mpeg video", "video/mpeg"),
	AT(0, "\0\0\1\263", "mpeg video", "video/mpeg"),

	AT(0, "%PDF-", "pdf document", "application/pdf"),
	AT(0, "%!", "postscript", "application/postscript"),
	AT(30, "mimetypeapplication/epub+zip", "epub document",
	    "application/epub+zip"),
	AT(0, "PK\3\4", "zip archive", "application/zip"),
	AT(0, "\320\317\021\340", "microsoft office document",
	    "application/msword"),
	AT(0, "Rar!", "rar archive", "application/x-rar"),
	AT(0, "7z\274\257", "7z archive", "application/x-7z-compressed"),
	AT(0, "\037\213", "gzip compressed", "application/gzip"),
	AT(0, "BZh", "bzip2 compressed", "application/x-bzip2"),
	AT(0, "\3757zXZ", "xz compressed", "application/x-xz"),
	AT(0, "(\265/\375", "zstd compressed", "application/zstd"),
	AT(257, "ustar", "tar archive", "application/x-tar"),
	AT(0, "!<arch>\n", "archive", "application/octet-stream"),

	AT(0, "#!/bin/sh", "commands text", "text/x-shellscript"),
	AT(0, ".\\\"", ROFF, "text/troff"),
	AT(0, "'\\\"", ROFF, "text/troff"),
};

/* Microsoft's documents are zip files too, known by a directory in them
 * a zero is the end of what comes before its name, or password/ is a word/
 */
static const char *docs[][3] = {
#define DOC	"application/vnd.openxmlformats-officedocument."
	{ "\0word/", "word document", DOC "wordprocessingml.document" },
	{ "\0xl/", "excel document", DOC "spreadsheetml.sheet" },
	{ "\0ppt/", "powerpoint document", DOC "presentationml.presentation" },
};

/* the words by which v7 knew a language; pre is what C's preprocessor reads */
static const char *c[] = {
	"int", "char", "float", "double", "struct", "extern", 0
};
static const char *pre[] = {
	"include", "define", "ifndef", "ifdef", "if", "pragma", 0
};
static const char *fort[] = {
	"function", "subroutine", "common", "dimension", "block", "integer",
	"real", "data", "double", 0
};
static const char *asc[] = { "sys", "mov", "tst", "clr", "jmp", 0 };
static const char *as[] = {
	"globl", "byte", "even", "text", "data", "bss", "comm", 0
};

static int mime;

static const char *
either(const char *word, const char *type)
{
	return mime ? type : word;
}

/* whether p begins with a word of the table */
static int
lookup(const char *p, const char *tab[])
{
	size_t n;

	for (p += strspn(p, " \t\n"); *tab; tab++) {
		n = strlen(*tab);
		if (!strncmp(p, *tab, n) && p[n] && strchr(" \n\t{/", p[n]))
			return 1;
	}
	return 0;
}

/* to one of set, or to the end if that is more than nl lines away */
static const char *
upto(const char *p, const char *set, int *nl)
{
	for (; *p && !strchr(set, *p); p++)
		if (*p == '\n' && !(*nl)--)
			return "";
	return p;
}

/* past blanks and comments */
static const char *
ccom(const char *p)
{
	for (;;) {
		p += strspn(p, " \t\n");
		if (strncmp(p, "/*", 2))
			return p;
		if (!(p = strstr(p + 2, "*/")))
			return "";
		p += 2;
	}
}

static const char *
language(const char *buf)
{
	const char *p;
	int nl;

	for (p = ccom(buf); *p == '#'; p = ccom(p)) {
		if (isalpha(p[1]) && lookup(p + 1, pre))
			return "c program text";
		p += strcspn(p, "\n");
	}
	/* a declaration, or else a function: its (, ) and { */
	for (;; p++) {
		p += strspn(p, " \t\n");
		if (lookup(p, c) && strpbrk(p, ";{"))
			return "c program text";
		nl = 7;
		p = upto(p, "(;", &nl);
		if (*p != ';')
			break;
	}
	if (*upto(upto(p, ")", &nl), "{", &nl))
		return "c program text";

	for (p = buf; *p == 'c' || *p == '#'; p += *p == '\n')
		p += strcspn(p, "\n");
	if (lookup(p, fort))
		return "fortran program text";

	for (p = buf; *p; p += strspn(p, " \t\n")) {
		if (lookup(p, asc) || (*p == '.' && lookup(p + 1, as)))
			return "assembler program text";
		/* a request has two letters, and .PHONY more */
		if (*p == '.' && p > buf && p[-1] == '\n' && isalpha(p[1]) &&
		    (isspace(p[2]) || (isalnum(p[2]) && !isalpha(p[3]))))
			return ROFF;
		/* a comment begins with / there, and a label ends in : */
		p += strcspn(p, *p == '/' ? "\n" : "\n:");
		p += *p == ':';
	}
	return 0;
}

/* by how often it has each letter */
static int
english(const char *p)
{
	int ct[128] = { 0 }, n, vow, freq, rare, badpun = 0, punct = 0;

	for (n = 0; *p; n++, p++) {
		if (!(*p & 0200))
			ct[*p | 040]++;
		if (strchr(".,)%;:?", *p)) {
			punct++;
			if (p[1] && p[1] != ' ' && p[1] != '\n')
				badpun++;
		}
	}
	if (n < 50 || badpun * 5 > punct)
		return 0;
	vow = ct['a'] + ct['e'] + ct['i'] + ct['o'] + ct['u'];
	freq = ct['e'] + ct['t'] + ct['a'] + ct['i'] + ct['o'] + ct['n'];
	rare = ct['v'] + ct['j'] + ct['k'] + ct['q'] + ct['x'] + ct['z'];
	if (2 * ct[';'] > ct['e'] || ct['>'] + ct['<'] + ct['/'] > ct['e'])
		return 0;
	return vow * 5 >= n - ct[' '] && freq >= 10 * rare;
}

static const char *
text(const char *buf, int mode)
{
	static char word[64];
	const char *s;
	int garbage;

	if (!strncmp(buf, "#!", 2))
		return "commands text";
	/* what is not UTF-8 */
	garbage = mbstowcs(0, buf, 0) == (size_t)-1;
	if ((s = language(buf))) {
		snprintf(word, sizeof(word), "%s%s", s,
		    garbage ? " with garbage" : "");
		return word;
	}
	if (garbage)
		return "data";
	if (mode & 0111)
		return "commands text";
	if (english(buf))
		return "English text";
	for (s = buf; *s; s++)
		if (*s & 0200)
			return "utf-8 text";
	return "ascii text";
}

/* strip takes the table of symbols away */
static const char *
executable(int fd, const char *buf)
{
	Elf64_Ehdr h;
	Elf64_Shdr s;
	int i;

	memcpy(&h, buf, sizeof(h));
	if (memcmp(h.e_ident, ELFMAG, SELFMAG))
		return 0;
	for (i = 0; h.e_ident[EI_CLASS] == ELFCLASS64 && i < h.e_shnum; i++)
		if (pread(fd, &s, sizeof(s), h.e_shoff + i * sizeof(s)) ==
		    sizeof(s) && s.sh_type == SHT_SYMTAB)
			return "executable not stripped";
	return "executable";
}

static const char *
kind(const char *name)
{
	static char buf[32768], special[64];
	struct stat st;
	const char *exec;
	char *b;
	int fd, i, j, n, plain;

	if (stat(name, &st) < 0)
		return "cannot stat";
	if (S_ISDIR(st.st_mode))
		return either("directory", "inode/directory");
	if (S_ISCHR(st.st_mode) || S_ISBLK(st.st_mode)) {
		snprintf(special, sizeof(special), "%s special (%d/%d)",
		    S_ISCHR(st.st_mode) ? "character" : "block",
		    major(st.st_rdev), minor(st.st_rdev));
		return either(special, "inode/special");
	}
	if (!S_ISREG(st.st_mode))
		return either(S_ISFIFO(st.st_mode) ? "fifo" : "socket",
		    "inode/special");
	if ((fd = open(name, O_RDONLY)) < 0)
		return "cannot open";
	memset(buf, 0, sizeof(buf));
	n = read(fd, buf, sizeof(buf) - 1);
	exec = executable(fd, buf);
	close(fd);
	if (n <= 0)
		return n ? "cannot read" : either("empty", "inode/x-empty");
	if (exec)
		return either(exec, "application/x-executable");

	/* text has no control characters but blanks, bells and escapes */
	for (i = 0; i < n; i++)
		if ((unsigned char)buf[i] < 7 || buf[i] == 127 ||
		    (buf[i] > 13 && buf[i] < 27))
			break;
	plain = i == n;
	for (i = 0; i < LEN(kinds); i++) {
		if (memcmp(buf + kinds[i].off, kinds[i].sig, kinds[i].len))
			continue;
		/* or a note that begins with BMW would be a picture */
		if (plain && !strchr("%!#.'", *kinds[i].sig))
			continue;
		if (!strcmp(kinds[i].word, "matroska video") &&
		    memmem(buf, n < 64 ? n : 64, "webm", 4))
			return either("webm video", "video/webm");
		if (!strcmp(kinds[i].word, "zip archive"))
			for (j = 0; j < LEN(docs); j++)
				if (memmem(buf, n, docs[j][0],
				    1 + strlen(docs[j][0] + 1)))
					return either(docs[j][1], docs[j][2]);
		return either(kinds[i].word, kinds[i].type);
	}
	if (*buf == 'd' && memmem(buf, n, "4:infod", 7))
		return either("torrent", "application/x-bittorrent");
	/* a film from television has a G each 188 bytes */
	if (*buf == 'G' && buf[188] == 'G' && buf[376] == 'G')
		return either("mpeg video", "video/mp2t");

	if (!plain)
		return either("data", "application/octet-stream");
	b = buf + strspn(buf, "\357\273\277 \t\r\n");
	if (*b == '.' && isalpha(b[1]) && isalpha(b[2]) && isspace(b[3]))
		return either(ROFF, "text/troff");
	if (*b == '{')
		return either("json text", "application/json");
	if (*b == '<') {
		if (strcasestr(b, "<html") || strcasestr(b, "<!doctype html"))
			return either("html text", "text/html");
		if (strstr(b, "<svg"))
			return either("svg picture", "image/svg+xml");
		if (!strncmp(b, "<?xml", 5))
			return either("xml text", "text/xml");
	}
	/* the last letter may be cut in the middle */
	if (n == sizeof(buf) - 1)
		while (n && buf[n - 1] & 0200)
			buf[--n] = 0;
	return either(text(buf, st.st_mode), "text/plain");
}

static void
say(const char *name)
{
	if (!mime)
		printf("%s:\t", name);
	puts(kind(name));
}

int
main(int argc, char *argv[])
{
	FILE *f;
	char name[PATH_MAX], *b;

	setlocale(LC_CTYPE, "C.UTF-8");
	b = strrchr(*argv, '/');
	mime = !strcmp(b ? b + 1 : *argv, "mime");
	if (argc == 3 && !strcmp(argv[1], "-f")) {
		if (!(f = fopen(argv[2], "r"))) {
			fprintf(stderr, "Can't open %s\n", argv[2]);
			return 2;
		}
		while (fgets(name, sizeof(name), f)) {
			name[strcspn(name, "\n")] = 0;
			say(name);
		}
		return 0;
	}
	while (*++argv)
		say(*argv);
	return 0;
}
