# Research Linux

Research Linux is a Linux system in the shape of Unix v7, the Research Unix of 1979. Where
v7 had an answer, this system uses it. Where that is not possible, `hier(7)` gives the
reason.

This repository is the full system. On the computer it is the directory `/usr/src`. Each
subject has its place:

| To learn | Read |
|---|---|
| what the system is, and how to use it | this file |
| what each file on the disk is for | [hier(7)](root/usr/man/man7/hier.7): `man hier` |
| all that `makeall` does | [makeall(8)](root/usr/man/man8/makeall.8): `man makeall` |
| why the system is as it is | [principles.md](principles.md) |
| what that means for code | [concrete_examples.md](concrete_examples.md) |
| how we make the system better | [tests/README.md](tests/README.md) |

## The idea

This is the short form of [principles.md](principles.md).

**The system is a body, and its programs are the organs.** The system is nothing apart from
its parts, as a body is nothing apart from its organs. Each organ does one job, and leaves
the other jobs to the other organs. The heart does not try to think, and the brain does not
try to pump blood.

**A part that does the work of other parts makes them useless.** `cat` joins files. Berkeley
gave it an option to number lines, which is the job of `pr`. If each program does all jobs,
there is no reason to have small programs, or pipes, or a system. systemd is the large
example: it starts the system, sets the clock, runs jobs at set times and keeps the log. It
is a second body inside the first.

**Two forces pull on Unix.** The *selfish* force wants the system to serve one program. The
*organic* force wants each program to serve the system, and keeps old promises. When they
meet, the system gets two tools for each job, and each tool brings more tools with it. There
is no stable middle: Unix is accepted whole, or it becomes something else.

**This is one idea, not a list of rules.** The principles below come from it. If a principle
is not clear, or does not agree with the idea, the idea decides.

## The anatomy

These tables show the parts of the system: what each part does, what does it here, what did
it in v7, and what does it on a typical Linux system. `man hier` goes through the same body
file by file.

### How the computer starts and stops

| Part | Research Linux | Unix v7 | Typical Linux |
|---|---|---|---|
| **Firmware.** A small program that is always in the computer. It runs when you turn on the power, and loads the first program from the disk. | UEFI, which loads the kernel directly | A program in read-only memory, which loaded `/boot`; that loaded `/unix` | UEFI (before, the BIOS), then a boot loader: GRUB or systemd-boot |
| **Kernel.** The one program that touches the hardware. It lets the other programs use the hardware, and shares it between them. | Linux, with the drivers of this computer only, all in one file of 12 MB | `/unix`, one file of 51 KB | Linux, with thousands of drivers in separate files |
| **init.** The first program that the kernel starts. It starts all the others. | sinit, `/etc/init` | `/etc/init` | systemd |
| **Start script.** The list of commands that make the system ready. | `/etc/rc`, some 70 lines | `/etc/rc`, 14 lines | Hundreds of systemd units |
| **Login.** It asks for your name and password, and gives you a shell. | `getty` and `login` | `getty` and `login` | A graphical login, with PAM and logind |
| **Stop script.** It stops the programs, and writes to the disk all that is still in memory. | `/etc/shutdown`, by `poweroff` | You typed `sync`, then stopped the machine | systemd |

### How the files are kept

| Part | Research Linux | Unix v7 | Typical Linux |
|---|---|---|---|
| **The tree.** The names under which you find files. It is made for people, not for the computer. Each directory holds one kind of thing, and has a short name, because you type it: `bin` holds the programs. | v7's tree | `/bin`, `/dev`, `/etc`, `/lib`, `/tmp`, `/usr` | The same, and `/opt`, `/run`, `/sbin`, `/srv`, `/var`, `/usr/local`, `/usr/share` |
| **File system.** The way the kernel writes the tree on the disk. | ext4 | v7's own, with names of 14 letters at most | ext4, Btrfs or XFS |
| **Device files.** The hardware, as files in `/dev`. To write to `/dev/tty` is to write on the screen. | The kernel makes them, and `hotplugd` gives them their groups | You made each one with `mknod` | The kernel and udev, a part of systemd |
| **Kernel files.** Files that are not on the disk. When you read one, the kernel answers a question. | `/proc` and `/sys` | None: `ps` read the kernel's memory | `/proc` and `/sys` |
| **Swap.** A place on the disk for what does not fit in memory. | `/dev/swap`, a link to a file | `/dev/swap`, a part of the disk | A file, a part of the disk, or compressed memory |
| **Disk repair.** It mends the tree after the power fails. | `e2fsck`, at each start | `icheck` and `dcheck`, by hand | `e2fsck` and others, at each start |

### What you type to, and its skills

| Part | Research Linux | Unix v7 | Typical Linux |
|---|---|---|---|
| **Shell.** It reads what you type, and starts the programs you name. It can also read its commands from a file, and that file is then a new program. | OpenBSD's `ksh` for you, `dash` for scripts | Stephen Bourne's `sh` | `bash` or `zsh` |
| **Core utilities.** The skills of the computer: to join files (`cat`), sort lines (`sort`), find words (`grep`). The shell joins them into larger skills. | sbase and ubase of suckless, and four of OpenBSD's (`diff`, `patch`, `pr`, `col`) | The 153 programs of `/bin` | GNU's coreutils, findutils, grep, sed and more |
| **awk.** A small language for text in columns. | `awk` of its authors | `awk` | `gawk` or `mawk` |
| **Editor.** You write text with it. | `vis`, and `ed` for scripts | `ed` | `nano`, `vim` or VS Code |
| **Pager.** It shows a long text one screen at a time. | `less` | None: the text was on paper | `less` |
| **Manual.** The pages that explain each program. | `man`, a short script, with `mandoc` | `man`, a short script, with `nroff` | man-db, with groff |
| **Character table.** The computer keeps numbers, not letters. The table gives each letter its number. | `/usr/pub/ascii`, and UTF-8 for the letters of all languages | `/usr/pub/ascii` | UTF-8 |
| **Archives.** Many files in one, made smaller. | `tar` (of libarchive), `gzip`, `xz`, `zstd` | `tar`, for tapes | GNU `tar`, `gzip`, `xz`, `zstd` |

### How programs are made

| Part | Research Linux | Unix v7 | Typical Linux |
|---|---|---|---|
| **Compiler.** It translates C, which people read, into the instructions that the processor obeys. | `cc`, which is GCC | `cc`, by Dennis Ritchie | GCC or Clang |
| **Assembler and linker.** They make the instructions into a file, and join files into a program. | `as` and `ld`, of GNU binutils | `as` and `ld` | `as` and `ld`, of GNU binutils |
| **C library.** The code that all C programs need, for example to open a file or print a line. | musl, copied into each static program; glibc, shared by the others | `libc.a`, copied into each program | glibc, shared by all |
| **Other libraries.** Code that many programs need, for example to draw a letter. | `/lib`, where each library has one name | `/lib` and `/usr/lib`, 13 in all | `/usr/lib`, where a library has up to three names |
| **make.** It knows which files come from which, and makes again only the old ones. | GNU `make` | `make` | GNU `make`, with autoconf, CMake or Meson before it |
| **Sources.** The text that the programs are made from. | `/usr/src` | `/usr/src` and `/usr/sys` | Not on the computer |
| **"Package manager".** It adds, updates and removes programs. | `makeall`, a script that makes them from their sources | `makeall`, a script that made all the commands | `pacman`, `apt` or `dnf`, which copy programs that others made |

### How the computer meets the world

| Part | Research Linux | Unix v7 | Typical Linux |
|---|---|---|---|
| **Network.** It joins the Wi-Fi network, and gets an address there. | `wpa_supplicant` and `sdhcp` | `uucp`, by telephone | NetworkManager or systemd-networkd |
| **Clock.** It sets the time. | `rdate`, each hour | You typed the date | systemd-timesyncd or chrony |
| **Sound.** It mixes the sound of the programs. | PipeWire | None | PipeWire |
| **Bluetooth.** Headphones and speakers without a wire. | BlueZ, with a `dmenu` menu | None | BlueZ, with the desktop's menu |
| **Keys.** It changes what a key does. | `keyd` | None | The desktop's settings |

### The screen

| Part | Research Linux | Unix v7 | Typical Linux |
|---|---|---|---|
| **Display server.** It lets many programs draw on one screen. | Xorg | None: a terminal showed one text | Wayland, or Xorg |
| **Window manager.** It puts the windows in their places. | `dwm` | None | GNOME or KDE |
| **Terminal.** The place where you type to the shell. | `st`, a program | A machine, which printed on paper or had a screen | GNOME Terminal or Konsole |
| **Menu.** You type some letters of a name, and choose. | `dmenu` | None | The desktop's menu |
| **Messages.** Short notes that programs show you. | `dunst` | `write` and `wall` | The desktop's |
| **Web.** | Firefox | None | Firefox or Chrome |
| **Documents.** | `mupdf` to read, OnlyOffice to write | `troff`, which made pages for a typesetting machine | LibreOffice and a PDF viewer |
| **Pictures, films and music.** | `nsxiv`, `mpv` and `cmus` | None | The desktop's |

### The administration

| Part | Research Linux | Unix v7 | Typical Linux |
|---|---|---|---|
| **Settings.** Text files that you edit. | `/etc`, some 40 entries | `/etc`, 18 entries | `/etc`, hundreds of files |
| **Users.** Who can log in. | `/etc/passwd`, `/etc/group` and `/etc/shadow` | `/etc/passwd` and `/etc/group` | The same as here, and PAM |
| **root.** The user who can do everything. You become root for one command. | `doas` and `su` | `su` | `sudo`, `su` and polkit |
| **Jobs at set times.** | `cron` | `cron` | systemd's timers |
| **Log.** What the programs say when nobody looks. | None: errors go to the console | `/usr/adm/messages` | journald, a part of systemd |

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
   when you obey rules. Each language has its own place. The shell uses the core programs. C
   has only itself and its libraries. Python has its modules. Two thousand lines of C can be
   twenty lines of shell, but a program that others stand on can deserve C. No language is
   better than the others, and *none must try to be another*, as the heart does not try to be
   the lung. The shell keeps the manners it took from ALGOL, and C keeps its own. The shell
   itself has three *mantles*: v7's, Heirloom's and Korn's. A script wears one of them, from
   its first line to its last ([test 04](tests/04-beautification.md) says which).
6. **A grandmother can do the administration.** To add, remove or update a program is one
   command, or a file of a few lines.
7. **Better than the other small systems.** The aim is to be smaller and easier than oasis,
   Morpheus, CRUX and KISS. We must study them, and come nearer to v7 than they do. v7 is
   still better than all of us.
8. **Limits are good.** They are not there to make life hard. In a system that is one body,
   most features make no sense in the place where people put them. `cat -n` is not forbidden:
   there is no reason for it, because `pr -n` exists.

## What is not here

suckless and cat-v explain why these programs are [harmful](https://harmful.cat-v.org/software/).
If a package needs one of them, look first for another package, then for another way to
build it.

- **systemd** and its parts (udev, logind, journald). sinit, `/etc/rc`, `hotplugd` and
  `login` do their work. libudev-zero answers the programs that ask for udev.
- **autoconf, automake and libtool.** If the git repository of a package has only
  `configure.ac`, the package comes from its release, which has a finished `configure`.
- **CMake.** A package that needs it is built without it by its recipe (transmission), or
  replaced: the IJG's libjpeg is here for libjpeg-turbo, and scrot for maim.
- **PAM.** `login`, `su` and `doas` read `/etc/passwd` and `/etc/shadow` themselves.
- **Perl.** No package needs it to build or to run. Only the manual pages of some programs
  need it, and those pages are not here.

## Work in progress

These parts do not agree with the principles. Each one stays for a reason, and must go when
the reason goes.

| What | Why it stays for now |
|---|---|
| **glibc** | The programs that come already built need it: Firefox, OnlyOffice, ScanTailor, Node, `adb`, and Claude Code. The programs that load code while they run (the graphics drivers, PipeWire, GTK, `cmus`, Python) need a shared C library, but it can be musl: Alpine runs them on it. Alpine also has Firefox, Node and `adb` for musl, and Claude Code has a build for it. OnlyOffice and ScanTailor have none. glibc can go when these two are replaced, or bring their own glibc, as GIMP does. |
| **Dynamic programs** (86 of the 215 in `/bin`, December 2026) | They share their libraries with the programs of the line above. A static `git` needs a second zlib, built with musl, and we do not keep one library twice. So a program is static when no dynamic program needs its libraries. |
| **`/lib64`** | One link. Each glibc program has the name `/lib64/ld-linux-x86-64.so.2` in it, because the rules for x86-64 fix that name. It goes with glibc. |
| **D-Bus** | BlueZ, `dunst` and Firefox send their messages through it. BlueZ is the one that holds it: it cannot be built without D-Bus, and nothing else here plays sound on Bluetooth headphones. |
| **GLib and GTK** | Firefox and OnlyOffice need GTK, and GTK needs GLib. BlueZ, `dunst` and WirePlumber need GLib too. GTK can go only with both of the first two, as Firefox has no other way to draw on Linux. |
| **systemd's interfaces** | systemd is not here, but Xorg, libinput and PipeWire ask questions of its library, libudev. libudev-zero, which is small, answers them. |
| **GNU's tools** | GCC, binutils and `make` build the system. The builds of glibc and the kernel need GNU's `grep`, `sed`, `awk`, `m4` and `bison`, which are in `/usr/lib/build`, out of your way. Claude Code needs `bash`. |
| **Python** | Meson, which builds many of the libraries, is a Python program. So is `yt-dlp`. |
| **Programs that come already built** | Firefox and OnlyOffice take too long to build on this computer. GIMP and ScanTailor need CMake or more. |

## How we work on it: the tests

`tests/` holds one file for each kind of inspection: is the system near to v7, is it healthy,
does it hold files that nothing uses, is its code clean. Start Claude Code in `/usr/src`, and
tell it "do the next test", or "do test 03". It does one test in a session, corrects what is
wrong, asks you about what changes the design, and writes a line in `tests/log`.
[tests/README.md](tests/README.md) gives the procedure.

Claude Code knows these documents without help. Its instructions for all projects
(`local/etc/claude/CLAUDE.md`) load `principles.md` and `concrete_examples.md`, and the
`CLAUDE.md` here loads this file. A hook, `local/etc/claude/tidy`, runs each time Claude
stops. If Claude changed files, the hook gives it the rules for scripts and the lines that
break them.

## How we build it: makeall

In v7, `/usr/src/cmd/makeall` was a short script that made each command from its source. Ours
does the same for the full system, and gets the new releases too.

| Command | What it does |
|---|---|
| `makeall` | updates everything: gets each new release, puts your changes on it, builds it, installs it |
| `makeall dwm` | builds and installs `dwm`, also when there is no new release |
| `makeall -n` | only says what has a new release |
| `makeall -d dwm` | removes `dwm` |
| `makeall -b dwm` | goes back to the version of `dwm` before the last build |
| `makeall -u` | builds nothing, and sends the installed packages to GitHub, where `install` gets them |

Run one `makeall` at a time. Each one uses all the processors, and two together can fill the
memory of a small computer and stop it for hours. If a package fails, the installed one stays
as it was.

### A package

A package is a directory: `cmd/<name>` for a command, `lib/<name>` for a library, `sys` for
the kernel, `root` for the files that this repository itself supplies.

| File | What it is |
|---|---|
| `build` | the recipe: some lines of shell |
| `*.patch` | your changes to the source |
| `src/` | the source: a git clone of the release, with your changes as commits on top |
| `files` | the list of what the package installed |
| `version`, `time` | the release it was built from, and how many seconds the build took |
| `old/` | the version before, for `makeall -b`. Only root can read it |
| `bad` | the release that you went back from |

git keeps only the recipe and the patches. `makeall` writes the rest.

There are three kinds of programs:

1. **Static**, with musl: the programs that you need to repair the others, and each program
   whose libraries no dynamic program needs.
2. **Dynamic**: the other programs that are built here.
3. **Already built** by their developers. Each has its own directory in `/usr/lib`, and a
   link to its command in `/bin`. If it is only one file, it is in `/bin`.

### A recipe

This is the full recipe of libass, with which `mpv` draws subtitles:

```
git=https://github.com/libass/libass
ref='tags/[0-9]*'
deps='freetype fribidi harfbuzz fontconfig'
```

A recipe sets some of these names:

| Name | Meaning |
|---|---|
| `git` | the repository of the developers |
| `ref` | what to follow there: `'tags/v*'` is the newest release (not a test release), `heads/master` is the development |
| `url`, `ver` | for a package that comes as a file and not from git. `url` is its address, with `$v` for the version. It starts with `https`: `makeall` refuses `http`, because what it gets runs as root in the end. `ver` is a command that prints the newest version (see below). With `ver` and no `url`, the package comes already built, and `build()` gets it |
| `tar` | which part of the file to unpack, as patterns and options of `bsdtar`, if the file has no top directory: `--exclude CVS usr.bin/diff` |
| `deps` | the packages that the build needs |
| `conf` | options for `configure`, `meson` or `make`. The build expands it when it starts, so `'LDFLAGS="$LDFLAGS"'` works. A line that continues on the next one must end in `\` |
| `static` | `musl` makes the programs static, and builds a library as an archive only. A library that only static programs use goes into `/usr/lib/musl` (see `conf` of `lib/libnl`) |
| `skip` | what the build does not read, and so is not in `src`: usually the tests. These are git's patterns: `arch/[!x]*`. One that starts with `!` stays |
| `rm` | what to delete from the installed files. The manual page of a program goes with it. `bin/*` deletes the test programs of a library. `lib/libfoo.*` deletes a library with its archive (`makeall` keeps an archive that is alone) |
| `build()` | a build of its own, if the standard one is not correct for the package. It installs into `$D` |

`ver` can use these commands:

- `latest <page> <name>` finds the newest file of that name on a download page.
- `listed <page> "<pattern>"` finds what is in the `\(…\)` of the pattern, on any page.
- `tag <repository> [<prefix>]` finds the newest tag `<prefix><number>`.

`build()` can use these commands:

- `std` is the standard build: `configure` of a release, or else `meson`, or else `make`.
- `pymod <directory>` installs a Python module.
- `unpack <address> <option>...` gets an archive and unpacks it with `bsdtar`'s options.
- `appimage <address> <directory>` unpacks an AppImage and does not run it.

Four things to know:

- A recipe does not change the source. A change to the source is a patch.
- Meson uses only libraries that are installed. If one is missing, an option left at `auto`
  goes off and nobody tells you. Turn on what you need: `-Dx11=enabled`.
- A `configure` that is written by hand, as that of `entr`, can ignore the options of `std`
  and install into `/usr/local`. `makeall` then stops, and names the files. Write a `build()`
  that ends in `make install PREFIX= MANPREFIX=/usr/man DESTDIR=$D`.
- A program written here (`cmd/clipkeep`) has no `git` and no `url`. Its source is beside its
  recipe, and its version is the last commit that changed it.

### To add a package

1. See how [KISS](https://github.com/kisslinux/repo),
   [Alpine](https://gitlab.alpinelinux.org/alpine/aports) and
   [oasis](https://github.com/oasislinux/oasis/tree/master/pkg) build it.
2. Write its recipe, `cmd/<name>/build` or `lib/<name>/build`. Claude can write it.
3. Run `makeall <name>`.
4. Read `files`. Put in `rm` each file that you do not use.
5. At its end, `makeall` names each new file that [hier(7)](root/usr/man/man7/hier.7) does not
   explain. Write there what the file is for. If you cannot say it, put the file in `rm`.
6. Commit.

There is one program for each job. If two packages install the same command, the recipe of
the worse one deletes it with `rm`, and says why.

### To remove a package

1. Run `makeall -d <name>`. It stops if another package needs this one. At the end it names
   the settings and scripts that still speak of the package.
   It also names the lines of `hier(7)` that are not true now.
2. Delete all those lines.
3. Commit.

To delete only some files of a package, add them to its `rm`. This has an effect at the next
build. If the build is long, delete the files from the disk and from `files` by hand, then
run `makeall -u <name>`.

A library goes when no program uses it. `readelf -d` of each program and library must not
show its name as `NEEDED`. A program can also load a library by name, so this search must find
nothing (with GNU's `grep`, because the system's has no `-r`):

```
/usr/lib/build/grep -rlF libfoo.so /bin /etc /lib /usr/lib
```

### To change a package

1. See how the systems named above change it. They often had the same problem before.
2. Edit its source in `src`, and commit there.
3. Run `makeall <name>`. It saves your commits as `*.patch`.
4. Commit the patches in `/usr/src`.

`git log upstream..` in `src` shows your changes. `makeall` does not build a `src` that has
changes without a commit, because it would lose them.

Sometimes a new release does not agree with your changes, and `makeall` stops. Correct the
conflict in `src`, run `git rebase --continue`, then `makeall <name>` again.

### To change a setting

The settings of the system are in `root/etc`, and `makeall` installs them in `/etc`:

1. Edit the file in `/usr/src/root/etc`, and commit.
2. Run `makeall root`. It stops if you changed the file in `/etc` itself, because it would
   lose that change.

To run a command at set times, add a line to `root/etc/crontab` in the same way. `cron` reads
it at the next start, or immediately after `doas pkill -HUP cron`.

Your own settings are in `~/local/etc`. Edit them there.

### To undo a bad update

```
makeall -b <name>
```

This puts back the version that `makeall` replaced last, in a second, and keeps the bad one: the
same command goes forth again. `makeall` then passes over the bad release, and builds the next
one. Packages that need a library of the bad version are built again.

It needs no program that uses glibc, so it can undo a bad glibc too. If the terminal does not
start, press Ctrl+Alt+F2 and log in there.

`makeall` keeps one version. To go back further, name the release in the recipe:
`ref=tags/v1.2.3`, or `ver='echo 1.2.3'`, then run `makeall <name>`.
`git ls-remote --tags <address>` shows the names. When a later release is good, remove the
change.

**A kernel that does not start.** Turn the computer off and on, and press the key of the boot
menu (step 4 of the next section). Choose `Research Linux, old kernel`. This is
`/boot/olinux`, the kernel that ran before. Then run `makeall -b sys`, and the usual entry starts
that kernel too.

**A bad musl.** The shell, `doas` and `mv` have it in them, so they cannot undo it. Go into the
system from the ISO (see the end of "What install does"), and copy the files back from the `old`
directories, `cmd/*/old` and `lib/musl/old`.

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
5. **Join the Wi-Fi network** that you will use. The new system uses only Wi-Fi, and knows
   only the networks that you join here. `iwctl device list` shows the name of the device, if it is not `wlan0`.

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

- **Commit** in `/usr/src` what `install` changed there for your computer.
- **Correct `hier(7)`** for the devices of your computer. `tests/hier` shows what is different.
- **Look in the log** for `makeall: failed:` (a package that failed: run `makeall <name>`) and
  for `nowhere to fetch` (firmware that linux-firmware does not have, as the sound firmware
  of Intel laptops since about 2019).
- **Set your time zone**, `TZ` in `root/etc/profile`. It is the rule of the zone itself, as in
  v7. On the ISO, `tail -1 /usr/share/zoneinfo/<zone>` prints it.
- **Name your graphics driver** in `lib/mesa/build`, and run `makeall mesa`. The recipe builds
  only the driver of Intel's Haswell (crocus). Without its driver, X works, but slowly. AMD's
  driver (radeonsi) and Nvidia's (nouveau) build without LLVM, and newer Intel's (iris) needs
  it to build.
- **To join another Wi-Fi network**, press Super+Shift+I. Without X:

  ```
  wpa_passphrase '<network>' '<password>' | doas sh -c 'cat >>/etc/wpa_supplicant.conf'
  wpa_cli reconfigure
  ```

### What install does

1. It makes two parts on the disk: `/boot` (512 MB), which the firmware reads, and the root,
   which holds all else, with a swap file of 8 GB.
2. It writes down what the ISO knows of the computer: the drivers, their firmware, the
   microcode of the processor and the Wi-Fi networks.
3. It unpacks the packages, and writes your passwords.
4. It clones this repository into `/usr/src` and writes your name, your disk and your swap
   file in `root/etc`. Then it runs `makeall root`, and `makeall sys` for the kernel.
5. It adds two entries to the firmware's boot menu, `Research Linux` and `Research Linux, old
   kernel`, and puts them first. There is no boot loader. If the disk of another system is
   in the computer, choose it in the same menu. On the ISO, `efibootmgr -o` changes the order.

To repair the system from the ISO, go into it as yourself:

```
mount /dev/<disk>2 /mnt; mount /dev/<disk>1 /mnt/boot
for d in dev sys; do mount --rbind /$d /mnt/$d; mount --make-rslave /mnt/$d; done
mount -t proc proc /mnt/proc; mount -t tmpfs tmpfs /mnt/tmp
chroot --userspec=1000:998 /mnt /bin/env -i HOME=/usr/<you> USER=<you> PATH=/bin TERM=$TERM /bin/ksh -l
```

To leave, type `exit`, then `umount -R /mnt`.

`makeall` sends each package that it builds to the release `packages` with `gh`, so log in
once with `gh auth login`. If you keep your own copy of this repository, make its release with
`gh release create packages`, and fill it with `makeall -u`. Then write the name of your
repository in `r=` of `install`.

### The kernel

`sys/config` has only what is different from the kernel's own defaults. `EXTRA_FIRMWARE` in it
names the firmware, which `sys/build` gets and puts in the kernel. To change an option, in
`sys/src`:

```
PATH=/usr/lib/build:$PATH         # GNU sed, flex and bison
cp ../config .config
scripts/config -e <option>        # -d turns it off
make olddefconfig savedefconfig
cp defconfig ../config
```

Then read `git diff ../config`. If there is a new line that you did not write, the option
that you turned off had kept another one on. Turn that one off too, if nothing needs it.

If a new release changes the name of an option, `sys/build` stops, because the kernel's own
tools would drop the driver and say nothing. Correct the name in `config`, or delete the
line.

`CONFIG_CMDLINE` in `config` sets `ath9k.btcoex_enable=1`, an option of the Wi-Fi driver. On
this computer, Wi-Fi and Bluetooth are one card and use the same radio band. With the option,
they take turns. Without it, downloads were four times slower while music played on Bluetooth
headphones. A computer with another Wi-Fi driver ignores it.

`sys/obj` keeps the results of the last build, 1 to 2 GB, so that a small release builds in
minutes and not in 45. To build from nothing, delete it.

On a new computer, `sys/fit` adds the drivers that the ISO used. An option that is off in
`config` is a decision, and `sys/fit` does not turn it on. The one exception is a menu that
only holds drivers, which it opens (`override` in the log). The log also names what it could
not add.

## Your files

`install` copies `local/` to `/usr/<you>/local`. All your settings, data and scripts are
there: `man environ` says which directory is for what.

**Menus.** They open with a key:

- Super+C is Bluetooth: to connect, disconnect, pair or forget a device, or turn Bluetooth
  off. Before you pair a device, put it in its pairing mode: the menu looks for 10 seconds.
- Super+Shift+I is Wi-Fi: to join, leave or forget a network, or turn Wi-Fi off. The password
  shows as you type it. The menu cannot join a network that has only WPA3, or that asks for a
  user name, because `wpa_supplicant` is built without a TLS library.
- Super+Shift+Z mounts a disk or an Android phone, and Super+Shift+M unmounts it. Unmount a
  disk before you pull it out, or you can lose what you copied. This also stops a USB hard
  disk safely. To mount it again, pull it out and put it in.

**Shell.** Your shell is OpenBSD's `ksh`, with the keys of vi. Press Esc to leave insert mode.
Our patches add these:

- A command is green, or red if there is no such command.
- Tab completes a name, and a second Tab shows the choices.
- Ctrl+O runs `lf` and goes to the directory where you leave it. Ctrl+A starts `bc`. Ctrl+E
  opens the line in `vis`, and runs it when you quit. To add a key, write an alias such as
  `_O` in `~/local/etc/shell/kshrc`.
- All your shells share one history. The shell of root has the keys of Emacs, and forgets its
  history when you leave it.

**Bookmarks.** Write directories in `~/local/etc/shell/bm-dirs`, and files in `bm-files`, then
run `shortcuts`. Each one becomes an alias. A directory becomes a variable too: `cd $d`.

**Programs.**

- `lf` is the file manager. `l` opens a file, and `L` shows it in `less`. The first lines of
  its `icons` file explain the icons and colors.
- `~/local/etc/mimeapps.list` says which program opens which type of file. Firefox opens the
  types that it does not name.
- `mupdf` shows PDF and EPUB files in inverted colors. `I` turns them back, and F1 shows the
  keys. It does not read DjVu.
- `cmus` plays music with the keys and colors of ncmpcpp. Its `rc` file shows them.
- The icons of messages, in `local/share/icons`, must be PNG, because nothing here reads SVG
  for `dunst`. To convert one: `mutool draw -c rgba -w 50 -h 50 -o x.png x.svg`. It draws
  gradients in black.
- Python has no `pip`. `python3 -m ensurepip --user` puts it in your home. Then use
  `pip3 install --user --only-binary=:all: <name>`.

**Films on your television.** While you are logged in, all devices on your network can see
`~/srv/media/movies` and `~/srv/media/tv`, and can change nothing. In NOVA, the Android video
player, add a WebDAV share: the address of this computer (`ip -4 addr show wlan0`), port 8080,
path `/`. NOVA knows an episode by `S01E05` or `1x05` in its name, or by a directory
`<show>/Season 1/`. The internet cannot see the films, because the router stops it.

**When something is wrong.**

- *The internet stops*, usually after large downloads. Run `netdiag` before you restart. It
  writes the state of the network to `~/local/var/state`, then tries some repairs.
- *The computer does not answer*, for example when the memory is full. Hold Alt, and tap
  SysRq (PrtSc, on some keyboards with Fn). Keep Alt down and press `f`: this stops the
  program that uses the most memory. If this does not help, press `s`, `u` and `o` in the
  same way, some seconds apart. This writes the disks and turns off the power. It is safer
  than the power button.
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
