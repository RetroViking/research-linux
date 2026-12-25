/* See LICENSE file for copyright and license details.
 *
 * asks btd, which plays on your headphones
 */
#include <sys/socket.h>
#include <sys/un.h>

#include <stdio.h>
#include <unistd.h>

int
main(int argc, char *argv[])
{
	struct sockaddr_un a = { AF_UNIX, BTSOCK };
	char b[4096], status = '2';
	ssize_t n;
	int s;

	if ((s = socket(AF_UNIX, SOCK_STREAM, 0)) < 0 ||
	    connect(s, (struct sockaddr *)&a, sizeof(a)) < 0) {
		perror("bt: " BTSOCK);
		return 1;
	}
	dprintf(s, "%s %s\n", argc > 1 ? argv[1] : "",
	        argc > 2 ? argv[2] : "");
	read(s, &status, 1);
	if (status == '1')
		fputs("bt: ", stderr);
	while ((n = read(s, b, sizeof(b))) > 0)
		write(status == '0' ? 1 : 2, b, n);
	if (status == '1')
		fputc('\n', stderr);
	if (status == '2')
		fputs("usage: bt [scan]\n"
		      "       bt pair|connect|disconnect|forget address\n",
		      stderr);
	return status - '0';
}
