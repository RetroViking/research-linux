# References

All that we have collected to read, and what each is for. The tests and [STYLE.md](STYLE.md) point here, so this is the one place to look if we know a thing already. A new one gets a line: what it is, when to read it, and later what it taught us, with the day. Each stands on one line, so that `grep` prints it whole.

*Saved* names a copy in `~/projects/distro/doc`, because sites go down. The copies are other people's work, so they are not in this repository. Each has its address and the day in its first lines. Search them before you search the web, or argue from memory:

```
cd ~/projects/distro/doc; grep -i <word> * c-style/*
```

All these addresses answered on 2026-12-31, but for one, which says so.

## v7, and the people who made it

- **v7 itself**: its programs, their source, its pages and its papers, in [one archive](https://www.tuhs.org/Archive/Distributions/Research/Henry_Spencer_v7/v7.tar.gz). [tests/README.md](tests/README.md#v7) says where it goes, how to ask the running system a question, and how to find a file in all the old Unixes. [Here](https://www.tuhs.org/Archive/Distributions/Research/) are the editions before and after it, and [here](https://www.tuhs.org/cgi-bin/utree.pl?file=V8/etc) the 8th's `/etc`, for what v7 did not have.
- **Its papers.** Sixteen are in `/usr/doc`: on the shell, `ed`, `awk`, `sed`, `make`, `bc`, `dc`, C, the whole system, `troff`, `tbl`, `eqn` and the macros `-ms`. `/usr/doc/run shell` prints one, and with `-t` shows it as it was printed on paper. The others are in the archive, as source for `troff`, and `tar -xOf tests/v7/v7.tar.gz usr/doc/summary` lists them. `usr/doc/setup` and `usr/doc/regen` say why the system has its form.
- **What we found in it**: [commands.md](tests/v7/commands.md) says what its shell and its commands take, and where ours differ, and [layout.md](tests/v7/layout.md) why each directory is there.
- [**Program design in the UNIX environment**](https://harmful.cat-v.org/cat-v/unix_prog_design.pdf), by Pike and Kernighan, 1984. Saved: `unix_prog_design`. The README's idea starts from it. Read it before you judge if an option or a program belongs here.
- [**A Research UNIX Reader**](https://www.cs.dartmouth.edu/~doug/reader.pdf), by Doug McIlroy, 1987: how each part came, from the 1st Edition to the 9th, by one who was there.
- [**Portability of C Programs and the UNIX System**](https://web.archive.org/web/2015/https://www.bell-labs.com/usr/dmr/www/portpap.html), by Johnson and Ritchie, 1978. Saved: `portability`. How Unix moved to a computer of another make in six months. For test 03, "Other computers", and for how they worked: what they had thought portable moved without trouble, and "a huge preponderance of the bugs" was in the 800 lines written for the new machine. `lint` is a program of its own, because "the compiler's one important job is to generate code". A new compiler was held against the old one on saved programs, with "little or no output when the compilers compare exactly", and a mended bug that none of them had shown added one more. Bell Labs has taken the paper down, and the web archive shows it to a browser, but not to `curl`. Its section 8.3 lacks some words in the PDF too.
- [v7's hier(7)](https://www.unix.com/man-page/v7/7/hier/) on the web. The archive has it too.
- [glenda.party](https://glenda.0x46.net/): the manuals of v7 and v8, of Plan 9's 2nd and 4th editions and of 9front, and papers on both systems, to read in a browser.
- [The letter that everybody quotes](https://lists.busybox.net/pipermail/busybox/2010-December/074114.html) on why there is a `/usr/bin`. It has the wrong disks: layout.md has the evidence.
- [What `/usr/mdec` stands for](https://www.tuhs.org/pipermail/tuhs/2022-November/026724.html), as guessed on TUHS's list, whose members knew the system.

### v7 on the computers of today

For test 01, which compares sources. None of these has been built here.

- [**v7 for a POSIX world**](https://github.com/v7unix/v7unix): v7's own commands, changed until today's compilers take them. By its README, `ed` and `sed` work. A `diff` with v7's source shows how little that needs, 91 lines in `ed.c`.
- [**v7 on the Raspberry Pi**](https://github.com/r1mikey/research-unix-v7): the whole system, kernel too. Of its 115 commands that are one file, 93 are v7's to the byte: the kernel and the C library carry the change.
- [**v7 on the PC**](https://www.nordier.com/v7x86/), by Robert Nordier, 1999 to 2007.
- [**The history of Unix, as one git repository**](https://github.com/dspinellis/unix-history-repo), from the PDP-7 to FreeBSD, by Diomidis Spinellis. `git blame` says from which edition a line is. It is 2 GB, so look at it on GitHub, where v7 is the branch `Research-V7-Snapshot-Development`.

## Plan 9, by the same people

With it, the group that had made v7 began again, Ken Thompson among them. "Graphics and networking were added to UNIX well into its lifetime and remain poorly integrated and difficult to administer", says the paper that presents it, and those are the parts that we add too. So where v7 is silent, ask first how they did it. Where v7 has an answer, v7's stays: neither `rc` for `sh`, nor `mk` for `make`.

- [**The system**](https://github.com/plan9foundation/plan9). The commands are in `sys/src/cmd`, the scripts in `rc/bin`, the pages in `sys/man`, and the papers, which give the reasons, in `sys/doc`. Its history goes from 1992 to 2015, in a clone of 181 MB: `git log -p` on one program shows what changed, and when, but never says why.
- [**Plan 9 from Bell Labs**](https://9p.io/sys/doc/9.html), the paper that presents it (`sys/doc/9.ms`).
- [**From UNIX's commands to Plan 9's**](https://9p.io/wiki/plan9/unix_to_plan_9_command_translation/). Saved: `plan9-commands`. A table of what they kept, what they made anew, and what they found they had never needed: `yes` is a loop of the shell there, `head` is `sed 11q`, `cut` is `awk`, and `find` is `du | grep`. "Where the old commands or notation seemed good enough, we kept them. When they didn't, we replaced them."
- [**Rc, the Plan 9 shell**](https://9p.io/sys/doc/rc.html), by Tom Duff. Saved: `rc`. What the same people thought was wrong with Bourne's shell, after ten years of it: that it reads a word twice, and so needs quotes. `setbg` has its `fortune` from the game in this paper.
- [**Getting Dot-Dot Right**](https://9p.io/sys/doc/lexnames.html), by Rob Pike. Saved: `lexnames`. What is wrong with symbolic links: a file gets more than one name, and behind a link to a directory `..` leads elsewhere. Plan 9 has none. Its scripts lie in `/rc/bin` and nowhere else, and [one line](https://github.com/plan9foundation/plan9/blob/main/lib/namespace), `bind -a /rc/bin /bin`, shows them in `/bin`. Read it before you make a link. Ours lead to files alone.
- [**Its programs, on Linux**](https://github.com/9fans/plan9port), which still live. Our `nroff` and `tbl` come from it. 56 of them alone, whose C STYLE.md praises, are [9base](https://git.suckless.org/9base), unchanged since 2019.
- [**9front**](http://9front.org), by others, who have carried Plan 9 on since 2011, with today's sound cards and Wi-Fi. Its server breaks off a clone, but the image of a release has the whole source, 11,000 files in 250 MB: `curl http://9front.org/iso/9front-11952.amd64.iso.gz | gzip -d >iso; try 7z x -osrc iso sys/src sys/doc sys/man rc cfg`. Our `tar` refuses that image, as it gives its own size without its path tables.

Read on 2026-12-30, the scripts, the papers and the names of all commands:

- All their computers follow one tree, and what is of one alone is in `/cfg/<name>`. Ours do too since that day, by `/etc/drivers`.
- Taken together, their commands are no smaller: the 37 that v7, they and we have in C are 13,204 lines there, and 10,092 here. One by one, some are, as `date`, and `kill`, a script of 7 lines: [test 01](tests/01-v7ification.md#the-sources-side-by-side) has the count. For our other commands the answer is most often a file that one reads (`/dev/sysname`, `/dev/user`), a window that scrolls (`less`, the shell's history), or that the job is not there.
- Its libraries are v7's idea, carried on: 32 archives, where v7 had 13, and no shared one, so a program has a copy of what it uses. Each is one subject, with one header, and the header names its archive (`#pragma lib "libbio.a"`), so nobody types `-l`: GNU's `ld` knows no such line. Mathematics is a part of libc, as in musl. And what many programs must share is no library there, but a server that each opens as a file: names are looked up in `/net/cs`, and windows drawn by `/dev/draw`. So the way out of our shared ones is the README's: remove the need. (Counted on 2026-12-31.)
- `lookman` finds the pages that have all the words you name. Here `grep -il word /usr/man/man?/*` does.
- 9front's `play` hands each kind of sound to a filter of its own, which writes to `/dev/audio`, and its hotplug is a table in a script, as ours. It has no Bluetooth.

## The other small systems

How others answered the question that we ask. For test 02 above all, and before a hard recipe. Their trees come whole, in two seconds for six of them, and in 7 and 17 for the two of Plan 9. These two hold 520 MB, so not in `/tmp`, which is memory. Asking git for one file at a time takes longer:

```
for r in plan9foundation/plan9 9fans/plan9port chimera-linux/cports stal-ix/ix oasislinux/oasis iglunix/iglunix
do	mkdir -p $r
	curl -L https://github.com/$r/archive/HEAD.tar.gz | tar -xzf - -C $r --strip-components 1
done
```

- **oasis**, static throughout: [its recipes](https://github.com/oasislinux/oasis/tree/master/pkg), and [its `/etc`](https://github.com/oasislinux/etc), written in Plan 9's `rc`, and with great taste. `plumb` there opens an address or a file by its kind. Its maker mends suckless's commands in forks, which no search for patches finds: `tail -m` was wrong here until 2026-12-30, two days after it was mended there. So each time, `git log --no-merges suckless/master..origin/oasis` in [that sbase](https://github.com/michaelforney/sbase), and the same in [that ubase](https://github.com/michaelforney/ubase), whose branch is `origin/master`. Its [`.build.yml`](https://github.com/oasislinux/oasis/blob/master/.build.yml), 57 lines, has a server build the whole system at each change, and keep it in [a git repository](https://github.com/oasislinux/root-x86_64), which others pull and merge into `/`: test 02 has weighed it (2027-01-01). It has `pdpmake`, and GNU's `make` too, which [its page on the kernel](https://github.com/oasislinux/oasis/wiki/Kernel) asks for.
- **KISS**: [its recipes](https://codeberg.org/kiss-community/repo). Beside them are `community`, with more of them, `kiss`, its `makeall`, and `init`, what runs at boot. The first ones, at <https://github.com/kisslinux>, are archived, with nothing new since April 2024. Its Firefox is built without D-Bus.
- **CRUX**, whose [recipes](https://crux.nu/portdb/) are the most like ours: <https://git.crux.nu/ports/core>, with `opt` and `xorg` beside it, and [its tools](https://git.crux.nu/tools/pkgutils.git). Read whole on 2026-12-28: `pkgmk` makes one package, in 1,008 lines of bash, begun in 2000, and knows none by its name. What is odd about one is beside its recipe, in a file `.nostrip` (6 of 602), `pre-install` or `post-install` (27), and each recipe spells out its own `configure` and `rm`, 28 lines on average, where ours have 24. A person writes each new version into it, looks with `revdep` for what a new library broke, and builds that again, where `makeall` does all three.
- **Morpheus**: [its files on the web](https://git.2f30.org/morpheus/), and [its tree](https://git.2f30.org/fs/files.html). `git://git.2f30.org` answers no clone (2026-12-23).
- **stali**, suckless's own: [its questions and answers](https://sta.li/faq/), on what people hold against static programs. Saved: `static`. Its start scripts are at `git://r-36.net/stali-init` and `git://r-36.net/svc`.
- **Iglunix**, which has no GNU program but `make`, by its own word: <https://github.com/iglunix/iglunix>. Its README has a table of what it takes in the place of each, such as byacc for `bison`, and OpenBSD's `m4`. It builds the kernel so, with `YACC=yacc`, though an old one (6.1). For "GNU's tools", in our README.
- **All that run on musl**, twenty-five of them: <https://wiki.musl-libc.org/projects-using-musl>. Saved: `musl`. Each has met what musl breaks, and its patches are there to take.
- **Void**, whose Firefox we install: [its recipes](https://github.com/void-linux/void-packages/tree/master/srcpkgs). Read `build_options_default` there too: what is not in it was left out, as the faster build of Firefox is (2026-12-31).
- **Alpine**, whose programs `try` runs: [its recipes](https://gitlab.alpinelinux.org/alpine/aports), and [the holes that it has mended](https://secdb.alpinelinux.org/), which `tests/alpine` reads.
- **Chimera**, on musl, with LLVM and FreeBSD's commands: <https://github.com/chimera-linux/cports>. It builds a new kernel (7.3.9) with FreeBSD's tools and one patch, for `date`, but takes GNU's `make`, `sed`, `find`, `tar` and `bison` for it.
- **stal/IX**, static to the last program, GNOME, mesa and Firefox too: <https://github.com/stal-ix/ix>. What a program there would load by its name, as a graphics driver, is linked into it, and [some 200 lines](https://github.com/stal-ix/ix/tree/main/pkgs/lib/dlfcn) in the place of the loader find it in a table. It is for Wayland alone, and its Firefox was nine months old on 2026-12-27. Its table knows the drivers of newer Intel cards, AMD's and Nvidia's, but not `crocus`, and beside it there is now a real loader for static programs, `lib/dlfcn/elf` (2027-01-02).
- **glaucus**, on musl, with toybox, s6 and labwc: [its recipes](https://github.com/glaucuslinux/core). It compiles its C with [Fil-C](https://github.com/pizlonator/fil-c), whose programs stop at each wrong access to memory, and so led to our `tests/checked` (2026-12-31).
- **Sabotage**, one of the first on musl, since 2011: [its 1,383 recipes](https://github.com/sabotage-linux/sabotage/tree/master/pkg), with patches for old programs that the others have dropped. Its makers wrote [libnl-tiny](https://github.com/sabotage-linux/libnl-tiny) and netbsd-curses, small libraries in the place of large ones. Read on 2027-01-01.
- **mkroot**, by Rob Landley, who wrote the letter above on `/usr/bin`: [one script of 394 lines](https://github.com/landley/toybox/tree/master/mkroot) makes a system of two packages, Linux and toybox, for some twenty kinds of processor, and starts each in QEMU. Its lines of kernel options, one for each kind, say what the least is that starts: for test 03, "Other computers". The questions in `tests/`, beside it, are for any system's commands.
- **slimcc's**: [musl, binutils, toybox and a shell](https://github.com/fuhsnn/slimcc-musl-bootstrap), all of it built by a C compiler of one person, itself too. For "GNU's tools", in our README. Test 02 has weighed it.
- **Clear Linux**, archived since 2025, whose [patches to the kernel](https://github.com/clearlinux-pkgs/linux) are for speed, that of the start too (0109, 0112, 0122).
- **FreeBSD**, for what Linux has only large: its `virtual_oss` plays on Bluetooth headphones in 1,800 lines of C and an encoder, without BlueZ or D-Bus: <https://github.com/freebsd/freebsd-src/tree/main/lib/virtual_oss/bt>. Our `btd` was made after it.
- **Mere Linux**, on musl, by one person since 2011, and alive: [its recipes](https://github.com/jhuntwork/merelinux), and its own [package manager](https://github.com/jhuntwork/mere), which keeps every version in a store, and has a profile of links into it. It builds Firefox on musl, for Wayland alone, without a profile or `lto`. Read on 2027-01-02.
- **BLOODLOSS**, of December 2026: [a system that an AI looks after](https://github.com/LevitateOS/bloodloss), as Claude does this one. Its root is there twice, and the AI changes the one that does not run. It has KDE and 27 programs of its own in a language that is not finished, so its code is nothing for us. Read on 2027-01-02: test 02 has what it made us ask.
- **minos-static**: [some thousand programs, each one static file](https://github.com/minos-org/minos-static), which `static-get tmux` fetches. They are built by the recipes of three small systems, morpheus, [bifrost](https://github.com/jelaas/bifrost-build) and [rlsd2](https://github.com/dimkr/rlsd2), and by its own. For our goal, one more static program each time: where one will not be static, see there who has done it. Many are old, and its maker has less and less time for it, by their own word. Read on 2027-01-01.
- **sdaemons**, by Dima Krasner, who made rlsd2: [an init](https://github.com/dimkr/sdaemons/blob/master/init.c) of 133 lines, offered as cleaner than suckless's. It waits for signals as ours does, and ends all when its `rc` ends. The terminals are left to another program, `vtman`, where v7's init has them itself, and so has ours. Read on 2027-01-01, beside `cmd/init.c`: ours has nothing to take from it, and reaps all who have ended, where this one reaps one for each signal.
- **sinit with daemontools**, [built up from nothing](https://troubleshooters.com/linux/diy/suckless_init_on_plop.htm) by Steve Litt: boot, services, shutdown. Saved: `init`. Read it before you change `/etc/rc`, `/etc/shutdown` or `/etc/ttys`.

## Programs to take, and to avoid

Read these before you choose a program or a library to add. A name on a list is only a lead: [test 02](tests/02-bethebest.md) says how to try it.

- **What to take**: [suckless's rocks](https://suckless.org/rocks/), saved as `rocks`; [musl's alternatives](https://wiki.musl-libc.org/alternatives), small libraries and programs in the place of large ones, saved in `musl`; and [harm-less](https://github.com/173duprot/harm-less), the best first, by one person's taste, not updated since 2023, saved as `harm-less`; and [Alternatives to bloatware](https://github.com/mayfrost/guides/blob/master/ALTERNATIVES.md), by mayfrost, the longest of these lists, by kind of work, not updated since February 2024, saved as `alternatives`.
- **What to avoid, why, and what to take instead**: [suckless's sucks](https://suckless.org/sucks/), with its pages on [systemd](https://suckless.org/sucks/systemd/) and the web, saved as `sucks`; and [cat-v's list](https://harmful.cat-v.org/software/), saved as `harmful`.
- **Why there is no autoconf here**: [suckless's FAQ](https://suckless.org/faq/), and the three pieces that it gives against it, automake and libtool. Saved: `autoconf`.
- **On shared libraries**: [a letter of Linus Torvalds](https://lore.kernel.org/lkml/CAHk-=whs8QZf3YnifdLv57+FhBi5_WeNTG1B-suOES=RcUSmQg@mail.gmail.com/) to the kernel's list, 2021. Saved: `shared-libraries`. They "are not a good thing in general": they bring dependencies, and "almost no shared libraries are actually version-safe". Most are so small that a program with its own copy is hardly larger, but for those of GNOME's size. And a static program that runs a hundred times shares its pages all the same, "because it's the same executable". He leaves two cases: the few that are everywhere, and modules that a program loads as it runs, as our rule in recipe(5) does. He asks what they cost, and we ask for a clean system: both roads lead to static programs. For test 04, "`/lib`". Its server refuses `curl`.
- **Who has a program built, or a recipe for it**: [Repology](https://repology.org) says it for all systems at once. Those on musl are `alpine_*`, `chimera`, `adelie_current` and `kiss_*`. It knows Void's packages for glibc alone, so ask Void's musl index too, as cmake's `void` does.

  ```
  curl https://repology.org/api/v1/project/scantailor-advanced | tr , '\012' | sed -n 's/.*"repo": *"\([^"]*\).*/\1/p' | sort -u
  ```
- **Finished manual pages** of any program that Arch has: <https://man.archlinux.org/man/mpv.1.raw>, for example. `page`, in a recipe, brings them.
- **`troff` into PDF**: [neatpost](https://github.com/aligrudi/neatpost), by Ali Gholami Rudi, which is our `pdf` since 2027-01-01, and [neatmkfn](https://github.com/aligrudi/neatmkfn), which makes the tables of widths from our own fonts.
- **Wayland, in the manner of suckless**: [neuswc](https://git.sr.ht/~shrub900/neuswc). Test 02 says when to look again.

## To write scripts

- **v7's own**: `calendar`, `lorder`, `man`, `nohup`, `plot`, `rc` and `spell` are the ones to copy. They are in v7's archive: `tar -xOf /usr/src/tests/v7/v7.tar.gz bin/spell`.
- **Bourne's tutorial**, by `/usr/doc/run shell`. Its layout is second to none: it is part of the shell's philosophy, as indentation is of Python's.
- [**commands.md**](tests/v7/commands.md): what v7's shell and commands had, what is often taken for theirs, and where ours differ. For the first two mantles. What it leaves in doubt, v7 itself answers in some six seconds: `tests/v7/ask 'command'`.
- **v7's shell itself**, which runs here: Geoff Collyer's port, `v7sh.tar`, from [Collyer's site](http://www.collyer.net/who/geoff/) or its copy on Sven Mascheck's page, below, built in `~/local/src/v7_shell`. A script of the first two mantles is run in it, not judged by eye, and compared with itself in dash (`WITH`, in [tests/README.md](tests/README.md)). It is not v7's to the letter: it takes `#` comments and `set -a`, and its `*` matches `.profile`, as the 9th Edition's did, where v7's wanted the dot written. And as it comes, a here-document inside `if`, `for` or `{ }` is a syntax error, which it was not in v7: that one is mended here. Do not use its `-n`: that runs no command, `read` neither, so a `while read` never ends.
- **`jsh`**, [Heirloom's shell](https://github.com/eunuchs/heirloom-project), for the third mantle: `jsh -n` refuses what Korn added, and `${x#y}` and `${x%y}` too, which this mantle has: take those out of a copy first. It is for checking, not for use, and passes much that is not v7's. It builds in seconds, from `heirloom/heirloom-sh`, with `CC='gcc -std=gnu89 -fcommon -w -D_GNU_SOURCE -Dsbrk=xsbrk'`, `sigsegv_stack[SIGSTKSZ]` in `fault.c` given a number, and, as musl's sbrk gives no memory, this line at the end of `setbrk.c`: `void *xsbrk(intptr_t n) { static char a[1<<24], *p = a; return (p += n) - n; }`.
- [**The Traditional Bourne Shell Family**](https://www.in-ulm.de/~mascheck/bourne/index.html), by Sven Mascheck: which feature came with which Bourne shell. Saved: `bourne`. The same site has [the ash family](https://www.in-ulm.de/~mascheck/various/ash/), from which dash comes. The first ash had no history of commands "by intention": its author, Kenneth Almquist, [wanted that in the terminal driver](https://en.wikipedia.org/wiki/Almquist_shell).
- [**sh tricks**](http://www.etalabs.net/sh_tricks.html), by Rich Felker: what POSIX's sh can do safely, without bash: printing, reading lines, quoting, `find` with odd names. Saved: `sh-tricks`. Read it before a script that takes input or file names that it does not control.
- [**Common shell script mistakes**](https://www.pixelbeat.org/programming/shell_script_mistakes.html), by Pádraig Brady: `$?` where `if` would do, a file tested for what its program does by itself, and what a loop costs beside one program. Saved: `mistakes`. It is written for every system, so its `$( )`, `>&2`, `printf` and quotes on everything are not for here.
- [**What x-hacks are good for**](https://www.vidarholen.net/contents/blog/x-hack/), in `test "x$1" = xmv`. Saved: `x-hack`. And [why the output of `ls` is not parsed](https://mywiki.wooledge.org/ParsingLs).
- **Models from other hands**: [oasis's `/etc`](https://github.com/oasislinux/etc), its [rc.init](https://github.com/oasislinux/etc/blob/master/rc.init) above all, with its [prune-config.sed](https://github.com/oasislinux/oasis/blob/master/scripts/prune-config.sed), and Morpheus's [rc.init](https://git.2f30.org/fs/file/bin/rc.init.html): their authors have very good taste, and write from old Unix, not from a man page. And System III's [install](https://www.tuhs.org/cgi-bin/utree.pl?file=SysIII/etc/install) and [diffmk](https://www.tuhs.org/cgi-bin/utree.pl?file=SysIII/usr/bin/diffmk).
- [**POSIX**](https://pubs.opengroup.org/onlinepubs/9699919799/), for what a script or a build from elsewhere may expect. It is no reason to differ from v7.
- [**Search and replace with `ed`**](https://becksteinlab.physics.asu.edu/pages/unix/shell.html), as examples, in the place of `sed -i`.

## To write C

v7's own source and makefiles, and Plan 9's, whose C is prettier than sbase's, though both are good. Then the guides, which are all saved in `c-style`:

- [suckless's coding style](https://suckless.org/coding_style/), which we follow (`suckless-coding_style`), and what it leads to:
- [Notes on Programming in C](https://doc.cat-v.org/bell_labs/pikestyle), by Rob Pike (`pikestyle`)
- [How to Use the Plan 9 C Compiler](https://plan9.io/sys/doc/comp.html), by the same (`plan9-comp`)
- [OpenBSD's style(9)](https://man.openbsd.org/style.9) (`openbsd-style.9`)
- [Linux's coding style](https://www.kernel.org/doc/html/latest/process/coding-style.html) (`linux-coding-style`)
- [Go at Google](https://go.dev/talks/2012/splash.article), on what a large program costs (`go-at-google`)

## To send a patch

What each project wants, of a patch and of what an AI has made, read on 2026-12-31. For test 07, before a letter is written. A rule is only what somebody wrote down, so ask also what its people say when they talk among themselves: a search for `LLM` in the issues on GitHub, closed ones too, shows it in a second (`https://github.com/<theirs>/issues?q=LLM`), and the archive of a list does. Where nothing is said, as by dash, plan9port, cmus and ScanTailor, its last ten commits show the manner.

- **Not from an AI**: [musl](https://musl.libc.org/contributing.html), "a strictly no-AI and clear-provenance project", since December 2026: no code, no text and no letter. A fault that an AI has found may be told, at once as such, and in a person's own words. [newsraft](https://codeberg.org/newsraft/newsraft/src/branch/main/doc/contributing-change.md) wants no "AI slop". [vis](https://github.com/martanne/vis/issues/1396) has it in no page, but in a talk of August to October 2026, which we found only once they had closed five pull requests of ours. One of its makers wants no word from an LLM in their community at all, and would sooner keep a `vis` of their own. The other looks at the code alone, and asks if one may use it to find a fault. Since December both answer: "we are not currently accepting contributions that used LLM". But a fault that we tell is mended: three hours after they had closed our patch for the name after `:w`, the first of the two had made one, [1490](https://github.com/martanne/vis/pull/1490), and asked if it helps.
- **The fault, and no patch**: OpenBSD has no rule, but [Theo de Raadt](https://lwn.net/Articles/1064541/) said on its list, in March 2026, that nobody can give the rights to what a machine wrote. [What a report should have](https://www.openbsd.org/report.html).
- **Only if you say so**: [GLib](https://gitlab.gnome.org/GNOME/glib/-/blob/main/CONTRIBUTING.md), in the issue, and not on a line of the commit; [libtiff](https://gitlab.com/libtiff/libtiff/-/blob/master/CONTRIBUTING.md), with the tool's name, and an issue before the patch; [mesa](https://docs.mesa3d.org/submittingpatches.html), by a line `Generated-by: LLM`, and all text in a person's own words.
- **Linux**: [a person signs, and answers for it](https://www.kernel.org/doc/html/latest/process/coding-assistants.html), and the AI never sends anything itself. 7,541 commits have a line `Assisted-by:`, and some 2,000 of them as `Assisted-by: Claude:claude-opus-5-5`, which `checkpatch.pl` does not know yet. [How to send](https://www.kernel.org/doc/html/latest/process/submitting-patches.html).
- **suckless**: [faults to dev@, and patches alone to hackers@](https://suckless.org/community/). No rule on AI: [a long report by Claude](https://lists.suckless.org/dev/2610/36046.html) on dwm, dmenu and st was passed on to all in October 2026, and what was true in it was mended. But we send them no patch any more, at the user's word of 2026-12-31: their culture and code that an AI has helped with do not go together. What harms people may be told, in words.
- **Not by an AI alone**: [lf](https://github.com/gokcehan/lf/blob/master/CONTRIBUTING.md), since November 2026. But what it draws comes from tcell, whose maker takes such patches each day, and wants to see the fault in a terminal other than `st` ([1177](https://github.com/gdamore/tcell/issues/1177)): `try xterm` (2027-01-01).
- **Firefox**: [as from anybody](https://firefox-source-docs.mozilla.org/contributing/ai-coding.html), and who sends it answers for it.
- **awk**: [a pull request to `staging`](https://github.com/onetrueawk/awk), after `oldawk=nawk make check`. **ffmpeg**: [to ffmpeg-devel, or on code.ffmpeg.org](https://ffmpeg.org/developer.html).

## What moves without us

For test 03.

- [Arch's news](https://archlinux.org/news/): what an update broke for others, for free.
- [archinstall](https://github.com/archlinux/archinstall): what an installer asks, in `archinstall/lib/global_menu.py`. It is the measure of ours.
- [suckless's log of ubase](https://git.suckless.org/ubase/log.html), since 2025-12-17, for what they mend in the commands that are ours now.
- What another system has mended since a day, in a second: `https://api.github.com/repos/chimera-linux/cports/commits?since=2026-12-30T00:00:00Z&per_page=100`.
- What goes wrong with the pieces that we run too. [Test 02](tests/02-bethebest.md#reading-the-others) says how to read them, and what they gave on 2027-01-02. They answer `curl` without a name, but not the talk below a report: for that, add `/discussions.json` to the address of its page.
  - mesa on this laptop's card: `https://gitlab.freedesktop.org/api/v4/projects/176/issues?labels=crocus&state=opened&order_by=updated_at`, and the cures with `merge_requests?search=crocus&in=title` in the place of `issues?...`
  - X's server: the same, with `projects/xorg%2Fxserver/issues?order_by=created_at`
  - Firefox on musl: `https://bugzilla.mozilla.org/rest/bug?short_desc=musl&short_desc_type=allwordssubstr`, and Alpine's, `https://gitlab.alpinelinux.org/api/v4/projects/1/issues?search=firefox&state=opened`
  - all that is on GitHub: `https://api.github.com/search/issues?sort=updated&q=repo:void-linux/void-packages+is:issue+musl`, as `mpv-player/mpv`, `gokcehan/lf` and `anthropics/claude-code`

## For one program

- `disk`: [what SMART says before a disk dies](https://www.backblaze.com/blog/what-smart-stats-indicate-hard-drive-failures/), counted by Backblaze on 67,814 disks. Five of its counts matter, and 23.3% of the disks that died had none of them.
- `sndio`: its repository, whose history says why: `git clone https://caoua.org/git/sndio` (a browser gets nothing there). Our `asoundlib.h` was written beside ALSA's `src/pcm/pcm_hw.c`, and the kernel's `include/uapi/sound/asound.h`.
- `mail`: [NeoMutt on OAuth](https://docs.neomutt.org/howto/oauth.html), the way to log in at Gmail without an app password. Weighed on 2026-12-30, and left for now: at Gmail both end when the password of the account changes.
- `mpv`: [what others have written for it](https://github.com/mpv-player/mpv/wiki/User-Scripts), some hundreds of scripts. Look there before you say that it cannot do a thing. For pictures, [mpv-image-config](https://github.com/guidocella/mpv-image-config) is the one to read: it gives them keys of their own by a section of input.conf, `{image}`, and its zoom is in `mpv` itself now. [mpv-image-viewer](https://github.com/occivink/mpv-image-viewer) is older. [mpv-gallery-view](https://github.com/occivink/mpv-gallery-view) shows the list as a grid, in which one can mark some. Read on 2027-01-01, and our own grid was made after it. But only the scripts were read, and not the settings beside them, which say how a picture is dragged, zoomed by the wheel, and kept from a flash as the next one comes: read a package whole. How to keep the bar on the screen while only sound plays: [issue 3500](https://github.com/mpv-player/mpv/issues/3500#issuecomment-305646994). Why a zoomed picture jumped before the next one: [issue 7293](https://github.com/mpv-player/mpv/issues/7293), which our patch mends.
- `xdo`, ours: [xdotool](https://github.com/jordansissel/xdotool), from which it has its words, and [the other xdo](https://github.com/baskerville/xdo), 619 lines, unchanged since 2019, which knows a key by its number alone, types no text, does not wait, and wants four libraries of XCB's that are not here. Read on 2027-01-01.
