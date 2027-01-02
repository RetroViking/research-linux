# Research Linux

Research Linux is a Linux system in the shape of Unix v7, the Research Unix of 1979. Where
v7 had an answer, this system uses it. Where that is not possible, `hier(7)` gives the
reason.

This repository is the full system. On the computer it is the directory `/usr/src`. Each
subject has its place:

| To learn | Read |
|---|---|
| what the system is, why it is so, and how to use it | this file |
| what each file on the disk is for | [hier(7)](root/usr/man/man7/hier.7): `man hier` |
| all that `makeall` does, and the kernel | [makeall(8)](root/usr/man/man8/makeall.8): `man makeall` |
| how to write the recipe of a package | [recipe(5)](root/usr/man/man5/recipe.5): `man recipe` |
| how to write code for it | [STYLE.md](STYLE.md) |
| how it has grown, and what growth means here | [CHANGELOG.md](CHANGELOG.md) |
| what others wrote and made, that helps us | [REFERENCES.md](REFERENCES.md) |
| how we make the system better, and what is left to do | [tests/README.md](tests/README.md) |

## Where it comes from

It began with two looks. `ls /lib` on Unix v7 shows 18 files, and on Arch Linux there are some
44,000 below it. And in [oasis](https://github.com/oasislinux/etc), a small Linux system, the
longest script of `/etc` has 16 lines: nine short commands, and air between them. A person can see
such a system whole.

So what we want is a clean system. We do not do it to save anything: a disk is large, and what is
clean is small by itself.

## The idea

Research Linux is what Unix v7 would be, if it had stayed as it was and had only taken in what a
computer needs today, such as video and Bluetooth. The new parts go in as v7 itself would have
made them. They are consistent with its philosophy and its design, and do not break them.

Think of the system as one body: its programs are the organs, and each of them has one job. What is
there twice, or needs somebody to look after it, is a symptom. Do not ask what it costs, and do not
hide it: find the illness that it comes from, and cure that.

These rules follow. They are for each person, and each AI, who changes something here. When two
of them seem to disagree, or none covers your case, the two paragraphs above decide.

### Know v7 first

1. **v7 decides.** Where v7 has an answer, use it: its program, its name, its place, its options.
   What a command of v7 did, it does here. A new need gets a program of its own, and never a new
   meaning for an old one.
2. **Do not guess: look.** The source of v7, its manual and its papers go in `tests/v7`, and v7
   itself runs there and answers ([how](tests/README.md#v7)). Where it has no answer, see what its
   authors did next, in the 8th to 10th Editions: `tests/v7/tuhs` finds and prints their files. Then
   see how oasis, Morpheus, CRUX and KISS do it. [REFERENCES.md](REFERENCES.md) says where all of
   this is. The aim is to be smaller than they are, and nearer to v7.
3. **Study v7 from inside.** The name of a file and its place are only the surface. Learn why
   they were so. A form whose reason is gone goes too: v7 had `/bin` and `/usr/bin` because it
   had two disks, and here there is one `/bin`. A form whose reason holds stays, also when it
   looks strange.
4. **Correct the research.** It is a part of the system, as the code is. Write what you found, and
   where. Say what is certain, what is only probable, and what nobody knows. When you find
   something better, change what is written. [layout.md](tests/v7/layout.md) is the model.

### Before you add something

5. **One job has one program.** Find the part that does this job already. If there is one, use it,
   or mend it. `cat` has no option to number lines, because `pr -n` does that.
6. **No system inside the system.** A program that brings its own init, its own clock or its own
   settings makes ours useless, and in the end it is the real system. So systemd is not here. If we
   cannot avoid such a part, "Work in progress" gives the reason, and it goes when the reason goes.
7. **Join programs before you write one.** Most new work is a short shell script that joins those
   that exist. If they cannot do it, write a small program, with one job.
8. **It must be easy.** Each task of administration is one command, or a file of a few lines. A
   design that needs a person to remember a step is wrong. So is one that needs a line for
   each program: one rule serves all.

### How it is made

9. **Each file has a meaning.** `hier(7)` says what each file outside your home is for. If nobody
   can say it, the file goes.
10. **Small enough to understand.** You can check all of a change to a program of 10 lines, but not
    to one of 41 million. What you can hold in your mind, you can mend.
11. **Built from source, and mended there.** You do not wait for a developer. A fault is mended in
    the program itself, by the smallest patch, and not by a script around it. If a necessary
    program brings many others with it, and nothing else uses them, see if we can write one in its
    place. It must be minimal, and evergreen: it stands on standards that do not move, so that time
    does not break it, and it changes only when we change it. Then each update is shorter, and there
    are fewer patches to other people's programs to carry, and to send to them. In this way `btd`
    took the place of BlueZ and D-Bus.
12. **Static, with little to depend on.** In v7 and in Plan 9, a library is there once, as an
    archive, and a program has in it the parts that it uses. So no update can break it, and nothing
    is missing when it starts. Elsewhere a program looks for its libraries each time that it starts.
    This is dynamic linking, which v7 did not know and Plan 9 did not accept, and it is the illness.
    Its symptoms are a library that is there in two or three versions, the links between them, and
    the package manager that keeps them in step. We do not manage dependency hell: we make its cause
    needless, at the deepest level, by one more static program each time. Before you add a library,
    ask what wants it, and if that must be here at all. "Where we go" has the goal, and "Work in
    progress" what is still far from it.
13. **Each language is itself.** The shell joins programs, C has its libraries, and Python its
    modules. None tries to be another, and a script keeps to the manner of one shell, from its
    first line to its last: see [STYLE.md](STYLE.md).
14. **Nothing here is of one person, or of one computer.** Names, passwords, networks, disks
    and drivers are in the `/etc` of each computer, where `install` writes them.

## The anatomy

These tables show the parts of the system: what each part does, what does it here, what did
it in v7, and what does it on a typical Linux system. `man hier` goes through the same body
file by file.

"Typical Linux" is a desktop such as Ubuntu 26.04 or Fedora 44, as its installer leaves it. It
is larger, often for a good reason: it must run on all computers, for all people. Research
Linux is made for one computer and one person, as each v7 was made for its machine.

### How the computer starts and stops

| Part | Research Linux | Unix v7 | Typical Linux |
|---|---|---|---|
| **Firmware.** A small program that is always in the computer. It runs when you turn on the power, and loads the first program from the disk. | UEFI, which loads the kernel directly | A program in read-only memory, or one that you put in by hand with the switches. It loaded the first block of the disk; that loaded `/boot`, and that loaded `/unix`. You typed both names | UEFI (before, the BIOS), then a boot loader: GRUB or systemd-boot. It can start other systems too, and an older kernel |
| **Kernel.** The one program that touches the hardware. It lets the other programs use the hardware, and shares it between them. | Linux, with the drivers of this computer only, all in one file of 10 MB | `/unix`, one file of 51 KB, also made for one computer | Linux, with thousands of drivers in separate files. It loads only those that the computer needs, so one kernel runs on all computers |
| **init.** The first program that the kernel starts. It starts all the others. | `/etc/init` | `/etc/init` | systemd, which also watches them, and can start again those that fail |
| **Start script.** The list of commands that make the system ready. | `/etc/rc`, some 50 lines, one after the other | `/etc/rc`, 14 lines | No script, but systemd's units: small files, one for each service or task, which start side by side. Ubuntu has 470 |
| **Login.** It asks for your name and password, and gives you a shell. | `getty` and `login` | `getty` and `login` | A graphical login, with PAM and logind. `getty` and `login` are on the other consoles |
| **Stop script.** It stops the programs, and writes to the disk all that is still in memory. | `/etc/shutdown`, by `poweroff` | None: you typed `sync`, then stopped the machine | systemd, which stops each service in order |

### How the files are kept

| Part | Research Linux | Unix v7 | Typical Linux |
|---|---|---|---|
| **The tree.** The names under which you find files. It is made for people, not for the computer. Each directory holds one kind of thing, and has a short name, because you type it: `bin` holds the programs. | v7's tree, and `/boot`, `/mnt`, `/proc` and `/sys`: `man hier` says why | `/bin`, `/dev`, `/etc`, `/lib`, `/tmp`, `/usr` | The same as here, and `/home`, `/media`, `/opt`, `/root`, `/run`, `/srv` and `/var`. `/bin`, `/lib` and `/sbin` are now links into `/usr` |
| **File system.** The way the kernel writes the tree on the disk. | ext4 | v7's own, with names of 14 letters at most | ext4 (Ubuntu) or Btrfs (Fedora), which can also keep copies of an earlier state |
| **Device files.** The hardware, as files in `/dev`. To write to `/dev/tty` is to write on the screen. | The kernel makes them, and `hotplugd` gives them their groups | You made each one with `mknod` | The kernel makes them, and udev, a part of systemd, gives them their groups and more names |
| **Kernel files.** Files that are not on the disk. When you read one, the kernel answers a question. | `/proc` and `/sys` | None: `ps` read the kernel's memory | `/proc` and `/sys` |
| **Swap.** A place on the disk for what does not fit in memory. | `/dev/swap`, a link to a file | `/dev/swap`, a part of the disk | A file (Ubuntu), or compressed memory (Fedora) |
| **Disk repair.** It mends the tree after the power fails. | `e2fsck`, at each start | `icheck` and `dcheck`, by hand | `e2fsck`, at each start. Btrfs does not need it, because it never writes over the old tree |

### What you type to, and its skills

| Part | Research Linux | Unix v7 | Typical Linux |
|---|---|---|---|
| **Shell.** It reads what you type, and starts the programs you name. It can also read its commands from a file, and that file is then a new program. | OpenBSD's `ksh` for you, `dash` for scripts | Stephen Bourne's `sh` | `bash` for you. For scripts, `dash` (Ubuntu) or `bash` (Fedora) |
| **Core utilities.** The skills of the computer: to join files (`cat`), sort lines (`sort`), find words (`grep`). The shell joins them into larger skills. | sbase of suckless, our own (`mount`, `ps`, `login` and more), and five of OpenBSD's (`ed`, `diff`, `patch`, `pr`, `col`) | The 153 programs of `/bin` | GNU's coreutils, findutils, grep, sed and more. In Ubuntu, the coreutils are now those rewritten in Rust |
| **awk.** A small language for text in columns. | `awk` of its authors | `awk` | `gawk` or `mawk` |
| **Editor.** You write text with it. | `vis`, and `ed` for scripts | `ed` | `nano` or `vim`, and a graphical one |
| **Pager.** It shows a long text one screen at a time. | `less` | None: many terminals wrote on paper | `less` |
| **Manual.** The pages that explain each program. | `man`, a short script, with `nroff`, which Kernighan wrote again for Plan 9, and v7's macros; the pages of the core commands are v7's, with what ours add; v7's papers, in `/usr/doc`; and `learn`, which gives lessons | `man`, a short script, with `nroff`; papers, in `/usr/doc`; and `learn` | man-db, with groff. It can also search all the pages |
| **Character table.** The computer keeps numbers, not letters. The table gives each letter its number. | `/usr/pub/ascii`, and UTF-8 for the letters of all languages | `/usr/pub/ascii` | `man ascii`, and UTF-8 |
| **Archives.** Many files in one, made smaller. | `tar` and `zcat` (of libarchive), which open every kind; `gzip` | `tar`, for tapes, which made nothing smaller | GNU `tar`, `gzip`, `bzip2`, `xz`, `zstd` |

### How programs are made

| Part | Research Linux | Unix v7 | Typical Linux |
|---|---|---|---|
| **Compiler.** It translates C, which people read, into the instructions that the processor obeys. | `cc`, which is GCC | `cc`, by Dennis Ritchie | GCC or Clang, if you install it: most people do not need one |
| **Assembler and linker.** They make the instructions into a file, and join files into a program. | `as` and `ld`, of GNU binutils | `as` and `ld` | The same as here, with the compiler |
| **C library.** The code that all C programs need, for example to open a file or print a line. | musl, copied into each static program, and shared by the others | `libc.a`, copied into each program | glibc, shared by all |
| **Other libraries.** Code that many programs need, for example to draw a letter. | `/lib`, where each library has one name | `/lib` and `/usr/lib`, 13 in all | `/usr/lib`. A library has its full version in its name, and a link with a shorter one, so that two versions can be there together |
| **make.** It knows which files come from which, and makes again only the old ones. | GNU `make`, and Meson or a finished `configure` before it for many packages | `make` | The same as here, and CMake, if you install them |
| **Sources.** The text that the programs are made from. | `/usr/src` | `/usr/src` and `/usr/sys` | Not on the computer, but one command gets them: `apt source` |
| **"Package manager".** It adds, updates and removes programs. | `makeall`, a script that makes them from their sources, in minutes or hours | `makeall`, a script that made the commands, and only them: the kernel, the libraries and the games were made apart | `apt` or `dnf`, which get programs that the distribution made and signed, in seconds |

### How the computer meets the world

| Part | Research Linux | Unix v7 | Typical Linux |
|---|---|---|---|
| **Network.** It joins the Wi-Fi network, or uses the cable, and gets an address there. | `wpa_supplicant` for Wi-Fi, and `sdhcp` for the address | `uucp`, by telephone | NetworkManager, with `wpa_supplicant`: Wi-Fi, cable, telephone and VPN |
| **Clock.** It sets the time. | `rdate`, each hour | You typed the date | `chrony` or systemd-timesyncd, all the time |
| **Sound.** It mixes the sound of the programs. | OpenBSD's `sndiod` | None | PipeWire |
| **Bluetooth.** Headphones and speakers without a wire. | `btd`, written here, with a `dmenu` menu | None | BlueZ, with the desktop's menu |
| **Keys.** It changes what a key does. | `keyd` | None | The desktop's settings |

### The screen

| Part | Research Linux | Unix v7 | Typical Linux |
|---|---|---|---|
| **Display server.** It lets many programs draw on one screen. | Xorg | None: a terminal showed one text | A part of the desktop, which speaks Wayland. Xwayland is there for the programs that speak only X |
| **Window manager.** It puts the windows in their places. | `dwm` | None | The same part of the desktop: GNOME's Mutter or KDE's KWin |
| **Terminal.** The place where you type to the shell. | `st`, a program | A machine, which printed on paper or had a screen | Ptyxis (GNOME) or Konsole (KDE) |
| **Menu.** You type some letters of a name, and choose. | `dmenu` | None | The desktop's menu |
| **Messages.** Short notes that programs show you. | `notify-send`, and `wall` as the system stops | `write` and `wall`, from other people | The desktop's |
| **Web.** | Firefox | None | Firefox |
| **Documents.** | `mupdf` to read; `troff` to write letters and papers, as in v7, with `proof`, which shows its pages, and `pdf`, which makes a file of them; Microsoft's Word on the web for what others send | `troff`, which made pages for a typesetting machine | LibreOffice and a PDF viewer |
| **Pictures, films and music.** | `mpv` | `graph` and `plot`, which drew curves; no films or music | The desktop's |

### The administration

| Part | Research Linux | Unix v7 | Typical Linux |
|---|---|---|---|
| **Settings.** Text files that you edit. | `/etc`, some 60 entries, programs included | `/etc`, 18 entries, programs included | `/etc`, 172 entries in Ubuntu. The desktop also has a program for settings |
| **Users.** Who can log in. | `/etc/passwd`, `/etc/group` and `/etc/shadow` | `/etc/passwd` and `/etc/group` | The same as here, and PAM, which can also ask a server or a fingerprint reader |
| **root.** The user who can do everything. You become root for one command. | `doas` and `su` | `su` | `sudo`, `su` and polkit |
| **Jobs at set times.** | `cron` | `cron` | systemd's timers, and `cron` |
| **Mail.** Letters between people, on this computer or another, and from the programs. | `mail`, by the internet too, and `calendar`, which reminds you of dates | `mail`, by telephone too, and `calendar` | None: people read their mail on the web, or in Thunderbird, if they install it |
| **Log.** What the programs say when nobody looks. | None: errors go to the console, and are lost when you turn off the computer | `/usr/adm/messages`, for errors of the hardware | journald, a part of systemd, which keeps all; Ubuntu also has rsyslog |

## What is not here

[suckless](https://suckless.org/sucks/) and [cat-v](https://harmful.cat-v.org/software/) explain
why these programs are harmful. If a package needs one of them, look first for another package,
for example among [those that suckless recommends](https://suckless.org/rocks/), then for another
way to build it.

- **systemd** and its parts (udev, logind, journald). `init`, `/etc/rc`, `hotplugd` and
  `login` do their work. libudev-zero answers the programs that ask for udev.
- **D-Bus.** `sndiod`, `btd` and `notify-send` do the work of the programs that spoke on it. Firefox
  does not start without its library, so our recipe makes one that says that there is no bus.
  A second Firefox gives its address to the first by a socket, which our GLib opens for it.
- **autoconf, automake and libtool.** If the git repository of a package has only
  `configure.ac`, the package comes from its release, which has a finished `configure`.
- **CMake.** A package that needs it is built without it by its recipe (transmission,
  ScanTailor), or replaced: the IJG's libjpeg is here for libjpeg-turbo.
- **glibc.** musl does its work, in one file of 0.6 MB.
- **DRM.** The films of Netflix and similar sites need Widevine, which Google makes for glibc
  only. They do not play here.
- **mdoc**, BSD's language for pages, and what groff added to v7's. A page that comes in one of them is
  put into v7's as it is installed, so that one `nroff` reads all of them.
- **PAM.** `login`, `su` and `doas` read `/etc/passwd` and `/etc/shadow` themselves.
- **Perl.** No package needs it to build or to run. Only the manual pages of some programs
  need it, and those pages are not here.

## Work in progress

These parts do not agree with the rules. Each one stays for a reason, and must go when the reason
goes.

| What | Why it stays for now |
|---|---|
| **Dynamic programs** (39 of the 201 in `/bin`, January 2027) | Firefox comes already built, and some others load code while they run (the graphics drivers, Python), so they ask for shared libraries by their names. A static program that uses one of these would want it a second time, as an archive: one symptom more, and no cure. So the rest are dynamic too, until nobody asks for the library by its name. What none of these asks for is an archive, or goes into its one program: see `man recipe`. |
| **GTK** | Firefox needs it, with GLib and seven more. They are one library, beside Firefox, and can go only with it. Since September 2026 the makers of Firefox teach it to draw without GTK, but only on Wayland, and not on X (Mozilla's bug 2072603). |
| **systemd's interfaces** | systemd is not here, but Xorg and libinput ask questions of its library, libudev. libudev-zero, which is small, answers them, from inside Xorg. |
| **GNU's tools** | GCC, binutils and `make` build the system, and the kernel refuses another `make`. The builds of the kernel and of many packages need GNU's `grep` and `sed`, which are in `/usr/lib/build`, out of your way. Claude Code needs `bash`. |
| **Python** | Meson, which builds many of the libraries, is a Python program. So are `yt-dlp`, `films`, which shows your films to a television, `rmail`, which reads the letters that come from the internet, and scripts that the builds of mesa, GLib and libX11 run. |
| **Programs that come already built** | Firefox and Node take too long to build on this computer. Void Linux builds Firefox for musl, and we take it from there. Node and `lf` come from their developers: `lf` needs Go's compiler, which is far larger than it. Of Claude Code there is no source. |
| **`makeall` needs you there** | It is meant to run at night, alone. Since January 2027 it tries what it has built before it installs it. But each test still finds a fault in it or in what it builds: it has some 280 lines, and its `cmake` 840, where v7's had 42 and 144, and it joins some 90 packages. Each new one brings something that the others did not have. So run it while you can see what it says. |

## Where we go

A goal of years. Each bloat tour, test 04, brings it nearer by a step.

**Fewer files.** The measure is a person, and not the disk: to see a directory whole with `ls`, and
not to scroll. So one library of 5 MB is better than 28 that make 5 MB together. Beside its sources
and its papers, v7 had 736 files. On 27 December 2026 there were 6,697 here, and four days later
1,979: 826 of them are headers, which only a build reads, 337 are pages of the manual, and 361 the
lessons of `learn`.

**A thin `/lib`.** v7 had 13 libraries, and all were archives: a program got a copy of the parts
that it used, once, when it was made. Here `/lib` holds 17 shared libraries, from 80 on 27 December
2026. `ls` shows 36 names, which is one screen; v7 had 18. `mpv` loads 15 libraries each time it
starts, and Firefox 8. Each one is a file to find on the disk, some 15 milliseconds at the first
start, and one more that must be there in the right version. Their number must fall, until most
names in `/lib` end in `.a` and `.o`. There are four ways, the best first:

1. **Remove the need**: the program that asks for the library, or the part of it that does.
2. **One user, no library**: what one program alone uses is built inside it, by its recipe.
3. **One subject, one library**, as v7's `libm` was all of mathematics. A program then loads one file,
   and not five: X, letters, pictures, films, sound, secret letters and smaller data have one each.
4. **No name, no sharing**: a library that neither Firefox nor a plugin asks for by its name is an
   archive, as each of v7's was.

## How we work on it: the tests

`tests/` holds one file for each kind of inspection. There are seven:

1. Is the system near to v7?
2. Do others do something better, such as the other small systems?
3. Do we make our own lives hard?
4. Does it hold files that nothing uses?
5. Is its code clean?
6. Is it healthy, and fast?
7. Is what its pages say true, and is what it took from v7 the real thing?

`makeall claude` gets Claude Code, which `install` cannot bring, as its makers let nobody else give
it on. Start it in `/usr/src`, and tell it "do the next test", or "do test 04". It does one test in a
session, corrects what is wrong, and asks you about what changes the design. What you have to find
yourself, though a test is there for it, goes into `tests/misses`: the tests learn from it. What has
grown goes into [CHANGELOG.md](CHANGELOG.md). What is left to do waits in the file of the test that
will do it, and in no other list. [tests/README.md](tests/README.md) gives the procedure.

Claude Code reads this file, `STYLE.md` and `CHANGELOG.md` without help, and `home/local/etc/claude`
has its instructions for all projects. Two hooks there correct it: before a push, `tidy` says what
in a changed script goes against `STYLE.md`, and `recall` refuses a command that does not work on
this system.

## How we build it: makeall

In v7, `/usr/src/cmd/makeall` was a short script. It made the commands, whose sources were in that
directory, and nothing else: the kernel, the libraries and the games were made apart. Ours makes all
of these, and gets the new releases too.

As in v7, a second script, `cmake`, is beside it. `makeall` goes through all the packages: it finds
which of them need work, and puts them in order. `cmake` does that work, for one package at a time:
it gets the source, puts your changes on it, builds it and installs it. (The CMake of other systems
is another program, 21 years younger, and is not here.)

| Command | What it does |
|---|---|
| `makeall` | updates everything: gets each new release, puts your changes on it, builds it, installs it |
| `makeall dwm` | builds and installs `dwm`, also when there is no new release |
| `makeall -n` | only says what has a new release, and how long it takes to build; each Saturday, `cron` mails you this |
| `makeall -d dwm` | removes `dwm` |
| `makeall -b dwm` | goes back to the version of `dwm` before the last build |
| `makeall -cmp dwm` | builds `dwm`, says what differs from the one that is installed, and installs nothing |
| `makeall -r dwm` | builds nothing, deletes what the recipe of `dwm` now says to delete, and links a new setting beside it |
| `makeall -u` | builds nothing, and sends the installed packages to GitHub, where `install` gets them |

At the end of a full update, `makeall` also builds again the packages that were built longest ago, as
many as fit into 10 minutes. A build can break when something else in the system changes, and so you
learn it before a new release needs that build. This is only for now, because `makeall` is young, and
its builds still break. When it is mature, this goes. What was compiled once is kept, so it takes a
third of the time to build a package again.

Only one `makeall` works at a time, and a second one waits: two together can fill the memory of
a small computer, and stop it for hours. If a package fails, the installed one stays as it was.
If the power fails, run `makeall` again: it goes on from there. At its end, it tells you what
only you can decide, such as the purpose of a new file. It also names the programs that run as
they were before: log in again, or restart the computer, and they are the new ones.
Super+Shift+Q does both. Its `Update, then shut down` is for bedtime, once `makeall` can be left
alone: see "Work in progress".
[`man makeall`](root/usr/man/man8/makeall.8) has the details.

A package is a directory: `cmd/<name>` for a command, `lib/<name>` for a library, `games` for
the games, `sys` for the kernel, `root` for the files that this repository itself supplies. `cmd`
itself is a package too, for our own small commands, each a file, such as `cmd/mount.c`, as in v7.
You write two things there: `build`, the recipe, and your changes to the source, which
`makeall` saves as patches. Its settings lie there too, in `etc`. `makeall` makes all the rest. This is the full recipe of xrandr, which
lists the screens:

```
# xkeystone needs the nickle interpreter
git=https://gitlab.freedesktop.org/xorg/app/xrandr.git
ref='tags/xrandr-1.*'
deps=libX11
rm=bin/xkeystone
```

[`man recipe`](root/usr/man/man5/recipe.5) explains each name that a recipe can use.

There are three kinds of programs:

1. **Static**, with musl: the programs that you need to repair the others, each program that
   needs no library, and each whose libraries no dynamic program needs.
2. **Dynamic**: the other programs that are built here.
3. **Already built** by their developers. Each has its own directory in `/usr/lib`, and a
   link to its command in `/bin`. If it is only one file, it is in `/bin`.

### To add a package

1. **See if this work is done here already.** `man hier` has a line for each program, and
   `git log -i --grep=<name>`, in `/usr/src`, says if somebody has looked at this one before.
2. **Write its recipe**, `cmd/<name>/build` or `lib/<name>/build`, or let Claude write it.
   [Repology](https://repology.org) names all the systems that have it. Two programs can have one
   name, so see first that it is the same. Then see how they build it:
   [CRUX](https://crux.nu/portdb/), whose recipes are the most like ours,
   [KISS](https://codeberg.org/kiss-community/repo),
   [Alpine](https://gitlab.alpinelinux.org/alpine/aports),
   [Void](https://github.com/void-linux/void-packages/tree/master/srcpkgs) and
   [oasis](https://github.com/oasislinux/oasis/tree/master/pkg). "Where a file goes", in
   [hier(7)](root/usr/man/man7/hier.7), says if it belongs in `/bin` or in `/etc`.
3. **Build it, and install nothing**: `makeall -cmp <name>`. It names each file that the package
   would bring, and the directory where all of them are now. Delete with `rm`, in the recipe, those
   that nobody here needs. `try /usr/src/tmp.<name> <name>` runs it from there.
4. **Install an older release**, in `/usr/src`. `./cmake -n cmd/<name>` prints the newest one, and
   shows how to write it, as `2.5.2` or `refs/tags/v34`. `./cmake cmd/<name> <version>` builds the
   older one, and installs it. If the program has no releases, name an older commit, by its whole
   number.
5. **Try it**, as you will use it. A program can build without an error, and not start: `quark`
   asked for a user that is not here. The next sections say how to change its source. To build it
   again, run `./cmake cmd/<name>`. From now on `makeall` starts each new release, types to it, and
   keeps the old one if something is lost: you have to write nothing for that.
6. **Run `makeall <name>`**, which updates it to the newest, and moves your changes there. Only then
   is the recipe finished: that of `nroff` built its first release well, and failed at the next one.
   Try the program again.
7. **Say what each new file is for.** `makeall` names those that hier(7) does not explain. Write a
   line for each in `root/usr/man/man7/hier.7`, and run `makeall root`. If it names nothing more,
   all is well.
8. **Commit**: `git add cmd/<name> root`, and `git commit`. Git leaves out what `makeall` keeps
   there for itself. If you have your own copy on GitHub, the next `makeall` sends the package
   there: before its commit, it stays with you.

There is one program for each job, and `makeall` refuses two packages with the same file. The
recipe of the worse one deletes it, and says why.

A command that you write yourself needs no recipe: put its source in `cmd`, as `<name>.c`, and its page
beside it, as `<name>.1`, or as `<name>.8`, if it belongs in `/etc`. Then run `makeall cmd`. A script goes
into `root/bin`, and its page into `root/usr/man/man1`: run `makeall root`, once, as `/bin` gets a link to
the script. One that is of use to some, but not to everybody, as `dl`, goes into `root/usr/lib/useful` in the
same way. What only you need stays in `~/local/bin`.

To try a program, you need no recipe: `try <command>` gets it from Alpine, with all that it needs,
and runs it. If it is written in Python, `pypi <name>` gets it into your home. Both delete it with
`-d <name>`.

### To remove a package

Run `makeall -d <name>`. It refuses if another package needs this one, or one of its
libraries. At its end, it names the settings, the scripts and the lines of `hier(7)` that
still speak of the package, or of its commands. Delete those, and commit.

### To change a program

Edit its source in `src`, commit there, and build it. For example, larger letters in `st`:

```
cd /usr/src/cmd/st/src
vis config.def.h
git commit -a -m 'larger letters'
makeall st
```

(The first time, git asks who you are, and shows the commands that tell it.)
`makeall` saves your commits as patches beside the recipe, and puts them on each new release. Now try
the program. If it is good, commit the patches too:

```
cd /usr/src
git add cmd/st
git commit -m 'st: larger letters'
```

`makeall` does not do this for you, because it does not know if the change is good. It also does not
know if the change has other parts, such as a setting, a page or the recipe, which go into the same
commit. If you have your own copy on GitHub, `git push` sends it there.

If a release does not agree with your patches, `makeall` stops, and says what to do. The other small
systems often had the same problem before: see how they changed the program.

To take a change back, find its commit, and undo it:

```
cd /usr/src
git log cmd/st
git revert <the first letters of the commit>
makeall st
```

### To change a setting

The settings of a program lie beside its recipe: those of `lf` are in `cmd/lf/etc/lf`, and `/etc/lf`
has links to them. The scripts of the system, as `menu` and `status`, are in `root/bin`, and `/bin` has
links to them. So what you change there counts at once, without `makeall`. If it is good, commit it.

What is yours alone goes into `~/local/etc`, in a file of the same name: an alias into `shell/kshrc`, a
key of `mpv` into `mpv/input.conf`. It adds to the settings of the system, and wins. (`vis` and `htop`
then read only yours.) Your home is private, and this repository is not.

What the start reads is a copy, in `root/etc`. Edit it there, commit, and run `makeall root`, which
installs it in `/etc`. If you changed `/etc` itself, it stops, so that you do not lose that change. To
run a command at set times, add a line to `root/etc/crontab` in the same way: `cron` sees the change
within a minute.

The people, the disks, the drivers and the keyboard of your computer are in `/etc` alone, and `makeall`
keeps them. To add a person, see [`man 5 passwd`](root/usr/man/man5/passwd.5), and to add a disk,
[`man fstab`](root/usr/man/man5/fstab.5).

### To change the kernel

`/etc/drivers` names the drivers of your computer, and their firmware. `install` writes it with
`sys/fit`, from what the ISO used. The other options, the same for each computer, are in
`sys/config`. To change one, write its line in one of the two, and run `makeall sys`: see
`man makeall`.

### To undo a bad update

Run `makeall -b <name>`. It puts back the last version in a second, and passes over the bad
release until there is another. If the terminal does not start, press Ctrl+Alt+F2 and log in
there. Two packages can stop the computer itself:

- **The kernel.** Turn the computer off and on, and press the key of the boot menu (step 4 of
  the next section). Choose `Research Linux, old kernel`, the kernel that ran before. Then run
  `makeall -b sys`, and the usual entry starts that kernel too.
- **musl.** The dynamic programs share it, and the static ones have it in them. If only the
  dynamic programs fail, run `makeall -b musl`, which uses static programs alone. If the shell,
  `doas` and `mv` fail too, go into the system from the ISO (see "To repair the system"), and
  copy the files back from the `old` directories, `cmd/old`, `cmd/*/old` and `lib/musl/old`.

## Installing it

`install` puts the system on a full disk. It gets the packages, already built, from the
release named `packages` of this repository. It builds only the kernel, because a kernel has
the drivers of one computer, and mesa, if the packed one has no driver for your graphics card.
It runs on the installation disk of Arch Linux, which knows the hardware.

1. **Get the ISO of Arch**, the current one, from
   [archlinux.org/download](https://archlinux.org/download/), or with
   `curl -fLO https://geo.mirror.pkgbuild.com/iso/latest/archlinux-x86_64.iso`.
2. **Write it to a USB stick.** This erases the stick. `lsblk` shows its name. Use the full
   device (`/dev/sdb`), not a part of it (`/dev/sdb1`). As root, on Linux:
   `cat archlinux-x86_64.iso >/dev/sdb; sync`. On Windows or macOS, use
   [balenaEtcher](https://etcher.balena.io).
3. **Turn off Secure Boot** in the settings of the firmware. To open them, press a key when
   the power comes on, often F2 or Del. The new kernel has no signature, and Secure Boot
   does not start such a kernel.
4. **Start the computer from the stick.** Press the key of the boot menu when the power comes
   on, often F12, F11, F8 or Esc. Choose the UEFI entry of the stick. In the menu of Arch,
   press `e`, add ` firmware_class.dyndbg=+p` to the end of the line, and press Enter. With
   this option, the kernel names each firmware file that a driver loads, and `install` reads
   those names.
5. **Join the network.** A cable needs nothing from you. If you will use Wi-Fi, join your network
   now: the new system learns it here, and you can add others later. `iwctl device list` shows
   the name of the device, if it is not `wlan0`.

   ```
   iwctl --passphrase '<password>' station wlan0 connect '<network>'
   ```

6. **Run `install`.** Save it to a file first, because it reads your answers from the
   keyboard:

   ```
   curl -fLo install https://tinyurl.com/researchlinux
   sh install
   ```

   It asks for the disk (40 GB or more), your time zone, your user name and two passwords, one
   for root and one for you. **It erases the disk** after you type `yes`. Then it works alone,
   for about an hour on an old laptop, and most of it is the kernel. Its last line shows the
   minutes of the step, the megabytes that came from the network, and what it does now: while
   it changes, all is well. If it stops, the screen shows why, and `/mnt/usr/<you>/install.log`
   has the rest. Correct that, and run it again on the same disk: it continues where it stopped.
   To start from nothing, run `wipefs -a` on the disk first.
7. **Start the computer again**, without the stick. Log in on the first console, and X
   starts.

After the installation:

- **Type `learn`**, if these commands are new to you. It teaches files, the editor `ed`, pipes, papers and C,
  a small step at a time: it explains, you do it, and it checks.
- **Read what `install` said.** It names on the screen each package that failed: run
  `makeall <name>`. If it was mesa, X works, but slowly, as your graphics card has no driver.
  AMD's (radeonsi) and Nvidia's (nouveau) build without LLVM, and newer Intel's (iris) needs it
  to build. `install` also names each firmware file and driver that it could not add.
  linux-firmware does not have the sound firmware of Intel laptops since about 2019, for
  example.
- **Correct** the lines of `hier(7)` that are not true on your computer: `makeall` names them.
- **Name your keyboard**, if it is not American. Add this to `/etc/xorg.conf`, after an empty line and
  with the letters of your country, and log in again. The console, where you log in, stays American, as
  that of the ISO is.

  ```
  Section "InputClass"
  	Identifier "keyboard"
  	MatchIsKeyboard "on"
  	Option "XkbLayout" "de"
  EndSection
  ```
- **Run `setmail`**, if you want to write to people elsewhere, or to send them patches. It asks
  for your address, its password and your name: `man mail` says where to get the password.
- **Make your own copy of this repository**, if you want to keep your changes on GitHub, and
  to install them on other computers: `man makeall` says how.

### What install does

It makes two parts on the disk: `/boot` (512 MB), which the firmware reads, and the root, with
a swap file of 8 GB. One part in 100 of the root is only for the system, so that it still works
when your files fill the disk. It unpacks the packages, clones this repository into
`/usr/src`, and writes your name, your disk, your time zone, your passwords and your Wi-Fi
networks in `/etc`. Then it builds a kernel with the drivers and the firmware that the ISO used on
your computer. It also asks the packed mesa for your graphics card, and builds another if that one
does not know it.

Last, it puts two entries first in the boot menu of the firmware: `Research Linux`, and
`Research Linux, old kernel`. There is no boot loader. If the firmware loses these entries one day,
it finds the kernel all the same, as a copy of it is where each firmware looks (`/boot/efi`). If the disk of another system is in the
computer, choose it in the same menu. On the ISO, `efibootmgr -o` changes the order.

### To repair the system

If it does not start, go into it from the ISO, as yourself:

```
mount /dev/<disk>2 /mnt; mount /dev/<disk>1 /mnt/boot
for d in dev sys; do mount --rbind /$d /mnt/$d; mount --make-rslave /mnt/$d; done
mount -t proc proc /mnt/proc; mount -t tmpfs tmpfs /mnt/tmp
chroot --userspec=1000:998 /mnt /bin/env -i HOME=/usr/<you> USER=<you> PATH=/bin TERM=$TERM /bin/ksh -l
```

To leave, type `exit`, then `umount -R /mnt`.

## Your files

Your settings, data and scripts are in `/usr/<you>/local`. `install` copies `home/local` there, which
has bookmarks, feeds and addresses, to begin with. What serves everybody is not in your home, but in
the system: "To change a setting" says where. Two pages explain the rest:

- [`man intro`](root/usr/man/man1/intro.1): the keys, the menus that open with one (Bluetooth,
  Wi-Fi, disks and phones), what our patches add to the shell, your scripts, bookmarks, and films
  on your television.
- [`man environ`](root/usr/man/man5/environ.5): which directory is for what.

The computer remembers each Wi-Fi network that you join, and joins by itself the strongest one
that it knows. Super+Shift+I joins a new one. While a cable is in, the computer uses it in the
place of Wi-Fi.

### When something is wrong

- *The internet stops*, usually after large downloads, and the bar shows `[ ! ]` after WIFI. Run
  `netdiag` before you restart. It writes the state of the network to `~/local/var/state`, then
  tries some repairs.
- *The computer does not answer*, for example when the memory is full. Hold Alt, and tap
  SysRq (PrtSc, on some keyboards with Fn). Keep Alt down and press `f`: this stops the
  program that uses the most memory. If this does not help, press `s`, `u` and `o` in the
  same way, some seconds apart. This writes the disks and turns off the power. It is safer
  than the power button.
- *The bar shows `[ ! ]` after DISK, and you cannot save.* The disk made an error, and the kernel
  now only reads it, so that the damage does not grow. Restart: the start mends the files. If it
  happens again, copy your files to another disk, because this one is near its end.
- *The battery is almost empty.* Below 25% the bar shows `[ ! ]`. Below 5% the computer turns
  itself off.

## Status

The system comes from archinstall, which put Arch Linux on a computer with the same settings.
It keeps the history of that repository. It grew inside Arch, in phases, all done by December
2026:

- [x] 0. The dotfiles run on sbase and ubase.
- [x] 1. The base and the kernel, built on Arch with its compiler.
- [x] 2. glibc, binutils and gcc, so the system builds itself, in a chroot.
- [x] 3. X: dwm, st and dmenu, tested in Xephyr.
- [x] 4. Sound, Bluetooth and video.
- [x] 5. GTK and the upstream binaries.
- [x] 6. A partition of its own, dual-booting with Arch, since deleted.
- [x] 7. The rest of the programs.
- [x] 8. musl in the place of glibc, for all that is built here.
