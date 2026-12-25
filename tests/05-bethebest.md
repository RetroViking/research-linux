# 05: be the best

Do your best to beat absolutely everything else available (a core goal of the project), but also be aware of how other people do it in case you're missing something.

Many others have asked what a minimalist distro is, and have put real work into an answer. Ours is a thing of its own, a tribute to v7, but there is much we'd never discover playing solo: a problem we struggle with for weeks may have a known, established solution, ready in the community, to which we're blind. So referencing is important. Look for:

- a way out of what still plagues "Work in progress", in the README, that someone has found already;
- better software than ours, which would end some dependency hell and library-vomit;
- simpler ways to do what we do, easier to maintain and to use, that put our overengineered workflows to shame;
- packages already built, as Void's Firefox for musl, which took us way too long to think of;
- where we have the upper hand: useful to know too, and not to take for granted, but to take further.

## The other systems

- oasis, static throughout: <https://github.com/oasislinux/oasis>, and its start scripts, in Plan 9's rc: <https://github.com/oasislinux/etc>
- KISS: <https://codeberg.org/kiss-community>, where `repo` and `community` hold the recipes, `kiss` is its `makeall`, and `init` what runs at boot. The first ones, at <https://github.com/kisslinux/>, are archived, with nothing new since April 2024. Its Firefox is built without D-Bus.
- Morpheus: <https://git.2f30.org/morpheus/>, <https://git.2f30.org/fs/> and [its file list](https://git.2f30.org/fs/files.html). `git://git.2f30.org` answers no clone (2026-12-23): read it on the web. The others clone in seconds.
- Iglunix, which has no GNU program but `make`, by its own word: <https://github.com/iglunix/iglunix>. Its README has a table of what it takes in the place of each, such as byacc for `bison`, and OpenBSD's `m4`. It builds the kernel so, with `YACC=yacc`, though an old one (6.1). For "GNU's tools", in our README.
- All that run on musl, twenty-five of them: <https://wiki.musl-libc.org/projects-using-musl>. Each has met what musl breaks, and its patches are there to take.
- Chimera, on musl, with LLVM and FreeBSD's commands: <https://github.com/chimera-linux/cports>. It builds a new kernel (7.3.9) with FreeBSD's tools and one patch, for `date`, but takes GNU's `make`, `sed`, `find`, `tar` and `bison` for it.
- FreeBSD, for what Linux has only large: its `virtual_oss` plays on Bluetooth headphones in 1,800 lines of C and an encoder, without BlueZ or D-Bus: <https://github.com/freebsd/freebsd-src/tree/main/lib/virtual_oss/bt>.
- sinit with daemontools, from nothing: <https://troubleshooters.com/linux/diy/suckless_init_on_plop.htm> (random info I found while googling)

Their trees come in seconds without the files in them, and one file at a time after that:

```
git clone --bare --depth 1 --filter=blob:none https://github.com/chimera-linux/cports
git -C cports.git ls-tree -r --name-only HEAD | grep '/patches/'
git -C cports.git show HEAD:main/keyd/patches/sched.patch
```

The patches that Void, Alpine and Chimera (and KISS, oasis and Iglunix) have for our packages, 741 of them, were read so by name on 2026-12-25, and the likely ones in full. One was news to us: gcc's, for `std::locale("")`.

What to compare: how each gets its sources and knows they are the right ones, what runs at boot, what is static, and the size of what does our `makeall`'s job.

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

Those on musl are `alpine_*`, `chimera`, `adelie_current` and `kiss_*`. It knows Void's packages for glibc alone, so ask Void's musl index too, as makeall's `void` does. ScanTailor is on none of them (2026-12-25).

The pages of small sites are saved in `~/projects/distro/doc`, as sites go down: `init`, `autoconf`, `musl`, `rocks`, `sucks`, `harm-less`.

### Weighed, and left

Each was tried or looked up on the day given. Look again only if its reason has gone.

- muon, Meson in C (2026-12-25): it sets up 51 of our 57 packages that use Meson, in a second or two each, where Meson takes five. glib, gtk3, at-spi2-core, intel-vaapi-driver, pulseaudio and wireplumber stop it, each on a trifle. But only Meson would go, 4.3 MB: Python stays for `yt-dlp`, and for the scripts of mesa, glib and libxcb. Two tools for one job are worse than one, so it is all or nothing.
- QuickJS for Node, in `yt-dlp` (2026-12-25): the same answers in twice the time, 44 seconds and not 22. Node is here for the user's own work too.
- GNU's `install`, `ln` and `dd` (2026-12-25): the kernel needs them on four lines only (`install file -m 644 directory`, `ln -n`, `dd status=none`), but each `make install` finds them first, so to drop them is to build every package again and compare.
- Qt 6 from Void, for ScanTailor (2026-12-25): it brings Kerberos, LDAP, OpenSSL and 40 MB of ICU.
- musl's development branch (2026-12-25): its 73 commits since our release, read by name, have nothing that a program here needs and our patches lack.
- apout for SIMH (2026-12-25): it runs v7's programs without its kernel, in 8,100 lines of C, but knows no signals and no `stty`, and cuts names at 14 letters. Read, not tried.
- sbase's `bc` for ours (2026-12-25): its names have one letter, as v7's, and the kernel's `timeconst.bc` has long ones.
- A script for `fdupes` (2026-12-25): with `du` and `sha256sum` it took seconds, not hundredths, and missed 5 of 43 doubles.
- To do without `gperf` (2026-12-25): fontconfig alone needs it, but only a patch to its build could drop it, which each release could stop on.
- A few lines of shell for `xinit` (2026-12-25): it is 23 KB, and a mistake there takes the login.
- A file manager in C for `lf` (2026-12-25): sfm needs no library, but neither it nor the others show a picture, a film or a page beside the list.

## Overcome our own limits

To be the best is also to overcome what limits the system today. "Work in progress", in [the README](../README.md), lists it: the dynamic programs, which keep the system from being static throughout; on bad software, such as D-Bus, GLib and GTK, and systemd's interfaces; on programs that come already built. The reasons there say why each one stays for now, not that it must stay forever. Take them one at a time, the one that holds back the most first:

- Is its reason still true? Look at the disk and at upstream today, not at the table.
- What needs it, in the end? Follow the chain to the programs that we really use: one of them replaced, or built without an option, can free all that was there only for it.
- How do the others live without it? oasis is static throughout, and Void builds Firefox on musl.
- What is the smallest way out: an option, a patch, another program, a small one that answers in its place (as libudev-zero does for systemd's library), or to do without what it gives?

A step that only brings the end nearer counts too. If a limit can't be overcome yet, write in its row of the README what would have to change first.
