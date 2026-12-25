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
| how we make the system better | [tests/README.md](tests/README.md) |

## The idea

### The system is the one program

The system is a body, and its programs are the organs: an init, a kernel, a shell, the core
utilities. Imagine that the heart wants a part of its own that thinks, as the brain does, and
another that cleans the blood, as the kidneys do. It is then a body inside the body.

This is the problem with systemd. It has its own boot loader, its own clock, its own init,
and its own timers in the place of cron. If it is truly a "system", then *systemd is the real
operating system*, inside the other one. A true system cannot use it as an organ, because it
is almost a body itself. There are only two choices: a system without it, or systemd-OS.

Research Linux wants to be its own system. So each of its parts has one purpose. init does
init, the shell does the job of the shell, and that is all.

### A part that does the work of others makes them useless

This is the first evil that comes when people do not see that the program is the system. Rob
Pike and Brian Kernighan describe it in
[Program design in the UNIX environment](https://harmful.cat-v.org/cat-v/unix_prog_design.pdf)
(1984). `cat` joins files. Berkeley gave it the option `-n` to number lines, but that is the
job of `pr`: in System V, and here, `cat file | pr -n` does the same.

People answer that the option is faster, because it needs no second program and no pipe. This
is not true. Berkeley's `cat` has not only `-n`, but `-s`, `-b`, `-v`, `-ve` and `-vt`. The
research `cat` has none of them, and is "about five times faster" at its real job. It copies
large blocks, where an option can make it look at each byte.

With its options, `cat` is not `cat` now, but a small body of its own. It takes the jobs of
`pr`, `awk` and others, and *makes them useless*: if `cat` does what they do, why have them?
Everything that other programs do can go into yours. Then there is no reason for core
utilities, for pipes, or for a shell that joins them. They make sense only in a Unix system,
and lose it when each new program makes the wheel again.

### The selfish force and the organic force

So systemd needs no cron, no GRUB and no `ntpd`, and `cat` needs no `pr` and no `awk`. Do they
need nothing of Unix? They do. systemd needs the kernel, and `cat` needs an init that brings
the system to where `cat` can run. This is selfishness, in the everyday sense. Such a program
does not want to serve the system. It cares for the system only as its host, as in the joke
that Linux is a wrapper to run Emacs. Many people treat society so: it is there to serve them,
not they to serve it. They obey its rules only because a fight would hurt them too, and in
their hearts they resent it.

Two opposite forces thus fight inside a Unix-like system:

- **The selfish force** is the people who care only for a system of their own. They push to
  change Unix, and to remove what is in the way of theirs. In the end theirs is the real one.
  What was in Unix is gone, or is there only to serve the new design.
- **The organic force** keeps old promises, and so keeps the system whole. It cannot change
  things every two days, because that breaks what people expect. This is why a system of the
  1970s is still the same in 2026. It comes from a time when a file name had 14 letters at
  most, and commands had two, because people typed everything. But it is not fully the same.
  Modern needs, such as graphics and sound, had to go somehow into the old ways. If not, the
  system would change until nobody knew it, and we would repair our work every two days again.

Pike and Kernighan saw the two forces meet, but had no name for them. Berkeley wanted to make
Unix into its own idea of Unix, and never could, because the system *must* keep its old ways.
So the tools of POSIX live beside those of GNU, each of which seems to do the jobs of ten.
`awk` and the shell live beside Perl, which does most of what both do.

The result is *dependency hell*. You want to install program X, and you have `awk` and `sh`.
But its programmer used Perl for some small edits in the build, which `awk` could do. So you
need Perl. Perl needs Y, which you do not have, and Y needs more. Your system becomes ten
times larger. The other choice is a clean system, as Unix v7 was, but those days are past.

### Unix whole, or not at all

You can accept Unix whole, or change it until it is not Unix. There is nothing between. If you
want programs that are like systems, such as Emacs, why have `neomutt`, when Emacs reads mail?
Why have `newsraft`, when Emacs reads news? Each part must go or change, until Emacs is the
real system. If you keep the Unix philosophy, then Emacs has no purpose, and is even strange
to imagine.

Emacs tried to swallow Unix, to be the new system. Now Unix fights to swallow Emacs, as a body
fights a virus with its *antibodies*. Each of the two forces tries to destroy the other, and
they find no balance. There is no place to rest. There is only an endless attempt to reach
peace, by the end of the force that threatens one's life.

### One idea, not rules

Good code does not come from separate rules. It comes from this one idea, and the rules follow
from it. You do not need to learn them from books. If you think in this way, you have *no
choice*, because the answer is obvious. A person who wants something needs no rule that says
"if you fail, try again". In the same way, a person who sees the system as a body can design it
in only one way: the Unix way. We believe that this image is the philosophy of Unix, which
nobody said aloud. Without this root, a rule is useless:

- **Code is short.** Why? Because a program does not do much. `cat` needs only some lines.
  Each other thing that you can do to its text is another program, which is short for the same
  reason: it does its own job, and leaves the rest to others.
- **Do not write a new program: use those that exist.** Why? Because a shell script can do
  almost all that it needs with the core utilities, which sort, print, join, search and
  replace. So very many programs of Unix are only shell scripts, and they too become tools for
  newer scripts. They are like a library: what many scripts repeat goes into one script, and
  the others read it.
- **Each language is itself.** The heart works with the brain and the lungs, and is still a
  heart. The shell uses the core programs, C has only itself and its libraries, and Python has
  its modules. Two thousand lines of C can be twenty lines of shell, but a program that others
  stand on can deserve C. No language is better than the others, and *none must try to be
  another*.
- **Each language keeps its time.** The shell was not made for file names with spaces. If it
  had been, Stephen Bourne would have done what `rc` of Plan 9 did, which has only `$*` and
  only single quotes. This changes the design, which knows such names. It also changes the
  look: there are almost no quotes, which make code ugly and very hard to read. But the shell
  was born in the 1970s, so do not push modern habits into it. Its syntax expects names of one
  letter, or five at most, because of the screens of that time. Its makers did not imagine the
  long names that make a modern script a mess.

[STYLE.md](STYLE.md) puts a concrete light on this idea. It is not a book of laws. When you
are in doubt, the idea decides: the image of the body makes you think with care, and avoid bad
habits without trying.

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
| **Kernel.** The one program that touches the hardware. It lets the other programs use the hardware, and shares it between them. | Linux, with the drivers of this computer only, all in one file of 12 MB | `/unix`, one file of 51 KB, also made for one computer | Linux, with thousands of drivers in separate files. It loads only those that the computer needs, so one kernel runs on all computers |
| **init.** The first program that the kernel starts. It starts all the others. | sinit, `/etc/init` | `/etc/init` | systemd, which also watches them, and can start again those that fail |
| **Start script.** The list of commands that make the system ready. | `/etc/rc`, some 60 lines, one after the other | `/etc/rc`, 14 lines | No script, but systemd's units: small files, one for each service or task, which start side by side. Ubuntu has 470 |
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
| **Core utilities.** The skills of the computer: to join files (`cat`), sort lines (`sort`), find words (`grep`). The shell joins them into larger skills. | sbase and ubase of suckless, and four of OpenBSD's (`diff`, `patch`, `pr`, `col`) | The 153 programs of `/bin` | GNU's coreutils, findutils, grep, sed and more. In Ubuntu, the coreutils are now those rewritten in Rust |
| **awk.** A small language for text in columns. | `awk` of its authors | `awk` | `gawk` or `mawk` |
| **Editor.** You write text with it. | `vis`, and `ed` for scripts | `ed` | `nano` or `vim`, and a graphical one |
| **Pager.** It shows a long text one screen at a time. | `less` | None: many terminals wrote on paper | `less` |
| **Manual.** The pages that explain each program. | `man`, a short script, with `mandoc`; and v7's papers, in `/usr/doc` | `man`, a short script, with `nroff`; and papers, in `/usr/doc` | man-db, with groff. It can also search all the pages |
| **Character table.** The computer keeps numbers, not letters. The table gives each letter its number. | `/usr/pub/ascii`, and UTF-8 for the letters of all languages | `/usr/pub/ascii` | `man ascii`, and UTF-8 |
| **Archives.** Many files in one, made smaller. | `tar` (of libarchive), `gzip`, `bzip2`, `xz`, `zstd` | `tar`, for tapes, which made nothing smaller | GNU `tar`, `gzip`, `bzip2`, `xz`, `zstd` |

### How programs are made

| Part | Research Linux | Unix v7 | Typical Linux |
|---|---|---|---|
| **Compiler.** It translates C, which people read, into the instructions that the processor obeys. | `cc`, which is GCC | `cc`, by Dennis Ritchie | GCC or Clang, if you install it: most people do not need one |
| **Assembler and linker.** They make the instructions into a file, and join files into a program. | `as` and `ld`, of GNU binutils | `as` and `ld` | The same as here, with the compiler |
| **C library.** The code that all C programs need, for example to open a file or print a line. | musl, copied into each static program, and shared by the others | `libc.a`, copied into each program | glibc, shared by all |
| **Other libraries.** Code that many programs need, for example to draw a letter. | `/lib`, where each library has one name | `/lib` and `/usr/lib`, 13 in all | `/usr/lib`. A library has its full version in its name, and a link with a shorter one, so that two versions can be there together |
| **make.** It knows which files come from which, and makes again only the old ones. | GNU `make`, and Meson or a finished `configure` before it for many packages | `make` | The same as here, and CMake, if you install them |
| **Sources.** The text that the programs are made from. | `/usr/src` | `/usr/src` and `/usr/sys` | Not on the computer, but one command gets them: `apt source` |
| **"Package manager".** It adds, updates and removes programs. | `makeall`, a script that makes them from their sources, in minutes or hours | `makeall`, a script that made all the commands | `apt` or `dnf`, which get programs that the distribution made and signed, in seconds |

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
| **Messages.** Short notes that programs show you. | `notify-send` | `write` and `wall`, from other people | The desktop's |
| **Web.** | Firefox | None | Firefox or Chrome |
| **Documents.** | `mupdf` to read, Microsoft's Word on the web to write | `troff`, which made pages for a typesetting machine | LibreOffice and a PDF viewer |
| **Pictures, films and music.** | `nsxiv`, `mpv` and `cmus` | `graph` and `plot`, which drew curves; no films or music | The desktop's |

### The administration

| Part | Research Linux | Unix v7 | Typical Linux |
|---|---|---|---|
| **Settings.** Text files that you edit. | `/etc`, some 40 entries, programs included | `/etc`, 18 entries, programs included | `/etc`, 172 entries in Ubuntu. The desktop also has a program for settings |
| **Users.** Who can log in. | `/etc/passwd`, `/etc/group` and `/etc/shadow` | `/etc/passwd` and `/etc/group` | The same as here, and PAM, which can also ask a server or a fingerprint reader |
| **root.** The user who can do everything. You become root for one command. | `doas` and `su` | `su` | `sudo`, `su` and polkit |
| **Jobs at set times.** | `cron` | `cron` | systemd's timers, and `cron` |
| **Mail.** Letters between the users of one computer, and from its programs. | `mail`, and `calendar`, which reminds you of dates | `mail` and `calendar` | None: people read their mail on the web, or in Thunderbird, if they install it |
| **Log.** What the programs say when nobody looks. | None: errors go to the console, and are lost when you turn off the computer | `/usr/adm/messages`, for errors of the hardware | journald, a part of systemd, which keeps all; Ubuntu also has rsyslog |

## Principles

1. **Each file has a meaning.** You do not ignore a nose or an appendix because it is small:
   it is in the body, so you give it a name and study it. In the same way, each file is
   important because it is in the system. v7's `hier(7)` described its directories, its
   libraries and its files. The aim is that ours describes every file outside your home. This
   is not possible with the 44,000 files of Arch's `/lib`. It is possible here, because we
   answer for each file that goes in. If nobody can say what a file is for, it goes out.
2. **You do not depend on the developer.** Almost all is built from source, so you can mend a
   program today. transmission shows why: its downloads stopped at 99% for nine months, and
   no release corrected this (December 2026).
3. **Programming is easy.** Ordinary people cannot program complex things: they need short
   programs. You can check all of a change to a program of 10 lines, but not to one of 41
   million lines. Small parts also build in seconds, and it is easy to know how they work
   together. What you can understand is also what is beautiful.
4. **Static linking.** A static program has its libraries in it. It starts faster, and it
   needs no other file, so no update can break it. There are exceptions, which we do not
   like. They come from the selfish force: see "Work in progress".
5. **Principled coding.** You write good code when you understand why it is as it is, not
   when you obey rules. The shell alone has four *mantles*, from v7's to Korn's. A script
   wears one of them, from its first line to its last: see [STYLE.md](STYLE.md).
6. **A grandmother can do the administration.** To add, remove or update a program is one
   command, or a file of a few lines.
7. **Better than the other small systems.** The aim is to be smaller and easier than oasis,
   Morpheus, CRUX and KISS. We must study them, and come nearer to v7 than they do. v7 is
   still better than all of us.
8. **Limits are good.** They are not there to make life hard. In a system that is one body,
   most features make no sense in the place where people put them. Nobody forbids `cat -n`:
   there is no reason for it.

## What is not here

[suckless](https://suckless.org/sucks/) and [cat-v](https://harmful.cat-v.org/software/) explain
why these programs are harmful. If a package needs one of them, look first for another package,
for example among [those that suckless recommends](https://suckless.org/rocks/), then for another
way to build it.

- **systemd** and its parts (udev, logind, journald). sinit, `/etc/rc`, `hotplugd` and
  `login` do their work. libudev-zero answers the programs that ask for udev.
- **autoconf, automake and libtool.** If the git repository of a package has only
  `configure.ac`, the package comes from its release, which has a finished `configure`.
- **CMake.** A package that needs it is built without it by its recipe (transmission), or
  replaced: the IJG's libjpeg is here for libjpeg-turbo.
- **glibc.** musl does its work, in one file of 0.6 MB. Only ScanTailor brings a glibc, for itself: see
  "Work in progress".
- **DRM.** The films of Netflix and similar sites need Widevine, which Google makes for glibc
  only. They do not play here.
- **PAM.** `login`, `su` and `doas` read `/etc/passwd` and `/etc/shadow` themselves.
- **Perl.** No package needs it to build or to run. Only the manual pages of some programs
  need it, and those pages are not here.

## Work in progress

These parts do not agree with the principles. Each one stays for a reason, and must go when
the reason goes.

| What | Why it stays for now |
|---|---|
| **ScanTailor's glibc** | ScanTailor's makers build it for glibc only, so it brings one, from Debian, in its own directory. It goes when ScanTailor is built here, or replaced. Qt 5, which it needs, accepts this system, but nobody has built it here yet: that takes an hour or two. |
| **Dynamic programs** (62 of the 202 in `/bin`, December 2026) | Some load code while they run (the graphics drivers, GTK, `cmus`, Python), so they need shared libraries. The others share those libraries, because we do not keep one library twice. A library that only one program uses goes into that program: see `man recipe`. |
| **D-Bus** | Only its library is here, and no program speaks on it: Firefox and GTK do not start without the library. |
| **GLib and GTK** | Firefox needs GTK, and GTK needs GLib. GTK can go only with Firefox, which has no other way to draw on Linux. |
| **systemd's interfaces** | systemd is not here, but Xorg and libinput ask questions of its library, libudev. libudev-zero, which is small, answers them. |
| **GNU's tools** | GCC, binutils and `make` build the system. The builds of the kernel and of many packages need GNU's `grep`, `sed`, `m4` and `bison`, which are in `/usr/lib/build`, out of your way. Claude Code needs `bash`. |
| **Python** | Meson, which builds many of the libraries, is a Python program. So are `yt-dlp`, and `films`, which shows your films to a television, and scripts that the builds of mesa, GLib and libxcb run. |
| **Programs that come already built** | Firefox and Node take too long to build on this computer. Void Linux builds Firefox for musl, and we take it from there, and `adb` too. Node and `lf` come from their developers: `lf` needs Go's compiler, which is far larger than it. ScanTailor needs CMake. |

## How we work on it: the tests

`tests/` holds one file for each kind of inspection: is the system near to v7, is it healthy,
does it hold files that nothing uses, is its code clean. Start Claude Code in `/usr/src`, and
tell it "do the next test", or "do test 03". It does one test in a session, corrects what is
wrong, asks you about what changes the design, and writes a line in `tests/log`.
[tests/README.md](tests/README.md) gives the procedure.

Claude Code reads this file and `STYLE.md` without help: `CLAUDE.md` loads them here, and
`home/local/etc/claude/CLAUDE.md`, its instructions for all projects, loads them everywhere. A
hook, `home/local/etc/claude/tidy`, runs each time Claude stops. If Claude changed files, the hook
gives it the rules for scripts and the lines that break them. Another, `home/local/etc/claude/recall`,
runs before each command of Claude's. It names what in the command does not work on this
system, from the list in `tests/slips`.

## How we build it: makeall

In v7, `/usr/src/cmd/makeall` was a short script that made each command from its source. Ours
does the same for the full system, and gets the new releases too.

| Command | What it does |
|---|---|
| `makeall` | updates everything: gets each new release, puts your changes on it, builds it, installs it |
| `makeall dwm` | builds and installs `dwm`, also when there is no new release |
| `makeall -n` | only says what has a new release, and how long it takes to build |
| `makeall -d dwm` | removes `dwm` |
| `makeall -b dwm` | goes back to the version of `dwm` before the last build |
| `makeall -r dwm` | builds nothing, and deletes what the recipe of `dwm` now says to delete |
| `makeall -u` | builds nothing, and sends the installed packages to GitHub, where `install` gets them |

Only one `makeall` works at a time, and a second one waits: two together can fill the memory of
a small computer, and stop it for hours. If a package fails, the installed one stays as it was.
If the power fails, run `makeall` again: it goes on from there. At its end, it tells you what
only you can decide, such as the purpose of a new file. It also names the programs that run as
they were before: log in again, or restart the computer, and they are the new ones.
Super+Shift+Q does both, and more: at bedtime, choose `Update, then shut down`.
[`man makeall`](root/usr/man/man8/makeall.8) has the details.

A package is a directory: `cmd/<name>` for a command, `lib/<name>` for a library, `sys` for
the kernel, `root` for the files that this repository itself supplies. You write two things
there: `build`, the recipe, and your changes to the source, which `makeall` saves as patches.
It makes all the rest. This is the full recipe of libass, with which `mpv` draws subtitles:

```
git=https://github.com/libass/libass
ref='tags/[0-9]*'
deps='freetype fribidi harfbuzz fontconfig'
```

[`man recipe`](root/usr/man/man5/recipe.5) explains each name that a recipe can use.

There are three kinds of programs:

1. **Static**, with musl: the programs that you need to repair the others, and each program
   whose libraries no dynamic program needs.
2. **Dynamic**: the other programs that are built here.
3. **Already built** by their developers. Each has its own directory in `/usr/lib`, and a
   link to its command in `/bin`. If it is only one file, it is in `/bin`.

### To add a package

1. Write its recipe, `cmd/<name>/build` or `lib/<name>/build`, or let Claude write it. See
   first how [KISS](https://codeberg.org/kiss-community/repo),
   [Alpine](https://gitlab.alpinelinux.org/alpine/aports),
   [Void](https://github.com/void-linux/void-packages/tree/master/srcpkgs) and
   [oasis](https://github.com/oasislinux/oasis/tree/master/pkg) build the package.
   [Repology](https://repology.org) names all the systems that have it.
2. Run `makeall <name>`. It names each new file that [hier(7)](root/usr/man/man7/hier.7) does
   not explain. Say there what the file is for. If you cannot, delete it with `rm` in the
   recipe.
3. Commit.

There is one program for each job, and `makeall` refuses two packages with the same file. The
recipe of the worse one deletes it, and says why.

### To remove a package

Run `makeall -d <name>`. It refuses if another package needs this one, or one of its
libraries. At its end, it names the settings, the scripts and the lines of `hier(7)` that
still speak of the package, or of its commands. Delete those, and commit.

### To change a program

Edit its source in `src`, commit there, and run `makeall <name>`. It saves your commits as
patches, which you commit in `/usr/src`, and puts them on each new release. If a release does
not agree with them, `makeall` stops, and says what to do. The other small systems often had
the same problem before: see how they changed the program.

### To change a setting

The settings of the system are in `root/etc`. Edit them there, commit, and run
`makeall root`, which installs them in `/etc`. If you changed `/etc` itself, it stops, so that
you do not lose that change. To run a command at set times, add a line to `root/etc/crontab`
in the same way: `cron` sees the change within a minute. Your own settings are in
`~/local/etc`. Edit them there.

### To change the kernel

`sys/config` names the drivers of your computer. `install` writes it with `sys/fit`, from what
the ISO used. `man makeall` says how to change an option.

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
  copy the files back from the `old` directories, `cmd/*/old` and `lib/musl/old`.

## Installing it

`install` puts the system on a full disk. It gets the packages, already built, from the
release named `packages` of this repository. It builds only the kernel, because a kernel has
the drivers of one computer. It runs on the installation disk of Arch Linux, which knows the
hardware.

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

   It asks for the disk (40 GB or more), your user name and two passwords, one for root and
   one for you. **It erases the disk** after you type `yes`. Then it works alone for about an
   hour. If it stops, the end of `/usr/<you>/install.log` says why. Correct that, and run it
   again on the same disk: it continues where it stopped. To start from nothing, run
   `wipefs -a` on the disk first.
7. **Start the computer again**, without the stick. Log in on the first console, and X
   starts.

After the installation:

- **Read what `install` said.** It names on the screen each package that failed: run
  `makeall <name>`. It also names each firmware file and driver that it could not add.
  linux-firmware does not have the sound firmware of Intel laptops since about 2019, for
  example.
- **Commit** in `/usr/src` what `install` changed there for your computer. Later, `makeall`
  names the lines of `hier(7)` that are not true on it: correct them.
- **Set your time zone**, `TZ` in `root/etc/profile`. It is the rule of the zone itself, as in
  v7. On the ISO, `tail -1 /usr/share/zoneinfo/<zone>` prints it.
- **Name your graphics driver** in `lib/mesa/build`, and run `makeall mesa`. The recipe builds
  only the driver of Intel's Haswell (crocus). Without its driver, X works, but slowly. AMD's
  driver (radeonsi) and Nvidia's (nouveau) build without LLVM, and newer Intel's (iris) needs
  it to build.
- **Make your own copy of this repository**, if you want to keep your changes on GitHub, and
  to install them on other computers: `man makeall` says how.

### What install does

It makes two parts on the disk: `/boot` (512 MB), which the firmware reads, and the root, with
a swap file of 8 GB. It unpacks the packages, clones this repository into `/usr/src`, and
writes your name, your disk, your passwords and your Wi-Fi networks in the settings. Then it
builds a kernel with the drivers and the firmware that the ISO used on your computer.

Last, it puts two entries first in the boot menu of the firmware: `Research Linux`, and
`Research Linux, old kernel`. There is no boot loader. If the disk of another system is in the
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

`install` copies `home/local` to `/usr/<you>/local`, where all your settings, data and scripts
are. Two pages explain them:

- [`man intro`](root/usr/man/man1/intro.1): the menus that open with a key (Bluetooth, Wi-Fi,
  disks and phones), what our patches add to the shell, bookmarks, and films on your
  television.
- [`man environ`](root/usr/man/man5/environ.5): which directory is for what.

The computer remembers each Wi-Fi network that you join, and joins by itself the strongest one
that it knows. Super+Shift+I joins a new one. While a cable is in, the computer uses it in the
place of Wi-Fi.

### When something is wrong

- *The internet stops*, usually after large downloads. Run `netdiag` before you restart. It
  writes the state of the network to `~/local/var/state`, then tries some repairs.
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
