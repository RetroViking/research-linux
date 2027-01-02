# 02: be the best

Do your best to beat absolutely everything else available (a core goal of the project), but also be aware of how other people do it in case you're missing something.

Many others have asked what a minimalist distro is, and have put real work into an answer. Ours is a thing of its own, a tribute to v7, but there is much we'd never discover playing solo: a problem we struggle with for weeks may have a known, established solution, ready in the community, to which we're blind. So referencing is important. Look for:

- a way out of what still plagues "Work in progress", in the README, that someone has found already;
- better software than ours, which would end some dependency hell and library-vomit;
- simpler ways to do what we do, easier to maintain and to use, that put our overengineered workflows to shame;
- packages already built, as Void's Firefox for musl, which took us way too long to think of;
- where we have the upper hand: useful to know too, and not to take for granted, but to take further. It boots in 3 seconds, where Arch took 10: how fast are the others, and can it go below?

[REFERENCES.md](../REFERENCES.md) names all that there is to read for this, and what each has taught us: "Plan 9" first, then "The other small systems", then "Programs to take, and to avoid". What you learn from one goes into its line there.

## Waits

- *Last*: **single user, as v7 had it** (2027-01-02, branch `single`). v7's `init` gave a shell on the console before anything else, each time. Ours does not, so a typing error in `/etc/passwd` wants the ISO of Arch, and another computer to write it to a stick. On the branch, the firmware's entry `Research Linux, old kernel` has the word `single` on its line, the kernel hands it to `init`, and that gives the shell, and goes on with the start as it ends: 12 lines. Tried in User Mode Linux, where it mended a login that nobody could use, and with the real kernel in QEMU. The price: whoever holds the computer is root by two keys, where today they need a stick. After a yes: `git merge single`, `makeall cmd`, and the entry of this laptop made anew by `try efibootmgr`, in `unshare -m` with `efivarfs` mounted, as it has no options yet.
- *Last*: **`dwm` is ours, in `cmd/dwm`, as v7 had its sources** (2027-01-02, branch `dwm`), by the user's own measure for sbase, in [03](03-qualityoflife.md): once our patches have made it another program, following it has no point any more. 987 of its 3,760 lines are ours, in one patch of 1,995. In three weeks we changed it 26 times, and its makers 24 times in 17 months. Each change is a commit in `src` and a second one here, and would be one. The price: what its makers mend comes by hand, a page of their log at each visit of this test, as with ubase's. `compare/screen` sees no difference in 82 steps. Not `st`, which we changed 8 times. After a yes: `git merge dwm`, `rm -r cmd/dwm/src`, `makeall dwm`, `cfd` in `home/local/etc/shell/bm-files` and in the user's own, and dwm's log beside ubase's in REFERENCES.md.
- *Last*: **the goal and the rule about static programs stand in each other's way** (2027-01-02). The goal is one more static program each time (README, rule 12). The rule lets a library lie in `/lib` once, so what Firefox wants shared is shared for all. After the six of that day only `wpa_supplicant` is left that the rule would allow: 39 of the 201 in `/bin` stay dynamic for as long as there is a Firefox. 31 of them load nothing by its name, and could be static:

  | One more archive | Static by it |
  |---|---|
  | `libX11.a` | clipkeep, xclip, xdo, xhidecursor, xinit, xkbcomp, xprop, xrandr |
  | `libfreetype.a`, `libpng.a`, `libz.a` | dmenu, dwm, fc-list, fc-match, git, hsetroot, mupdf, notify-send, st, st-sixel, tar, zcat |
  | `libtls.a`, in the place of the shared one | curl, mutool, newsraft |
  | `libsndio.a` | sndiod, sndioctl |
  | `libstdc++.a`, in `/lib/gcc`, with the next gcc | tesseract, scantailor, both of transmission, gcc, g++ |

  Left are X's two servers, `mpv`, `ffmpeg`, `ffprobe`, Python, Node and Claude Code. `ls /lib` would show 41 names, where it shows 36. A release of one of these libraries builds again what holds it, some three minutes each time. And 33 recipes would lose their `static=musl`, as that would be the rule, and the eight the exception. The user had chosen the fewest files, on 2026-12-18 and 27. Since then a library is one file, and not five, and on 2027-01-02 they called a library that is there twice the symptom, and dynamic linking the illness: today we keep 31 programs ill, so that the symptom does not show. The first round of builds takes an hour, without those of C++.
- **A faster Firefox** (2026-12-31) waits for Void's answer, which `answers` will name: [issue 64594](https://github.com/void-linux/void-packages/issues/64594) asks them to turn on `lto`, which their recipe has. In 2022 they had refused `pgo`, as they have too few machines ([39652](https://github.com/void-linux/void-packages/issues/39652)). If they do it, it comes with an update, and there is nothing to do. If not, it goes under "Weighed". Alpine's, 27% faster ("Reading the others" has the numbers), is no way out: it stayed at 154 from 29 August to 4 November, while Mozilla mended holes in five releases, where Void has each within a day. A recipe that takes Alpine's where it is as new as Void's, some 30 lines more, was offered to the user that day, and not chosen.

## The spirit and the letter

We make v7 as it would be today, so what matters most is how its makers thought when the times changed. They have left two short texts on it, both saved in `~/projects/distro/doc`:

- `plan9-commands`, the table from UNIX's commands to Plan 9's. A program was there, often, because the last job had been a program too, and nobody had asked: `yes` is `while() { echo y }`, and `kill` a script of seven lines, which prints what to type. Ask it of our own commands that v7 did not have, as nothing forbids us there: `cut` is `awk -F`, `head` is `sed 10q`, `paste` is `pr -m`, and which else?
- `rc`, on their new shell. It says of each thing in Bourne's what was wrong with it, and what they kept.

Nothing in them has to come here: where v7 has an answer, v7's stays, `yes` too. They are for the question that no rule answers: what would they have done?

## Reading the others

What to compare: how each gets its sources and knows they are the right ones, what runs at boot, what is static, and the size of what does our `makeall`'s job. And the options that each gives to a package, ours beside theirs: on 2026-12-27 that showed in an hour what 741 patches had not. Meson makes the build that developers debug, unless it is told `--buildtype=release`, as KISS tells it 45 times. Sixty-five packages were compared that day, and X's libraries on 2026-12-30, with Chimera's and CRUX's: nothing there would change ours. Compare again what a release has rewritten.

What comes built already has its options too, and until 2026-12-31 nobody had read them: Void's Firefox is a plain `-O2`. Alpine and Chimera compile it twice, the second time by a profile of the first (PGO), and across all its files (LTO). By `try`, on this laptop, Alpine's is 27% faster in Speedometer 3.1: 5.48 of three runs, beside 4.33 of two. From a cold disk both show a page after some 16 seconds. Of our other packages they build only Python and zstd by a profile. To measure two Firefoxes: one after the other and by turns, each with a new profile, through Marionette, and look at the screen if one stands still, as an add-on of ours opened a page over it once.

How they look at their own work can be worth more than what they have. glaucus compiles all of its C with [Fil-C](https://github.com/pizlonator/fil-c), which stops at each wrong access to memory. That is not for us, but it led to `checked`, and in an hour to five faults, in programs that had passed every test here: [README.md](README.md#a-judge-that-sees-memory). musl's makers have a suite of their own, [libc-test](https://repo.or.cz/libc-test.git), which needs three minutes (`make -k`, and then `src/REPORT`): run it after a release of musl, or a change to our patches, beside a musl without them. On 2026-12-31 ours passed all that the plain one did, and four more. toybox has 2,493 questions with their answers, which can ask any system's commands (`TEST_HOST=1`). They have not been asked: Claude Code's auto mode refused to run them.

What all of them do and we did not showed only when we asked how they work, and not what they have (2027-01-01): Alpine, Void and Chimera have a `check()` in a recipe, which tries each build before anybody gets it. Our tests were there, and each page said "run it after each release", to whoever would remember. For a day 19 of our recipes had a `check()` too, each with a test of its own. Since 2027-01-02 one question serves all of them, and no recipe has a word of it: [README.md](README.md#what-a-new-build-is-asked).

The makers' own tests, which those `check()`s run, were run here once, on that day: some 1,200, of bc, e2fsck, expat, flex, gzip, libarchive, libjpeg, libpng, LibreSSL, sed and xz. Nothing was wrong, so on this system, with musl and our own commands, they do what they should. For this, a copy of `cmake` had `make -k check` after its `make`, `meson test` after its `meson compile`, and no `skip`. Give each a `HOME` of its own there, as bash's typed to a shell that kept its history in the real one. Look at why one fails before you believe it: 200 of e2fsck's did, for want of `gunzip`. Those of less, GNU make, curl and git want Perl, and were not run.

**What do those complain of who run the same pieces?** We had read what the others have, and how they work, and never what goes wrong there (2027-01-02). Void's Firefox, mesa's `crocus`, X's server, `mpv` and Claude Code are the same ones here, so what bites there bites here, or will. REFERENCES.md, "What moves without us", has the addresses: a page of titles takes a second, and a title that could be ours becomes one question here. That day, of 278:

- Alpine's Firefox stops at 2 GB as it sends a file, since NSPR does not know musl (17011). Void's does not: `PR_Seek64`, asked by Python's `ctypes`, goes on.
- X 26.1's Xvfb forgets the size of its screen (1970). `hidden` tells it twice already.
- mesa has seven reports of December on this laptop's driver, and three could meet Firefox and `mpv`: it ends the program where the graphics memory is full (17151), it crashes as a texture is made, every few days and without a known cause (17211), and it keeps the shaders of closed pages (17124, whose cure is on its way). So if Firefox or `mpv` falls without a word, look there first.

**Who is new?** REFERENCES.md has the systems that we knew to look for, and most are old (2027-01-02). GitHub finds the others by their day: `https://api.github.com/search/repositories?sort=updated&q=topic:musl+topic:linux-distribution`, or `q="linux+distribution"+static+musl+created:>2026-06-01`. Nearly all are toys. But one sentence of one of them, BLOODLOSS, "break one, boot the other", had us ask what we have on the day that ours does not start, and the answer was a stick that nobody has. So read what they promise, and ask how we keep that promise: it is not what they have that helps.

**How much of a library is used?** Ask it of each part that a recipe unpacks: count its lines, and the names of it that its one user calls (`nm -D`, or a search of the source). ALSA's had 130,414 lines, of which sndio called 49 functions, and twelve calls of the kernel's do all that they did. But look at what it does beside what its names say: it never let `poll` wake for less than a whole block, whatever sndio asked for, and only the real card showed that ours did, by half as many wakes again. Of libexif `nsxiv` takes one thing, the small picture that a camera puts into each photo, and of libnl `wpa_supplicant` two parts of some twenty.

REFERENCES.md says how to get their trees whole, in seconds.

The patches that Void, Alpine and Chimera (and KISS, oasis and Iglunix) have for our packages, 741 of them, were read so by name on 2026-12-25, and the likely ones in full. One was news to us: gcc's, for `std::locale("")`. The end of REFERENCES.md says how to ask what each has mended since then.

It also shows where we are ahead. musl gives a thread a stack of 128 KB. Chimera mends 36 packages for it, one by one, and one patch of ours to musl does it for all.

The start was timed on 2026-12-30, by the kernel's log and by when each process began (`/proc/*/stat`): the kernel took 1.5 seconds, `rc` 1.4, and X, after the password, 2.4, nearly all of it the arm of the disk. A cold disk is had by `echo 3 >/proc/sys/vm/drop_caches`, as root, and Xvfb stands in for X. So what comes after the login is where the seconds are.

The end was timed on 2027-01-02: 7 seconds from X, and 3 of them were a `sleep` that waited for nobody, as in every script of this kind since sysvinit's. Now `/etc/shutdown` looks who is still there, and it takes 4. `uml/vm`, with a picture each 0.4 seconds by `screendump`, shows where they go.

## Better software

A name on a list is only a lead: see that it still lives, and that it does what ours does. herbe, for example, shows notes without D-Bus or a daemon, in 220 lines, but one after another, where `ch` replaces its own as the volume changes: xnotify, in 2,200, says that it can do that too, but opens a new window each time, and leaves out a word wider than itself. So try the very thing that you would choose it for, beside ours, before you propose it.

And count both sides: what goes, with all that is there for it alone, and what comes, by the smallest version that does the job. Write that one, and count it, as somebody else's says nothing. On 2027-01-01 `mpv` was refused as a viewer of pictures for a script of 1,442 lines, and for two times that were taken in a home without a font cache. The user did not believe it. Ours has some 180, for 20,320 of C that go, and a large photo opens sooner than in `nsxiv`.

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
- From mpv-image-viewer and mpv-image-config (2027-01-02): a small map of a picture that is zoomed, a ruler, an equalizer, a picture turned on the screen alone, as Ctrl+X turns the file, and a finer filter for what is enlarged, `scale=spline36`. That one took 100 ms for each turn of the wheel, and not 50, and showed nothing more of a photo.
- A file manager in C for `lf` (2026-12-25): sfm needs no library, but neither it nor the others show a picture, a film or a page beside the list.
- Static X programs (2026-12-27): dwm, st and dmenu, static, drew the same 113 pictures, once they could find the pointers of libXcursor, which libX11 loads by its name. The first start from a cold disk took 0.1 s, not 0.4, and each later one 0.2 ms, not 1.5, which nobody feels; and each holds 1.4 MB more of memory. But each library would lie in `/lib` twice, as `.a` and as `.so`: one symptom more, where the illness is that Firefox asks for the `.so` by its name. So they wait for that, and the fewest files was the user's choice (2026-12-18).
- Wayland for X (2026-12-27): the user stays with X for now. `/lib` would lose ten libraries and gain four, as Firefox does not start without twelve of X's, on Wayland too (`readelf -d` on libxul.so): to join X's pieces took away more, and changed nothing on the screen. velox, oasis's, cannot show Firefox, which draws its page in a subsurface: in swc these functions are empty (`libswc/subsurface.c`, read, not tried). A fork of it, [neuswc](https://git.sr.ht/~shrub900/neuswc), has them as an experiment. dwl would do today, and has most of the patches that our dwm has, but it stands on wlroots: 108,000 lines, where velox is 25,000 with its libraries, and X's server 420,000. On Wayland the window manager is the display server too, so dwm could not become its new build with the windows open. All the same it is nearer to the idea than X: Plan 9's 8½ was one small program as well, with the window manager in it. Look again when Firefox draws without GTK, for which 14 libraries are here, as Mozilla makes that for Wayland alone (bugs 2072603 and 2087629); when Firefox or mesa end X; or when a hole in X's server stays open. Then neuswc first, before wlroots.
- Firefox's GTK from Void too (2026-12-27), as only Firefox needs it: it brings 38 libraries that are not here, from CUPS and Avahi to GnuTLS and a second OpenSSL. Ours, built without them, brings none.
- `lf` from its source (2026-12-27): Go can be fetched for the build alone, and made a working `lf` in 36 seconds. But that is 130 MB of downloads at each release, and the user takes the one that comes built.
- ccache (2026-12-27): it needs CMake, and does much that we do not. `/usr/lib/build/cc` does the rest in 70 lines.
- `factotum`, Plan 9's one keeper of keys and passwords (2026-12-30): it exists to have the protocols of its network in one program, where a fault is mended once. Our three, git's, `mail`'s and Wi-Fi's, share no protocol, and `curl` speaks two of them already. So it would only be one more place for a password. v7's `uucp` kept those of other computers in a file that it alone could read, as each of ours does.
- OAuth for `mail`, in the place of Google's password for programs (2026-12-30): it would last no longer. Both end when the account's own password changes. A token also ends after six months unused, and after 7 days where the app is "External" and in "Testing", as NeoMutt's README has it. Google's newer type, "Personal", is without the 7 days, but each user has to register one. It would be small, as our `curl` speaks it (`oauth2-bearer`, and `user = "address:"`): 9 lines more in `post`, tried with a pretend server alone. Look again if Google refuses the password once more: its OAuth Playground gives a pass for an hour, and so shows if that gets in where the password does not.
- `mail` in step with Gmail, so that what is deleted in one goes from the other (2026-12-31, not tried). Thunderbird and mutt need no such thing: they have no letters of their own, and show those of the server. v7's `mail` has a mailbox here, and the server's is a second one, which keeps its copy. From here to there would take some 20 lines: `mail` gives `post` the Message-ID of each letter that `d` deleted, and `post` moves it to the bin, by IMAP's `MOVE`. The other way is where it stops being small: each hour the whole list would have to be compared, and an answer that is empty by mistake would delete all your letters here. That account gets answers to patches alone, so the copy there does no harm.
- 9front's `aux/wpa`, 1,515 lines, for `wpa_supplicant` (2026-12-30): it makes the keys and nothing else, as their kernel looks for networks and joins them. On Linux that is the program's work too, and WPA3, which it lacks, is what we miss ourselves. `wpa_supplicant` is one static program that brings nothing with it.
- Another read-ahead for the disk (2026-12-30): since a change of June 2025 the kernel takes 8 MB by itself where a disk spins, and not 128 KB. From a cold disk Firefox shows a page in 14.5 seconds with that, in 27 with 128 KB, in 18 with 1 MB, and in 13 with 32 MB, but then a terminal comes later.
- The disk before the graphics card, as Clear Linux had it (its patch 0109, 2026-12-30): a tenth of a second, for a change in `drivers/Makefile`, where each release could stop on it.
- The five seconds that Bluetooth waits at each start (2026-12-30): its chip leaves the kernel's first question after its firmware unanswered. `usbcore.initial_descriptor_timeout=500` would probably make it half a second, not tried: it is there at 7 seconds, before anybody has logged in.
- oasis's `libinput`, without libudev (2026-12-30): a fork, last merged in 2022, for a system without X. In ours X itself asks libudev for the devices, so nothing would go.
- `src`, Plan 9's, which opens the source of a command (2026-12-31): the user's no. In v7 the place was always /usr/src/cmd/cat.c, and here `grep -lx /bin/cat /usr/src/*/*/files` names the package. A script of ten lines found the file itself for some 160 of 227 names.
- Python by a profile, as Void, Alpine and Chimera build it (2026-12-31): 6% faster in eight kinds of work, and its build takes 11 minutes, and not 1.3. gcc would have to keep `libgcov.a` for it, and the sources Python's 35 MB of tests.
- Another allocator for Firefox, scudo, which Alpine links it with (2026-12-31): under Void's it changed nothing, 4.35 for 4.33.
- [Phoenix](https://git.dec05eba.com/phoenix/about/), an X server written anew, in Zig, for the X that programs use today (2026-12-31): it runs only inside of another X server yet. It would be the smaller one that "Wayland for X" asks for, without a change to `dwm`: look again when it runs on a console.
- slimcc, a C compiler of one person (2026-12-31, read, not tried): it builds [a small system on musl](https://github.com/fuhsnn/slimcc-musl-bootstrap), itself and binutils included. But the kernel and our C++ (mesa, HarfBuzz, tesseract, ScanTailor) want gcc, so it would be a second one. The same holds for Kefir, another.
- GitHub's computers to build for us (2027-01-01), as oasis's maker has a server build the whole system at each change, and keep it as a git repository that others pull. In 2026 our packages had some 260 new releases, by Alpine's history, and all of them together take 10 hours to build here. That is 12 minutes a week, for some 60 lines more, and a second place where something can break.
- A fence of memory around a build, by control groups (2027-01-01): three options of the kernel, and six lines. Since zswap came, the kernel packs a compiler's memory 6.5 to 1, and two builds of 1.5 GB each in a computer of 1 GB hardly touched its disk. What is left of it is one line of `makeall`, by which a build gives way.
- XLibre, another team's X server (2027-01-01): X.Org has made its first large release in five years, 26.1, which is here, and both mend the same holes.
- [Ladybird](https://ladybird.org), the first new browser in many years (2027-01-01): its first public release is of 23 November 2026, and makes no promise of security yet. It needs Qt 6.10 in the place of GTK, and Rust and CMake to build, and no system on musl has it. Look again when its makers call it ready.
- [pdpmake](https://github.com/rmyorston/pdpmake), a `make` after POSIX alone (2027-01-01): oasis has it, but beside GNU's, which its page on the kernel asks for. Of 28 of our packages it stops at the makefiles of 11, those of the kernel, musl, git and mupdf among them. So GNU's would stay, and this one be a second for the same job.
- `/` as a git repository, as oasis has it, for our lists of files, the versions before and what `install` fetches (2027-01-02, reckoned and not tried): an update would be a commit, and going back a checkout. But GitHub takes no file above 100 MB, and `libxul.so` has 190. And git would keep each program a second time, where `old` is a link that costs nothing.
- `less` in a window of less than 20 columns, and `vis` in one of a line or two, can draw for ever (2026-12-31): no window here is so small.

## Overcome our own limits

To be the best is also to overcome what limits the system today. "Work in progress", in [the README](../README.md), lists it: the dynamic programs, which keep the system from being static throughout; on bad software, such as GLib and GTK, and systemd's interfaces; on programs that come already built. The reasons there say why each one stays for now, not that it must stay forever. Take them one at a time, the one that holds back the most first:

- Is its reason still true? Look at the disk and at upstream today, not at the table.
- What needs it, in the end? Follow the chain to the programs that we really use: one of them replaced, or built without an option, can free all that was there only for it.
- How do the others live without it? oasis is static throughout, and Void builds Firefox on musl.
- What is the smallest way out: an option, a patch, another program, a small one that answers in its place (as libudev-zero does for systemd's library, and twenty lines of Firefox's recipe for D-Bus's), or to do without what it gives?

The number that `log` has of this test is that of the dynamic programs in `/bin`:

```
find /bin -type f | while read f; do readelf -d $f 2>/dev/null | grep -q NEEDED && echo; done | wc -l
```

A step that only brings the end nearer counts too. If a limit can't be overcome yet, write in its row of the README what would have to change first.
