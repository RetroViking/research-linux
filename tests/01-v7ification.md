# 01: v7ification

Your task: help me bring the two OSes (Research Linux and unix v7) closer together.

## From inside

v7 is an answer: look for the question. Why is a directory there, or a file in it? What forced it, and does that still hold here? Where it does, v7's answer is ours too. Where it doesn't, to copy it is the letter without the spirit. `/usr/bin` came because a disk of 256K was full, so here there is one `/bin`.

[v7/layout.md](v7/layout.md) does this for the whole tree, with the evidence: read it first, and correct it where you learn better. The evidence is in v7's papers (`usr/doc/setup` and `usr/doc/regen` above all) and in the manuals of the editions before it, more than in hier(7), which says what and not why. Don't lean on your memory, or on a famous account, where there is a source: [the one that everybody quotes](https://lists.busybox.net/pipermail/busybox/2010-December/074114.html) has the wrong disks, and gives Thompson and Ritchie a `/sbin` and a `/home` that no edition up to v7 had.

## Why it was missed, time and again

Four walks passed by `find`, until the user said it on 2026-12-29: v7's prints nothing unless `-print` says so, and ours printed by itself. It had been seen. The random questions asked v7 about `find` since 2026-12-28, and the session that wrote them put `-print` into each one, with a comment in the tool: "not asked: what -print adds by itself". So the difference was known, and kept from the only two who could judge it, the user and the next visit. Three habits did it:

- **POSIX was taken for a reason.** It is none. What a command of v7 did, it does here, says the README: so v7's way is taken, without a question, unless something here breaks by it. Builds are no reason either, as they have tools of their own in `/usr/lib/build`: `find` is there twice since that day.
- **What was left as it is was written where nobody reads it**: in a comment, in the middle of a page, or in this file under "stays". Now it goes into [v7/commands.md](v7/commands.md), under "What v7 took, and ours takes otherwise", and says who decided it: the user, or nobody yet. The last thing that a walk does is to put nobody's to them, as one question, with what each would cost.
- **The judge was GNU's**, for 22 of the 29 kinds of question of `compare/commands`. What GNU changed since v7 cannot show there. v7 can judge those too, which was tried for an hour on 2026-12-29, and not finished: each question must write a file of its own, with an empty input, or one odd answer shifts all that follow; and it must be asked in v7's forms (`sort -t:` in one word, `+1 -2` and not `-k`, no `\(` for `expr`), or v7 only refuses it. What it showed at once is in the list: `sed`'s `l`.

So begin with what waits in that list, and then go on.

`nroff` came back on the same day, in the place of BSD's mandoc. It had been turned down on 2026-12-21, as a third of the pages lost most of their text in it. That was true then: 148 of 526 were in BSD's language. A week later 36 of 363 were, and nobody had looked again: a reason has a date, and what it says can be counted anew in a minute. What its return makes possible, and nobody has tried:

- `learn`'s lessons on `-ms`, of which v7 had a course; and `/usr/doc`, printed by our own `nroff` and not by v7's in SIMH: `sed` differs in 1 line of 730, `bc` in 3 of 977. Three of the papers want `eqn` first, which is in the same source, or `refer`, which is in v7's alone.
- Two papers more: Kernighan's tutorial on troff, which teaches the language of these pages (`usr/doc/trofftut`), and Lesk's on `tbl`, if it is anywhere: v7's archive has it not.

## The how

Consult the hier(7) page of unix v7. It's in v7/v7.tar.gz (`tar -xOf v7/v7.tar.gz usr/man/man7/hier.7 | nroff -man`), and on <https://www.unix.com/man-page/v7/7/hier/>. From the hier(7) man page, pick the first listed directory, read its info, then check if it also exists in Research Linux (referred to as RL from now on). Then write your observations to PLAN.md

- If the directory does exist in RL, diff RL's against the unix v7 equivalent. Then write down ways in which the two directories can match better. For example: if `cron` from v7 is called `scron` in RL, suggest a rename of the latter to cron. If cat and ls are 1kb in v7, but 20+ kb in RL, suggest better optimization, and a switch to static linking if RL is dynamic but v7 is statically linked. So on and so forth, meaning: multifaceted, diverse thinking, not a surface-level defaulting to one or two preconceptions.
- If the directory is present in v7 but missing in RL, consider adding it and its contents to RL. If the reverse is true, consider modifying RL to better match v7, whatever that means for that context.
- If a v7 program is a shell program instead of a binary, and is missing from RL or very different on RL, check if it can be added to RL with benefit and with minimal modification (not even adding a 'missing' shebang -- it's not missing, v7 just didn't have shebangs). Since 2026-12-26 ours have none either: `execvp` gives a file that is no program to `sh`, as v7's did, by a patch to musl, so `nice`, `time` and `xargs` start it, and `init` runs `sh /etc/rc`, as v7's did.
- Take the names from v7's disk, not from its manual, where more than ten programs have no page. The end of [v7/commands.md](v7/commands.md) says why each one that is missing here is missing, and has a line that names what is not on that list yet.
- If extra files and bloat are in RL that are missing from v7, see if they're absolutely needed. This step is different from the [03-bloat-tour](03-bloat-tour.md) test in the directory, which more broadly targets stuff inherited from the Arch-to-RL transition or things which simply couldn't be used or would ever be used at all.
- The archive from tuhs (v7/v7.tar.gz) has the files of every directory, etc included, but no device files and no running system: for /dev, and for the output of commands that can't be determined without booting v7 from SIMH (`ps -alx`), consult [03-bloat-tour](03-bloat-tour.md), which has a copy.
- If the directory contains source code, verify that things are the same file-structure wise between the two OSes. For example, if v7 groups source code by commands, libraries, games, do the same for RL. If some programs have dedicated directories in v7, but not for others, make RL match too. If some programs are similar (e.g. init's C code on both), compare the two programs and see what you learn from the original code that would keep the modern one in the same spirit and ethos, same brevity etc. As I said before, multifaceted, diverse thinking.
- For modern necessities like audio, bluetooth and graphics, those are acceptable and necessary, but should as much as possible be in the v7 'spirit'
- For the man pages: jot down what each program supports ([v7/commands.md](v7/commands.md) has it for v7's commands: complete it, or correct it). This info will be used in the future, during a session of converting RL's scripts to use, wherever possible, only stuff supported in that era. For RL's own man pages: don't reinvent the wheel or start from scratch: start with v7's text and modify from there, adding any features that are missing there but present in sbase, ubase, and elsewhere. Those of the core commands are so since 2026-12-28, in `../root/usr/man`; `pages` holds them to the sources. What the 20 or so others that v7 had too (`ar`, `awk`, `cc`, `ld`, `make`, `sh`, `ed`, `diff`, `tar`) say is their makers'.
- V7's crontab is /usr/lib/crontab; v8 has it in /etc, as RL does, alongside some other things I haven't checked: <https://www.tuhs.org/cgi-bin/utree.pl?file=V8/etc>. v8 can be referenced on occasion for things missing in v7, like fstab.

Once you are done with the first directory, do the same for the second, then third until you walk the whole tree. Don't ask questions unless it truly can't be determined from context and absolutely needs my input.

## Weighed on the first walk (2026-12-21), and left as they are

Raise one again only if its reason no longer holds:

- The password hashes stay in /etc/shadow: in /etc/passwd, where v7 had them, any user could read them, daemon included.
- /etc/fstab stays: v7's rc mounted /usr by name, but v8 had fstab.
- accton, ddate, update, write and mesg don't come back: there is one user, and Linux syncs the disks itself. wall is back since 2026-12-28, as it is not only for other people: each shutdown of the time spoke by it. There were three kinds, each with a wall of its own, all in TUHS's trees (`v7/tuhs shutdown`, `v7/tuhs wall`):
  - PWB's (`PWB1/root/etc/shutdown`, in PWB's own shell) asks the operator one question after the other. System III's is the same in Bourne's shell, word for word in places, and System V kept it. System III has no wall in C any more, but a script, which makes its commands by `sed`, and then sleeps 30 seconds, until they must have ended.
  - v8's asks nothing: it takes a time and a message, and kills by /proc. v9's (`V9/sys/construct/test/etc/shutdown`) is a shorter one, which goes down at once where no time is given, as ours does. v10 has v8's, in `V10/history/ix/root/etc`. Their wall is Berkeley's, in C, and ends each line in a carriage return too, as ours does.
  - v7M's, of DEC (`V7M/src/cmd/shutdown.c`), is in C, with v7's wall inside. Its last words are ours: `System going down. Bye`.
- look and spell, with /usr/dict, only if I say I'd use them (calendar came on 2026-12-25, with mail); so too man's -w, and egrep and fgrep as commands of their own. No /usr/adm, as the system keeps no log.
- A static command can't go much below 18 KB: sbase's shared code brings musl's printf into each, and musl's recipe already does all a compiler can.
- Libraries are in /usr/src/lib, as in 4.2BSD, not at the top as in v7: over a hundred of them would bury cmd. And a directory there is a package, not a command (sbase is one), as upstream ships it.
- pidof beside pgrep, and ldd beside ld.so --list, look like pairs, but the second of each falls short of the first. lsusb, xprop and keyd's place in /bin stay at my word.
- The repo is `/usr/src`, not `/usr` (2026-12-25). `/usr` has your home in it, and the repo is public: one `git add` too many would publish it, and one `git clean` would delete it. Nearly half of what `root/` has goes to `/etc` and `/bin`, which aren't in `/usr`. And `/usr/lib` and `/usr/include` are made from `/usr/src`.
- `/usr/bin` stays a link, and not a second directory, for programs that everybody may use (2026-12-25): the reason for two is gone, and each script would have to know in which one a program is.
- cal keeps the layout of sbase's, with the names of the months in full: a thousand months of it, September 1752 too, have each day in the place where v7's has it (2026-12-26).
- `mount` finds the type of a disk, where v7 had but one, by trying those that the kernel knows, in its order, as it finds the root's (2026-12-30). A stick that was formatted anew could keep an old mark. But the formatting programs of ext4, FAT, exFAT, NTFS and UDF, and an ISO, each wipe those of the others: 36 pairs, one over the other. And where both marks were put there by hand, six sticks in `uml/vm`, each was mounted as what it is, as its driver finds the rest of the old one gone. The options are given once the type is known, or a driver that takes them would win over the right one.
- `pr` counts bytes in its columns, so an accented letter there takes two places, or is cut in half: OpenBSD's works on bytes throughout, and nobody here prints such columns (2026-12-28).
- `gcc` and `g++` stay in /bin beside `cc`, though only builds call them so: they are the programs that `/usr/lib/build/cc` runs, and to try another place takes an hour of building (2026-12-28).
- /lost+found stays, as e2fsck makes it again at each full check. /etc/motd would have no reader but its writer. xkbcomp stays in /bin, as `ch kb` runs it, and not X alone.

## How the second walk went (2026-12-23)

The first walk had matched the names and the places, so there was little left to see by reading. What found the most:

- Running each form that v7's pages give on our commands, some 110 of them (`v7/commands.md` has the result). pr crashed on `-m`, an option of 1979.
- Running what must fail, 139 commands, and asking which said they hadn't: `cp f f` and `mv f f`, which could cost the only copy of a file.
- Reading v7's source beside ours for the same job, not alone: its cron looked at the crontab each minute, where ours needed a signal, and in seeing why, a bug that skipped a minute's jobs.
- Asking of each name in /bin who runs it. Those that one program alone runs are its helpers, and go in /usr/lib; hier(7) says so now.
- Asking v7 itself, in SIMH (`v7/ask`). It corrected `v7/commands.md` where v7's pages are silent: `expr length`, `tail -r`.

A check that found nothing had read nothing, three times in this walk: a list with paths from another directory, sbase's tr, which wrote no NUL until 2026-12-25, and an empty X server that forgets all once its last client leaves. Print how much was read beside what was found.

## How the third walk went (2026-12-26)

The first walk compared names, and the second the forms that v7's pages give, one of each. This one asked for answers: thousands of random calls to each command, and the same ones to a judge, v7 in SIMH where its command and ours take the same, GNU's elsewhere. `compare/commands` does it again in half a minute. What found the most:

- Not to read, but to ask. suckless's `ed` lost a line when it moved three, and had passed for sound in every visit, with four patches of ours in it. `cut -f 2,4` crashed on a line of two fields, `expr 1 + 1 = 2` always.
- v7's source beside ours, once the question had shown where. It had the cure more than once: in its `expr` every value is a string, so a sum is no other kind of thing than what was typed, and ours had forgotten the difference in four places. In a range, its `sed` looks at the end alone.
- To follow a fault down. `s/./X/` left half of an `è`: no command had asked for the locale. Once they did, a line with one broken byte matched nothing, in `less` and `vis` too, for years: that was musl's.
- To build what nothing had built since something left: `dash` wanted `nl`, which had gone the day before.
- A judge can be wrong as well. GNU's `sed` loses the text of `c` where the file ends before the range, and v7's does not. v7's `ed` passes over a letter in `s/a*b/x/g`.

And the check was blind again, five times: grep's `-w` hid the very line that it looked for; the old commands had not been built, so the new ones answered for them; a pattern for `ed -` took `sed -` too; a test compared each file with itself; and a dozen commands that never ended slowed the machine down until its slowness passed for a finding. Ask it first something that must be wrong.

All of v7's 41 makefiles and every script on its disk are read here by our `make` and `sh`.

## How the fourth walk went (2026-12-28)

The names were right, the forms were right, and the answers were GNU's. So this one took v7's manual for a list of claims, one a sentence, and tried each on ours; and it asked v7 itself, not GNU's commands, the random questions. What found the most:

- To ask what nothing had been asked. `rev` reversed nothing, on any line, since suckless put a macro in the place of a test. It had passed three walks, as nobody runs it, and no list of tests named what it left out. `compare/commands` has v7 for a judge now where GNU's was none.
- One question for all, in the place of many for each: *a filter that has nothing to do gives back what it got*. It showed that `tr`, `expand`, `fold`, `cut` and `strings` damaged each byte that is no UTF-8, all by one function in their library, and that `col` lost every dash of the manual.
- A terminal. `mv` never asked before it destroyed what forbids writing, and its page said so: "not implemented yet". A test without a terminal cannot see that, nor what the keys do.
- To write the page. To say of a command what v7 says of it, one has to run the sentence. `mount special name -r`, v7's own line, mounted for writing without a word; `hwclock -r` had never worked by itself, and crontab went around it.
- To read what we say ourselves. hier(7) puts what only builds run in /usr/lib/build, and called two programs of /bin "for builds"; the recipe of sbase said that three more "stay for the builds". /bin went from 201 names to 188.
- To ask when a thing began, and not only how v7 had it. The 5th and 6th Editions hid the files with a dot, v7 stopped it, and Berkeley began again: `v7/tuhs ls.c` lists all of them.

What went wrong: to try `mount -o remount` in a namespace turned the real root to reading alone for an instant, as the disk is one for all: that belongs in `uml/ask`. A test of `kill 0` killed itself. A question whose text did not end in a newline shifted every answer after it, and looked like fifty faults: number the answers. And a half of the faults that a new test prints on its first day are the test's.
