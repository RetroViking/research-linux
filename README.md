# Research Linux

A Linux system in the shape of v7, the Research Unix of 1979: a couple of minutes
of `ls` gives you the inventory of everything. Programs are in `/bin`, libraries in
`/lib`, sources in `/usr/src`, man pages in `/usr/man` and your files in
`/usr/<you>`, and nothing is there that you don't use.

This repo is the whole system. Checked out at `/usr/src`, it holds the recipe of every
package (commands in `cmd/`, libraries in `lib/`, the kernel in `sys/`, apart as v7's
`/usr/src` kept them), `makeall`, which builds them all, `install`, which installs it
on a computer from Arch's ISO, the system's files (`root/`), your dotfiles (`local/`) and
the tests (`tests/`): what Claude Code checks and improves in the system, one a session.
Tell it "do the next test", or "do test 03"; `tests/README.md` says how it goes about it.
This README is the system's manual, `principles.md` says why the system is as it
is, and `concrete_examples.md` what that means for code. Claude Code's instructions for
every project, `local/etc/claude/CLAUDE.md`, load those two, and `CLAUDE.md` here adds
this README, so Claude Code started in `/usr/src` knows all of it, even on a fresh
install. `local/etc/claude/tidy`, a hook, sends it back over what it changed each time it
stops, with the rules for scripts and the lines that break them.

It descends from archinstall, which installed Arch Linux with the same dotfiles, and
carries its history.

## Principles (TODO)

What the system aims at, above every rule below. Each follows from one idea, which
[principles.md](principles.md) sets out: the system is the one program, and each program
in it is an organ, which does its own job and leaves the others' to them. One that takes
in other jobs too (systemd, Emacs, a `cat` that numbers lines, which is `pr`'s job)
becomes a body inside the body, and makes the organs it replaces useless. So a principle
or rule is that idea applied, not a law of its own: where one is unclear, or seems to
go against the idea, the idea decides. The system doesn't meet all the principles below
yet, and the list is a work in progress too. Their founding text, by which the system's
progress is judged, is Rob Pike and Brian Kernighan's [Program design in the UNIX
environment](https://harmful.cat-v.org/cat-v/unix_prog_design.pdf) (1984).

1. **No cognitive overload: the files on the disk are for you, not for a developer.**
   Like the minimalist whose belongings fit in a backpack, or who can list all hundred
   of them on paper, the system keeps only what it uses. Your bedroom holds a bed, books
   and a desk, not screwdrivers, sewing kits and boxes untouched since the Reagan
   administration, which block the floor and bury what you look for. When `/dev` or
   `/lib` holds only what matters to you (`/dev` went from 162 entries to 31), seeing a
   file there means it's worth learning and remembering. Speed is a side effect: this
   is the point, and most distributions and the BSDs break it with every disk they fill.
2. **You don't depend on the developer.** Built from source, any program can be patched
   today, instead of waiting for its developers to see sense. transmission's downloads
   have stuck at 99% for nine months (as of December 2026) with no release that fixes
   them, which makes it useless at the one thing it's for. Never again: you take your
   freedom back.
3. **Programs as small as they can be.** A fix to a 10-line program can be checked
   whole, by a person or an LLM, to break nothing; a fix to a 41-million-line one
   can't. When every part of the system is small, and there are few of them, how they
   interact is easy to know too. And small programs compile in seconds, not hours.
4. **Static linking, with musl.** A static program starts without searching for its
   libraries, and reads less of a spinning disk. No missing library can break it, and
   it runs on another computer as it is, without a list of dependencies. It's the
   suckless way. (But never at the cost of a library built twice, once for glibc and
   once for musl: a program is static when no dynamic program needs its libraries,
   which today means mostly the programs that need nothing but the C library. See
   "Programs come in three kinds".)
5. **Beautiful code, of barely a few lines,** wherever possible.
6. **v7, as closely as possible, down to the details.** The biggest work in progress,
   as there's a lot to weigh at once.
7. **Brevity never at the expense of sense:** short code still follows
   [concrete_examples.md](concrete_examples.md).
8. **Administration a grandma could do:** adding a program, removing one, updating.
9. **Beat oasis, Morpheus, CRUX and KISS,** in minimalism (all of the above) and in ease
   of use, by coming closer than any of them to v7, which still beats them all, Research
   Linux included. That takes studying them, learning from them, and determination.
10. **Limits are good.** v7 is good design because its makers, after Multics, had to
    draw water from stone on a PDP-7 and a PDP-11. Today the limits are chosen: POSIX
    tools only, strict rules about what sucks and what rocks (suckless's terms), and a
    blacklist of what's [harmful](https://harmful.cat-v.org/software/): systemd, GNU,
    autoconf, CMake, Clang, GLib (GLib and parts of GNU still unavoidable, for now).
    Like the PDP's, they stop bad habits before they start, and leave computing that's
    fast, secure and easy.

## Rules

In practice, two of those principles decide every choice:

- **As close to v7 as Linux and today's programs allow.** Anything v7 didn't have
  exists only where something forces it, and this README says what forces it. A
  departure goes when its reason does.
- **Making or updating a package is as simple as it can be:** a recipe of a few
  lines, and one command.

Where a file may go:

- A package installs only into the layout's directories (below): `makeall` refuses
  one that puts a file anywhere else.
- Every file that `find / -xdev` lists outside `/usr/<you>` and `/usr/src` is on a
  package's `files` list, or is state named under "State". Anything else is junk:
  delete it.
- One program for each job. Where two packages install the same command, the
  recipe of the one that loses deletes its copy (`rm=`), and says why.

Not used, on principle (the suckless and cat-v case against them), and what does
their work instead:

- **systemd** and its parts (udev, logind, journald): sinit runs `/etc/rc`, the
  kernel's devtmpfs and hotplugd make and own the devices, `login` gives you your
  terminal, which X opens as you, and libudev-zero answers the programs that ask udev.
  There's no log: `/etc/rc` sends what the daemons print to `/dev/null`, but for their
  stderr, mostly errors, which reaches the console (run one by hand to see it all);
- **autoconf, automake and libtool:** a package whose git has only `configure.ac`
  comes as its release, whose `configure` is already made (`makeall` imports it as a
  commit, so your patches move to each release as before);
- **CMake:** a package that builds only with it is built directly, or replaced (the
  IJG's libjpeg, for libjpeg-turbo; scrot, for maim);
- **PAM:** `login`, `su` and `doas` read `/etc/passwd` and `/etc/shadow` themselves.

A package that would bring one of these back is a reason to look for another package,
or another way to build it, before it's a reason to add the tool.

## Layout

```
/bin           every program (v7's /bin held all 154 of its commands; it had no /usr/bin)
/boot          the ESP, holding the kernel, linux, and the last one known to boot, olinux (v7
               had /boot too, as a file: its boot program)
/dev           device files, for the devices you have
/etc           init and ttys (as in v7), rc, shutdown, hotplug, passwd, group, shadow,
               fstab, mtab, utmp, crontab, hosts, services, resolv.conf, profile,
               doas.conf, brightness (the backlight's, kept from one boot to the next),
               programs' settings that you edit, and the commands only the system runs,
               or only root should: mount, umount, mknod, getty, cron, dmesg, e2fsck,
               swapon and the like, out of PATH, as in v7 (scripts name them in full, or
               add /etc to their PATH); keyd stays in /bin, as /etc/keyd holds its
               settings
/lib           every library, and the C compiler's passes, in /lib/gcc (v7's /lib held
               libc, libm and the C compiler's passes, c0, c1 and c2)
/lib64         symlink to lib
/mnt           for mounting other filesystems
/proc /sys     the kernel's interfaces to processes and devices
/tmp           a tmpfs, which also holds what other systems put in /run
/usr/bin       symlink to /bin
/usr/include   headers
/usr/lib       what programs keep for themselves: their data, their helper programs,
               the tools only builds run (/usr/lib/build), the fonts (/usr/lib/font,
               v7's name), and each upstream binary's own directory (v7's /usr/lib held
               troff's macros and fonts and helpers like atrun)
/usr/man       man pages
/usr/pub       public files: ascii, v7's table of the character set
/usr/src       this repo, and each package's source: commands in cmd, libraries in lib,
               the kernel in sys (v7 had it in /usr/sys; 4BSD moved it into /usr/src, which
               keeps the system in one repo)
/usr/<you>     your home; /usr/<you>/srv holds what you serve (v7 kept a user's files
               under /usr/<name>)
```

`man hier` goes through it file by file, as v7's did.

What v7 didn't have, and why it's here anyway:

- **`/proc` and `/sys`:** libc, mesa, `ps` and nearly everything else open them by
  name. `/proc` itself comes from Research Unix's 8th Edition.
- **`/lib64`:** the one name the x86-64 ABI fixes. Every glibc program has
  `/lib64/ld-linux-x86-64.so.2` written into it.
- **`/usr/bin`, as a link:** countless scripts start with `#!/usr/bin/env`, which the
  kernel reads literally. v7's own `/etc/rc` put `/usr/bin` in `PATH`.
- **The kernel on the ESP** (`/boot/linux`), not `/unix`: the firmware can read only
  the ESP.
- **glibc**, beside musl: Firefox, OnlyOffice and the other upstream binaries are
  glibc programs. The static programs link musl instead, which builds use and no
  program loads.

What's left out, though Linux systems usually have it: `/sbin`, `/usr/local`, `/run`
and `/var` (runtime files and state go in `/tmp`, as builds are told, and the little
state that must last goes in `/etc`, as v7 kept `mtab` and `utmp` there: `utmp` is
there again, and `mtab` is a link to the kernel's list, `/proc/self/mounts`), and
`/usr/share` (every package's data directory is `/usr/lib`, and `/etc/profile` tells
GLib and GTK so, in `XDG_DATA_DIRS`). No translations, and no documentation besides
man pages: `makeall` deletes them from every package. What the repo writes has its
page, as v7's commands and files had (`man rc`, `man makeall`, `man environ`). Not so
the programs whose release leaves its man pages to a Perl or Python generator to make,
rather than ship them written: curl, ffmpeg, dunst, xdotool and mpv (each recipe says
what shows its help instead).
A package's default settings stay with it in `/usr/lib`; `/etc` holds only what you edit.

**A library has one name**, its soname, the one programs ask for: `libX11.so.6`.
Other systems give it two more. One is its full version, `libX11.so.6.4.0`, which
nothing asks for. The other, `libX11.so`, is a link that only the linker reads, when
a build says `-lX11`: a choice made in advance, when the library was installed, of
which of the versions installed side by side builds get, the one whose headers are in
`/usr/include`. Here a library is only ever installed in one version, so there is
nothing to choose in advance: ld, patched, takes `-lX11` to the newest `libX11.so.N`
itself, and `/lib` holds 216 entries where it held 461, three of them links where 191
were. That's two principles at once: a file that no program reads, and only builds
do, is a file for a developer (1), and the tool that needed it is patched instead (2).
OpenBSD does the same: its libraries have only versioned names (`libc.so.100.3`), and
its linker, lld patched in its tree, takes `-lc` to the highest version, after
looking for `libc.so` and before `libc.a`, as here. A link to another name stays, as
it says something the version doesn't: `libpng.so` means libpng16. v7 had no shared
libraries at all: a program copied what it needed from `/lib/libc.a` as it was built.

## State

Files that no package installs, which the system or you write:

- `/etc/shadow` (`passwd`) and `/etc/wpa_supplicant.conf` (`wpa_cli`), kept out of
  the repo because they hold secrets;
- `/etc/bluetooth`, the Bluetooth pairings, which bluetoothd writes (`/etc/rc` gives it
  that directory as `STATE_DIRECTORY`, as there's no `/var`);
- `/etc/brightness`, the backlight's, which `/etc/shutdown` saves and `/etc/hotplug`
  sets again at boot;
- `/etc/utmp`, who is logged in, which `login` writes and `/etc/rc` empties at boot, as
  v7's did;
- `/swapfile`, which `/etc/rc` links to `/dev/swap`, v7's swap device, on a system
  that `install` put on a disk of its own (here it's on sda2, mounted at `/mnt`);
- `/usr/lib/glib-2.0/schemas/gschemas.compiled`, the settings' schemas compiled into the
  one file GLib reads, which `makeall` rebuilds.

## Packages

`/usr/src/cmd/<name>/`, `/usr/src/lib/<name>/` or `/usr/src/sys/` holds one package:

- `build`, its recipe: a few lines of sh;
- `*.patch`, your changes to it, if you've made any;
- `src/`, its source: a git clone of upstream's release, with your changes as
  commits on top;
- `files`, the list of what it installed, `version`, the release it was built from,
  and `time`, how long its last build took, in seconds, from its fetch to its install.

`makeall` writes `src/`, `files`, `version`, `time` and, for an upload that failed,
`unsent`; git keeps the rest. `root/` is a package too: the repo's own files at their
place under `/` (`/etc`, `true`, `false`, `nohup` and `man`, which are v7's shell
scripts, v7's ASCII table, and the pages of what the repo writes), the layout's links
and mount points, and the `makeall` in `/bin`. So is a program written here, as
`cmd/clipkeep`: with neither `git` nor `url`, a recipe builds what its directory holds,
and its version is the repo's last commit to it.

### Recipes

A recipe sets some of these, and nothing else is needed:

| | |
|---|---|
| `git` | the upstream repository |
| `ref` | which of its refs to follow: `'tags/v*'` follows its newest release (release candidates and other test tags aside), `heads/master` its development |
| `url`, `ver` | for those whose git has no `configure` (it would take autoconf, automake and libtool to make one), or won't build without more tools, or whose release tags don't end in their number: the release tarball's address, with `$v` for the version, and a command printing the newest version: `latest <page> <name>` reads a download page, for the tarballs of that name, `listed <page> "<pattern>"` any page, for what the pattern has in its `\(…\)`, `tag <repository> [<prefix>]` a repository's tags named `<prefix><number>`. `ver` without `url` makes an upstream binary, which `build()` downloads |
| `tar` | for a tarball with no top directory, which `makeall` would strip (OpenBSD's whole tree): what of it to unpack, as bsdtar's patterns and options (`--exclude CVS usr.bin/diff`) |
| `deps` | the packages it needs to build |
| `conf` | options for its build: `configure`'s, meson's or make's. Expanded when the build starts, so `'LDFLAGS="$LDFLAGS"'` works, and a line that goes on to the next ends in `\`, or `eval` runs the next as a command |
| `static` | `musl` links its programs statically against musl, which they then need without `deps` saying so, and builds its libraries only as static archives. A library that only static programs link is built so too, into musl's directory, `/usr/lib/musl` (libnl's `conf`), where musl's builds find it |
| `skip` | what its build never reads, left out of `src` (test suites, mostly: gcc's is 123,000 of its 159,000 files), as git's patterns (the kernel's `arch/[!x]* arch/xtensa`, every architecture but x86); one that starts with `!` is kept after all (`!arch/*/crypto/Kconfig`) |
| `rm` | what to delete from what it installs, relative to `/`; a program's man page goes with it. A library's commands are mostly tools for testing it, which `rm` deletes (`bin/*`). A library goes as `lib/libfoo.*`, which takes its static archive too: `makeall` keeps a `.a` whose `.so` is gone |
| `build()` | its own build, where the standard one doesn't fit, run in a shell of its own, so that it may name its variables as it likes. It installs into `$D`, and can call `std`, the standard build, then add to it, or `pymod <dir>`, which copies a Python module into Python's, `unpack <url> <option>...`, which downloads an archive and unpacks it with those options of bsdtar's, or `appimage <url> <dir>`, which unpacks an AppImage there without running it |

A recipe never edits its source: `src` stays as git has it, so that a new release can
be rebased onto. A change to the source is a patch (see "Changing a package").

libass's whole recipe (mpv draws subtitles with it) is:

```
git=https://github.com/libass/libass
ref='tags/[0-9]*'
deps='freetype fribidi harfbuzz fontconfig'
```

The standard build is a release's generated `configure`, else meson's, else make's,
given the layout's directories, and `/tmp` for the state they keep. meson
takes dependencies only from what's installed: one that's missing stays missing,
rather than built from a copy meson downloads. So a recipe enables what you need
(mpv's `-Dx11=enabled`), as an option left at `auto` is dropped quietly when a library
it needs isn't there. `makeall` sets `CFLAGS` and `-j`, and strips the programs and
libraries built here, whatever their builds pass the linker (libtool, glibc and gcc
drop `-s`). It deletes a library's static archive when its shared library is installed
too, as only musl's programs link statically.

Programs come in three kinds:

1. **Static:** the base and the console programs you'd repair the rest with, so that
   no library update can break them, and any program whose libraries no dynamic
   program needs (wpa_supplicant, with libnl; file, with libmagic). They link musl,
   which makes `cat` tens of kilobytes where static glibc makes it 700.
2. **Dynamic:** every other program built here (git, curl, less, dwm, st).
3. **Upstream binaries:** what doesn't build here in reasonable time (Firefox,
   OnlyOffice), or only with what's left out here, as CMake (GIMP and ScanTailor, whose
   AppImages a recipe unpacks without running), or comes built anyway (lf): unpacked
   into its own directory in `/usr/lib`, with its commands linked into `/bin`, or
   straight into `/bin` when it's a single program. One that brings its own
   fontconfig finds its settings, in `/usr/lib/font`, through `FONTCONFIG_PATH`,
   which `/etc/profile` sets.

Why the line falls there: a musl program can't link a library built for glibc, as its
code calls glibc's own functions (binutils' `libbfd.a` calls `__isoc23_strtol`, glibc's
name for `strtol` in C23, which musl lacks). So a static git needs zlib built a
second time, against musl, and that second build is the duplicate this system
refuses: not a `.a` beside a `.so`, which deleting files could undo. And most libraries
must stay glibc's shared ones, held there by two kinds of program: those that load
code at run time, which a static program can't (mesa's and libva's GPU drivers,
PipeWire's and GTK's modules, imlib2's image loaders, cmus's plugins, Python's C
extensions), and the upstream binaries, glibc programs that link `/lib`'s libraries
(Firefox, OnlyOffice, Claude Code). Through them, zlib, zstd, xz, LibreSSL, ncurses,
SQLite, expat and X's libraries are all shared, and so is every program on top of
them. Half the recipes are libraries, so the share of static recipes looks small;
counted as programs, most of `/bin` is: 124 of its 216 (December 2026), beside 20
scripts and 22 links.

Linking more programs statically wouldn't shrink `/lib` either: a static git would
leave `libz.so.1` there for mesa and libpng. What keeps `/lib` small is that every
library in it is used. One that no program links (no file's `readelf -d` names it as
NEEDED) and no file names (`/usr/lib/build/grep -rlF libfoo.so /bin /etc /lib /usr/lib`,
which finds what loads it by name; GNU's, as sbase's has no `-r` and stops at a binary's
first zero byte) goes from its recipe, by its build's option or `rm`.
Some stay though nothing links them: NSS's modules, which NSS loads; libGLESv2, which
libepoxy, Firefox and OnlyOffice load; libnss_compat and libnss_files, which
OnlyOffice's Chromium loads; and libxcb-dri2, which mesa's `gl.pc` names, so builds
that look OpenGL up need it.

### makeall

- **`makeall`** goes through every package. It asks each upstream for its newest
  release (`git ls-remote`, which only lists refs), and where that's newer than the
  one built, fetches it (git then packs it, as a tarball's files come loose, and drops
  the releases before once no reflog names them, in 90 days), moves your commits onto
  it (`git rebase`), builds and installs it. When a library's soname changed, it then
  rebuilds the packages whose programs `ldd` finds missing a library, whatever their
  recipes' `deps` say: a release that keeps its sonames serves the programs built
  against the one before, so a new libpng rebuilds nothing else. What links a library
  that is only a static archive holds a copy of it, so it's rebuilt whenever that
  library is: every static program with musl, vis with Lua. And where a release leaves
  its old directory behind, holding the files of packages that need it (`python3.15`,
  once Python is 3.16, with mako's and the other modules'), `makeall` forgets their
  versions, so that it builds them again, as new ones, into the new directory.
- **`makeall dwm`** does the same for dwm, building it even when nothing is newer,
  and for the first time if it's new. After changing dwm, commit, then run it.
- **`makeall -n`** only says what has a newer release.
- **`makeall -u`** builds nothing: it sends what's installed to the repo's release, as a
  build does for its package (see below): all of it, into a release made anew.
- **`makeall -d dwm`** removes dwm (see "Adding and removing a package").

Run one `makeall` at a time: each uses every processor (`-j`), and two side by side
overrun a small machine's RAM. On a laptop with 3.7 GiB and its swap on a spinning
disk, that froze everything for two hours.

It builds in the order `tsort` puts the recipes' `deps` in, as you, and becomes root
(`doas`) only to install and remove. A build first installs into an empty directory,
`$D`, where `makeall` deletes what nothing here uses (translations, documentation other
than man pages, a library's section 3, its functions' pages, systemd's and udev's files,
other shells' completions and `profile.d` scripts, what only other tools read:
AppStream's metadata, gdb's scripts, gettext's rules, Vala's bindings, CMake's package
files and autoconf's macros, libtool's `.la` files, a static archive where its shared
library is too, what a build puts in `/tmp`, which its program makes as it runs), names
each library by its soname alone, with no link to it but from another name (see
"Layout"), gives a command that links to another that one's page (`man sh` shows
dash's), deletes the empty directories, as each package makes its own (the layout's, at
the top, stay), and moves the `*-config` scripts, which only builds run, to
`/usr/lib/build`. It refuses a package that puts a file outside the layout, or one that
another package installs (when a file moves from one package to another, build the one
that loses it first), and records the rest as `files`. Then each file goes into place by
a rename, so that running programs keep the old copy, the files the previous version had
that this one doesn't are deleted, and the build's outputs are cleaned from `src`. Then
the package goes to GitHub, as `install` unpacks it from there: its files, its `files`
and its `version`, as `<name>.tar.zst` in the repo's release named `packages`, replacing
the one before, with `gh`, logged in as the repo's owner (`gh auth login`, on each
machine that runs `makeall`, as any machine's packages serve the others; a fork makes
its release once, `gh release create packages`, fills it with `makeall -u`, and names
itself in `install`'s `r=`). The kernel stays out, as `install` builds each machine's
own. An upload that fails, as offline, marks the package `unsent`, and every `makeall`
but `-n` sends it again, until it goes. A package that fails leaves the installed one as
it was, and the packages that need it are skipped. Last, if it built anything, it
rebuilds GLib's index under "State".

### Changing a package

Before writing a patch, or a recipe, see how [KISS](https://github.com/kisslinux/repo),
[Alpine](https://gitlab.alpinelinux.org/alpine/aports) and
[oasis](https://github.com/oasislinux/oasis/tree/master/pkg) build the package: they
have often met its problem already, and solved it.

1. Edit its source in its directory's `src` (`/usr/src/cmd/dwm/src`), and `git commit`
   there.
2. `makeall <name>`.

`makeall` then saves your commits as `*.patch` in the package's directory
(`git format-patch`): commit those in `/usr/src`. It won't build a package whose `src`
holds changes you haven't committed, as it would build them, then lose them: after a
build, `src` returns to its commits. A fresh clone gets them back with
`git am`. `git log upstream..` in `src` lists your commits.

When a new release conflicts with your commits, `makeall` stops in the middle of the
rebase: fix the conflict in `src`, `git rebase --continue`, and run `makeall <name>`
again.

### Changing a setting

A setting in `/etc` is `root/etc`'s, which `makeall root` installs:

1. Edit it in `/usr/src/root/etc`, and `git commit` in `/usr/src`.
2. `makeall root`.

A change made in `/etc` itself, the next `makeall root` would undo: so it stops while a
file there that changed since it installed it differs from `root/etc`'s. Make the change
in `root/etc` too, or undo it. To run a command at set times, add a line to
`root/etc/crontab` the same way (`man cron`): cron reads it at boot, or at once after
`doas pkill -HUP cron`. Your own settings, in `~/local/etc`, you edit where they are.

### Undoing a bad update

When a release breaks a package, go back to the one before: pin its recipe to it, `ref`
to its tag alone (`ref=tags/v1.2.3`; `git ls-remote --tags <its git>` lists them), or
`ver` to its number (`ver='echo 1.2.3'`), then `makeall <name>`, which builds it, with
your commits moved back onto it. Take the pin out once a release fixes it: the next
`makeall` builds that one. A package that follows a branch (`ref=heads/master`) has no
release before, and its `src` holds only upstream's last commit, not its history: undo
what upstream changed since the build before, as a commit of yours, in its `src`,

```
git diff upstream@{1} upstream | git apply -R --index && git commit -m 'Undo upstream'
```

then `makeall <name>`. Once upstream mends it, drop that commit (`git reset --hard
HEAD^`, while it's your last), or the next `makeall` would undo upstream's changes again.

A kernel that doesn't boot: turn the computer off, then on, tap the boot menu's key (step 4
of "Installing it"), and pick `Research Linux, old kernel`. It's `/boot/olinux`, the one that
ran when `makeall sys` built the new one, as v7's paper on regenerating the system kept
`/ounix`. Then pin `sys/build` as above, or mend what's wrong, and `makeall sys`, which
leaves `olinux` alone as long as it's the one running.

### Adding and removing a package

To add one, see first how KISS, Alpine and oasis build it (above), write
`/usr/src/cmd/<name>/build`, or `lib/<name>/build` for a library (Claude can write it
for you), run `makeall <name>`, and check that `files` holds only what you use.

To remove one, `makeall -d <name>`, then commit in `/usr/src`. It deletes the files on
its list, but for those another package installs too, its asset in the release, which
`install` would unpack, and its directory. It refuses while another recipe's `deps`
names it, or a file of another package names one of its libraries (a minute or two of
reading the disk), unless that package brings that very library itself, as GIMP's does
many. And it says what in `local` and `root` still names it: its settings, and what calls
it, which go too.

An `rm` added to a recipe takes effect at its next build. To apply it now without a
rebuild (glibc's and gcc's take hours), delete what it matches from `/` (`doas rm`)
and its lines from `files`, then `makeall -u <name>` sends the package as it now is.

## Installing it

`install` puts the system on a computer's whole disk: the packages as built here, one
archive each in the repo's release named `packages` (see "makeall"), and a kernel built
there for the machine, as a kernel holds only its own machine's drivers. It runs on
Arch Linux's installation image, which knows the machine:

1. **Get Arch's ISO**, from [archlinux.org/download](https://archlinux.org/download/),
   or `curl -fLO https://geo.mirror.pkgbuild.com/iso/latest/archlinux-x86_64.iso`.
   The current one: one older than April 2024 has no `mkswap --file`, and an old
   kernel names some modules as ours no longer does.
2. **Write it to a USB stick**, which erases the stick. `lsblk` names the stick: the
   whole device (`/dev/sdb`), not a partition (`/dev/sdb1`). Then, as root, on this
   system or another Linux: `cat archlinux-x86_64.iso >/dev/sdb; sync`. On Windows or
   macOS, [balenaEtcher](https://etcher.balena.io) does it.
3. **Turn off Secure Boot** in the firmware's settings (a key as the machine powers
   on, often F2 or Del): the kernel `install` builds isn't signed, and the firmware
   would refuse to boot it.
4. **Boot the stick.** Plug it in, restart, and tap the boot menu's key as the machine
   powers on (often F12, F11, F8 or Esc, by maker); pick the stick's UEFI entry. At
   Arch's menu, press `e`, type ` firmware_class.dyndbg=+p` at the end of the line,
   which has the kernel log each firmware file a driver loads, and press Enter: you
   land in a root shell.
5. **Join the Wi-Fi network** you'll use: the new system goes online by Wi-Fi alone,
   with the networks the ISO joined (`iwctl device list` names the device, if not
   `wlan0`):

   ```
   iwctl --passphrase '<password>' station wlan0 connect '<network>'
   ```

6. **Run `install`:**

   ```
   curl -fLo install https://tinyurl.com/researchlinux
   sh install
   ```

   It's saved to a file, not piped into `sh`, as it reads your answers from the
   keyboard. It asks which disk to install on (40 GB at least), which it erases once
   you type `yes`, your user name, and root's password and yours, then runs alone for
   an hour or so, most of it the kernel's build. The screen shows what it does, and
   `/usr/<you>/install.log` all of it. If it stops, the end of the log says why: fix
   that, and run it again on the same disk, which goes on where it stopped (`wipefs -a`
   the disk first to start over).
7. **Reboot**, take the stick out, and log in as you on the first console: X starts.

To join another Wi-Fi network later, use the Wi-Fi menu, Super+Shift+I (see "Your
files"). Without X, add it to `/etc/wpa_supplicant.conf` and have wpa_supplicant read it
again:

```
wpa_passphrase '<network>' '<password>' | doas sh -c 'cat >>/etc/wpa_supplicant.conf'
wpa_cli reconfigure
```

What it does, as you would by hand:

1. It makes the ESP (512 MB), which `/boot` mounts and the kernel lives on, then the
   root, which holds your home and an 8 GB swap file, `/swapfile`.
2. It notes what the machine needs, which the ISO knows: the modules its kernel loaded,
   the firmware they read, the CPU's microcode, and the Wi-Fi networks iwd joined, which
   go in `/etc/wpa_supplicant.conf` (the system goes online by Wi-Fi alone: `/etc/rc`
   runs DHCP on `wlan0`).
3. It unpacks every package's archive into the root, which brings each one's `files`
   and `version` in `/usr/src` too, and writes your passwords.
4. In the new system, as you, it clones this repo into `/usr/src`, around those, and
   fits it to the machine: the ESP in `fstab`, the swap file in `rc`, and your name for
   `m`'s in `passwd` and `group`. Then `makeall root` installs that `/etc`, and
   `makeall sys` builds the kernel with the system's own compiler, the machine's drivers
   and firmware added to `sys/config` (see "The kernel"). Nothing of Arch is written to
   the disk.
5. It adds the firmware's boot entries, first in its boot order, which boot the kernel
   with no boot loader: `Research Linux`, and `Research Linux, old kernel`, which has one
   to boot from the first kernel update on (see "Undoing a bad update"). The firmware's
   boot menu starts other systems; on the ISO, `efibootmgr -o` reorders the entries, and
   `efibootmgr -n <entry>` boots one once.

Then it's yours. What it changed for the machine is uncommitted in `/usr/src`: commit
it. A package that failed is named in the log (`makeall: failed:`): fix it, then
`makeall <name>`. Your time zone is `TZ` in `root/etc/profile`, set to the zone's rule
itself, as in v7, since the system keeps no zoneinfo files: the rule is the last line of
the zone's file (`tail -1 /usr/share/zoneinfo/<zone>`, on the ISO).

It fits the kernel and its firmware to the machine, but not mesa, whose recipe builds
Haswell's GPU driver alone (crocus): on another GPU, X draws without it until
you name its drivers in `lib/mesa/build` (most need LLVM) and `makeall mesa`. Firmware
that linux-firmware lacks, like the SOF sound firmware of Intel laptops since about
2019, the log names as `nowhere to fetch`.

To work in the system from the ISO, as to fix a package that stopped the install, mount
it, then its kernel interfaces, and run a shell in it as you (`rslave`, or unmounting
them would unmount the ISO's own):

```
mount /dev/<disk>2 /mnt; mount /dev/<disk>1 /mnt/boot
for d in dev sys; do mount --rbind /$d /mnt/$d; mount --make-rslave /mnt/$d; done
mount -t proc proc /mnt/proc; mount -t tmpfs tmpfs /mnt/tmp
chroot --userspec=1000:998 /mnt /bin/env -i HOME=/usr/<you> USER=<you> PATH=/bin TERM=$TERM /bin/ksh -l
```

To leave, `exit`, then `umount -R /mnt`.

### The kernel

`sys/config` is this machine's, holding only what differs from the kernel's defaults.
Its `EXTRA_FIRMWARE` names the firmware built in, which `sys/build` fetches from
linux-firmware, but for Intel's microcode, which comes from Intel. To change an option,
in `sys/src`:

```
PATH=/usr/lib/build:$PATH         # GNU sed, flex and bison
cp ../config .config
scripts/config -e <option>        # -d turns it off
make olddefconfig savedefconfig
cp defconfig ../config
```

Then read `git diff ../config`: a line it gains, but for the option you changed, is one that
the option you turned off had turned on by itself. Turn it off too, unless something needs
it.

An option that a new release renamed or removed stops `sys/build`, where `olddefconfig`
would drop it without a word, and its driver with it: rename it in `config`, or delete it.

The kernel compiles in `sys/obj`, beside `src`, which keeps its objects from one build to
the next (1 to 2 GB): a stable release, weekly, then rebuilds only the files it changed,
where a build from nothing takes 45 minutes here. Delete `sys/obj` to start from nothing.

On a new machine, `sys/fit` adds its drivers to it, as `sys/build` runs it first when
`install` left the ISO's notes in `/iso`: each module the ISO loaded, with the
options it needs (`sys/streamline` finds them, as the kernel's `streamline_config.pl` does
for `make localyesconfig`, in awk, as there's no Perl, and stops at a line of Kconfig it
doesn't know rather than leave a driver out), and the firmware they read. What
`config` turns off stays off, as a choice: a driver (Intel's MEI, which any Intel machine
loads), and what needs it. So does forced idling (`INTEL_POWERCLAMP`), which any Intel
machine loads too: off by default, `config` can't hold it, so `sys/fit` names it. But a
menu it turns off, which only gathers drivers, opens for the one the machine needs
(`I2C_HID`, for a touchpad), as the log's `override` lines say. The log also names what it
couldn't add: an option that needs one that's off for no choice of `config`'s (support for
running under a hypervisor, for a virtual machine's drivers), and firmware that's nowhere
to fetch.

## Your files

`local/` holds your dotfiles, which `install` copies to `/usr/<you>/local`:

- Very useful scripts are in `local/bin/`.
- Super+C opens the Bluetooth menu (`menu bt`): it connects or disconnects each
  paired device, with its battery if it says, pairs a new one (put it in pairing mode
  first: the menu looks for 10 seconds), forgets one, or turns Bluetooth off, or on.
  While a device is connected, the bar says `BT connected`. Super+Shift+I opens the
  Wi-Fi menu (`menu wifi`), after a 3-second scan: it leaves the network you're on, or
  joins one in range, each with its signal, as the kernel rates it (asking a new one's password, which shows as you type it, and
  keeping it in `/etc/wpa_supplicant.conf`), forgets one, or turns Wi-Fi off, or on.
  It joins open and WPA2 networks, but not one that takes WPA3 alone, or a user name, as
  wpa_supplicant is built without a TLS library.
- Super+Shift+Z mounts a disk's partition, a disc or an Android phone where you say
  (`mountctl`), and Super+Shift+M unmounts one: do it before unplugging a disk, as what
  you copied may not be on it yet. If it says that something still uses the disk, close
  that first. Unmounting the last partition of a USB hard disk also stops it, so that its
  heads aren't retracted hard as you unplug it: to mount it again, plug it in again.
- The notifications' icons, in `local/share/icons/`, are PNG: dunst reads images through
  gdk-pixbuf, which has no SVG loader here, as librsvg needs Rust. mupdf converts an SVG
  icon at the size dunst draws it: `mutool draw -c rgba -w 50 -h 50 -o x.png x.svg`. It
  fills gradients black, though: `transmission.png`, which has them, was drawn by librsvg,
  through the `gegl` that GIMP brings (`gegl:svg-load`, run by GIMP's own `ld-linux`).
- Settings for vis, ksh, lf (whose previews st draws), cmus, nsxiv, mpv and
  more. In lf, `L` reads a file in less, where `l` opens it in vis. PDFs and EPUBs
  open in mupdf, its colours inverted (`I` turns them back; F1 lists its keys); DjVu
  files don't open, as mupdf doesn't read them. Other files open with what
  `~/local/etc/mimeapps.list` names for their type, or in Firefox: `local/bin/xdg-open` reads
  it, as there's no xdg-utils. lf's icons file holds the icons and the colors; its first
  lines explain how. cmus has ncmpcpp's colours and keys, where it has the command
  (its `rc` lists them): `p` pauses, `>` and `<` skip, `b` seeks back, `o` finds the
  playing track, and `y`, cmus's own, adds to the playlist.
- Everything lives in `~/local`: `/etc/profile` puts settings in `~/local/etc`, data
  in `~/local/share`, cache and state in `~/local/var`, and the shell's files in
  `~/local/etc/shell`, whose `profile` moves other programs' files there too.
- Bookmarks in text files that `shortcuts` turns into aliases: directories in
  `~/local/etc/shell/bm-dirs` (each also a variable: `cd $d`), files in
  `~/local/etc/shell/bm-files`.
- Your shell is OpenBSD's ksh, in vi mode: Esc leaves insert mode, and the cursor is a
  block until you're back in it. Its patches (`cmd/oksh`) give it what zsh had here: the
  line in colour (a command green, or bold red if there's none of that name), the arrow
  keys in insert mode too, and Ctrl keys that type an alias: Ctrl+O types `_O` of
  `~/local/etc/shell/kshrc`, which runs lf and moves to the directory you leave it in,
  Ctrl+A starts bc, and Ctrl+E edits the line in vis, running it when you quit. Tab
  completes a command or a file name, and a second Tab lists the choices. Every ksh you
  open shares one history, `~/local/var/state/ksh_history`. Root logs in to ksh too,
  but without your kshrc: Emacs keys, with the arrows, and a history that ends with the
  login. dash, `/bin/sh`, runs the scripts only.

The scripts and settings use only what sbase, ubase and POSIX offer. The xinitrc
starts a session bus, PipeWire unless it still runs from an earlier X session, and
clipkeep, which keeps what you copy once you close the program you copied it from (X
forgets it then). The bus listens at `$XDG_RUNTIME_DIR/bus`, as systemd's does, which
is how keyd's volume keys, run through doas with a cleared environment, still reach
dunst: `/etc/vol` runs them as whoever is logged in on the VT on screen. PipeWire then
starts WirePlumber and pipewire-pulse itself, and init gives the logins the
realtime and nice priorities it takes, which rtkit grants elsewhere.

While you're logged in, the xinitrc serves `~/srv/media/movies` and `~/srv/media/tv`,
read-only, over WebDAV on port 8080, through rclone, which your cloud drives already
use. Nothing else in `srv/media` is listed or served, but anyone on the same network
can browse and play those two (not from the internet: it serves over IPv4 alone, which the
router keeps in). In NOVA, the Android video player (phone or TV), add a
WebDAV share: the laptop's address (`ip -4 addr show wlan0`), port 8080, path `/`.
NOVA knows an episode by `S01E05` or `1x05` in its file name, or by a
`<show>/Season 1/` folder above it, and takes any other file for a film.

Python comes without pip: `python3 -m ensurepip --user` puts pip in your home, and
`pip3 install --user --only-binary=:all:` the Python programs you use (praw, curl_cffi,
img2pdf, pipx), as ready-made wheels. A program pipx installed under the other Linux's
Python names that interpreter, so reinstall it with this one:
`pipx reinstall --assume-no-preinstalls <name>`.

If the internet dies, typically after heavy downloading, run `netdiag` before
rebooting. It saves the network state to `~/local/var/state/netdiag-<time>.txt`,
then tries fixes cheaper than a reboot and stops at the first that works.

If the computer freezes, as when the RAM is full, the kernel still listens: hold Alt, tap
SysRq (PrtSc, with Fn where it shares its key with another, as PgDn), and with Alt still
down press `f`, which kills the program that takes the most memory. If that's no help,
press `s`, `u` and `o` the same way, a few seconds apart: it writes the disks, makes them
read-only and turns the power off, stopping the disk first, where holding the power button
cuts it.

On battery, the laptop turns itself off below 5% (`/etc/crontab`), as at 0% the power would go
with the disk spinning and everything mounted. The bar warns from 25%: `[ ! ]`.

## Status

The system grew in a staging root on Arch, in phases, all done by December 2026:

- [x] 0. The dotfiles run on sbase and ubase.
- [x] 1. The base and the kernel, built on Arch with its compiler.
- [x] 2. glibc, binutils and gcc, so the system builds itself, in a chroot.
- [x] 3. X: dwm, st and dmenu, tested in Xephyr.
- [x] 4. Sound, Bluetooth and video.
- [x] 5. GTK and the upstream binaries.
- [x] 6. A partition of its own, dual-booting with Arch, since deleted.
- [x] 7. The rest of the programs.
