# 04: the bloat tour

**First, see if there is anything to do.** Count the files, as below, and compare with the number in its last line in `log`. If it has not grown, and what `makeall` has named as `new:` since then is explained, say so and stop. That takes ten minutes.

**Then weigh what a change costs to prove.** The visit of 2026-12-29 took a day, and more than five hours of it were builds: the compiler four times, and 78 packages once more. If what you found takes more than an hour to prove, tell the user first how long, and what it would save, and let them choose. Gather all the changes before the first long build, so that there is one round of them, and not four.

Please walk the directory tree (bin, dev, etc... till everything is covered) and check for anything that the system doesn't use. v7's system was so coherent its hier(7) listed not only directories, but also libraries and other files! (Try doing that with Arch's 44.000 file-vomit from '/lib'...)

Ours lists them too. Run `./hier` first, as `makeall` does: it prints each file that hier(7) leaves out, and each name in it that is no longer there. For each such file, either say in hier(7) what it's for, or delete it.

Count files, and not megabytes: the goal is that a person can see a directory whole with `ls`, without scrolling, so 28 small files are 28 times as bad as one large one. These say how many there are, which packages have the most, and what `ls` shows. On 2026-12-31 it was 1,979 files, and 253 names in man1, 186 in /bin, 163 in /usr/include, 49 in /etc, 36 in /lib and 21 in /usr/lib, where one screen has 36:

```
cat /usr/src/*/files /usr/src/*/*/files | sort -u | while read f; do test -d "$f" -a ! -h "$f" || echo; done | wc -l
wc -l /usr/src/*/files /usr/src/*/*/files | sort -n | tail -20
for d in /bin /etc /lib /usr/include /usr/lib /usr/man/man1; do echo `ls $d | wc -l` $d; done
```

Megabytes count for nothing: the disk has a terabyte.

**And look at what is in use, too.** A part is needless if the user never asks for what it does, or if another one here does it as well. This has taken away the most so far, and no search for unused files would have found it: `st` shows pictures by sixel, so ueberzugpp went, with 125 MB that only it wanted, and `mpv` shows pictures and plays music, so `nsxiv` and `cmus` went. So list what the system can do, as the user sees it: each key of `dwm`, each entry of `menu`, each script, each patch and each option of ours. Say when each was last used (the shell's history, and when the file was last read), and what else here could do it. *Last*, bring the user the five that would take the most along with them, each with what they would lose by it. They decide.

[CHANGELOG.md](../CHANGELOG.md), under 03, has what has gone so far, and by which way.

## Waits

- **`ld` is to know what each of our joined libraries holds**, as it knows since 2026-12-28 what musl's libc does: the user's word, of 2027-01-01. `-lbz2`, `-llzma` and `-lzstd` are in libz, `-lgif`, `-ljpeg` and `-lwebp` in libpng, `-lssl` and `-lcrypto` in libtls, `-lfontconfig` and `-lharfbuzz` in libfreetype, X's names in libX11, those of ffmpeg in libavcodec. It is a table beside `in_libc`, in the third patch of `cmd/binutils`, and the name that is looked for changes there, some 15 lines. Then the `sed` on a `configure` goes from curl, libarchive, imlib2, tesseract, ScanTailor and ffmpeg, and the `conf` of dwm and dmenu, and recipe(5) need not tell a stranger of it. The price is binutils, 50 seconds, and those eight. A `configure` left at auto can then find bzip2, GIF and the like where it does without today, and nobody says so: so set up every package that has one, by the old `ld` and by the new, and `diff` what each has found: `git show 48e57187:tests/setup` stops a recipe where its own compiling begins.
- **One computer to try on, and not two** (2027-01-02). `uml/ask` wants a kernel of its own, with its `config` and `mklinux`, and ten minutes on each new computer, or `new` does not ask if the system still starts. With `CONFIG_KVM` and `CONFIG_KVM_INTEL`, two lines of `sys/config`, QEMU would run on the processor itself, which can do it (`vmx` in /proc/cpuinfo). Then `uml/vm`, which takes two minutes, would be as quick, with the real kernel, and the other could go: 330 lines. It waits for the next release of the kernel, as it wants a restart. Measure then what the two cost it, in size and in memory.
- *Last*: **the old partition of this laptop** (2026-12-31). That evening the system moved to the partition of the home, so that there is one, as `install` makes it. The 50 GB where it was are as they were, and `Research Linux, old kernel` starts them, until the next update of the kernel gives that name to the new system's. What shall become of them: room for the home, which wants `resize2fs`, by `try`, and a restart, or nothing? It wants `e2fsck -f` first, 23 seconds, and with `-D` that also makes the home's own directory small, which has kept 393 KB from a day with thousands of files. Until then it stands first in the menu that mounts a disk, before each stick.

## Three questions for each file

Ask them of what is used too, as every file here is used by something:

1. What wants it, in the end? Can that go, or do without it?
2. Has it one user alone? Then it goes into that user, with its headers, its page and its recipe: recipe(5) says how.
3. Is it a piece of something? Then the pieces become one, if only programs look inside, as v7's `libc.a` held 153. What a person reads or edits stays as files: pages, settings, lessons. And what nobody needs goes, and is not packed: do not hide files only to make the count look good.

The cost is no answer. "The same bytes under fewer names" was Claude's reason against joining libxcb, until v7 was asked, and fewer names is the gain. And when a rule turns out right, list at once all that it fits: the rest of X fitted the same rule on the same day, and it took two days, and the user, to see it.

Before a part goes, try what others ask of the programs that used it, and not only what these do alone. When the bus of D-Bus went, on 2026-12-25, Firefox was tried with sound, films and messages, and was well. But a second Firefox could no longer give it an address, so each key and script that opens a page was dead, and it was the user who saw it, three days later. And go through what it answers itself, key by key and button by button: the table in its source, and the settings of whoever used it. `nsxiv` and `cmus` went on 2027-01-02, with the word that only a view and a cache were lost. Within the hour the user missed the wheel, the mouse and the arrows, which stood in `config.h` and in their own `cmus/rc`. The next night they saw five things more, and two of them were in the lines by which `lf` starts it: directories between the pictures, and a blank `lf` beside them. Each trial had typed `mpv` by hand. So start it from where the user does. And
read the patches that it had, and its source where it did a thing well: each is a cure that the one in its place may want too. We had
mended the pause of `cmus` on 2026-12-25. `mpv` lost a fifth of a second of music at each, and came back half a second late, and
the user asked if there was a `sleep` in it. `git log --diff-filter=D --name-only --format= -- '*/*.patch'` names all that went.

Before any search, ask the disk what nobody has read in a month. It keeps when each file was last read, to within a day, and v7's find asked for it in the same way. A search through the files reads them all, and empties the answer. The visit of 2026-12-27 read nearly all of them, so it says nothing before 2027-01-27.

```
find /bin /etc /lib /usr/include /usr/lib /usr/man -type f -atime +30 -print
```

## Where to look

- **What nothing opens.** A program names its files by their paths, which are strings in it: search /bin, /etc, /lib and /usr/lib for the name of every suspect at once (GNU's `grep -raoF -f`, a minute or two). What one program alone opens can be one file, or be inside it: the keyboards were 180 files for `xkbcomp`, and the pointers 63 for libXcursor. Each was changed in some twenty lines, so that a file of one's own still comes first. And `try strace -f -z -e trace=file` says what a program really opens: nine of Firefox's files were never.
- **A reason that has lapsed.** rclone was here for cloud drives, whose settings had not changed in 11 months. `ls -lt ~/local/etc ~/local/var/state` and the shell's history say when a program was last used.
- **What something that left has left behind, and what it has taken with it.** `git log --diff-filter=D --name-only --format= -- '*/build'` names the packages that went: what did each want that nobody else does? 76 of ALSA's 78 files named the outputs of 58 cards for PipeWire. And before a tool goes, look for its name in every `meson.build` and `configure`: a program of GLib's was deleted as nothing ran it, and for three days GTK could not have been built.
- **Two programs for one job.** Read hier(7)'s lines for /bin by the job, and not by the name. `cmus` and `mpv` both played music, and a visit had weighed `cmus` by its plugins alone: the user saw it (2027-01-01). No other such pair was there that day.
- **What a program does here, and not what it can do.** This names those that neither a script, a build nor your shell's history knows; then read what the others are asked for. `ip` came in a package of 57,768 lines, with 15 pages and seven repairs in three weeks, to switch a card on: `ifconfig`, 111 lines, does it (2026-12-31).

  ```
  cd /usr/src; tr -cs 'A-Za-z0-9_.+-' '\012' <~/local/var/state/ksh_history | sort -u >/tmp/h
  for f in /bin/* /etc/* /usr/lib/build/*
  do	n=${f##*/}
  	grep -qxF -e "$n" /tmp/h || git grep -qwF -e "$n" -- home root/etc cmake makeall '*/build' cmd/dwm tests || echo $n
  done
  ```
- **A directory of `/usr/lib` whose name is no program's.** X had its keyboards, its pointers and the faults of touchpads in three of them, beside its own, and Firefox's GTK two more, with a variable of the login to say where (2026-12-31).
- **A list that names what is not here.** Two thirds of the lines by which X finds a locale led to none.
- **What a recipe says that it leaves out**, beside what is on the disk: OnlyOffice's said "without other languages' translations", and 446 files of them were there. And what is missing: `ip` had pages for tunnels that this kernel can't make, and none for `ip address`.
- **What comes already built.** The tables for debuggers in each program (`readelf -SW`), the libraries that no program's NEEDED names, and those there twice, by their soname and by their full version. What asks for a piece by its name can be changed where it lies: Firefox's recipe changes some 190 bytes, by the table in which an ELF file lists what it needs.
- **What lies on the disk twice**: `fdupes -r` on /bin, /lib and /usr/lib. git was there three times. 24 of libmupdf's 45 MB were a font that is in /usr/lib/font too. The kernel's headers were in its build directory too, so `/usr/include/linux` and five more are links to there.
- **The libraries**, each with the programs that load it, those with one user first:

  ```
  for f in /bin/*; do ldd $f 2>/dev/null | sed -n "s|^	\(lib[^ ]*\) .*|\1 ${f##*/}|p"; done | sort \
  | awk '{ n[$1]++; w[$1] = w[$1] " " $2 } END { for (i in n) print n[i], i ":" w[i] }' | sort -n
  ```
  One that is also loaded by name has more users than it shows, as libavcodec has Firefox. A program can also load one and call nothing of it: `readelf -dW --dyn-syms` gives what it needs and the names that it lacks. Our `ld` writes down only what is used since 2026-12-27, so a new one can come only with what is built elsewhere.
- **The headers.** A program followed each `#include` of the sources here (`git show 48e57187:tests/headers`), and named those that none asks for, and those that one other header alone asks for, which `pieces` puts into that one. All that it named went by 2027-01-01, and it was wrong once, so it is here no more: only a build proves that a header may go. Ask for it only once: `functional` asks for `mofunc_impl.h` six times on purpose, with other macros each time, and `hb.h` grew from 1.5 KB to 3.4 MB. `cc -E -v - </dev/null` prints where the compiler looks, and in which order: gcc's own `stdarg.h` and ten more stood behind musl's.
- **What many files say in common** is a rule. Each `.pc` file said that a library is in /lib, and the newest. `ld` knows that musl has libm and seven more inside its libc, so eight empty archives went.
- **What only a build reads.** Five packages, and 15 lines of `makeall` for their sake, served two recipes, which fetch those things themselves now. Which tool no build calls, only builds can say: in the copy of the system, each name of /usr/lib/build was a script that wrote itself down, and ran the real tool. But a log of what was called says nothing of the builds still to come, and without `egrep` gcc's configure went on, with another answer: take the tool away there, build all, and search the logs for `not found`.
- **The kernel**, a program like the others, and the largest that is built here. Each line of `sys/config` needs a reason, and 180 of 389 had none. Try it in a directory of its own (`make KBUILD_OUTPUT=... olddefconfig`), and compare the two whole `.config`: options go along with those you name, as debugfs, which `netdiag` reads, hung on one for statistics. Look for each interface by its name in the programs first: Firefox and Claude Code read `/proc/pressure`. What Arch has built in (`=y` in the `config.x86_64` of its package `linux`) is no module, so `fit` never sees it, and cannot give it back to another computer. And `dmesg` says what it keeps for itself: 64 MB for cards that reach only 4 GB, where 1.1 were in use at the most.
- **The inside of the largest files**, by `nm --size-sort` on a build that is not stripped yet: mesa held the counters of 29 GPUs, for one.
- **What runs**, by the memory that it holds (VmRSS, in /proc/*/status): rclone held 68 MB, more than X. And what is awake and serves nobody: `active_duration` beside `connected_duration`, in /sys/bus/usb/devices/*/power. The webcam and the fingerprint reader, without a driver, kept the USB bus awake.

## `/lib`

The README's goal of years: `ls /lib` on one screen, and fewer shared libraries, until most names end in `.a` and `.o`. The line under "The libraries", above, says where it stands.

A library is shared only where something asks for it by its name as it runs, Firefox or a plugin: recipe(5) has the rule, and since 2026-12-31 `libcurl`, `libexpat`, `libffi` and `libImlib2` are archives by it, and `libsqlite3` since 2027-01-02: one of Firefox's files asked for it, though Firefox brings its own, so a link gives it that one. What is left, and why:

- libtls has ten users, and nothing asks for it so. But an archive shows LibreSSL's 1,227 inner names, and to hide them by `ld -r` gives each user all of its 2.4 MB, the X server too, for one sum.
- mesa's five (libGL, libEGL, libGLESv2, libgbm, libgallium) could be one. But its makers link them out of some eighty archives, so a link of our own would follow each release by hand, and Firefox opens three of them by name.
- libgcc_s has a script beside it, for the few functions that only gcc's archive has: `g++ -shared` names no archive.
- libXft is an archive, as it ties two subjects: in libX11 it would load the fonts for `xprop` too.

What joining taught:

- A library can be opened by its name as a program runs, which no `readelf` shows. libX11 opened libXcursor, for the theme of the pointers, libva-drm libva-x11, and Firefox libXss. Without them all start, and say nothing. Since 2027-01-01 `makeall` searches every file for the name of a library as it deletes it, and says which still have it: read that line. Before, this was a thing to remember, and the visit that wrote it down missed the driver in libva's own recipe: for four days `mpv` decoded films on the processor. No search finds a name that is put together as the program runs, as Qt does with libXcursor. So run each program with a `dlopen` of your own before it (LD_PRELOAD), which writes down what is asked for.
- Compare the names of the functions, all the old ones together with the one new library, before any program is built with it: `nm -D --defined-only`. Two of one name are a clash, and `ld` says so only if both are strong. Look at what is new there, too: an archive hides nothing, so LibreSSL showed 1,227 inner names, as `bn_add`, and a program's own function of that name would have been called in its place.
- A new name for the file, if the old one still has users: libtls, and not libssl, holds LibreSSL. For some minutes `curl` would otherwise have had two copies of libcrypto, one in each library, and it is what fetches the cure.
- `gone`, in /usr/src, keeps the old libraries until nothing links them. A build that has the name of a piece in its own makefile (imlib2, and the Qt in ScanTailor) finds the old file as long as it is there, so only once they are gone does it show.
- A library that finds its own parts by their names (`dlsym`) cannot be an archive, as a static program has no `dlopen`. A table of them does the same in fewer lines (Imlib2's loaders, 2026-12-31).
- An archive does not bring what it needs: `pkg-config`, in root/usr/lib/build, has a line for it, and a recipe that names the library itself gets the others too, after it.

## How to prove it

- **The graphics card is still at work.** Run `./boot` before the first change, and again once the last one is installed: it asks for the card as `mpv` does, and as Firefox does, and names the one that has lost it. Nothing else says so, as a film plays without the card too, on the processor. It was lost three times in December 2026, each time in another way: `mpv` had been built without VA-API (12-14), mesa without the GLES 1 that Firefox looks for (12-19), and this test had joined libva, whose driver still asked for a name that was gone (12-28).
- **Build in a root of its own**, a copy of the system ([README.md](README.md#a-copy-of-the-system-to-build-in)), with the real `/usr/src/obj`: so the live system is the old one, for every comparison, until all has passed. Some twenty faults stayed there on the first day, of 48 packages.
- **Try a program without its suspects**, with the files moved aside, not deleted, on a virtual screen, before and after. And have the check fail once, to prove that it is without them: fontconfig's copies all read the live settings, and so agreed. X took the installed keyboard files, whatever `-xkbdir` said. Mount the copy over the real place, where nobody can go around it: `doas unshare -m sh -c '/etc/mount -o bind copy place && exec doas -u you ...'`.
- **Headers want no build**: the preprocessor gives the same text and the same macros for each header that is left, in C and in C++98 to C++26, 1,417 questions in three minutes. Look at their sizes too.
- **Run the old one twice first**, or the new one gets the blame. GIMP's pixels changed in the last bit when the computer was busy. Firefox draws a few symbols in a font that it picks by chance: eight runs with, and eight without.
- **A rule for an event** passes by hand, on a device that has been there for hours, and fails at the event itself, when the kernel has not yet given the device its driver. Make the event: `echo 1 >/sys/bus/usb/devices/usb1/1-0:1.0/usb1-port6/disable`, and then 0.
- **A new kernel** starts in QEMU before it does here: [README.md](README.md#our-system-booted-without-a-reboot).

## Traps

What a deletion breaks without a word:

- What has not been built since something left may not build any more: gcc wanted `bzip2`, in a script of its makers' that fetches its libraries, a day after a search of the sources had found nobody. A package without a `time` file has never been built by this makeall.
- What a visit joins can tell others that it is gone. libwebp's `.pc` file still named one that the recipe deleted, so Imlib2's configure left out its loader, and for a day no WebP picture opened. makeall had said so, in one line among hundreds: read each `gone:`, and tell a configure what you need by its name, `--with-webp`: then it stops.
- What a recipe deletes, the program can still ask for. The first new gcc could link nothing, as `rm` had taken a script that it wanted. A recipe that changes a program starts it before it is installed, as gcc's, the X server's, Python's and Firefox's do.
- By subject is too much: with the kernel's headers for firewalls went one that libnl's asked for, and `wpa_supplicant` could not be built. Search /usr/include too, and build again what a deletion could touch.
- A header can be asked for by a package that has a file of that name itself. ffmpeg asks for LibreSSL's `<tls.h>`, and has a `libavformat/tls.h`: so the search for users found none, it went on 2026-12-31, and ffmpeg could not be built any more. Mesa, which has a `libsync.h` too and asks for libdrm's, could not be built until 2027-01-01, when test 02 broke it on purpose, to try something else. So a header is out only once its users have been built without it.
- Nothing seems to ask for `expat_config.h`: Python does, which has one of its own in its source, and does not use it here.
- X does not start without a drawing of the keyboard (`geometry`), though no program here shows one: its rules must name all five kinds (`xkb/maprules.c`), and an include that fails takes the keyboard along (tried 2026-12-31).
- Name what goes, and not what stays, and read the list before you ask. Eighty of git's pages were to go as its plumbing, where git(1) counts 70, and the user was asked twice.
- What runs on still asks for the old files, as X does for the keyboards, when one is plugged in. So those stay until the next start, whose check (`~/local/var/state/boot`) takes them away.
- A path that moves can be in other programs too, as the keyboards' is in ScanTailor. Hide the old one from the program alone, by a mount in `unshare -m`, and see if it does as before.

And of `makeall`:

- A tag looked up from a server that does not answer is empty, and GitLab then gives the development.
- An unquoted pattern in a recipe's `rm` is expanded in /usr/src: `t[dehwx]*` met `tests`.
- A `version` file that is touched makes everything that holds a copy of the package be built again: musl's, 40 packages. A new assembler makes the store of objects forget all.
- A new file that takes the name of an old directory is moved into it, and not into its place: give it another name, as /usr/lib/xkb has, or delete the directory first, by `-r`.
- Of a new clone, `configure` may look older than its `configure.ac` by a millisecond, and make then calls autoconf. A part that a recipe gets by `git clone` stays in `src`, where `git clean -f` leaves a repository alone.
- A claim in this file can be old in a day. Read what it says of a part before you leave the part alone.

## Weighed, and left as they are

Counted in files. Raise one again only if its reason no longer holds:

- C++'s headers and musl's: each is one that the standard names, or that is asked for more than once.
- The libraries' headers: each is one that a build here reads, or a source names. Some are pieces of one other, as `va/va_dec_vp9.h`, but a program may ask for them by name one day.
- Firefox's gmp-clearkey: some sites play films by it, which need no key of Google's.
- mesa's libraries (5), and libdril_dri.so in /lib/dri, X's second way to OpenGL, if glamor fails: see "`/lib`" above.
- git's helpers (11, in /usr/lib/git-core): shell that git itself runs, and links to one program.
- `gio-launch-desktop`, beside Firefox: GLib starts each program by it, and to do without takes a patch of GLib. `lessecho`: `less` calls it for each name after `:e`, and for Tab.
- X's list of other names for the locales (locale.alias), though most lead nowhere: a login that says `de_DE.utf8` is found by it.
- NotoSansCJK-Bold: Firefox takes it for bold Chinese, Japanese and Korean. Libertinus Math: it alone has the letters of formulas, and without it Firefox draws boxes for them.
- GNU's grep and sed, in /usr/lib/build: builds, and our recipes, use what POSIX's have not, as `sed -i`. bc is the kernel's and yours.
- nasm: FFmpeg's recipe and mpv's both want it. egrep and md5sum, in /usr/lib/build: gcc's configure and zstd's makefile call them.
- In the kernel: PROC_CHILDREN, though only checkpoint/restore had turned it on, as Claude Code reads those files; low-energy Bluetooth, as nobody else runs it without; the IOMMU, as Intel's interrupt remapping comes with it; and what `fit` cannot add for another computer, as Arch has it built in and not as a module: I2C touchpads, PCIe hotplug, Bluetooth on a serial line, and USB 1 on AMD (OHCI; UHCI ended before UEFI came).
- `menu mount` still mounts a disc, though this kernel has no driver for a disc drive (3774a82e): a future laptop may have one. ISO 9660 and UDF stay too, as a USB stick can hold an ISO.
- curl's 25 protocols, and FFmpeg's encoders and filters: they are no files, and the options that leave them out are long.
- /usr/src holds the sources, 6 GB, and a build reads a quarter of mesa's. But each name in `skip` is one more that an update can stop on, and nobody lists them with `ls`.

## Once something may go

Name it in the recipe's rm, and run `makeall -r <name>`: it leaves the disk as a build would, and says what went. `makeall -b <name>` puts it back.
