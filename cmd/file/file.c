/* See LICENSE file for copyright and license details.
 *
 * v7's file, for the files of today: what kind each one is, by its first bytes,
 * as the MIME type that mimeapps.list and lf's settings go by
 */
#define _GNU_SOURCE
#include <sys/stat.h>
#include <ctype.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define LEN(a)		(sizeof (a) / sizeof *(a))
#define AT(o, s, t)	{ o, sizeof (s) - 1, s, t }

/* the first that holds: what begins as another does comes before it */
static const struct {
	int off, len;
	const char *sig, *type;
} kinds[] = {
	AT(0, "\211PNG", "image/png"),
	AT(0, "\377\330\377", "image/jpeg"),
	AT(0, "GIF8", "image/gif"),
	AT(8, "WEBP", "image/webp"),
	AT(0, "BM", "image/bmp"),
	AT(0, "II*\0", "image/tiff"),
	AT(0, "MM\0*", "image/tiff"),
	AT(0, "P5\n", "image/x-portable-anymap"),
	AT(0, "P6\n", "image/x-portable-anymap"),
	AT(4, "ftypavif", "image/avif"),
	AT(4, "ftyphei", "image/heif"),
	AT(4, "ftypmif1", "image/heif"),
	AT(0, "AT&TFORM", "image/vnd.djvu"),

	AT(4, "ftypM4A", "audio/x-m4a"),
	AT(4, "ftypM4B", "audio/x-m4a"),
	AT(8, "WAVE", "audio/x-wav"),
	AT(8, "AIFF", "audio/x-aiff"),
	AT(0, "fLaC", "audio/flac"),
	AT(0, "ID3", "audio/mpeg"),
	AT(0, "\377\373", "audio/mpeg"),
	AT(0, "\377\372", "audio/mpeg"),
	AT(0, "\377\363", "audio/mpeg"),
	AT(0, "\377\362", "audio/mpeg"),
	AT(0, "\377\361", "audio/aac"),
	AT(0, "\377\371", "audio/aac"),
	AT(0, "#!AMR", "audio/amr"),
	AT(28, "\200theora", "video/ogg"),
	AT(0, "OggS", "audio/ogg"),

	AT(4, "ftypqt", "video/quicktime"),
	AT(4, "moov", "video/quicktime"),
	AT(4, "ftyp", "video/mp4"),
	AT(0, "\032E\337\243", "video/x-matroska"),
	AT(8, "AVI ", "video/x-msvideo"),
	AT(0, "0&\262u", "video/x-ms-asf"),
	AT(0, "FLV", "video/x-flv"),
	AT(0, "\0\0\1\272", "video/mpeg"),
	AT(0, "\0\0\1\263", "video/mpeg"),

	AT(0, "%PDF-", "application/pdf"),
	AT(0, "%!", "application/postscript"),
	AT(30, "mimetypeapplication/epub+zip", "application/epub+zip"),
	AT(0, "PK\3\4", "application/zip"),
	AT(0, "\320\317\021\340", "application/msword"),
	AT(0, "Rar!", "application/x-rar"),
	AT(0, "7z\274\257", "application/x-7z-compressed"),
	AT(0, "\037\213", "application/gzip"),
	AT(0, "BZh", "application/x-bzip2"),
	AT(0, "\3757zXZ", "application/x-xz"),
	AT(0, "(\265/\375", "application/zstd"),
	AT(257, "ustar", "application/x-tar"),
	AT(0, "\177ELF", "application/x-executable"),

	AT(0, "#!/bin/sh", "text/x-shellscript"),
	AT(0, ".\\\"", "text/troff"),
	AT(0, "'\\\"", "text/troff"),
};

/* Microsoft's documents are zip files too, known by a directory in them */
static const char *docs[][2] = {
#define DOC	"application/vnd.openxmlformats-officedocument."
	{ "word/", DOC "wordprocessingml.document" },
	{ "xl/", DOC "spreadsheetml.sheet" },
	{ "ppt/", DOC "presentationml.presentation" },
};

static const char *
kind(const char *name)
{
	static char buf[32768];
	struct stat st;
	const char *type;
	char *b;
	int fd, i, n;

	if (stat(name, &st) < 0)
		return "cannot stat";
	if (S_ISDIR(st.st_mode))
		return "inode/directory";
	if (!S_ISREG(st.st_mode))
		return "inode/special";
	if ((fd = open(name, O_RDONLY)) < 0)
		return "cannot open";
	n = read(fd, buf, sizeof buf - 1);
	close(fd);
	if (n <= 0)
		return n ? "cannot read" : "inode/x-empty";
	buf[n] = 0;

	for (i = 0; i < LEN(kinds); i++)
		if (kinds[i].off + kinds[i].len <= n &&
		    !memcmp(buf + kinds[i].off, kinds[i].sig, kinds[i].len))
			break;
	if (i < LEN(kinds)) {
		type = kinds[i].type;
		if (!strcmp(type, "video/x-matroska") &&
		    memmem(buf, n < 64 ? n : 64, "webm", 4))
			return "video/webm";
		if (!strcmp(type, "application/zip"))
			for (i = 0; i < LEN(docs); i++)
				if (memmem(buf, n, docs[i][0],
				    strlen(docs[i][0])))
					return docs[i][1];
		return type;
	}
	if (*buf == 'd' && memmem(buf, n, "4:infod", 7))
		return "application/x-bittorrent";
	/* a film from television has a G each 188 bytes */
	if (n > 376 && *buf == 'G' && buf[188] == 'G' && buf[376] == 'G')
		return "video/mp2t";

	/* text has no control characters but blanks, bells and escapes */
	for (i = 0; i < n; i++)
		if ((unsigned char)buf[i] < 7 || buf[i] == 127 ||
		    (buf[i] > 13 && buf[i] < 27))
			return "application/octet-stream";
	b = buf + strspn(buf, "\357\273\277 \t\r\n");
	if (*b == '.' && isalpha(b[1]) && isalpha(b[2]) && isspace(b[3]))
		return "text/troff";
	if (*b == '{')
		return "application/json";
	if (*b != '<')
		return "text/plain";
	if (strcasestr(b, "<html") || strcasestr(b, "<!doctype html"))
		return "text/html";
	if (strstr(b, "<svg"))
		return "image/svg+xml";
	return strncmp(b, "<?xml", 5) ? "text/plain" : "text/xml";
}

int
main(int argc, char *argv[])
{
	while (*++argv)
		printf("%s:\t%s\n", *argv, kind(*argv));
	return 0;
}
