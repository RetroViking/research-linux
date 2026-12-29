# 03: the bloat tour

**First, see if there is anything to do.** Count the files, as below, and compare with the number in the last line of `log`. If it has not grown, and what `makeall` has named as `new:` since then is explained, say so and stop. That takes ten minutes. On 2026-12-29 it had not grown since the visit of the day before: 2,682 then, and 2,668 that morning.

**Then weigh what a change costs to prove.** The fifth visit took a day, and more than five hours of it were builds: the compiler four times, and 78 packages once more. If what you found takes more than an hour to prove, tell the user first how long, and what it would save, and let them choose. Gather all the changes before the first long build, so that there is one round of them, and not four.

Please walk the directory tree (bin, dev, etc... till everything is covered) and check for anything that the system doesn't use. v7's system was so coherent its hier(7) listed not only directories, but also libraries and other files! (Try doing that with Arch's 44.000 file-vomit from '/lib'...)

Ours lists them too. Run `./hier` first, as `makeall` does: it prints each file that hier(7) leaves out, and each name in it that is no longer there. For each such file, either say in hier(7) what it's for, or delete it.

Count files, and not megabytes: the goal is that a person can see a directory whole with `ls`, without scrolling, so 28 small files are 28 times as bad as one large one. These say how many there are, which packages have the most, and what `ls` shows. On 2026-12-29 it was 2,668 files in the morning, and 2,005 in the evening, and 259 names in man1, 186 in /bin, 165 in /usr/include, 47 in /etc, 36 in /lib and 23 in /usr/lib, where one screen has 36:

```
cat /usr/src/*/files /usr/src/*/*/files | sort -u | while read f; do test -d "$f" -a ! -h "$f" || echo; done | wc -l
wc -l /usr/src/*/files /usr/src/*/*/files | sort -n | tail -20
for d in /bin /etc /lib /usr/include /usr/lib /usr/man/man1; do echo `ls $d | wc -l` $d; done
```

Megabytes count for nothing: the disk has a terabyte. Three visits counted them, and so passed by 28 small files that one large one could hold.

Ask three things of each file, and of what is used too, as every file here is used by something:

1. What wants it, in the end? Can that go, or do without it?
2. Has it one user alone? Then it goes into that user, with its headers, its `.pc`, its page and its recipe: recipe(5) says how.
3. Is it a piece of something? Then the pieces become one, if only programs look inside, as v7's `libc.a` held 153. What a person reads or edits stays as files: pages, settings, lessons. And what nobody needs goes, and is not packed: do not hide files only to make the count look good.

The cost is no answer. "The same bytes under fewer names" was Claude's reason against joining libxcb, until v7 was asked, and fewer names is the gain. And when a rule turns out right, list at once all that it fits: the rest of X fitted the same rule on the same day, and it took two days, and the user, to see it.

Before a part goes, try what others ask of the programs that used it, and not only what these do alone. When the bus of D-Bus went, on 2026-12-25, Firefox was tried with sound, films and messages, and was well. But a second Firefox could no longer give it an address, so each key and script that opens a page was dead, and it was the user who saw it, three days later.

Before any search, ask the disk what nobody has read in a month. It keeps when each file was last read, to within a day, and v7's find asked for it in the same way. A search through the files reads them all, and empties the answer. The visit of 2026-12-27 read nearly all of them, so it says nothing before 2027-01-27.

```
find /bin /etc /lib /usr/include /usr/lib /usr/man -type f -atime +30
```

## v7, booted in SIMH

```
$ ls -al dev
total 4
drwxr-xr-x 2 root      304 Dec 31 19:03 .
drwxr-xr-x 8 root      288 Dec 31 19:02 ..
crw--w--w- 1 dmr     0,  0 Dec 31 19:29 console
crw-r--r-- 1 bin     8,  1 Jan 10 15:40 kmem
-rw-rw-r-- 1 bin       775 Jan 10 15:26 makefile
crw-r--r-- 1 bin     8,  0 Jan 10 15:39 mem
brw-rw-rw- 1 root    3,  0 Dec 31 19:03 mt0
crw-rw-rw- 1 root   12,128 Dec 31 19:03 nrmt0
crw-rw-rw- 1 bin     8,  2 Dec 31 19:05 null
crw-rw-rw- 1 root   12,  0 Dec 31 19:03 rmt0
brw-r--r-- 1 root    6,  0 Dec 31 19:07 rp0
brw-r--r-- 1 root    6,  7 Dec 31 19:06 rp3
crw-r--r-- 1 root   14,  0 Dec 31 19:02 rrp0
crw-r--r-- 1 root   14,  7 Dec 31 19:02 rrp3
brw-r--r-- 1 root    6,  1 Dec 31 19:02 swap
crw-rw-rw- 1 bin    17,  0 Jan 10 15:40 tty


$ ls -al etc
total 94
drwxr-xr-x 2 root      336 Dec 31 19:28 .
drwxr-xr-x 8 root      288 Dec 31 19:02 ..
-rwxrwxr-x 1 bin      1102 May  5 05:06 accton
-rwxrwxr-x 1 bin      6064 May  5 05:19 cron
-rw-rw-rw- 1 bin         0 Jan 10 15:21 ddate
-rwxrwxr-x 1 bin      5350 May  5 05:27 dmesg
-rwxrwxr-x 1 bin      1458 May  5 05:36 getty
-rw-r--r-- 1 root       49 Jan 10 15:26 group
-rwxrwxr-x 1 bin      2482 May 16 15:19 init
-rwxrwxr-x 1 bin      8484 May  5 05:47 mkfs
-rwxrwxr-x 1 bin      3642 May  5 05:48 mknod
-rwxrwxr-x 1 bin      3976 May  5 05:48 mount
-rw-r--r-- 1 root       64 Dec 31 19:28 mtab
-rw-r--r-- 1 root      141 Jan 15 01:24 passwd
-rw-rw-r-- 1 bin       366 May 14 18:00 rc
-rw-rw-r-- 1 bin       266 Jan 24 12:32 ttys
-rwxrwxr-x 1 bin      3794 May  5 06:15 umount
-rwxrwxr-x 1 bin       634 May  5 06:16 update
-rw-r--r-- 1 bin        40 Dec 31 19:28 utmp
-rwxrw-r-- 1 root     4520 May  5 06:18 wall
$


$ ls -al lib
total 607
drwxrwxr-x 2 bin       336 Jan 22 19:58 .
drwxr-xr-x 8 root      288 Dec 31 19:02 ..
-rwxrwxr-t 1 bin      5112 May  5 06:26 as2
-rwxrwxr-t 1 bin     23924 May  7 02:49 c0
-rwxrwxr-t 1 bin     35282 May 16 04:03 c1
-rwxrwxr-t 1 bin     11632 May  7 02:50 c2
-rwxrwxr-x 1 bin     14298 May  5 06:47 cpp
-rw-rw-r-- 1 bin       200 Jan 22 20:49 crt0.o
-rwxrwxr-x 1 bin     82454 May  5 07:11 f77pass1
-rw-rw-r-- 1 bin       236 Jan 22 20:49 fcrt0.o
-rw-rw-r-- 1 bin       592 Jan 22 20:49 fmcrt0.o
-rw-rw-r-- 1 bin     72388 May 16 15:56 libc.a
-rw-rw-r-- 1 bin      2508 May  5 07:20 libln.a
-rw-rw-r-- 1 bin     20082 May  5 03:28 libm.a
-rw-rw-r-- 1 bin      5052 Jan 22 20:08 libplot.a
-rw-rw-r-- 1 bin      7602 Jan 22 20:08 libt300.a
-rw-rw-r-- 1 bin      8090 Jan 22 20:08 libt300s.a
-rw-rw-r-- 1 bin      8464 Jan 22 20:08 libt4014.a
-rw-rw-r-- 1 bin      7642 Jan 22 20:08 libt450.a
-rw-rw-r-- 1 bin       556 Jan 22 20:49 mcrt0.o
$


$ ls -al /
total 130
drwxr-xr-x 8 root      288 Dec 31 19:02 .
drwxr-xr-x 8 root      288 Dec 31 19:02 ..
drwxrwxr-x 2 bin      2496 Dec 31 19:10 bin
-rwxrwxr-x 1 bin      6900 May 16 01:33 boot
drwxr-xr-x 2 root      304 Dec 31 19:03 dev
drwxr-xr-x 2 root      336 Dec 31 19:28 etc
drwxrwxr-x 2 bin       336 Jan 22 19:58 lib
drwxrwxrwx 2 bin       304 Dec 31 19:18 tmp
-rwxrwxr-x 1 sys     52850 Jun  8 16:56 unix
drwxr-xr-x15 bin       304 May 17 01:02 usr
$

$ ps -alx
 F S UID   PID  PPID CPU PRI NICE  ADDR  SZ  WCHAN TTY TIME CMD
 3 S   0     0     0 213   0   20  2235   2   4262 ?   4:36 swapper
 1 S   0     1     0   0  30   20  2316   8  46060 ?   0:00 /etc/init
 1 S   7    16     1   0  30   20  4035  11  46114 co  0:00 -sh
 1 R   7    34    16   4  50   20  4553  20        co  0:00 ps -alx
 1 S   0    12     1   0  40   20  2606   5 140000 ?   0:00 /etc/update
 1 S   1    15     1   0  40   20  3571  10 140000 ?   0:00 /etc/cron
$
```

## `/lib`

The README's goal of years: `ls /lib` on one screen, and fewer shared libraries, until most names end in `.a` and `.o`. `./libs` says where it stands. On 2026-12-27 it had 135 names, 80 of them shared libraries. Two days later it is one screen, 36 names, 22 of them shared.

What is left, and why:

- mesa's five (libGL, libEGL, libGLESv2, libgbm, libgallium) could be one. But its makers link them out of some eighty archives, so a link of our own would follow each release by hand, and Firefox opens three of them by name.
- libgcc_s has a script beside it, for the few functions that only gcc's archive has: `g++ -shared` names no archive.
- libXft is an archive, as it ties two subjects: in libX11 it would load the fonts for `xprop` too.

What joining taught:

- A library can be opened by its name as a program runs, which no `readelf` shows. libX11 opened libXcursor, for the theme of the pointers, libva-drm libva-x11, and Firefox libXss. Without them all start, and say nothing. A search for the names in every file finds these, but not a name that is put together as the program runs, as Qt does with libXcursor. So run each program with a `dlopen` of your own before it (LD_PRELOAD), which writes down what is asked for.
- Compare the names of the functions, all the old ones together with the one new library, before any program is built with it: `nm -D --defined-only`. Two of one name are a clash, and `ld` says so only if both are strong. Look at what is new there, too: an archive hides nothing, so LibreSSL showed 1,227 inner names, as `bn_add`, and a program's own function of that name would have been called in its place.
- A new name for the file, if the old one still has users: libtls, and not libssl, holds LibreSSL. For some minutes `curl` would otherwise have had two copies of libcrypto, one in each library, and it is what fetches the cure.
- `gone`, in /usr/src, keeps the old libraries until nothing links them. A build that has the name of a piece in its own makefile (imlib2, and the Qt in ScanTailor) finds the old file as long as it is there, so only once they are gone does it show.
- A library that finds its own parts by their names (`dlsym`) opens itself by its name, and not the program (`dlopen(NULL)`): else a program that opens the library as it runs finds none of them. Python's ctypes showed it, with Imlib2 (2026-12-29).
- A bundle of many packages is built and tried in a root of its own, a copy of the system: see "What found the most, the fourth time".

## What found the most, the first time (2026-12-22)

/bin, /dev, /etc, /lib, /usr/include and /usr/man had been through a tour before the tests began.

- /usr/lib, which that tour left: each package's data is named by the program that reads it, so one search of /bin, /etc, /lib and /usr/lib for every suspect's name at once (GNU's grep -raoF -f, a minute or two) says which nothing reads.
- Compare what a recipe says it leaves out with what is on the disk: OnlyOffice's said "without other languages' translations", and 446 files of them were there.
- Look at what's missing as well: ip had pages for tunnels this kernel can't make, and none for ip address.
- A shared library with one user is shared by nobody: 29 of 153, on 2026-12-24, before 18 went into their users. `./libs` names them, and recipe(5) says which of them stay. One that is also loaded by name (libva, libnotify) has more users than it shows.
- A program is tried without its suspects on a virtual screen, before and after, with the files moved aside, not deleted. And the check is made to fail once: fontconfig's copies all read the live settings, through FONTCONFIG_PATH, and so agreed.

## What found the most, the second time (2026-12-24)

- What comes already built, which the first tour's searches left out: GIMP did as much with 317 MB as with 670, until it went whole, the same day. Three looks found it: the tables for debuggers in each program (`readelf -SW`), the libraries that no program's NEEDED names, and those there twice, by their soname and by their full version.
- What runs, by the memory it holds (VmRSS, in /proc/*/status): rclone held 68 MB, more than X, to show one directory to a television. films does it now.
- A reason that has lapsed: rclone was here for cloud drives, whose settings had not changed in 11 months. `ls -lt ~/local/etc ~/local/var/state` and the shell's history say when a program was last used.
- `fdupes -r` on /bin, /lib and /usr/lib: git was there three times.
- What a recipe leaves out, again: PipeWire's deleted the program for AVB, and kept its plugins; libnl's deleted four libraries, and kept their 97 headers. And each .pc file, whose library should be there: ask `pkg-config --libs-only-l` of each, and look in /lib for .so and .a.
- A copy of what the system has: 24 of libmupdf's 45 MB were a font for Chinese, Japanese and Korean, with its faces in the same order as the one in /usr/lib/font.
- A trial without the suspects must fail once, to prove that it is without them. setxkbmap passed on a copy without its lists, as it falls back on the installed files, which had them; once these were gone too, no key changed the layout, for some minutes.
- What has not been built since something left may not build any more: xkeyboard-config wanted Perl, days after Perl had gone. gcc wanted `bzip2`, in a script of its makers' that fetches its libraries, a day after a search of the sources had found nobody (2026-12-29). A package without a `time` file has never been built by this makeall.
- An old program can differ from itself: GIMP's pixels change in the last bit when the computer is busy, as babl picks its conversions by timing them. Run the old one twice first, or the new one gets the blame.

## What found the most, the third time (2026-12-27)

- What something that left had left behind. `git log --diff-filter=D --name-only --format= -- '*/build'` names the packages that went: what did each want that nobody else does? 76 of ALSA's 78 files named the outputs of 58 cards for PipeWire, and sndio opens a card by its number; a variable was for the fontconfig that ScanTailor brought.
- What something that left had taken with it. The last visit deleted a program of GLib's as nothing ran it, and for three days GTK could not have been built. So before a tool goes, look for its name in every `meson.build` and `configure`, and in the variables of the `.pc` files, which name tools by their path.
- The kernel, which is a program like the others, and the largest that is built here. Each line of `sys/config` needs a reason, and 180 of 389 had none. Try it in a directory of its own (`make KBUILD_OUTPUT=... olddefconfig`), and compare the two whole `.config`: options go along with those you name, as debugfs, which `netdiag` reads, hung on one for statistics. And look for each interface by its name in the programs first: Firefox and Claude Code read `/proc/pressure`. What Arch has built in (`=y` in the `config.x86_64` of its package `linux`) is no module, so `fit` never sees it, and cannot give it back to another computer. Then start the new kernel in QEMU: [README.md](README.md#our-system-booted-without-a-reboot) says how.
- What the kernel keeps for itself. `dmesg` said it at each boot: 64 MB for cards that reach only 4 GB, where 1.1 were in use at the most (`swiotlb`, in debugfs).
- The inside of the largest files, by `nm --size-sort` on a build that is not stripped yet: mesa held the counters of 29 GPUs, for one.
- What only a build reads. Five packages, and 15 lines of `makeall` for their sake, served two recipes, which fetch those things themselves now.
- The packages with the most files, and what each does here: npm's 1,650 did one thing, for which its archive can be fetched each time. Meson's 254 are one file now, compiled, which starts in a third of the time.
- Headers that no source here reaches, 946 of 3,338: a script followed each `#include` of 92,000 files, in the order of their inodes, in six minutes. The kernel's 262 went, by subject (firewalls, TV cards) and not one by one, and each of its headers that stays was compiled alone. By subject was too much: an installed header, libnl's, asked for a firewall's, so `wpa_supplicant` could not be built any more, which showed by chance the same day. Search /usr/include too, and build again what a deletion could touch.
- What a program loads and never calls. GNU's `ld` wrote down each library that a makefile named, used or not: 38 programs and libraries had one for nothing, `ar` flex's, and a PDP-11 without a screen libpng. `readelf -dW --dyn-syms` gives what each program needs, and the names that it lacks; a needed library that defines none of those is loaded in vain. Ours writes down only what is used, since that day, as v7's did with an archive, so a new one can come only with what is built elsewhere.
- What is awake and serves nobody: `active_duration` beside `connected_duration`, in /sys/bus/usb/devices/*/power. The webcam and the fingerprint reader, without a driver, kept the USB bus awake. The processor uses 1.28 W with them awake or asleep, by its own meter, so what is saved is in themselves, and only the battery's `power_now` could show it.
- Three traps. A rule for an event passes by hand, on a device that has been there for hours, and fails at the event itself, when the kernel has not yet given the device its driver. Make the event: `echo 1 >/sys/bus/usb/devices/usb1/1-0:1.0/usb1-port6/disable`, and then 0. Firefox draws a few symbols in a font that it picks by chance, so one run with and one without prove nothing: eight of each do. And a program can go around a copy: X took the installed keyboard files, whatever `-xkbdir` said, and passed without the letters. Mount the copy over the real place, where nobody can: `doas unshare -m sh -c '/etc/mount -o bind copy place && exec doas -u you ...'`.

## What found the most, the fourth time (2026-12-28)

One measure, the number of files, and one more question: must it be a file of its own?

- **Who wants each library.** A script listed, for each file that a package installs, the packages that link it (`readelf -d`) and those whose `deps` name it. Of 157 packages 38 had one user alone, as libexif, and 17 were pieces of something, as fribidi. All 55 are recipes no more. Their headers and `.pc` files were half of what went: nobody had asked for those, only for the program behind them.
- **What each source includes**, for all headers at once: 104,000 files, sorted by inode, in four minutes, and then the closure, by the headers' own `#include`. Of the kernel's 711 a source here can reach 273, and of C++'s 507 the standard ones reach 374.
- **What lies on the disk twice.** The kernel's headers were in its build directory too, so `/usr/include/linux` and five more are links to there, as BSD had one. That took 14 lines out of a recipe, and a patch out of another, where a list of those to delete had been wrong once already.
- **A rule in the place of files.** `ld` knows that musl has libm and seven more inside its libc, so eight empty archives went.
- **What comes built, and asks for a piece by its name.** Firefox had a link for each. Its recipe changes the names in its files instead, some 190 bytes, by the table in which an ELF file lists what it needs.
- **What a group is called, and what is in it.** Eighty of git's pages were to go as its plumbing, and git(1) counts 70 there. The rule had named what stays, by four words of git's own list, and so it took all else, as `git-init-db`, another name for `git-init`. So the user was asked twice. Name what goes, and read the list before you ask. And 31 layouts of the keyboard, `us` among them, name files of Sun's inside, which only their variants for Sun's keyboards ask for: each of the 1,352 variants was compiled with those files and without.
- **A root of its own.** 48 packages were built in a copy of the system, a directory where `makeall` runs under `chroot`, with the real `/usr/src/obj`: so the live system was the old one, for every comparison, until all had passed. Some twenty faults stayed there. The worst said nothing: ncurses, static now, had `-static` in its `.pc`, for which Python left out `curses`; and a part that a recipe gets by `git clone` stayed in `src`, where `git clean -f` leaves a repository alone, so that the next update would not have begun.
- **What even the copy could not show**: Firefox's recipe took a library's name from `/lib`, where the real system still had the old link too. That name was one letter longer than its place in the file, so all behind it moved, and Firefox did not start. `ldd` had passed it. So a recipe that changes a program starts it before it is installed, as this one does now, and `/lib` holds the old names until the end of a run. And `sndiod`, which ran on, could not open the card any more once ALSA's file was gone, as ALSA opens its own library again by its name: `./boot` said so. The old file, put back into `/lib` and named in `gone`, helps until the next run deletes it.
- Traps. A tag looked up from a server that does not answer is empty, and GitLab then gives the development. An unquoted pattern in a recipe's `rm` is expanded in /usr/src: `t[dehwx]*` met `tests`. A `version` file that is touched makes everything that holds a copy of the package be built again: musl's, 40 packages. A new assembler makes the store of objects forget all, even if its answers are the same, byte for byte. A file that takes the name of a directory is moved into it by `makeall`, not into its place: so give it another name, as vis's lexers.lua has, or delete the directory first, by `-r`.

## What found the most, the fifth time (2026-12-29)

The rules were all there. What was left was to ask, for each, what else it fits.

- **A header that only one other asks for is a piece of that one.** gcc's recipe had learnt it the day before, for the processor's instructions, and nobody had asked who else was so: musl's `bits/`, which keeps the processors apart, where there is one here; C++'s own `bits/`; `lzma/`, `fribidi/` and `harfbuzz/`, whose makers forbid to ask for a part. `pieces`, in cmake, joins them, and `./headers` finds the next ones. No build was needed to prove it: the preprocessor gives the same text and the same macros for each header that is left, in C and in C++98 to C++26, 1,417 questions in three minutes. It found one fault, a name in quotes, which means the file beside, and is another once the piece has moved. It could not find the second: where a header asked 17 times for another, the text went in 17 times, and `hb.h` grew from 1.5 KB to 3.4 MB, the same to the preprocessor, and slower for each build. So look at the sizes too. And to put it in only at the first request would have been worse: `functional` asks for `mofunc_impl.h` six times on purpose, with other macros each time. What is asked for once is a piece, and nothing else.
- **What the compiler never reads.** `cc -E -v - </dev/null` prints where it looks, and in which order: gcc's own `stdarg.h` and ten more stood behind musl's.
- **What one program alone opens.** A path is a string in the program: search all of them for each directory of /usr/lib. The keyboards were 180 files for xkbcomp, the pointers 63 for libXcursor, ALSA's settings 658 lines by which sndio learnt what `hw:0` is, and Imlib2 kept five loaders in a directory. Each program was changed in some twenty lines, so that a file of one's own still comes first. vis needed no change: Lua's `package.preload` lets one file hold twelve.
- **What seventy files say.** Each library had a `.pc` file, or several, for where it is, which version, and what it needs: here the answers are always /lib, the newest, and what the library names itself. So a script says it for all, with a table of the names that are a part of another. In the copy, the 31 packages whose builds ask such things asked both, it and pkgconf, side by side: 2,500 questions, and each answer that differed was written down. So the first table was seen to say yes to `libavif`, as it had `libav*` for FFmpeg's, and to say nothing to ScanTailor, whose helpers want `xcbproto_version` of libxcb. And pkgconf had been wrong too: see the first trap.
- **Which tool no build calls.** In the copy, each name of /usr/lib/build was a script that wrote itself down, and ran the real tool. After fifty builds nobody had called `c99`, `egrep` or `md5sum`. Without them gcc's configure went on, with another answer, as an old helper of it calls `egrep`, and zstd's makefile warned that it has no `md5sum`: so only `c99` went. A search of the sources had not shown them, and a log of what was called says nothing of the builds still to come. Take the tool away in the copy, build all, and search the logs for `not found`. In the same way `cc` wrote down which headers the preprocessor had read, by one line of `sed` more. 83 of the libraries' were never among them, and no source names them: X's, for parts of it that ended long ago, FreeType's inner ones, FFmpeg's for Windows, Apple and Android, and those of GLES. A search of the sources had missed most, as mupdf brings a FreeType of its own, and asks for that; `./headers` knows it now. And GTK's cairo, which only its recipe fetches, asked for one that seemed free.
- **What a program opens, and not only what it misses**: `strace -f -z -e trace=file`, with the strace that `./vain` gets. Nine of Firefox's files were never opened, or only for a picture that dwm does not show.
- Traps:
  - What a visit joins can tell others that it is gone. When the pictures became one library, libwebp's `.pc` file still named `libsharpyuv.pc`, which the recipe deleted: so pkgconf said that there is no WebP, Imlib2's configure left out its loader, and for a day no WebP picture opened. makeall had said so, in one line among hundreds: `imlib2: gone: /lib/imlib2/loaders/webp.so`. Read each `gone:`, and tell a configure what you need by its name, `--with-webp`: then it stops.
  - What a recipe deletes, the program can still ask for. The first new gcc could link nothing: it wanted the script `libgcc_s_asneeded.so`, which `rm` had taken, as the option against it had gone to the outer configure, and not to gcc's own. Now the recipe asks the new compiler before it is installed, as the X server's makes a keyboard first, and Python's imports each module.
  - makeall moves a new file into an old directory of the same name. What was a directory, and is a file now, needs another path, as /usr/lib/xkb.
  - Of a new clone, `configure` may look older than its `configure.ac` by a millisecond, and make then calls autoconf: bash did not build in the copy of the system, and might not have on a new computer.
  - What runs on still asks for the old files: sndiod for ALSA's settings, each time it opens the card, and X for the keyboards, when one is plugged in. So those two stay until the next start, whose check (`~/local/var/state/boot`) takes them away.
  - A path that moves can be in other programs too, as the keyboards' is in ScanTailor. Hide the old one from the program alone, by a mount in `unshare -m`, and see if it does as before.
  - A claim in this file can be old in a day. Read what it says of a part before you leave the part alone.

## Weighed, and left as they are

Counted in files. Raise one again only if its reason no longer holds:

- C++'s headers and musl's: each is one that the standard names, or that is asked for more than once.
- The libraries' headers: each is one that a build here reads, or a source names. Some are pieces of one other, as `va/va_dec_vp9.h`, but a program may ask for them by name one day.
- cmus's three plugins, in /usr/lib/cmus: they have the same six names inside, so to have them in the program would take a patch of all of them.
- Firefox's gmp-clearkey: some sites play films by it, which need no key of Google's.
- mesa's libraries (5), and libdril_dri.so in /lib/dri, X's second way to OpenGL, if glamor fails: see "`/lib`" above.
- git's helpers (15, in /usr/lib/git-core): shell that git itself runs, and links to one program.
- NotoSansCJK-Bold: Firefox takes it for bold Chinese, Japanese and Korean. Libertinus Math: it alone has the letters of formulas, and without it Firefox draws boxes for them.
- GNU's grep and sed, in /usr/lib/build: builds, and our recipes, use what POSIX's have not, as `sed -i`. bc is the kernel's and yours.
- nasm: FFmpeg's recipe and mpv's both want it. egrep and md5sum, in /usr/lib/build: gcc's configure and zstd's makefile call them.
- In the kernel: PROC_CHILDREN, though only checkpoint/restore had turned it on, as Claude Code reads those files; low-energy Bluetooth, as nobody else runs it without; the IOMMU, as Intel's interrupt remapping comes with it; and what `fit` cannot add for another computer, as Arch has it built in and not as a module: I2C touchpads, PCIe hotplug, Bluetooth on a serial line, and USB 1 on AMD (OHCI; UHCI ended before UEFI came).
- mountctl still mounts a disc, though this kernel has no driver for a disc drive (3774a82e): a future laptop may have one. ISO 9660 and UDF stay too, as a USB stick can hold an ISO.
- curl's 25 protocols, and FFmpeg's encoders and filters: they are no files, and the options that leave them out are long.
- /usr/src holds the sources, 6 GB, and a build reads a quarter of mesa's. But each name in `skip` is one more that an update can stop on, and nobody lists them with `ls`.

## Once something may go

Name it in the recipe's rm, and run `makeall -r <name>`: it leaves the disk as a build would, and says what went. `makeall -b <name>` puts it back.
