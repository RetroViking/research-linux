# 03: the bloat tour

Please walk the directory tree (bin, dev, etc... till everything is covered) and check for anything that the system doesn't use. v7's system was so coherent its hier(7) listed not only directories, but also libraries and other files! (Try doing that with Arch's 44.000 file-vomit from '/lib'...)

Ours lists them too. Run `./hier` first, as `makeall` does: it prints each file that hier(7) leaves out, and each name in it that is no longer there. For each such file, either say in hier(7) what it's for, or delete it.

Before any search, ask the disk what nobody has read in a month. It keeps when each file was last read, to within a day, and v7's find asked for it in the same way. A search through the files reads them all, and empties the answer. Everything was installed anew on 2026-12-24, so it says nothing before 2027-01-24.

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

## What found the most, the first time (2026-12-22)

/bin, /dev, /etc, /lib, /usr/include and /usr/man had been through a tour before the tests began.

- /usr/lib, which that tour left: each package's data is named by the program that reads it, so one search of /bin, /etc, /lib and /usr/lib for every suspect's name at once (GNU's grep -raoF -f, a minute or two) says which nothing reads.
- Compare what a recipe says it leaves out with what is on the disk: OnlyOffice's said "without other languages' translations", and 446 files of them were there.
- Look at what's missing as well: ip had pages for tunnels this kernel can't make, and none for ip address.
- A shared library with one user is shared by nobody: 29 of 153, on 2026-12-24, before 18 went into their users. This names them, and recipe(5) says which of them stay. One that is also loaded by name (libva, libnotify) has more users than it shows:

  ```
  find /bin /etc /lib /usr/lib -type f ! -path '/usr/lib/scantailor-advanced/*' | xargs readelf -d 2>/dev/null |
  sed -n 's|.*(NEEDED).*\[\(.*\)\]|/lib/\1|p' | sort | uniq -c | sed -n 's/^ *1 //p' | xargs ls 2>/dev/null
  ```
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

## Weighed, and left as they are

Raise one again only if its reason no longer holds:

- Six of fontconfig's settings in use name fonts that aren't here (Vera, Unifont, Delicious), but without them its answers change.
- WirePlumber's scripts for cameras, Flatpak and Snap (40 KB): its settings require the cameras'.
- PipeWire's modules that no setting names: pactl loads some by name, and Bluetooth others.
- libinput's quirks and ALSA's and PipeWire's settings for other sound cards: small, and another laptop, or a headset, may need them.
- NotoSansCJK-Bold (20 MB): Firefox takes it for bold Chinese, Japanese and Korean.
- The pointers wait and progress (9 MB of the 12 in /usr/lib/icons): 60 pictures each, in six sizes, of which X takes one. A program to cut them would be more code than it is worth.
- libdril_dri.so (120 KB) in /lib/dri: X's second way to OpenGL, if glamor fails.
- PROC_CHILDREN stays in the kernel, though only checkpoint/restore had turned it on: Claude Code reads those files.
- mountctl still mounts a disc, though this kernel has no driver for a disc drive (3774a82e): a future laptop may have one. ISO 9660 and UDF stay too, as a USB stick can hold an ISO. eject went.
- Libertinus Math: it alone has the letters of formulas (1,168 characters), and without it Firefox draws boxes for them.

## Once something may go

Apply the recipe's new lines to an empty copy of the package, made from its files list, and delete from the disk what that copy lost: it tests the recipe, and leaves the disk as a rebuild would.
