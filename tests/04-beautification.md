# 04: beautification

The philosophy, the mantles, the rules and the list of what to read are all in [STYLE.md](../STYLE.md).

## Your goal

To use STYLE.md, and what it says to read, to clean up the codebase of Research Linux. Since we mostly had to fix problems and bugs until now, and add new features in a haste, this had to be postponed till the initial work was done; not to say RL is complete or bug-free by any stretch of the imagination, but at least now we can start from *something*, whereas before we started ex-nihilo and had to create this 'first draft' from there.

It's now time for looking at what we did in a haste, cleaning up and polishing it according to the philosophy expressed here.

Important: from this episode of our RL journey, two things should follow: the improved, cleaned-up system, and a hook that will make it easy and non-mysterious for you to apply these cleanups as soon as you finish drafting the code you write. I say, non-mysterious, because up till now you lacked the concrete information from this document and had to play 'by ear', as it were, knowing to look out for bloat, but lacking the reference for doing it properly.

When both goals have been accomplished, then it is understood that: the hook will prevent the need of future revisions when new code will be written, and if not, the revisions will be much better, Claude will 'get it' so to speak; it won't be guessing, as before. If you think these principles need to be added to the repo, so that Claude is less likely to miss them, you can do that as well, acknowledging that too much information can cause Claude to perform worse, so: make sure the 'how to code' stuff is compact, and the 'philosophy of code' is clear and impossible to misinterpret.

## Start here: the rules of 2026-12-27

They are the user's, and each is in STYLE.md, where it is decided. Nearly nothing here was written by them: `dl`, `safe`, `install` and `root/build` are the first. `home/local/etc/claude/style` prints what a program can see of them, in all 220 scripts and recipes in five seconds:

```
cd /usr/src; home/local/etc/claude/style install makeall `git ls-files | grep '/build$'` `git ls-files home root tests | xargs grep -l '^#!/bin/sh'`
```

1. **Comments.** Keep only those that stop a future Claude from changing what looks odd and is meant. On that day there were 776 lines of them, and v7's eighteen scripts have one. How to use a script goes into its page, or into intro(1), before the line that says it goes.
2. **Where they break.** 306 of those lines go on from the one before, in 98 files. `style` sees only the worst, that end in *the* or *of*: read them all. A phrase ends before its line does, and most should be one line, in the manner of `spell`.
3. **Functions.** From three uses on, and only if the code must be the same in all: 45 are not, in 13 scripts, and 13 of those are makeall's. What recipes call of makeall stays, and the four of `compare/sandbox`, which other scripts read.
4. **Space.** Blank lines between the groups of a short script, as in oasis's [rc.init](https://github.com/oasislinux/etc/blob/master/rc.init); indentation where it is long, as in [diffmk](https://www.tuhs.org/cgi-bin/utree.pl?file=SysIII/usr/bin/diffmk).
5. **Long options.** One to a line, or two short ones: 75 lines have more, in 44 files. What a recipe passes must stay the same, word for word: print `eval "set -- $conf"; printf '%s\n' "$@"` before and after.
6. **References.** Read the model before you write: v7's own, System III's, and [oasis's `/etc`](https://github.com/oasislinux/etc). A guess shows.
7. **Names.** No user's name, password or disk is in the repository, as in oasis's [passwd](https://github.com/oasislinux/etc/blob/master/passwd): `install` writes them in `/etc`. None is left.
8. **The x trick,** `test "x$1" = xmv`. Before you add it, or delete it, see what it guards from. `safe` lost it on 2026-12-22 as an old habit, and let `!` and `(` through. STYLE.md, "Use `test` sparingly", says when it is needed; since that day, no name is in a long `test` here.

9. **No twice** is yes: `test ! x || command` is `if [ x ]`. Sixteen lines had it, `empty` above all, and none has since that day. `style` finds a new one.
10. **`test -e`** is Korn's. v7 and Heirloom have `-f` and `-d`, and what a script does not need it does without. Only `ch`, `status`, `hotplug` and lf's `previewer` have it, and `tests/hier`, for devices.

`dl` is also what golf does when it goes too far: each branch had its options whole, one to a line, and was made to share them through a variable. It was shorter, and nobody could see any more what `dl -a` runs.

## Muscle memory

Some lines are there because one always writes them, not because anyone thought of what they do: the `udevadm settle` that follows a new partition table, the quotes in `x="$1"`. Looking for them is one way to golf, and the surest: such a line goes without a loss. Conscious intention beats muscle memory any day, and code where each line was meant is also easier to read.

So ask of each wait, guard, quote, option and setting what happens without it. The answer comes from the program's source, or from a run without the line, never from memory, as memory is what wrote it. Then:

- **Nothing happens:** it goes. If it could come back, it also gets a line in [muscle-memory](muscle-memory): a pattern, a tab, and why it does nothing. The hook reads that file, and shows Claude each line of a changed script that has a habit in it. A pattern must be wrong wherever it matches, or the hook nags, and is ignored: `read -r`, `|| :` and `2>/dev/null` have real uses, so they aren't in it, and are asked about by hand.
- **Something happens, but the code doesn't show what:** it stays, with a label.
- **It once did something:** say until when. `settle` was needed until systemd 259, of December 2025: before, udevd had the kernel drop the partitions and add them again, and `mkfs` could come in between.
- **It does something, but nobody knows if it helps:** a number copied from a wiki, say. That's the user's to decide.

Where the first ones were (2026-12-23), in some 5,000 lines:

- What Arch needs, and this system doesn't: `core_pattern`, against systemd-coredump.
- Advice that travels in pairs: `fq` with bbr, needed until Linux 4.13, and never used by Wi-Fi.
- The rules of another shell: bash splits the file after `>`, so its scripts quote it. dash, ksh and v7's shell don't.
- Options that say the default again, as those of `/boot` in fstab did. For meson, compare a recipe's `conf` with the `value` in its `meson.options`. For make, compare what `make -n` prints with the option and without. An option can also hide a mistake: with `-l eng`, tesseract's default, maimpick never read Italian, for which its data is here.
- `mkdir -p` where the directory is always new.

## How the first run went (2026-12-22)

What found the most:

- Heirloom's shell itself, as a checker: `jsh -n` refuses what Korn added, and so says which shell a script really plays.
- v7's own shell, already built, where the first pass hadn't looked. Of the twenty scripts written as v7's, ten weren't, and jsh had passed them all: `${1:-x}`, `${1%%:*}`, `read -r`, `~`, `set -f`, `[!.]`, printf, a blank in `${1+-d $1}`, `read` taking two blanks for two separators. `sendto` came out shorter for it. shutdown was only parsed: a run needs stand-ins for all that it stops.
- Running the old and the new with stand-ins (compare/script, compare/makeall): it found faults in the old scripts that reading had passed over, as what fails without a word shows as a difference. A stand-in must fail where the real program does, or it hides what `set -e` will do (mountctl, with a phone).
- Then reading what was written, all the same. Four mistakes of the rewriting passed every check, and only reading found them: a variable that install already used for the disk, `expr` answering 0 under `set -e`, a line broken inside `${n% *}`, and that one of mountctl's.
- bash's `declare -f`, which prints a function as the shell parsed it: a script whose layout alone changed gives the same text before and after. It proved `install`, which nothing here can run.
- Reading a recipe beside makeall, not alone: they shared their variables' names.
- One question from the user, what each `read -r` guards from. Looked up in the source of what it reads, not guessed, it left 11 of 42, and found two bugs: menu could not join a Wi-Fi network whose name isn't ASCII, nor mountctl unmount such a directory, as wpa_cli and findmnt -P write those letters as `\xc4\x83`.
- A program compared with three others on thousands of made-up expressions (sbase's test, with dash's, bash's and v7's own): it took minutes, and found two bugs in dash.

Weighed, and left as they are:
- np and wp, yours, in their own styles, but for wp's first line. np's `^` is a pipe in jsh.
- The C: clipkeep and our patches keep to each project's style. Some lines are over 80 columns, dwm's table of keys above all; wrapping a comment isn't worth a new init. Wrap them when the code beside them changes.
- An address, and the text of a file that a recipe writes, may be over 80 columns.

## How the second run went (2026-12-24)

It went where the first had not: our C, the settings, the Lua and the awk. The hook had done its work: in 240 scripts and recipes, not one habit was back.

What found the most:

- A patch read against upstream, hunk by hunk, with two questions: can anything turn this on, and what would the next release stop on? dwm's renamed `config.def.h`, so each touch of it by upstream stopped the update, and upstream touches it most.
- Every name that points at something: a font, a theme, a file, a setting, a key in a page. "Adwaita Mono", "Adwaita-dark" and `/etc/inputrc` were Arch's, four of Firefox's settings were gone, and dwm's page named the wrong key.
- The program itself, asked for its defaults: cmus writes them all as it quits, `mpv --list-options` prints them, Firefox tells them through Marionette, meson's own reader (`mesonbuild.optinterpreter`) gave those of 186 options in a second, and a `configure` run with an option and without leaves two trees to compare.
- A file of ours inside a patch, as st-copyout was, is seen by no check: beside the recipe it is.
- `compare/screen`, made for this run.

Memory was wrong five times, and a run said so each time:

- Transparency "cannot be seen without a compositor": it dims reversed text.
- dunst's `frame_color` does nothing with a frame of 0: it hides the frame of the progress bar.
- `--disable-werror` is only for development versions: this release of binutils is marked as one.
- curl's `off` turns brotli off: it means that nobody asked, so it looks for it.
- The first check of the fonts' settings was silent because it asked about the two that do nothing.

Weighed, and left as they are:

- st's transparency and dwm's tray, at the user's word: nothing here uses them today.
- Options that turn off a library that is not here, but could come for another package (curl's brotli, imlib2's formats): libinput once found vis's Lua, and wanted it.
- The 20 lines that `v7/ask` and `uml/ask` share: a module for both would be longer.
- `htoprc`, which htop writes itself.
