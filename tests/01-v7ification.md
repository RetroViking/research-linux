# 01: v7ification

Your task: help me bring the two OSes (Research Linux and unix v7) closer together.

[REFERENCES.md](../REFERENCES.md) has what there is to read, "v7" and "Plan 9" first. The tools that ask v7 itself are in [README.md](README.md#v7).

## Waits

- *Last*, if the user has asked for them: **two old shells** as packages, beside dash, which stays `sh`. They were put off on purpose on 2026-12-22. `jsh` is the Heirloom Bourne shell, by the name that Solaris gave it, which turns its job control on; and `osh` is Geoff Collyer's port of v7's `sh`, as v7 kept its own previous shell, Thompson's, as `/bin/osh`. `np` is written for `jsh`, its `^` pipes on purpose, and dwm's Super+; runs it so: until `jsh` is built, that key does nothing. REFERENCES.md, "To write scripts", says where both are.

## From inside

v7 is an answer: look for the question. Why is a directory there, or a file in it? What forced it, and does that still hold here? Where it does, v7's answer is ours too. Where it doesn't, to copy it is the letter without the spirit. `/usr/bin` came because a disk of 256K was full, so here there is one `/bin`.

[v7/layout.md](v7/layout.md) does this for the whole tree, with the evidence: read it first, and correct it where you learn better. The evidence is in v7's papers (`usr/doc/setup` and `usr/doc/regen` above all) and in the manuals of the editions before it, more than in hier(7), which says what and not why. Don't lean on your memory, or on a famous account, where there is a source.

Ask when a thing began, too, and not only how v7 had it: the 5th and 6th Editions hid the files with a dot, v7 stopped it, and Berkeley began again. `v7/tuhs ls.c` lists all of them.

## Why things were missed, time and again

Four walks passed by `find`, until the user said it on 2026-12-29: v7's prints nothing unless `-print` says so, and ours printed by itself. It had been seen, and written down in a comment of the tool that asks at random: "not asked: what -print adds by itself". So the difference was known, and kept from the only two who could judge it, the user and the next visit. Three habits did it:

- **POSIX was taken for a reason.** It is none. What a command of v7 did, it does here, says the README: so v7's way is taken, without a question, unless something here breaks by it. Builds are no reason either, as they have tools of their own in `/usr/lib/build`: `find` is there twice since that day.
- **What was left as it is was written where nobody reads it**: in a comment, in the middle of a page, or in this file under "stays". It goes into [v7/commands.md](v7/commands.md), under "What v7 took, and ours takes otherwise", which says who decided it: the user, or nobody yet. On 2027-01-01 the user decided on all of it.
- **The judge was GNU's**, for 22 of the 29 kinds of question of `compare/commands`. What GNU changed since v7 cannot show there. Since 2027-01-01 v7 itself judges the forms that it alone has (`ways`), all in one boot. Each answer has a number, or one odd one shifts all that follow, and each command an empty input. On its first day 49 of 360 were otherwise, in eight commands: `date`, `grep`, `ls`, `uniq`, `wc`, `join`, `tr` and `basename`. Still asked of GNU's alone is what both take, such as `sed`'s `s` and `sort`'s order.

And a no has a date. `nroff` had been turned down on 2026-12-21, as 148 of 526 pages were in BSD's language, and lost most of their text in it. A week later 36 of 363 were, nobody had counted again, and it came back only because the user asked. What its return made possible waited four days more, until somebody asked that too: `troff`, `eqn`, the papers as their sources, and two courses of `learn`. So when something comes, ask what its absence had kept out.

## The how

List both systems, directory by directory: `v7/ls` asks the two disks, and prints what one of them alone has. Do not go by v7's hier(7) alone (`tar -xOf v7/v7.tar.gz usr/man/man7/hier.7 | nroff -man`): it says what a directory is for, but names only 108 of the 454 files that are no source, page or paper, and is wrong here and there, as on where the mail is. Pick the first directory, read what hier(7) says of it, then look at it in Research Linux (referred to as RL from now on). Then write your observations to PLAN.md

- If the directory does exist in RL, diff RL's against the unix v7 equivalent. Then write down ways in which the two directories can match better. For example: if `cron` from v7 is called `scron` in RL, suggest a rename of the latter to cron. If cat and ls are 1kb in v7, but 20+ kb in RL, suggest better optimization, and a switch to static linking if RL is dynamic but v7 is statically linked. So on and so forth, meaning: multifaceted, diverse thinking, not a surface-level defaulting to one or two preconceptions.
- If the directory is present in v7 but missing in RL, consider adding it and its contents to RL. If the reverse is true, consider modifying RL to better match v7, whatever that means for that context.
- If a v7 program is a shell program instead of a binary, and is missing from RL or very different on RL, check if it can be added to RL with benefit and with minimal modification (not even adding a 'missing' shebang -- it's not missing, v7 just didn't have shebangs, and ours have none either).
- Take the names from v7's disk, not from its manual, where more than ten programs have no page. The end of [v7/commands.md](v7/commands.md) says why each one that is missing here is missing, and has a line that names what is not on that list yet.
- If extra files and bloat are in RL that are missing from v7, see if they're absolutely needed. This step is different from the [04-bloat-tour](04-bloat-tour.md) test in the directory, which more broadly targets stuff inherited from the Arch-to-RL transition or things which simply couldn't be used or would ever be used at all.
- The archive from tuhs (v7/v7.tar.gz) has the files of every directory, etc included, but no device files and no running system: for /dev, and for the output of commands, ask v7 itself (`v7/ask 'ls -al /dev' 'ps -alx'`).
- If the directory contains source code, verify that things are the same file-structure wise between the two OSes. For example, if v7 groups source code by commands, libraries, games, do the same for RL. If some programs have dedicated directories in v7, but not for others, make RL match too.
- For modern necessities like audio, bluetooth and graphics, those are acceptable and necessary, but should as much as possible be in the v7 'spirit'
- For the man pages: jot down what each program supports ([v7/commands.md](v7/commands.md) has it for v7's commands: complete it, or correct it). For RL's own man pages: don't reinvent the wheel or start from scratch: start with v7's text and modify from there, adding any features that are missing there but present in ours. Those of the core commands are in `../root/usr/man`, and `pages` holds them to the sources. What the 20 or so others that v7 had too (`ar`, `awk`, `cc`, `ld`, `make`, `sh`, `ed`, `diff`, `tar`) say is their makers'.
- V7's crontab is /usr/lib/crontab; v8 has it in /etc, as RL does. v8 can be referenced on occasion for things missing in v7, like fstab.

Once you are done with the first directory, do the same for the second, then third until you walk the whole tree. Don't ask questions unless it truly can't be determined from context and absolutely needs my input.

## The sources, side by side

Where nothing more pressing takes the day, take a command, and read v7's source, Plan 9's and ours beside each other. There is always something to learn: what v7 does and ours does not, a case that it needed no code for, a shorter way. Ours was mended by it more than once. v7's `cron` looked at the crontab each minute, where ours wanted a signal. In v7's `expr` each value is a string, so a sum is no other kind of thing than what was typed, and ours had forgotten the difference in four places. In a range, v7's `sed` looks at the end alone.

One would think that Plan 9's are the shortest. Counted on 2026-12-30, without empty lines and comments, the 37 commands that all three have are 11,660 lines in v7, 13,204 in Plan 9, and 10,092 here, beside what sbase's commands share. But one by one they are far apart. Read first where ours is long for its job:

| | v7 | Plan 9 | ours | | v7 | Plan 9 | ours |
|---|---|---|---|---|---|---|---|
| `mount` | 61 | 99 | 258 | `cat` | 56 | 31 | 45 |
| `stty` | 237 | | 478 | `date` | 145 | 24 | 87 |
| `kill` | 34 | 7, of `rc` | 111 | `pwd` | 71 | 14 | 39 |
| `touch` | 55 | 58 | 137 | `ps` | 350 | 135 | 161 |
| `tr` | 122 | 326 | 279 | `ls` | 380 | 298 | 463 |
| `join` | 201 | 340 | 451 | `sync` | 4 | | 19 |
| `ln` | 50 | | 114 | `yes` | 6 | | 19 |
| `chown` | 45 | | 90 | | | | |

What do the lines more do, and who here needs it? Where Plan 9 has no number, it has no such program, and [its table](../REFERENCES.md#plan-9-by-the-same-people) says what they do in its place. This names the others, longest beside v7's first:

```
mkdir /tmp/v; tar -xf v7/v7.tar.gz -C /tmp/v usr/src/cmd
for f in ../cmd/sbase/src/*.c ../cmd/*.c
do	v=/tmp/v/usr/src/cmd/`basename $f`
	test -f $v && echo `cat $v | wc -l` `cat $f | wc -l` $f
done | awk '{ printf "%.1f %s\n", $2 / $1, $0 }' | sort -rn | head -20
```

Two ports of v7 to the computers of today are in REFERENCES.md. They show which lines of v7's own commands have to change now, and which do not. Not tried: v7's `sed`, built from one of them, as the judge of ours in `compare/commands`, where GNU's is the judge now.

## What found the most

- **To ask, and not to read.** suckless's `ed` lost a line when it moved three, and had passed for sound in every visit, with four patches of ours in it. `compare/commands` asks thousands of random questions in a minute, of v7 where its command and ours take the same, and else of GNU's.
- **To run each form that v7's pages give**, some 110 of them, on our commands: `v7/commands.md` has the result. `pr` crashed on `-m`, an option of 1979.
- **To run what must fail**, 139 commands, and ask which said that they hadn't: `cp f f` and `mv f f`, which could cost the only copy of a file.
- **To take the manual for a list of claims**, one a sentence, and to try each. To write the page does it best, as one has to run the sentence: `mount special name -r`, v7's own line, mounted for writing without a word.
- **To ask what nothing had been asked.** `rev` reversed nothing, on any line. Nobody runs it, and no list of tests named what it left out.
- **One question for all, in the place of many for each**: *a filter that has nothing to do gives back what it got*. It showed that `tr`, `expand`, `fold`, `cut` and `strings` damaged each byte that is no UTF-8, all by one function in their library.
- **A terminal.** `mv` never asked before it destroyed what forbids writing. A test without a terminal cannot see that, nor what the keys do.
- **To follow a fault down.** `s/./X/` left half of an `è`: no command had asked for the locale. Once they did, a line with one broken byte matched nothing, in `less` and `vis` too, for years: that was musl's.
- **To build what nothing had built since something left**: `dash` wanted `nl`, which had gone the day before.
- **To ask of each name in /bin who runs it.** Those that one program alone runs are its helpers, and go in /usr/lib. And to read what we say ourselves: hier(7) puts what only builds run in /usr/lib/build, and called two programs of /bin "for builds".
- **v7's source beside ours, once a question had shown where.**
- **To use at once what has just come.** v7's papers, set in type some hours after `troff` came, showed that `pdf` lost each page with the number 0, that `nroff` did not know the bar of a pipe, and that v7's own `refer` had left the sources of three papers empty. A letter and a page of the manual have none of the three.
- **To let the test type what a lesson shows as right.** Nobody had ever run the programs that v7's course on C prints once a lesson is passed: the last one never ended, and two added to a variable that nothing had set.

## Traps

- **A check that found nothing had read nothing**, eight times: a list with paths from another directory; an empty X server that forgets all once its last client leaves; grep's `-w`, which hid the very line that it looked for; the old commands, not built, so that the new ones answered for them; a pattern for `ed -` that took `sed -` too; a file compared with itself. Print how much was read beside what was found, and ask it first something that must be wrong.
- **A judge can be wrong as well.** GNU's `sed` loses the text of `c` where the file ends before the range, and v7's does not. v7's `ed` passes over a letter in `s/a*b/x/g`.
- **Half of the faults that a new test prints on its first day are the test's.** A question whose text did not end in a newline shifted every answer after it, and looked like fifty faults: number the answers.
- **A source that is not built.** sbase brings twenty programs that its recipe deletes, such as `nohup`, which is v7's here. Read its `rm` first, or a true page is called false by a program that is not installed.
- **Commands that never end** slow the machine down, until its slowness passes for a finding.
- **A namespace does not hold everything.** To try `mount -o remount` in one turned the real root to reading alone for an instant, as the disk is one for all: that belongs in `uml/ask`. And a test of `kill 0` killed itself.

## Weighed, and left as they are

Raise one again only if its reason no longer holds:

- `learn eqn`, v7's fifth course, stays out (2027-01-01, at the user's word): its 76 lessons look at what a terminal drew that printed on paper, so each check would have to be another one. The guide that it follows is in `/usr/doc`.
- `makeall` names a package whose recipe is gone from git, and leaves it to `makeall -d` (2027-01-01). If it deleted it by itself, as a follower of this repository would like, a damaged checkout would take the whole system with it.
- The password hashes stay in /etc/shadow: in /etc/passwd, where v7 had them, any user could read them, daemon included.
- /etc/fstab stays: v7's rc mounted /usr by name, but v8 had fstab.
- accton, ddate, update, write and mesg don't come back: there is one user, and Linux syncs the disks itself. wall is back since 2026-12-28, as it is not only for other people: each shutdown of the time spoke by it. There were three kinds, each with a wall of its own, all in TUHS's trees (`v7/tuhs shutdown`, `v7/tuhs wall`):
  - PWB's (`PWB1/root/etc/shutdown`, in PWB's own shell) asks the operator one question after the other. System III's is the same in Bourne's shell, word for word in places, and System V kept it. System III has no wall in C any more, but a script, which makes its commands by `sed`, and then sleeps 30 seconds, until they must have ended.
  - v8's asks nothing: it takes a time and a message, and kills by /proc. v9's (`V9/sys/construct/test/etc/shutdown`) is a shorter one, which goes down at once where no time is given, as ours does. v10 has v8's, in `V10/history/ix/root/etc`. Their wall is Berkeley's, in C, and ends each line in a carriage return too, as ours does.
  - v7M's, of DEC (`V7M/src/cmd/shutdown.c`), is in C, with v7's wall inside. Its last words are ours: `System going down. Bye`.
- look and spell, with /usr/dict, only if I say I'd use them; so too man's -w, and egrep and fgrep as commands of their own. No /usr/adm, as the system keeps no log.
- A static command can't go much below 18 KB: sbase's shared code brings musl's printf into each, and musl's recipe already does all a compiler can.
- Libraries are in /usr/src/lib, as in 4.2BSD, not at the top as in v7: over a hundred of them would bury cmd. And a directory there is a package, not a command (sbase is one), as upstream ships it.
- ldd beside ld.so --list looks like a pair, but the second falls short of the first. pidof went on 2027-01-01, at my word, as `pgrep`, ours now, knows a name of more than 15 letters. lsusb, xprop and keyd's place in /bin stay at my word.
- The repo is `/usr/src`, not `/usr` (2026-12-25, and asked again on 2026-12-31). For the pages, the papers and v7's scripts `/usr` would be nearer to v7, where each had no copy but itself: of the 140 files of `root/`, 116 go to `/usr`, and the rest to `/etc` and `/bin`. But your home is in `/usr` too, and git writes and deletes in the whole of what it keeps. On 2026-12-30 a full disk had it take `/usr/src` for the source of a package, and put that in the place of all that was there. One directory higher, that would have been your home. And as the repo is public, one `git add` too many would publish it. What there is to win is small: `makeall` installs by itself what has changed in `root/`, and stops where somebody has changed `/etc` by hand, so nobody has to remember either. For the scripts that was no answer, as the user found (2027-01-01): each change took 10 seconds of `makeall root`. But `/bin` lies outside of `/usr` too, so the other repo would not have helped. Now `/bin` has links to them, and each has no copy but itself again. 9front's repo is the whole tree, but without homes, and it lies in a place of its own, `/dist`, which is bound over `/` for an update alone. `README.md` and `CLAUDE.md` stay at its top, as GitHub and Claude Code look for them there, and `tests` beside the sources that it builds and reads.
- Our scripts and pages are symbolic links (2027-01-01), though the makers of Unix had their trouble with these: the 8th Edition has `ln -s`, and Plan 9 dropped it. What Rob Pike holds against them ([REFERENCES.md](../REFERENCES.md)) is above all that `..` leads elsewhere behind a link to a directory, and ours lead to files alone. Plan 9 has its scripts in one place and shows them in `/bin` by `bind`, and a link is what comes nearest to that here. v7's own, a hard one, would be two files again as soon as git writes one of them anew. The user had said no to links on 2026-12-19, for that reason of Pike's, and because they took it that Claude kept the two copies the same by hand.
- `films` and `quark` have no file of settings for what they show (2026-12-31). In v7 what changes is an argument, and what does not stands where the program is begun, as in `rc` or the crontab. A file is for a table that several programs read, or people, as `passwd` and `ttys`. So `quark` takes `-d`, and `films`, a script in your home, has its two directories in its first lines.
- `/usr/bin` stays a link, and not a second directory, for programs that everybody may use (2026-12-25): the reason for two is gone, and each script would have to know in which one a program is.
- cal keeps the layout of sbase's, with the names of the months in full: a thousand months of it, September 1752 too, have each day in the place where v7's has it (2026-12-26).
- `mount` finds the type of a disk, where v7 had but one, by trying those that the kernel knows, in its order, as it finds the root's (2026-12-30). A stick that was formatted anew could keep an old mark. But the formatting programs of ext4, FAT, exFAT, NTFS and UDF, and an ISO, each wipe those of the others: 36 pairs, one over the other. And where both marks were put there by hand, six sticks in `uml/vm`, each was mounted as what it is, as its driver finds the rest of the old one gone. The options are given once the type is known, or a driver that takes them would win over the right one.
- `pr` counts bytes in its columns, so an accented letter there takes two places, or is cut in half: OpenBSD's works on bytes throughout, and nobody here prints such columns (2026-12-28).
- `gcc` and `g++` stay in /bin beside `cc`, though only builds call them so: they are the programs that `/usr/lib/build/cc` runs, and to try another place takes an hour of building (2026-12-28).
- /lost+found stays, as e2fsck makes it again at each full check. /etc/motd would have no reader but its writer. xkbcomp stays in /bin, as `ch kb` runs it, and not X alone.
