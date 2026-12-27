# 03: the bloat tour

Please walk the directory tree (bin, dev, etc... till everything is covered) and check for anything that the system doesn't use. v7's system was so coherent its hier(7) listed not only directories, but also libraries and other files! (Try doing that with Arch's 44.000 file-vomit from '/lib'...)

Ours lists them too. Run `./hier` first, as `makeall` does: it prints each file that hier(7) leaves out, and each name in it that is no longer there. For each such file, either say in hier(7) what it's for, or delete it.

Count files, and not megabytes: the goal is that a person can see a directory whole with `ls`, without scrolling, so 28 small files are 28 times as bad as one large one. This says which packages have the most:

```
wc -l /usr/src/*/files /usr/src/*/*/files | sort -n | tail -20
```

Until 2026-12-27 Claude weighed in megabytes, here and in "Weighed, and left as they are" below. There vis's 170 languages are "1 MB", and X's 139 headers are kept for one driver. Weigh those again.

Then ask of what is used, too, whether it has to be a file of its own. Three visits asked only what nothing uses, and X's libraries passed each time, as each of them had its users: it was the user who asked why there were so many. What its makers cut in pieces is the first suspect. And the cost is no answer: "the same bytes under fewer names" was Claude's reason against joining libxcb, until v7 was asked.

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

## `/lib`, a step at each visit

The README's goal of years, the user's word since 2026-12-27: fewer shared libraries, until archives and objects are most of what is there. `./libs` says where it stands. Take one step at each visit, and write the new numbers in `log`. On the first day: 96 shared libraries, 30 archives, 5 objects; `mpv` loads 48 (95 and 45 since test 05 of the same day), and `dwm` 14, of which 8 are X's and 4 draw letters.

The first question is always the first of the README's three: does what wants it have to be here? Then these, the most for the least building first:

| Step | Fewer | Built again |
|---|---|---|
| Letters: FreeType, fontconfig, HarfBuzz, FriBidi | 3 | a minute or two |
| GLib's four; Pango, cairo, GTK, ATK, gdk-pixbuf, which Firefox alone loads, are one more | 11 | ten minutes |
| FFmpeg's seven | 6 | FFmpeg, 25 minutes, and mpv |
| LibreSSL's three, libwebp's four, libva's three | 7 | five minutes |

That is 53 in the place of 80, and no program lost. The libraries with one user that `./libs` still names have their reason in recipe(5), but for Firefox's, which wait for the step of GLib. recipe(5) says how pieces are joined, as X's are. What comes built, as Firefox, asks for each piece by its name: a link with that name, in its own directory and not in `/lib`, leads to the one file, which the loader opens once. Before each step, `nm -g --defined-only` on the pieces: two functions of one name are a clash, and `ld` is silent if one is weak.

X's pieces went first, on the evening of 2026-12-27: 95 libraries became 80, and 30 archives 33. `dwm` starts with 7 libraries, where it had 14, Firefox with 34, from 46, and `mpv` with 36, from 45. What it taught:

- A library can be opened by its name as a program runs, which no `readelf` shows. libX11 opens libXcursor, for the theme of the pointers, and Firefox libXss, to see that nobody is there. Without them both start, and say nothing: only the pointer changes. A search for the names in every file finds these two, but not a name that is put together as the program runs, as Qt does with libXcursor. So run each program with a `dlopen` of your own before it (LD_PRELOAD), which writes down what is asked for.
- A piece that needs another subject stays out: libXft, in libX11, would have loaded the fonts for each X program, and `xprop` would have started in 2.2 ms, not 1.0. It is an archive, of 90 KB in each of its five programs.
- Compare the names of the functions, all the old ones together with the one new library, before any program is built with it. Then try the programs as they are on it, by LD_LIBRARY_PATH, with links for the old names.
- `gone`, written by hand with the old names, makes `makeall` build all that links them, and delete them once nobody does. It then names what still needs one: a build that has the name of a piece in its own makefile (imlib2, and the Qt in ScanTailor) finds the old file as long as it is there. So once they are gone, `makeall -cmp` on all that was built says who can do without.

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
- What has not been built since something left may not build any more: xkeyboard-config wanted Perl, days after Perl had gone. A package without a `time` file has never been built by this makeall.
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

## Weighed, and left as they are

Raise one again only if its reason no longer holds:

- Six of fontconfig's settings in use name fonts that aren't here (Vera, Unifont, Delicious), but without them its answers change.
- libinput's quirks: small, and another laptop may need them.
- NotoSansCJK-Bold (20 MB): Firefox takes it for bold Chinese, Japanese and Korean.
- The pointers wait and progress (9 MB of the 12 in /usr/lib/icons): 60 pictures each, in six sizes, of which X takes one. A program to cut them would be more code than it is worth.
- libdril_dri.so (120 KB) in /lib/dri: X's second way to OpenGL, if glamor fails.
- PROC_CHILDREN stays in the kernel, though only checkpoint/restore had turned it on: Claude Code reads those files.
- mountctl still mounts a disc, though this kernel has no driver for a disc drive (3774a82e): a future laptop may have one. ISO 9660 and UDF stay too, as a USB stick can hold an ISO. eject went.
- Libertinus Math: it alone has the letters of formulas (1,168 characters), and without it Firefox draws boxes for them.
- vis's colours for 170 languages (1 MB): one day a file in one of them is opened. Python's library too: a language has its modules.
- curl's 25 protocols, and ffmpeg's encoders and filters: the options that leave them out are longer than what they save.
- The other GPUs of intel-vaapi-driver (5 MB): laptops of 2010 to 2019 have them.
- In the kernel: low-energy Bluetooth, as nobody else runs it without; the IOMMU, as Intel's interrupt remapping comes with it; and what `fit` cannot add for another computer, as Arch has it built in and not as a module: I2C touchpads, PCIe hotplug, Bluetooth on a serial line, and USB 1 on AMD (OHCI; UHCI ended before UEFI came).
- X's headers for drivers (139), for one driver: its makers have no list of those that it needs.
- The drawings of keyboards in xkeyboard-config (30 files): X compiles one as it starts, and has no keys without it.
- /usr/src holds 6.3 GB, and a build reads a quarter of mesa's 400 MB. But each name in `skip` is one more that an update can stop on, and the disk is four fifths empty.

## Once something may go

Name it in the recipe's rm, and run `makeall -r <name>`: it leaves the disk as a build would, and says what went. `makeall -b <name>` puts it back.
