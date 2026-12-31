# 05: beautification

The philosophy, the mantles and the rules are all in [STYLE.md](../STYLE.md). What to read is in [REFERENCES.md](../REFERENCES.md), "To write scripts" and "To write C".

## Your goal

To use STYLE.md, and what it says to read, to clean up the codebase of Research Linux. Since we mostly had to fix problems and bugs until now, and add new features in a haste, this had to be postponed till the initial work was done; not to say RL is complete or bug-free by any stretch of the imagination, but at least now we can start from *something*, whereas before we started ex-nihilo and had to create this 'first draft' from there.

It's now time for looking at what we did in a haste, cleaning up and polishing it according to the philosophy expressed here.

Important: from this episode of our RL journey, two things should follow: the improved, cleaned-up system, and a hook that will make it easy and non-mysterious for you to apply these cleanups as soon as you finish drafting the code you write. I say, non-mysterious, because up till now you lacked the concrete information from this document and had to play 'by ear', as it were, knowing to look out for bloat, but lacking the reference for doing it properly.

When both goals have been accomplished, then it is understood that: the hook will prevent the need of future revisions when new code will be written, and if not, the revisions will be much better, Claude will 'get it' so to speak; it won't be guessing, as before. If you think these principles need to be added to the repo, so that Claude is less likely to miss them, you can do that as well, acknowledging that too much information can cause Claude to perform worse, so: make sure the 'how to code' stuff is compact, and the 'philosophy of code' is clear and impossible to misinterpret.

## Start here: the rules of 2026-12-27

They are the user's, and each is in STYLE.md, where it is decided. The whole shell was put under them that day. `home/local/etc/claude/style` prints what a program can see of them, in all scripts, recipes and C in some eight seconds. `wp`, the user's own, is all that it should name:

```
cd /usr/src; home/local/etc/claude/style install makeall cmake `git ls-files | grep '/build$'` `git ls-files cmd home root tests | xargs grep -l '^#!/bin/sh'` `git ls-files '*.[ch]'`
```

What it cannot see is left to you, in what has been written since:

1. **Comments.** Keep only those that stop a future Claude from changing what looks odd and is meant. For each: what would Claude change, if it were not there? If nothing, it goes. How to use a script goes into its page, or into intro(1), before the line that says it goes.
2. **Where they break.** A phrase ends before its line does, and most should be one line, in the manner of `spell`.
3. **Functions.** From three uses on, and only if the code must be the same in all. What recipes call of cmake stays, and the four of `compare/sandbox`, which other scripts read. lf's settings hold shell too, which `style` does not read.
4. **Space.** Blank lines between the groups of a short script, as in oasis's `rc.init`; indentation where it is long, as in System III's `diffmk`. STYLE.md shows both.
5. **References.** Read the model before you write: v7's own, System III's, and oasis's `/etc`. A guess shows.
6. **Names.** No user's name, password or disk is in the repository, as in oasis's `/etc/passwd`: `install` writes them in `/etc`.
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

## Where to look

- **What has just become ours.** No visit had read `cmd/ubase`, as its 3,950 lines came two hours after the last one of 2026-12-30. Its `stty` had 858, for what v7 did in 237: nine functions that only set bits, and a column of 14 flags by which a second pass over the table found the members of `sane` or `raw`. Now a combination is a line of the words that it stands for, and the program reads it as it reads yours. So where a function does nothing but set what a table names, or a flag says to which group a line belongs, the group is data too.
- **Two programs that are one**, as `swapon` and `swapoff`: of the 54 lines of the second, 6 were not in the first. One name can be a link, and `basename(*argv)` says which was called.
- **The include that nothing needs.** The rewrite of `ubase` had left 22 of them in 20 of its 25 programs, and gcc says nothing of it. `style` does now: it names a header of which no word stands in the file.
- **A check that nobody hears.** Four tests printed what was wrong, and ended with 0 all the same. An import that nothing used, `sys`, showed it.
- **All files of one kind, in one sitting.** Each of the 98 recipes was clean by itself, and `style` named nothing in them. Read one after the other, they said the same things again and again. What three do by hand is a rule that is missing. So is it where a page shows lines to copy: recipe(5) had the block for a library inside a program, and fourteen recipes had it, in one form or another.
- **The one that needs it most** has the general rule already. The X server's recipe builds fourteen parts, by a loop of its own; the others had the short, special form. And ask of each exception what made it necessary: three recipes changed the `.pc` files of what they had just built, and all of it went once `pkg-config` itself knew the place.
- **Reading a recipe beside `cmake`, and a script beside what calls it**, not alone: they share their variables' names.
- **A phase written out, in its order, where a name had stood for it.** `makeall` was seen to build again, for a new musl, the very release that the user had gone back from, and `mountctl` to ask the same question in two branches.
- **The page, before a line on usage goes.** intro(1) sent the reader to dwm(1) for all the keys, and dwm(1) had only its own: some thirty keys were in no page.
- **Each `read -r`, quote and guard: what does it guard from?** Looked up in the source of what it reads, not guessed, this left 11 of 42, and found two bugs: `menu` could not join a Wi-Fi network whose name isn't ASCII, nor `mountctl` unmount such a directory.
- **A patch against upstream, hunk by hunk**, with two questions: can anything turn this on, and what would the next release stop on? dwm's renamed `config.def.h`, so each touch of it by upstream stopped the update, and upstream touches it most. Eleven patches changed pages that nobody installed any more, in 59 hunks.
- **Every name that points at something**: a font, a theme, a file, a setting, a key in a page. "Adwaita Mono", "Adwaita-dark" and `/etc/inputrc` were Arch's, four of Firefox's settings were gone, and dwm's page named the wrong key.
- **The program itself, asked for its defaults**: cmus writes them all as it quits, `mpv --list-options` prints them, Firefox tells them through Marionette, meson's own reader (`mesonbuild.optinterpreter`) gave those of 186 options in a second, and a `configure` run with an option and without leaves two trees to compare.
- **A file of ours inside a patch**, as st-copyout was, is seen by no check: beside the recipe it is.

What takes the place of a function:

- For two uses: a variable, with a command (`$on`) or a formula (`$(($f))`), or a loop of two rounds (`for v in old new`).
- For two branches that share a phase: a `case` before it, and another after it.
- For what a signal calls: the signal sets a flag, and the loop does the work. Else it is done in the middle of something else.
- For a body that is long: a `(` and a `)` on lines of their own, and no deeper indentation, as in `install`.

## How to prove it

- **Which shell a script really plays**, the shells say. `jsh -n` refuses what Korn added. v7's own shell refuses more: of twenty scripts written as v7's, ten weren't, and `jsh` had passed them all: `${1:-x}`, `${1%%:*}`, `read -r`, `~`, `set -f`, `[!.]`, `printf`, a blank in `${1+-d $1}`, `read` taking two blanks for two separators.
- **The old and the new, with stand-ins** (`compare/script`, `compare/makeall`): what fails without a word shows as a difference. A stand-in must fail where the real program does, or it hides what `set -e` will do.
- **Where only the layout and the comments change**, `compare/layout` proves it, in a recipe word by word. bash's `declare -f` prints a function as the shell parsed it: it proved `install`, which nothing here could run then.
- **Then read what was written, all the same.** Four mistakes passed every check, and only reading found them: a variable that `install` already used for the disk, `expr` answering 0 under `set -e`, a line broken inside `${n% *}`, and a stand-in that could not fail.
- **An address**, asked by the old form and by the new one, side by side: seconds, and no build.
- **A program that changes a state**, as `stty`: the old and the new get the same words, each on a terminal of its own that begins with the same random modes, and then the modes are compared too, not only what was printed. 12,000 in half a minute, as eight can wait side by side.
- **A recipe**: `makeall -cmp`, for one or two packages of each kind. All of them at once take hours, and wait for the user's word: name the price first. For the large ones, [setup](README.md#a-recipe-up-to-its-build) builds the parts and runs the configure step: what meson then would compile was the same by the old recipe of mesa and by the new, line by line. Where a file differs that was built before the present compiler, make it by the old recipe with the compiler of today. And the recipe that changes the most is the first to build, however well it reads: libX11's, which no build had tried, would have stopped at its next release, twice over.
- **Two models of one thing, fed the same random input**: sbase's `test` beside dash's, bash's and v7's own, on thousands of made-up expressions, took minutes, and found two bugs in dash. The test of `ksh` was written anew that way, 40,000 texts.

## Traps

- **Memory was wrong each time that it was asked**, and a run said so. Transparency "cannot be seen without a compositor": it dims reversed text. dunst's `frame_color` "does nothing with a frame of 0": it hides the frame of the progress bar. curl's `off` "turns brotli off": it means that nobody asked, so it looks for it. An option of binutils was "only for development versions": this release is marked as one.
- **Numbers in commit messages**, written from memory, were wrong in each of the five that had any. Count first.
- **A menu under test wrote to the real `/dev/rfkill`**, and Wi-Fi was off for 14 minutes. `compare/script` refuses now to write to anything real.
- **Stand-ins that could not fail**: `ping` always answered, and a mounted disk stayed in the list, so half of the cases tested nothing, and said "the same". Look at what ran (`SHOW=1`), before you believe it. Nor is a tool of the same day to be believed at its word: `setup -c` called mesa's old recipe "set up" as soon as its first part was made.
- **A check that is silent** because it asked about the wrong thing: that of the fonts' settings asked about the two that do nothing.
- **A short line that weighs a lot.** In a static program, a function brings all that it calls: one `sscanf` made `stty` 14 KB larger, a third of it, and one `strdup` 5, as `malloc` came with it. So hold the size of what is built against the old one's too: `nm -S --size-sort` says what came (2026-12-31).
- **A semicolon in a `:` comment** of `xinitrc`, which the shell would have run. `style` sees it.

## Waits

Asked on 2026-12-31, the first that matters most:

- *First*: **a manner for Python.** It is the language of 25 of our files and of 4,600 lines, nearly all in `tests`, more than the shell of `cmake`, `makeall` and `install` with all the recipes. STYLE.md has not a word on it, and so each session wrote its own: a tab for each level in all of them, but `'` around a string in 18 and `"` in six, `%` in most and f-strings in four, and 566 lines over 80 columns, the longest of 157. What most do already is C's and awk's own way, and could be the rule: a tab, 80 columns, `'`, `%`, one statement a line. Then `style` would read it as it reads C. The price is some ten minutes of Claude's; that nothing has changed is proven by the parsed tree of each file, which must be the same but for the f-strings. Against it: nobody but Claude reads these.
- *First*: **`pidof` can go**, 98 lines with its page. Until 2026-12-30 it knew what `pgrep` did not, a name of more than 15 letters, as the kernel cuts it there: `transmission-daemon` is all that asks for it, in `menu`, `transadd` and `watchlater`. Now `pgrep` is ours. Eight lines in `readproc` give it the name whole, from the command, and `ps` shows it whole as well. Against it: who types `pidof` from habit finds nothing.
- *Last*: **`ld` can know what each of our joined libraries holds**, as it knows since 2026-12-28 what musl's libc does: that `-lbz2`, `-llzma` and `-lzstd` are in libz, `-lgif`, `-ljpeg` and `-lwebp` in libpng, `-lssl` and `-lcrypto` in libtls, X's names in libX11. Six recipes put the new name into a `configure` by `sed`, and dwm's and dmenu's by `conf`; recipe(5) has to tell a stranger of it, and a new package stops until somebody has remembered. It is some 15 lines more in a patch of ours, and binutils and those eight built again, for the round of the bloat tour. Against it: a `configure` left at auto would then find bzip2, GIF and the like in packages that do without today, so each has to be looked at once.

## Weighed, and left as they are

- `np` and `wp`, the user's own, in their own styles, but for wp's first line. np's `^` is a pipe in jsh.
- The C, whose comments are of its own kind: a line for each function, as suckless writes them, and the numbers of the protocols. Patches keep to each project's style. Some lines are over 80 columns, dwm's table of keys above all: wrap them when the code beside them changes.
- An address, and the text of a file that a recipe writes, may be over 80 columns.
- st's transparency and dwm's tray, at the user's word: nothing here uses them today.
- Options that turn off a library that is not here, but could come for another package (curl's brotli, imlib2's formats): libinput once found vis's Lua, and wanted it.
- The 20 lines that `v7/ask` and `uml/ask` share: a module for both would be longer. So with the tests: seven of them hold a terminal by `pty`, each in a few lines of its own. Four started an Xvfb so too, until 2026-12-31: `tests/hidden` came for what Claude types by hand, and two of them use it.
- `htoprc`, which htop writes itself.
- `ch`'s arithmetic. sndioctl adds and subtracts by itself, and would need no lock, but then the steps fall between whole percents.
- `--localstatedir` and `--runstatedir` in `std`: no package here uses either any more. They are two of the row that puts GNU's tree onto ours.
- `for i in $x; do echo usr/include/$i.h; done`, in the `rm` of six recipes: a list, and how it is written.
- The question "Yes or No?" by dmenu, one line in four files. No comes first in three, and Yes in nsxiv's, which deletes: so the user wants it (2026-12-30).
- 21 recipes with a `ver`: their list of releases is at another address than the files, or the version has another form there.
