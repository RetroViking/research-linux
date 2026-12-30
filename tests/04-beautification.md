# 04: beautification

The philosophy, the mantles, the rules and the list of what to read are all in [STYLE.md](../STYLE.md).

## Your goal

To use STYLE.md, and what it says to read, to clean up the codebase of Research Linux. Since we mostly had to fix problems and bugs until now, and add new features in a haste, this had to be postponed till the initial work was done; not to say RL is complete or bug-free by any stretch of the imagination, but at least now we can start from *something*, whereas before we started ex-nihilo and had to create this 'first draft' from there.

It's now time for looking at what we did in a haste, cleaning up and polishing it according to the philosophy expressed here.

Important: from this episode of our RL journey, two things should follow: the improved, cleaned-up system, and a hook that will make it easy and non-mysterious for you to apply these cleanups as soon as you finish drafting the code you write. I say, non-mysterious, because up till now you lacked the concrete information from this document and had to play 'by ear', as it were, knowing to look out for bloat, but lacking the reference for doing it properly.

When both goals have been accomplished, then it is understood that: the hook will prevent the need of future revisions when new code will be written, and if not, the revisions will be much better, Claude will 'get it' so to speak; it won't be guessing, as before. If you think these principles need to be added to the repo, so that Claude is less likely to miss them, you can do that as well, acknowledging that too much information can cause Claude to perform worse, so: make sure the 'how to code' stuff is compact, and the 'philosophy of code' is clear and impossible to misinterpret.

## Start here: the rules of 2026-12-27

They are the user's, and each is in STYLE.md, where it is decided. The third visit, on the same day, put the whole shell under them. `home/local/etc/claude/style` prints what a program can see of them, in all scripts and recipes in some eight seconds. `wp`, the user's own, is all that it should name:

```
cd /usr/src; home/local/etc/claude/style install makeall cmake `git ls-files | grep '/build$'` `git ls-files cmd home root tests | xargs grep -l '^#!/bin/sh'`
```

What it cannot see is left to you, in what has been written since:

1. **Comments.** Keep only those that stop a future Claude from changing what looks odd and is meant. For each: what would Claude change, if it were not there? If nothing, it goes. How to use a script goes into its page, or into intro(1), before the line that says it goes.
2. **Where they break.** A phrase ends before its line does, and most should be one line, in the manner of `spell`.
3. **Functions.** From three uses on, and only if the code must be the same in all. What recipes call of cmake stays, and the four of `compare/sandbox`, which other scripts read. lf's settings hold shell too, which `style` does not read.
4. **Space.** Blank lines between the groups of a short script, as in oasis's [rc.init](https://github.com/oasislinux/etc/blob/master/rc.init); indentation where it is long, as in [diffmk](https://www.tuhs.org/cgi-bin/utree.pl?file=SysIII/usr/bin/diffmk).
5. **References.** Read the model before you write: v7's own, System III's, and [oasis's `/etc`](https://github.com/oasislinux/etc). A guess shows.
6. **Names.** No user's name, password or disk is in the repository, as in oasis's [passwd](https://github.com/oasislinux/etc/blob/master/passwd): `install` writes them in `/etc`.
7. **The x trick,** `test "x$1" = xmv`. Before you add it, or delete it, see what it guards from. `safe` lost it on 2026-12-22 as an old habit, and let `!` and `(` through. STYLE.md, "Use `test` sparingly", says when it is needed; since that day, no name is in a long `test` here.
8. **Joints.** A long pipe begins each line with its `|`: `style` sees that. A long chain of `&&` does the same, but not in an `if`, and only you can see it (2026-12-28).
9. **Doubles in what is written about it.** A rule that stands twice in STYLE.md, or a comment that says a rule again, goes.
10. **What files say in common** (2026-12-30). `style` reads one file at a time, and so do you, as long as each comes up on a day of its own. Read all of one kind in one sitting: `cat */build */*/build`. What three of them do by hand is a rule that is missing.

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

## How the third run went (2026-12-27)

It went over the shell once more, whole, with the user's rules of the morning. makeall was the most of it: of its 37 functions 17 stay, and its loop has each phase once.

What found the most:

- Writing down what a phase does, in its order, where a name had stood for it. makeall was seen to build again, for a new musl, the very release that the user had gone back from, and mountctl to ask the same question in two branches.
- Looking for the page before deleting a line on usage. intro(1) sent the reader to dwm(1) for all the keys, and dwm(1) had only its own: some thirty keys, those of mpv, and most variables of these tools were in no page.
- `compare/layout`, made for this run: where only the layout and the comments change, it proves it, in a recipe word by word.
- `style` itself, which counted a word in a message as a use of a function, and so had passed over `on`, `src` and `back`.

What takes the place of a function:

- For two uses: a variable, with a command (`$on`) or a formula (`$(($f))`), or a loop of two rounds (`for v in old new`).
- For two branches that share a phase: a `case` before it, and another after it.
- For what a signal calls: the signal sets a flag, and the loop does the work. Else it is done in the middle of something else.
- For a body that is long: a `(` and a `)` on lines of their own, and no deeper indentation, as in `install`.

Four mistakes of the run's own:

- A menu under test wrote to the real `/dev/rfkill`, and Wi-Fi was off for 14 minutes: `compare/script` replaced a path only where a `/` followed it. It refuses now to write to anything real.
- Stand-ins that could not fail: `ping` always answered, and a mounted disk stayed in the list, so half of the cases tested nothing, and said "the same". Look at what ran (`SHOW=1`), before you believe it.
- A semicolon in a `:` comment of `xinitrc`, which the shell would have run. `style` saw it.
- Numbers in commit messages, written from memory, and wrong in each of the five that had any. Count first.

Weighed, and left as they are:

- The C, whose comments are of its own kind: a line for each function, as suckless writes them, and the numbers of the protocols.
- `ch`'s arithmetic. sndioctl adds and subtracts by itself, and would need no lock, but then the steps fall between whole percents.
- The addresses of netdiag and of recipes, over 80 columns.
- `np` and `wp`, the user's own.

## How the fourth run went (2026-12-30)

It went where no visit had been: between the files. Each of the 98 recipes was clean by itself, and `style` named nothing in them. In one sitting they turned out to say the same things again and again:

| What they did by hand | How often | What does it now |
|---|---|---|
| wrote an address twice, to get a release and to ask for the newest | 52 times | a `*` in the address |
| made a directory of the layout in `$D` | 38 | it is there |
| built a library that is no package of its own | 58 libraries, in three ways | `part` |
| joined archives into one library, in five lines | 7 | `whole` |
| told pkg-config where all this lies, or bent its files | 13 | our `pkg-config` sees where each file is |
| compiled a program of ours, and copied its page | 8 | `std`: the section of the page says the place |

So the recipes have 2,289 lines, from 2,555, and `cmake` 757, from 695. random's has one.

What found the most:

- **The page that teaches it.** recipe(5) had the block to copy, "This is how nsxiv has libexif", and fourteen recipes had it, in one form or another. Where a page shows lines to copy, a rule is missing.
- **The one that needs it most.** The X server's recipe builds fourteen parts, so it had the general rule already, in a loop of its own. The others had the short, special form. What the loop tested for (is it autoconf's or Meson's?) was no bloat: the first draft of `part` lacked it, and X's makers are moving from one to the other now.
- **Asking of each exception what made it necessary.** Three recipes changed the `.pc` files of what they had just built, one of them then needed an exception to that, and the X driver three options against it. All of it went once `pkg-config` itself knew the place.
- **What a later decision made dead.** The pages of sbase and ubase have come from `root` since 2026-12-28, and theirs are deleted; but eleven of our patches still changed them, in 59 hunks, on each of which the next commit of suckless's could have stopped an update. The pages of patches that are to be sent stay.
- **Our C**, nine tenths of it written after the second visit, the only one that had looked at C: 5,000 lines, and nothing worse than `sizeof` in two manners. It had been written with the guides open, and with a test for each program.

What shows that nothing changed:

- Every address, asked by the old form and by the new one, side by side: seconds, and no build.
- `makeall -cmp`, for one or two packages of each kind. All of them at once would have taken hours, and were refused, rightly: a build of hours waits for the user's word. Without the five largest it was 18 minutes, and the word came at once: name the price first.
- A control, where a file differs that was built before the present compiler: the old recipe, with the compiler of today, made the very `grep` that the new one makes.
- [setup](README.md#a-recipe-up-to-its-build), for the large ones: their parts are built, and their configure step runs, in minutes. What meson then would compile, of mesa and GTK, was the same by the old recipe and by the new, line by line.
- Two models of one thing, fed the same random bytes: the shell's test was written anew that way, 40,000 texts.

And what none of these showed: libX11's recipe, which no build had tried yet, would have stopped at its next release, twice over.

- The old one gave `xcb-proto` a real prefix, and nothing said why. Read once more, line by line against the new one, it did: libxcb asks pkg-config for a variable, the place of those modules, and runs them there. So `pkg-config` answers that too with the real place.
- Then only its build showed the other fault. `libtool` leaves a `.la` file beside each library, which says that all is in `/lib` already, and believes it, once it finds one: the old `pkg-config` had never told it where to look. `part` deletes them now. So the recipe that changes the most is the first to build, however well it reads.

Nor is a tool of the same day to be believed at its word: `setup -c` called mesa's old recipe "set up" as soon as its first part was made, and only the file that it should have left was missing.

The patterns of the old blocks are in [muscle-memory](muscle-memory): they find 75 lines in 51 of the old recipes, and the hook names one that comes back.

Weighed, and left as they are:

- `--localstatedir` and `--runstatedir` in `std`: no package here uses either any more. They are two of the row that puts GNU's tree onto ours.
- The tests: seven of them hold a terminal by `pty`, and four start an Xvfb, each in a few lines of its own, in two languages. A module for all would be longer.
- `for i in $x; do echo usr/include/$i.h; done`, in the `rm` of six recipes: a list, and how it is written.
- The question "Yes or No?" by dmenu, one line in four files. No comes first in three, and Yes in nsxiv's, which deletes: so the user wants it (2026-12-30).
- 21 recipes with a `ver`: their list of releases is at another address than the files, or the version has another form there.
