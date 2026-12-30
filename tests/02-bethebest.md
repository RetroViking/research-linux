# 02: be the best

Do your best to beat absolutely everything else available (a core goal of the project), but also be aware of how other people do it in case you're missing something.

Many others have asked what a minimalist distro is, and have put real work into an answer. Ours is a thing of its own, a tribute to v7, but there is much we'd never discover playing solo: a problem we struggle with for weeks may have a known, established solution, ready in the community, to which we're blind. So referencing is important. Look for:

- a way out of what still plagues "Work in progress", in the README, that someone has found already;
- better software than ours, which would end some dependency hell and library-vomit;
- simpler ways to do what we do, easier to maintain and to use, that put our overengineered workflows to shame;
- packages already built, as Void's Firefox for musl, which took us way too long to think of;
- where we have the upper hand: useful to know too, and not to take for granted, but to take further. It boots in 3 seconds, where Arch took 10: how fast are the others, and can it go below?

## The other systems

- Plan 9 comes first: with it, the group that had made v7 at Bell Labs began again, Ken Thompson among them. "Graphics and networking were added to UNIX well into its lifetime and remain poorly integrated and difficult to administer", says the paper that presents it (`sys/doc/9.ms`), and those are the parts that we add too. So where v7 is silent, ask how they did it. Where v7 has an answer, v7's stays: neither `rc` for `sh`, nor `mk` for `make`.
  - The system: <https://github.com/plan9foundation/plan9>. The commands are in `sys/src/cmd`, the scripts in `rc/bin`, the pages in `sys/man`, and the papers, which give the reasons, in `sys/doc`. Its history goes from 1992 to 2015, in a clone of 181 MB: `git log -p` on one program shows what changed, and when, but never says why.
  - Its programs, on Linux: <https://github.com/9fans/plan9port>, which still lives. Our `nroff` and `tbl` come from it.
  - 56 of these alone, whose C STYLE.md praises: <https://git.suckless.org/9base>, unchanged since 2019.
  - 9front, by others, who have carried Plan 9 on since 2011, with today's sound cards and Wi-Fi: <http://9front.org>. Its server breaks off a clone, but the image of a release has the whole source, 11,000 files in 250 MB: `curl http://9front.org/iso/9front-11952.amd64.iso.gz | gzip -d >iso; try 7z x -osrc iso sys/src sys/doc sys/man rc cfg`. Our `tar` refuses that image, as it gives its own size without its path tables.

  Read on 2026-12-30, scripts, papers and the names of all commands:

  - All their computers follow one tree, and what is of one alone is in `/cfg/<name>`. Ours do too since that day, by `/etc/drivers`.
  - Thirty-seven of our commands have a namesake there in C: 14,611 lines, and ours 11,884. So there is nothing smaller to take. For the other 126 the answer is most often a file that one reads (`/dev/sysname`, `/dev/user`), a window that scrolls (`less`, the shell's history), or that the job is not there.
  - Nearly each of their pages ends by saying where the source is, and `src` opens it: `TODO.txt` asks for it.
  - `lookman` finds the pages that have all the words you name. Here `grep -il word /usr/man/man?/*` does.
  - 9front's `play` hands each kind of sound to a filter of its own, which writes to `/dev/audio`, and its hotplug is a table in a script, as ours. It has no Bluetooth.
- oasis, static throughout: <https://github.com/oasislinux/oasis>, and its start scripts, in Plan 9's rc: <https://github.com/oasislinux/etc>. Its maker mends suckless's commands in forks, which no search for patches finds: `tail -m` was wrong here until 2026-12-30, two days after he had mended it. So each time, `git log --no-merges suckless/master..origin/oasis` in <https://github.com/michaelforney/sbase>, and the same in his `ubase` (its `origin/master`).
- Clear Linux, archived since 2025, whose [patches to the kernel](https://github.com/clearlinux-pkgs/linux) are for speed, that of the start too (0109, 0112, 0122).
- KISS: <https://codeberg.org/kiss-community>, where `repo` and `community` hold the recipes, `kiss` is its `makeall`, and `init` what runs at boot. The first ones, at <https://github.com/kisslinux/>, are archived, with nothing new since April 2024. Its Firefox is built without D-Bus.
- CRUX, whose recipes are the most like ours: <https://git.crux.nu/ports/core>, with `opt` and `xorg` beside it, and <https://git.crux.nu/tools/pkgutils.git> the tools. Read whole on 2026-12-28: `pkgmk` makes one package, in 1,008 lines of bash, begun in 2000, and knows none by its name. What is odd about one is beside its recipe, in a file `.nostrip` (6 of 602), `pre-install` or `post-install` (27), and each recipe spells out its own `configure` and `rm`, 28 lines on average, where ours have 24. A person writes each new version into it, looks with `revdep` for what a new library broke, and builds that again, where `makeall` does all three.
- Morpheus: <https://git.2f30.org/morpheus/>, <https://git.2f30.org/fs/> and [its file list](https://git.2f30.org/fs/files.html). `git://git.2f30.org` answers no clone (2026-12-23): read it on the web. The others clone in seconds.
- Iglunix, which has no GNU program but `make`, by its own word: <https://github.com/iglunix/iglunix>. Its README has a table of what it takes in the place of each, such as byacc for `bison`, and OpenBSD's `m4`. It builds the kernel so, with `YACC=yacc`, though an old one (6.1). For "GNU's tools", in our README.
- All that run on musl, twenty-five of them: <https://wiki.musl-libc.org/projects-using-musl>. Each has met what musl breaks, and its patches are there to take.
- Chimera, on musl, with LLVM and FreeBSD's commands: <https://github.com/chimera-linux/cports>. It builds a new kernel (7.3.9) with FreeBSD's tools and one patch, for `date`, but takes GNU's `make`, `sed`, `find`, `tar` and `bison` for it.
- stal/IX, static to the last program, GNOME, mesa and Firefox too: <https://github.com/stal-ix/ix>. What a program there would load by its name, as a graphics driver, is linked into it, and [some 200 lines](https://github.com/stal-ix/ix/tree/main/pkgs/lib/dlfcn) in the place of the loader find it in a table. It is for Wayland alone, and its Firefox was nine months old on 2026-12-27.
- FreeBSD, for what Linux has only large: its `virtual_oss` plays on Bluetooth headphones in 1,800 lines of C and an encoder, without BlueZ or D-Bus: <https://github.com/freebsd/freebsd-src/tree/main/lib/virtual_oss/bt>.
- sinit with daemontools, from nothing: <https://troubleshooters.com/linux/diy/suckless_init_on_plop.htm> (random info I found while googling)

Their trees come whole, in two seconds for six of them, and in 7 and 17 for the two of Plan 9. These two hold 520 MB, so not in `/tmp`, which is memory. Asking git for one file at a time takes longer:

```
for r in plan9foundation/plan9 9fans/plan9port chimera-linux/cports stal-ix/ix oasislinux/oasis iglunix/iglunix
do	mkdir -p $r
	curl -L https://codeload.github.com/$r/tar.gz/HEAD | tar -xzf - -C $r --strip-components 1
done
```

The patches that Void, Alpine and Chimera (and KISS, oasis and Iglunix) have for our packages, 741 of them, were read so by name on 2026-12-25, and the likely ones in full. One was news to us: gcc's, for `std::locale("")`. What each has mended since then, GitHub says in a second: `https://api.github.com/repos/chimera-linux/cports/commits?since=2026-12-30T00:00:00Z&per_page=100`.

The start was timed on 2026-12-30, by the kernel's log and by when each process began (`/proc/*/stat`): the kernel took 1.5 seconds, `rc` 1.4, and X, after the password, 2.4, nearly all of it the arm of the disk. A cold disk is had by `echo 3 >/proc/sys/vm/drop_caches`, as root, and Xvfb stands in for X. So what comes after the login is where the seconds are.

What to compare: how each gets its sources and knows they are the right ones, what runs at boot, what is static, and the size of what does our `makeall`'s job. And the options that each gives to a package, ours beside theirs: on 2026-12-27 that showed in an hour what 741 patches had not. Meson makes the build that developers debug, unless it is told `--buildtype=release`, as KISS tells it 45 times. We never had, so 44 packages carried tables that were thrown away, and the graphics driver its assertions. Sixty-five packages were compared that day, and X's libraries on 2026-12-30, with Chimera's and CRUX's: nothing there would change ours. Compare again what a release has rewritten.

It also shows where we are ahead. musl gives a thread a stack of 128 KB. Chimera mends 36 packages for it, one by one, and one patch of ours to musl does it for all.

## Better software

- <https://suckless.org/rocks/> and <https://wiki.musl-libc.org/alternatives>: small programs and libraries, by what they do
- <https://github.com/173duprot/harm-less>: the same, the best first, by one person's taste, not updated since 2023
- <https://suckless.org/sucks/>, and its page on [systemd](https://suckless.org/sucks/systemd/): what to avoid, why, and what to take in its place
- <https://suckless.org/faq/>: why they don't like autoconf

A name on a list is only a lead: see that it still lives, and that it does what ours does. herbe, for example, shows notes without D-Bus or a daemon, in 220 lines, but one after another, where `ch` replaces its own as the volume changes: xnotify, in 2,200, says that it can do that too, but opens a new window each time, and leaves out a word wider than itself. So try the very thing that you would choose it for, beside ours, before you propose it.

Who has a program built already, or a recipe for it, [Repology](https://repology.org) says, for all systems at once:

```
curl https://repology.org/api/v1/project/scantailor-advanced | tr , '\012' | sed -n 's/.*"repo": *"\([^"]*\).*/\1/p' | sort -u
```

Pages for `man`, of any program that Arch has, come finished from https://man.archlinux.org/man/mpv.1.raw, and `page`, in a recipe, brings them.

Those on musl are `alpine_*`, `chimera`, `adelie_current` and `kiss_*`. It knows Void's packages for glibc alone, so ask Void's musl index too, as cmake's `void` does. ScanTailor is on none of them (2026-12-25).

The pages of small sites are saved in `~/projects/distro/doc`, as sites go down: `init`, `autoconf`, `musl`, `rocks`, `sucks`, `harm-less`.

### Weighed, and left

Each was tried or looked up on the day given. Look again only if its reason has gone.

- muon, Meson in C (2026-12-25): it sets up 51 of our 57 packages that use Meson, in a second or two each, where Meson takes five. glib, gtk3, at-spi2-core, intel-vaapi-driver, pulseaudio and wireplumber stop it, each on a trifle, and half of these six are gone since. But only Meson would go, 4.3 MB: Python stays for `yt-dlp`, and for the scripts of mesa, glib and libX11. Two tools for one job are worse than one, so it is all or nothing.
- QuickJS for Node, in `yt-dlp` (2026-12-25): the same answers in twice the time, 44 seconds and not 22. Node is here for the user's own work too.
- GNU's `install`, `ln` and `dd` (2026-12-25): the kernel needs them on four lines only (`install file -m 644 directory`, `ln -n`, `dd status=none`), but each `make install` finds them first, so to drop them is to build every package again and compare.
- Qt 6 from Void, for ScanTailor (2026-12-25): it brings Kerberos, LDAP, OpenSSL and 40 MB of ICU.
- musl's development branch (2026-12-25, and again on 2026-12-30): its commits since our release bring a program here nothing but two security fixes, which the first reading, by name, had passed over. `tests/alpine` names such fixes since then.
- apout for SIMH (2026-12-25): it runs v7's programs without its kernel, in 8,100 lines of C, but knows no signals and no `stty`, and cuts names at 14 letters. Read, not tried.
- sbase's `bc` for ours (2026-12-25): its names have one letter, as v7's, and the kernel's `timeconst.bc` has long ones.
- A script for `fdupes` (2026-12-25): with `du` and `sha256sum` it took seconds, not hundredths, and missed 5 of 43 doubles.
- To do without `gperf` (2026-12-25): fontconfig alone needs it, but only a patch to its build could drop it, which each release could stop on. It is no package any more: freetype's recipe gets it for the moment (2026-12-28).
- A few lines of shell for `xinit` (2026-12-25): it is 23 KB, and a mistake there takes the login.
- A file manager in C for `lf` (2026-12-25): sfm needs no library, but neither it nor the others show a picture, a film or a page beside the list.
- Static X programs (2026-12-27): dwm, st and dmenu, static, drew the same 113 pictures, once they could find the pointers of libXcursor, which libX11 loads by its name. The first start from a cold disk took 0.1 s, not 0.4, and each later one 0.2 ms, not 1.5, which nobody feels; and each holds 1.4 MB more of memory. But each library would lie in `/lib` twice, as `.a` and as `.so`, and the fewest files was the user's choice (2026-12-18).
- Wayland for X (2026-12-27): the user stays with X for now. `/lib` would lose ten libraries and gain four, as Firefox does not start without twelve of X's, on Wayland too (`readelf -d` on libxul.so): to join X's pieces took away more, and changed nothing on the screen. velox, oasis's, cannot show Firefox, which draws its page in a subsurface: in swc these functions are empty (`libswc/subsurface.c`, read, not tried). A fork of it, [neuswc](https://git.sr.ht/~shrub900/neuswc), has them as an experiment. dwl would do today, and has most of the patches that our dwm has, but it stands on wlroots: 108,000 lines, where velox is 25,000 with its libraries, and X's server 420,000. On Wayland the window manager is the display server too, so dwm could not become its new build with the windows open. All the same it is nearer to the idea than X: Plan 9's 8½ was one small program as well, with the window manager in it. Look again when Firefox draws without GTK, for which 14 libraries are here, as Mozilla makes that for Wayland alone (bugs 2072603 and 2087629); when Firefox or mesa end X; or when a hole in X's server stays open. Then neuswc first, before wlroots.
- Firefox's GTK from Void too (2026-12-27), as only Firefox needs it: it brings 38 libraries that are not here, from CUPS and Avahi to GnuTLS and a second OpenSSL. Ours, built without them, brings none.
- `lf` from its source (2026-12-27): Go can be fetched for the build alone, and made a working `lf` in 36 seconds. But that is 130 MB of downloads at each release, and the user takes the one that comes built.
- ccache (2026-12-27): it needs CMake, and does much that we do not. `/usr/lib/build/cc` does the rest in 70 lines.
- `factotum`, Plan 9's one keeper of keys and passwords (2026-12-30): it exists to have the protocols of its network in one program, where a fault is mended once. Our three, git's, `mail`'s and Wi-Fi's, share no protocol, and `curl` speaks two of them already. So it would only be one more place for a password. v7's `uucp` kept those of other computers in a file that it alone could read, as each of ours does.
- 9front's `aux/wpa`, 1,515 lines, for `wpa_supplicant` (2026-12-30): it makes the keys and nothing else, as their kernel looks for networks and joins them. On Linux that is the program's work too, and WPA3, which it lacks, is what we miss ourselves. `wpa_supplicant` is one static program that brings nothing with it.
- Another read-ahead for the disk (2026-12-30): since a change of June 2025 the kernel takes 8 MB by itself where a disk spins, and not 128 KB. From a cold disk Firefox shows a page in 14.5 seconds with that, in 27 with 128 KB, in 18 with 1 MB, and in 13 with 32 MB, but then a terminal comes later.
- The disk before the graphics card, as Clear Linux had it (its patch 0109, 2026-12-30): a tenth of a second, for a change in `drivers/Makefile`, where each release could stop on it.
- The five seconds that Bluetooth waits at each start (2026-12-30): its chip leaves the kernel's first question after its firmware unanswered. `usbcore.initial_descriptor_timeout=500` would probably make it half a second, not tried: it is there at 7 seconds, before anybody has logged in.
- oasis's `libinput`, without libudev (2026-12-30): a fork, last merged in 2022, for a system without X. In ours X itself asks libudev for the devices, so nothing would go.

## Overcome our own limits

To be the best is also to overcome what limits the system today. "Work in progress", in [the README](../README.md), lists it: the dynamic programs, which keep the system from being static throughout; on bad software, such as GLib and GTK, and systemd's interfaces; on programs that come already built. The reasons there say why each one stays for now, not that it must stay forever. Take them one at a time, the one that holds back the most first:

- Is its reason still true? Look at the disk and at upstream today, not at the table.
- What needs it, in the end? Follow the chain to the programs that we really use: one of them replaced, or built without an option, can free all that was there only for it.
- How do the others live without it? oasis is static throughout, and Void builds Firefox on musl.
- What is the smallest way out: an option, a patch, another program, a small one that answers in its place (as libudev-zero does for systemd's library, and twenty lines of Firefox's recipe for D-Bus's), or to do without what it gives?

A step that only brings the end nearer counts too. If a limit can't be overcome yet, write in its row of the README what would have to change first.
