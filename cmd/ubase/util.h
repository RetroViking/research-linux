/* See LICENSE file for copyright and license details. */
#include <sys/types.h>

#define UTMP	"/etc/utmp"

extern char *argv0;

/* by 20h: use main(int argc, char *argv[]) */
#define ARGBEGIN	for (argv0 = *argv, argv++, argc--;\
					argv[0] && argv[0][0] == '-'\
					&& argv[0][1];\
					argc--, argv++) {\
				char argc_;\
				char **argv_;\
				int brk_;\
				if (argv[0][1] == '-' && argv[0][2] == '\0') {\
					argv++;\
					argc--;\
					break;\
				}\
				for (brk_ = 0, argv[0]++, argv_ = argv;\
						argv[0][0] && !brk_;\
						argv[0]++) {\
					if (argv_ != argv)\
						break;\
					argc_ = argv[0][0];\
					switch (argc_)

#define ARGEND			}\
			}

#define ARGC()		argc_

#define EARGF(x)	((argv[0][1] == '\0' && argv[1] == NULL)?\
				((x), (char *)0) :\
				(brk_ = 1, (argv[0][1] != '\0')?\
					(&argv[0][1]) :\
					(argc--, argv++, argv[0])))

struct proc {
	int pid, ppid, sid, tty;
	unsigned flags;
	unsigned long utime, stime;
	long priority, nice, rss;
	unsigned long long start;
	char state, name[64];
	char *cmd;	/* empty if it has none, as the kernel's own */
};

struct passwd;
struct stat;

void eprintf(const char *, ...);
void weprintf(const char *, ...);
char *estrdup(const char *);
long estrtol(const char *, int);
struct passwd *epwnam(const char *);
void password(const struct passwd *);
void become(const struct passwd *);
int readproc(const char *, struct proc *);
int uids(int, uid_t *, uid_t *);
char *mountof(const struct stat *, char **);
