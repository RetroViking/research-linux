# Tests

What Claude Code checks and improves in the system, one test a session. Each numbered file is a test: what to do, in full.
To run one, tell Claude "do the next test", or name it: "do the doctor".

Each kind of knowledge has one place, so that nothing is told twice:

| What | Where |
|---|---|
| how to look, and the traps | the file of the test, by subject, and not visit by visit |
| what is left to do, or waits for the user's word | the file of the test that will do it, under "Waits" |
| what was tried, and why it stays as it is | the same, under "Weighed" |
| what the user had to find, by its kind | `misses`: see [What the user finds](#what-the-user-finds) |
| what has grown, and why that is better | [CHANGELOG.md](../CHANGELOG.md) |
| what there is to read | [REFERENCES.md](../REFERENCES.md) |
| what trips Claude in any session, and what only the user or their computer has | Claude's own memory, by subject too: no report of a visit, and no trap that is here |
| which test comes next, and the numbers to compare | `log`, a line for each test done, the last at the end |

Until 2026-12-30 each line of `log` told all that the visit had found: `git show 686a0f58:tests/log`.

## What Claude does

1. Read `../README.md`, `../STYLE.md` and `../CHANGELOG.md`, unless they're loaded already, as `CLAUDE.md` does. Then read
   `../REFERENCES.md`, whole: a test names the part that it begins with, and what helps is often in another.
2. Pick the test: the one named, or else by the last line of `log`. If it says `begun`, that
   test was cut short: go on with it, from its notes (`PLAN.md`, if it wrote one) and
   `git log` since that day. If not, take the test after it, and the first one after the
   last, or when `log` is empty; but pass over one that was done out of its turn, a day or
   two before. Do one test a session, no more.
3. If the test is a new one, and `PLAN.md` is here from an earlier one, move what is still open in it to the test that it
   belongs to, but for what was decided against, and delete it.
4. Add a line to `log`, such as `2026-12-22 v7ification begun`, and commit it.
5. Read "Waits" in the test's file, and ask the user what it says to ask *first*. Then run `said`: it prints what they wrote
   since the last visit of any test. What they had to point out, and has no line in `misses`, gets one. The kind that has the
   most lines comes first in this visit, as there the tests are blind: `grep -v '^#' misses | cut -f3 | sort | uniq -c`.
6. Do the test, by the global `CLAUDE.md`'s rules: fix the bugs, and keep what changes a feature or the design for step 7.
   Before proposing a change, see that it wasn't decided against: `git log -i --grep=<name>` says so, as does your memory.
   What changes in `home/local` goes to the user's own `~/local` too, as a patch, before the commit:
   `git diff HEAD -- home/local ':!home/local/etc/claude' | patch -V none -d ~/local -p3`. Never as a copy,
   which twice has erased lines that only the live file had: `slips` refuses it. The hooks run from here.
   What changes in `root/bin` runs at once, for the user too, as `/bin` has links to it: try it as a copy, elsewhere, and
   check out nothing older in `/usr/src` itself.
7. Ask, all at once, what the file says to ask *last*, and what the visit has found.
8. Correct what the test's file says that is no longer true. Each visit also looks in a way that no visit has tried. One that
   finds something stays, with the day and what it found, and one that has found nothing in two visits goes: so the file
   changes by what works, and does not only grow. A trap goes there too, and not into Claude's memory. What has grown goes into the changelog, in the part of that test: what was
   there before, what is there now, and why that is better, in three or four lines. Many a visit brings none, as a mended
   fault is told by its commit.
9. Put `done` in the place of `begun`, with nothing after it but the numbers that the next visit compares, and commit and
   push. One of them is the lines that `misses` got since the last visit of any test, as `misses 2`: the tests work if it falls.

A new test is a new file, with the next number.

## What the user finds

What the user has to point out, though a test is there for it, is a fault of that test, and the tests grow by it: in any session,
and not only in a visit. Until 2027-01-01 the thing was mended, and its test got one more question, about that thing alone. So
the user had to find the next of its kind too. The scripts of `/bin` were copies of those in `root/bin`, and that was in front
of Claude six times in 13 days. The user had asked about such copies three times. One visit had written down that v7's had none,
and another had counted 101 runs of `makeall root`, and put them under builds.

1. **The problem counts, and not the cure that they propose.** "Should `/usr` be the repo? You have to remember to synchronise
   both" got a no, for good reasons, and the copies stayed. If their cure will not do, find one that does, or the problem goes
   under "Waits", in their words. And a no to a cure of yours may rest on what you did not tell them: write down its reason,
   or that you do not know it, and when the same problem comes up elsewhere, say how things are now, and propose it again.
2. **Mend it, and then say of what kind it is**, in a sentence that does not name the thing: "one thing in two places, which
   somebody has to keep the same".
3. **Look for the rest of that kind, at once and everywhere**, by a few lines of a program if one can see it. Mend what that
   finds, or propose it. For the scripts it took ten seconds, and found 39 files of the user's home and 230 pages.
4. **Give it a line in `misses`**, and a new kind, if none fits. If the look found more than the thing itself, it goes into the
   file of its test.

The hook asks for this before each push.

## What waits

What is left to do stands in the file of the test that will do it, whatever session it comes from, and in no other list. Until
2026-12-30 there was a `TODO.txt` too, where each test left a tail that nobody pulled.

- An item stays only if it serves fidelity to v7, updates that run for years untouched, or daily use.
- What can be done at once is done, and not written down. An item says what it waits for, and why nothing sooner will do:
  [the doctor](06-doctor.md) reads all of them for the harm that they do.
- A question says when to ask it. *First*: a yes is work for that visit, or changes what it looks at. *Last*: the visit can
  still change the answer, or a yes wants a restart, or the user's hands. It gives the price, what speaks against it and how
  it was tried, so that a yes or a no is all that is needed.
- What is answered goes: it is done, or, after a no, it stands under "Weighed", with the reason and the day.
- The repo is public, so nothing private goes there.

## The order

What can change the most comes first. The first three ask what the system should be: as v7 (01), as others have found it (02),
and as we live and work with it (03). A yes there can replace a part, or change how all of them are made. Then how much of it
there is (04), and how it is written (05), which change much less. The doctor (06) comes after all of them, as only what has
changed is worth another look. And what is said of it comes last (07). So no test spoils what the one before it has done.

The first four can each want much built anew. What the first three decide, and only a round of builds can prove, waits for the
round of the bloat tour, so that there is one and not four.

The order has changed twice, so `log` has names, and a commit means the numbers of its day. Until 2026-12-29 the doctor was 02, and
"be the best" 05. What the bloat tour broke, the doctor found only on its next turn: `mpv` heard no letter outside ASCII for five
days. And PipeWire, BlueZ and D-Bus were trimmed, and then cleaned, a day before "be the best" replaced all three. Until
2026-12-31 the bloat tour was 03, beautification 04, the doctor 05, and quality of life 06. So what that one had changed in
`makeall`, `install` or `hotplug` was in use for days before the doctor looked at it.

## Lines that habit writes

`muscle-memory` holds the ones found to do nothing, each as a pattern and the reason. `home/local/etc/claude/style <script>
...` looks for them, and for what else a program can see of [STYLE.md](../STYLE.md): lines over 80 columns, a comment that
the shell reads or that breaks off inside a phrase, crowded options, a function used once or twice, a `trap` on 0 that Ctrl+C
passes over. In C it sees the columns too, `sizeof` without its parentheses, and a header of which the file uses nothing. In
Python it sees those that are wide, two statements on one, the wrong quotes, an f-string, and an import that nothing uses.
A hook, `home/local/etc/claude/tidy`, notes the files as each turn begins. Before a `git push`, it names those that changed since,
asks whether the work is done as the global `CLAUDE.md` wants it, and runs `style` on all three: `recall` holds
the push back for it, once, and the same push then goes through. As the turn ends, it asks about what changed after that, or was
never pushed. Until 2026-12-29 it asked at the end alone, and a script with four faults had been pushed by then.
[05-beautification](05-beautification.md) says how to find more habits, and what goes in. The hook also names each script in
your `~/local` that lost its execute bit, which the copy in `home/local` has. And where the C of a command changed, in a
patch or here, and its page did not, it asks if the page is still true: many a fix changes nothing that it says.

## Commands that fail here

`slips` holds the forms that Claude types from habit, and that this system does not have: `cat -n`,
`ls --color`, `timeout`. Each line has a pattern, a proof, and what to type. It also names the trees that take
minutes to search, such as your settings, where Firefox keeps 17,000 files. A hook,
`home/local/etc/claude/recall`, looks there before each command of Claude's, and refuses it, with what to type
in its place. A search of such a tree may run in the background. `style` asks it about scripts.

What Claude types itself has GNU's `sed` and `grep`, and a `sleep` that takes half a second, by `home/local/etc/claude/env`, which
Claude Code reads before each command. Until 2026-12-31 its shell had a `find` and a `grep` of Claude Code's own, which pass for
GNU's, but the system's `sed`: 83 of 277 refusals were `sed -i` and its like. In a script, and behind `xargs` and `doas`, all of
them are the system's, and there `slips` still refuses.

Until 2026-12-27 it only put a note beside the result, and half of its notes were false alarms: Claude passed them
over, and searched the whole disk again in each session, 150 minutes in eleven days. So a new line has to be right
wherever it matches. To try a change of `recall`, give it the commands of old transcripts, and read what it refuses now and
did not before, or the other way round: each as `{"command":"..."}`, on its input, as it takes a file for a script.

`reruns [day]` says what `slips` lacks, from the transcripts of Claude's sessions since that day, or
else since quality of life was last done. It also runs each proof: one that no longer fails is a line to
delete. And it shows each to `recall`, alone and in a script, as `recall` reads the two in other ways: until 2027-01-02 it saw nothing
of `pgrep` in a script. It takes some 20 seconds, and a third of one for the session of now. `tidy` runs it on each turn of Claude's
as it ends, so that a mistake is on the list before it can come again. [03-qualityoflife](03-qualityoflife.md) says what to do with the answer.

`tidy` also names what is new in the home and begins with a dot. Such a directory comes from a program that ran
without the variables of a login (`env -i`, `doas -u`, a chroot). Two did on 2026-12-27: Claude's tests, and
`/etc/vol`, now `/etc/session`, by which each press of a volume key made `~/.cache`. Deleting it is no cure: find who ran the program,
and give it the variables. The date of the directory says when.

## What makeall asks by itself

A recipe's `check()` names the test that `makeall` runs on a new build before it installs it: recipe(5). Where the test finds
something wrong, the old program stays. So nobody has to remember any more to run these after a release: `vis`, `less`, `ksh`,
`compare/shells` (dash), `compare/commands` (sbase, awk, OpenBSD's, nroff), `firefox` (GTK too), `mail`, `notify`, `learn/try`,
`xdo`, `mpv`, which is for its settings, those of `lf`, `dwm` and the sound of a pause too, `dwm`, how it leaves, `card`, for whatever stands between a film and the graphics card (mesa, libva,
ffmpeg, mpv, Firefox), and, once `uml/mklinux` has been run, `cmd` and `wifi`. Each takes a minute at the most. The others are
run by hand: a new look nobody can judge but you.

On its first day, 2027-01-01, it was given four bad builds that December had brought unseen, and it refused each: an `awk` that
lost statements, as its makers had released it, and the `mpv`, the libva and the mesa by which films went to the processor.

## Comparing old and new

What is rewritten must do what it did. Eight tools show whether it does; each prints what
differs, and nothing but a count when nothing does. Break the new version on purpose once,
to see the difference show.

- `compare/layout old new` says what differs in two versions of a script or a recipe beside their
  layout and their comments. Where it says nothing, there is nothing more to try.

- `compare/script old new [arg ...]` runs both versions of a script, each in a fresh home, with
  stand-ins for the programs it calls, and says what differs in what they ran, printed and left:

  ```
  git show HEAD:root/bin/xdg-open >/tmp/old
  STUBS='mpv curl firefox dl transadd' compare/script /tmp/old ../root/bin/xdg-open https://a/b.png
  ```
  With `WITH`, the second runs in another shell, and may be the same script:

  ```
  WITH=~/local/src/v7_shell/sh compare/script ../root/bin/man ../root/bin/man 8 rc
  ```

  | Variable | What it holds |
  |---|---|
  | `STUBS` | the programs to stand in for, whose calls are compared; `kill` always is one |
  | `CAN` | the directory of what they answer: a file of shell for each |
  | `EATS` | those of them whose input is compared too |
  | `SETUP` | commands that fill the home |
  | `IN` | a file there to give as input |
  | `FAKE` | paths, as `/sys`, `/etc` and `/dev/rfkill`, to look for in the home instead |
  | `SORT=1` | for a script that runs things side by side, or leaves some running |
  | `SHOW=1` | prints what the new one did |
  | `MAX` | the seconds that each may take, 10 unless you say |

  It refuses a script that would write to a real device, or to a file of the system. Until 2026-12-27 it
  did not, and a menu under test turned the real Wi-Fi off. A stand-in fails only by `exit 1`: read with
  `SHOW=1` what ran, as one that always answers yes tests nothing.

- `compare/makeall [commit [directory]]` takes `makeall` and its `cmake`, as they were in that commit, the last one
  unless you say, and as they are here, or in that directory, side by side, through 87 steps in a
  small `/usr/src` of its own: new releases, a changed soname, your commits, a conflict,
  packages that fail, an upload offline, a removal, a package trimmed, a version gone back
  to, a run cut short, the turns of old packages, a server that is gone, a patch that `git revert` took back,
  a library joined from its parts, one that a program opens by its name, two programs of ours that only their pages
  describe.
  It takes 15 seconds, and nothing it does leaves `/tmp`.

- `compare/cuts [directory]` stops `makeall` at some 40 moments of a new release, of the same by the package's name,
  of `-r`, of `-b`, of two turns, of a patch that a `git pull` changed and of a new clone, as a power cut would, runs it
  again, and names the moments whose end is not that of a run that nobody cut, with what ran then, and what the second run
  said. Then it fills the disk instead, but for 0, 12, 24 ... 228 KB, and gives the room back before the second run. Last, it
  cuts nothing, and has one command after the other fail, some 60 on each of three roads, while there is a new list of files:
  it names those after which `makeall` says that all is well, and / is not. It takes some two minutes, the seven side by side,
  each in the same small `/usr/src`, which `compare/sandbox` makes. Run it after each change to `makeall` or `cmake`. `STEP` is
  the milliseconds between two cuts, where you want others.
  On its first day, 2026-12-26, `-b` lost the good version at 21 of 76 moments, and `-r` a link, as
  `/bin/sh` is one. On 2026-12-28 two faults made on purpose passed both of these tools: nothing had cut a release that
  nobody named, and the stand-in for `chown` left the setuid bit, which the real one clears. On 2026-12-29 the first full
  disk had `-b` forget which release it had left, so that the next `makeall` would have installed that one again. On
  2026-12-30 the first new clone showed the worst: a disk that was full as it began left half a repository, and the next
  `makeall` took `/usr/src` itself for the package's source, and overwrote it. On 2027-01-01 the first command that failed
  was the `find` of a pipe, where `set -e` hears only the last: the list of the new files was empty, and so all of the
  package was deleted, without a word.

- `compare/screen old new steps` runs two builds of an X program, each on a server of its own,
  through the same steps, a line of commands each, and says after which of them the screens
  differ, or what was printed. `compare/steps` has those for dwm, st and dmenu, some 20 seconds
  each: for a change to our patches, and for a release that moved them.

  ```
  cd compare; ./screen /bin/dwm ../../cmd/dwm/src/dwm steps/dwm
  ```
  In a line of the steps, `P` is the program. `W` is the seconds from a step to its picture, `.15`
  unless you say, and `OUT` where the first two pictures that differ go.

- `compare/commands [name ...]` asks our core commands, and a judge, the same random questions, some 7,000 in a
  minute. A name is that of a kind of question: `files` has `cp`, `mv`, `ln` and `rm`, and `tree` `ls` and `find`. A
  wrong one prints them all. v7 itself judges `ed`, `rev`, `col`, `cmp`, `tee`, `ls`, `find` and `nroff`, and, as
  `ways`, the forms that it alone has, such as `sort +1 -2`, all in one boot; the file that should come out judges
  `diff` and `patch`, and what went in judges `same`: twenty filters that have nothing to do, and must give back each
  byte. For the others it is GNU's commands, whose source it gets, and makes once, in four minutes, and for `awk`
  GNU's, by `try`. `letters`, of several bytes, which GNU's count as so many, brings its own answers. `makeall` runs
  it, and by hand it belongs after a change to musl. Without a disk that has v7 on it, v7's part is left out. `SEED=2`
  asks others, `N` is how many of each, 300 unless you say, and `OURS` where our commands are, and `MEM` the KB that
  each may have. On its first day, 2026-12-26, twenty of our commands answered 880 of them wrongly, and some lost
  data. On 2026-12-29 `awk` lost each statement but the first of a block within a block.

- `compare/speed` asks how long our commands take, in 25 seconds, best with nothing else at work. It gives each a text of 80 KB,
  and then one four times as long, once as one long line and once as many short ones, and names what needs more than eight
  times as long for it. Then it gives 2 MB to ours and to GNU's, which `compare/commands` makes, and names what takes three
  times as long as theirs. `find`, `diff` and `tar` have no judge there. `OURS` is as for `compare/commands`, whose texts are
  all short. So nobody had seen, until 2026-12-31, that `sed` took 62 seconds for a `y` on one line of 232 KB, nor that `tail`
  took 3.6 for one of 4 MB: both take some 10 ms now.

- `compare/shells [shell]` gives `dash`, `ksh` and `bash` the same random scripts, 1,500 in 15
  seconds, and prints those in which `dash`, or the shell you name, stands alone, made as small as
  they can be. `DASH=` names another one, not yet installed, and `SEED` and `N` ask others, or more.
  `ksh` is often alone: it counts bytes, not letters. On its first day, 2026-12-26, it found that
  `"$@"$a` passed an empty argument where `a` has two blanks in a row.

## A judge that sees memory

`checked` is a `cc`, Alpine's gcc by `try`, whose programs stop, with 99, as soon as they read or write where they should not.
What nobody has set holds a pattern in them, and not the zero that chance gives. It needs no question whose answer is known: any
input will do, and any of these tests can try what it made. A test that compiles takes it by `CC`:

```
CC=/usr/src/tests/checked ./mail
./checked -D_GNU_SOURCE -o /tmp/new/id ../cmd/id.c ../cmd/util.c
MEM=unlimited OURS=/tmp/new compare/commands
```
The reports are files, `/tmp/checked.*`, with the line and who called it: look there after each run, as a test can swallow what a
program says. For a package, copy what git has of its `src`, and give its `make` or `configure` this `CC`, `-O1`, and
/usr/lib/build in `PATH`. In `uml/ask` it wants musl's loader and libgcc_s in the `lib` of its directory, and in `cmd` that
`su` and `passwd` are root's. Some need a larger stack (`ulimit -s`).

On its first day, 2026-12-31, all of our own C was clean. In that of others, which had passed every test here, it found that `find
-perm -444` read what nobody had set, that `awk` copied from memory that it had given back, and that `less` could open a file at
line 924, as the window grew. Each of them went well by chance.

## A screen that nobody sees

`. /usr/src/tests/hidden`, as the first line of a trial, gives the rest of it a screen and a home of its own, and no sound. So no
window, message or file of the trial reaches you. All of it goes as that shell ends. Each variable that led into your home leads
into the new one, so our own scripts find there what a login gives them. `shot file.png` takes a picture, and `SIZE` is another
size than 1366x768.

```
. /usr/src/tests/hidden
dwm & st -e man ls & xdo sleep 1
shot /tmp/ls.png
```
In the week to 2026-12-31 Claude had started such a screen by hand 181 times, each time by some eight lines from memory. 128 of
them left the runtime directory yours, where programs find each other: so `slips` refuses an `Xvfb` of one's own, unless it needs
an option that this one has not.

Use it for `vis` too, though it opens no window: what is deleted in it goes into X's clipboard, and that was the user's on
2026-12-31, by a key of `less` that starts the editor.

What is there for 30 ms no picture shows, and a person sees it: `ffmpeg -f x11grab -framerate 50 -i $DISPLAY -t 1 -f framemd5 -`
writes a sum for each moment, and `uniq` leaves one for each change. So `mpv` counts the steps from one picture to the next. As
raw frames it wants `-fps_mode passthrough`: ffmpeg made up those that it thought missing, a thousand copies of the first, and so
nothing seemed to change (2027-01-02). What a window manager uncovers for a moment stays to be seen if the program stands still
meanwhile, by `kill -STOP`: the wallpaper was there in 8 of 8 pictures, and the camera had missed it in 2 of 9.

What only the graphics card shows is filmed on the real screen, and nobody sees that either. `film.c` makes a window there, far
outside, which `dwm` passes over, and runs a program in it. It presses what its stdin says, and prints each moment at which the
window looks different, and how many of 100 points have changed. `-o` keeps a picture of each in a directory.

```
cc -O -o /tmp/film film.c -lX11
printf 'sleep 1\nkey space\n' | /tmp/film -o /tmp/pics 2 mpv --wid=%w --no-audio a.png b.png
```
On its first day, 2027-01-02, the first picture came as 6, and 94 a second later: a piece of 320x200, by a patch of ours that
every question on the hidden screen had passed.

What to know there: each home is new, so time the second run of a program, as the first makes its caches (`mpv`'s fonts took
0.12 s, 2027-01-01). It has no OpenGL, so `mpv` needs `--vo=x11`, and nothing that the graphics card does is tried. Wait for a
window by `xdo search`, as the first program of a home takes longer, but some ten times and no more: `--sync` has no end, and
with a program that does not start, `makeall` would wait for ever (2027-01-02). At a TERM `dwm` asks the windows to close, so there
`kill -9` ends it at once. The first program of GTK notes on the screen which OpenGL it found, and then the second loads none, until
`xprop -root -remove GDK_VISUALS`. On a real screen X is root, and mesa writes `/.cache`, unless `HOME` is elsewhere.

## The compiler that remembers

`cc` holds `/usr/lib/build/cc`, by which `makeall` compiles nothing twice, against the compiler itself: the object,
the list for `make`, what it says and how it ends, in 20 cases, the first time and the second, when it copies. It
takes four seconds, and prints what differs, and a count. Run it after a change to that script, and after a release
of gcc: a wrong object, given without a word, would be the worst fault of all. A directory names another one to try.
It does not see what `make` passes on, which on 2026-12-27 stopped eleven packages: so after such a
change, `makeall -cmp sbase less libdrm` too: a makefile with variables of its own, a `configure`, and Meson.
If you doubt what a build got, delete /usr/src/obj, and all is compiled anew.

## What a program looks for in vain

`vain command ...` runs a command, and then says each file, program and socket that it asked for and did not get, the most
asked for first. The first time, `try` gets it `strace`. Most lines are places where a thing could also be, such as
`~/.icons`. Look for what has nothing in its place. On its first day, 2026-12-29, it showed that `mpv` had heard no letter
outside ASCII for five days, as X's `Compose` for it had gone with the languages that nobody here speaks. Run it on what
loads a library, after a visit that made libraries smaller.

`try strace -f -z -e trace=file command` says the opposite: what a program does open. So what is
installed beside it, and never opened, has no reader (2026-12-29: nine files of Firefox).

## What /lib holds

`libs` counts the libraries, and says how many each program loads as it starts, which have one user alone, and which none:
for the bloat tour, and the README's "Where we go".

## Who asks for a header

`headers` reads each `#include` of the sources here, and names the headers in /usr/include that none of them asks for, and
those that one other header alone asks for, which `pieces` in a recipe can put into that one, if it asks only once: see
recipe(5). It takes two minutes. It does not see what a recipe fetches by itself, as GTK's cairo and ScanTailor's Qt: `grep
unpack */*/build` names those. So a header that it names is out only once its users are built without it, and come out the
same.

## Our system, booted without a reboot

`uml/ask command ...` boots this system in User Mode Linux, a kernel that runs as a program,
and prints what it answers: its real `init`, `rc`, `getty`, `login` and `shutdown`, on copies of
its disks. It takes a few seconds, and needs no root. So nothing that starts or stops the system
has to wait for the user's reboot. Three commands are its own: `cut` is a power cut, `off` a
`poweroff`, which says if it left a disk unclean, and after both it boots again; `console`
prints what the console said.

```
cd uml; ./ask -n ../../root 'echo hi >note' off 'cat note' console
```
With `-n`, the files of a directory go over the system's: here, those of `root` that are not
installed yet, or what `makeall -cmp` leaves of a package. The home and a small swap file are on its
root, as `install` leaves them, and what other disks `/etc/fstab` names are there, and empty. On its console `keyd`
(`inotify:`) complains, as it has no keys, and nothing else should. `wlan0` is there, and `eth0`, whose cable goes in with
`doas ifconfig cable up`. `doas veth eth1 veth1` plugs in a second card. `/dev/sda` is a disk to pull out
(`echo 1 >/sys/block/sda/device/delete`).
`uml/mklinux` makes the kernel, once, in some ten minutes.

`uml/install [dir]` runs `../install` whole in the same kernel, on a blank disk, with Arch's own `sfdisk`,
`mkswap`, `bsdtar` and `chroot`; then on another, where the network drops in the clone, and again after
that. It boots both, logs in as the new user, and says what is wrong. Run it after a change to `install`,
`init`, `rc` or the way packages are sent. It takes some five minutes, and two more the first
time, for the 500 MB of Arch's image and the release, which it keeps in `dir`, or else in
`~/local/var/cache/install`: delete that after. Not in `/tmp`, which is
RAM, and which its 3 GB fill. Only the kernel is not built.

`fit` runs that part, the kernel's recipe as `install` has it run, on the notes that Arch would leave on another computer, a
desktop of AMD's: the search for its drivers, `/etc/drivers`, its firmware and the whole configuration, up to the build. It
prints what is wrong, in 30 seconds. Run it after a change to `sys/build`, `sys/fit` or `sys/streamline`, after a release of
the kernel, and when a tool of the builds goes. It is here because `install` could build no kernel for four days, as `bison`
had left on 2026-12-26 and `fit` still asked for it, and nothing said so.

`uml/vm 'command' ...` starts the real kernel, by UEFI, in QEMU, which emulates the whole computer, and then your login, X,
`dwm` and the bar, on copies, with `home/local` for a home. It opens a terminal, runs the commands there, turns the computer
off, and prints what they answered. So a new kernel, X, `profile` or `xinitrc` waits for no restart of the user's, and never
takes their login from them. It needs two minutes, best in the background, and leaves its screen in
`~/local/var/cache/vm/session.png`: look at it. What you leave running there wants `>/dev/null 2>&1`, or the test waits for it, and
never comes to turn the computer off. `AFTER` is shell for the time when it is off, with its disks in `$D`:
`try debugfs,e2fsprogs-extra -R 'cat /usr/you/note' $D/a.img` shows a file there, as the one that `vis` leaves as the power goes.

```
uml/vm 'echo $DISPLAY' 'ps -ef' 'sh boot'
```
`boot` and `start`, in that home, are those of `tests`. `boot` misses the Wi-Fi, Bluetooth, the graphics card, Firefox and a
driver for GLX there, and should miss nothing else. `-n` is as for `ask`. `SETUP` holds shell that changes the copies before
they become disks, `$R` the root and `$H` the home: `SETUP='rm $R/bin/dwm'` shows what a login does without it. `KERNEL` is
another kernel than `/boot/linux`, and `MEM` the megabytes, 900 unless you say: with 5000, `swiotlb` is at work. The first
time, `try` gets it QEMU. It has no GPU: what mesa draws is seen on the real one alone. Do not run it beside `uml/install`:
there its kernel found no `init`, and alone it did (2026-12-28). It is probably the disk, on which the other writes gigabytes.

`QEMU` holds more options for QEMU. What `hotplugd` and its scripts say goes to the console, which X covers:
`/etc/hotplugd 2>/hot &` in the copy's `rc` keeps it.

A device that comes and goes while X runs needs a second monitor of QEMU's, on a socket, to which one writes `device_add` and
`device_del`. The computer inside says when, as it reaches this one at 10.0.2.2: `curl http://10.0.2.2:8123/plug`, to some ten
lines of Python's `http.server` here. Keys go the same way, by `sendkey`: the first one of `xdo` did not reach `dwm`. So a
USB headset was tried on 2026-12-31, and what it had heard was in a file:

```
QEMU='-device qemu-xhci,id=xhci -audiodev none,id=n -global hda-duplex.audiodev=n -audiodev wav,id=u,path=/tmp/heard.wav
	-chardev socket,id=m,path=/tmp/mon,server=on,wait=off -mon chardev=m' uml/vm 'curl http://10.0.2.2:8123/plug'
device_add usb-audio,id=h,audiodev=u,bus=xhci.0
```

Two screens want a graphics card that our kernel does not know, QEMU's `virtio-vga`. So copy `sys/obj` to `sys/obj2`, add
`CONFIG_VIRTIO_MENU`, `CONFIG_VIRTIO_PCI` and `CONFIG_DRM_VIRTIO_GPU` to the config, and make `bzImage` there as `sys/build`
does, `libelf` first: two minutes. In the copies of `hotplug` and `menu`, `-Virtual-1*` stands for `-eDP-*`, the laptop's own.

```
KERNEL=/usr/src/sys/obj2/arch/x86/boot/bzImage QEMU='-vga none -device virtio-vga,max_outputs=2' uml/vm xrandr
```
`echo on >/sys/class/drm/card0-Virtual-2/status` plugs the second one in, and `off` pulls it out, each followed by
`echo change >/sys/class/drm/card0/uevent`, as this card's driver sends no event of its own. `video=Virtual-2:e` in `-append`,
after `root=/dev/sda ro`, has it there from the start. Try three moments: from the start, at the login, and while X runs. And
have `profile` send an event before it starts X: at a login of 2026-12-30, the real kernel did.

## A copy of the system, to build in

`root make` copies the system, but not the sources, into `~/local/var/cache/root`, a gigabyte in four minutes, and
`root command ...` runs a command there, as you. For a change that touches many packages at once: `makeall` builds all of them
there, and sends nothing, while the system that runs stays the old one, for every comparison. It has the real `/usr/src/obj`, so
that what is compiled there takes a third of the time here afterwards. Until 2026-12-31 neither found what the other had made.

```
root make
root sh -c 'cd /usr/src && ./makeall zlib curl'
```
A program from there runs here too: `LD_LIBRARY_PATH=$R/lib $R/bin/dwm`, in a script, is a new version for `compare/screen`.
`R=~/local/var/cache/root uml/vm 'command'` boots it. Delete it after, with `doas`. On its first day, 2026-12-28, 48 packages
went through it, and some twenty faults stayed there.

## A recipe, up to its build

`setup package ...` gets a package, builds the libraries that it alone needs, sets it up, and stops where its own compiling
would begin: a mistake in the recipe of mesa shows after 43 seconds, and not after 14 minutes. `-c commit` takes the recipe
and the `cmake` of then, but of none before 2026-12-30, whose recipes built their parts by hand. With `KEEP=1`, what
configure found stays in its `src`, so copy `build/build.ninja` or `config.h` from there, set it up once more, and `diff`
says if the two would compile the same. It was made as 70 recipes had changed.

## What the updates will bring

Quality of life starts from these two. Each says nothing of what is well.

- `patches [package ...]` tries our commits on each upstream's development branch, and
  names those that the next release would stop on, and those that upstream has already,
  which `makeall` will drop by itself. What they mend in another way stops nothing, and ours stays beside it. So such a patch
  has a last line in its message, as `Until src/var.c has setenv`, and `patches` says when it has. It touches nothing in
  `src`, and takes half a minute, nearly all of it for the kernel: `patches vis musl` tries two alone.
- `alpine` names each package that Alpine has in a newer version, but for those that follow a branch. `makeall -n` says the
  same, but not of an upstream that renamed its tags, or that publishes its fixes elsewhere: ours then stays on the old
  release, and nothing says so. It also names the security holes that Alpine mended by a patch in the very release that is here
  (secdb.alpinelinux.org), and those of each library that is inside a package, by the package's `parts`. A patch or a recipe
  of ours that has the number of a hole on a line of its own, as CVE-2026-6042, says that it is mended, or not here. It takes
  three seconds, and `makeall` runs it, with `-n` too, if you name no package. On its first day, 2026-12-30, it named four holes
  of musl, whose release was nine months old. Two had no patch here, though the commits of musl since then had been read by name
  five days before. Until 2026-12-31 it was blind to the 70 parts, HarfBuzz, libwebp and GLib among them, as nobody had written
  down which release of each was inside, and to sqlite, whose version is 3550000 and not 3.55.0. So when a package comes, change
  its version by hand to an old one with a hole, and see it named.

## After a boot

`boot` names what did not come up: a daemon, a disk, the sound, the graphics card, the volume keys, an error in
the kernel's log or X's. Silence is health. Claude runs it by itself, at your first message after each
start, as `boot once`, a hook in `home/local/etc/claude/settings.json`. Until 2026-12-31 it did not look in the
first 90 seconds, and did not say so: that silence, too, looked like health.
Run it by hand half a minute after a login, when all has started.

What a change can prove only at a real start goes into `~/local/var/state/boot`, as commands that say what is wrong, and
nothing when all is well: `boot` runs them too, and deletes the file once they are silent. So ask nobody to restart, and to
come back and say so. Until 2026-12-27 that began a session of its own, 21 times in six days.

## How long a start takes

`start` says how long the last start of this computer took, in the kernel, in `rc`, and in X until the bar is there, and how much
memory each program holds that it began. The kernel remembers all of it, so run it at any time. For the memory of a session that
is fresh, `uml/vm ./start` asks a copy: on 2026-12-31 it was 85 MB, the kernel's own with it. The seconds there are QEMU's.

## What others answer

`answers` names the letters in your mailbox that answer one of ours, by its title, or come from a list itself, and what has
changed on GitHub in all that is yours there, or has your name in it: a comment, a merge, a close. It runs as each of your
messages to Claude comes, by a hook in `home/local/etc/claude/settings.json`, and says each thing once. Silence is no news. It
takes a fifth of a second, and asks GitHub once an hour. `cron` brings the letters, and your envelope stays. So Claude hears of
an answer whenever you work together, and not in test 07 alone: tell the user, and do what [07](07-cleanup.md) says of it.

## Wi-Fi

`wifi` has the Wi-Fi menu join a pretend network, by the real `wpa_supplicant`, in the system that boots
without a reboot: a new network, a wrong password, one that is too short, Esc, a password that changed,
off and on, leave and forget. It says what is wrong, and a count, in 40 seconds, and needs `uml/mklinux`
first. The first time it takes a minute and a half more, to make the network: `uml/ap`, our `wpa_supplicant` with
one option more, and the LibreSSL that it was built with. Run it after a change to `menu`: `MENU` names another one to try, and `WIFI` a directory with another
`etc/wpa_supplicant` and `bin/wpa_cli`.

## The messages

`notify` builds `cmd/notify-send` and tries it on hidden screens, in five seconds: clicks, the
end of a message, many at once, odd text. It prints what is wrong, and a count. Run it after a
change to that program, and look at a message too: it does not see letters that are missing.

## Firefox

`firefox` starts one on a hidden screen, with a profile of its own, and has others give it addresses, as Super+e does,
and each script that opens a page: one, three at once, and one after a crash. It also downloads a file whose type the
server does not name, as many do, and sees that it opens. It takes some ten seconds, and prints what
is wrong, and a count. `FIREFOX` names another one. `makeall` runs it for GTK too, whose GLib carries the address
(`lib/gtk3/glib.diff`). It is here because the bus went on 2026-12-25, and this with it, and only the user saw it.

## Programs that are not here

`try` has the script of that name run a program of each kind: one that Alpine keeps in `/bin`, one that we have too, a link,
a script, a window of GTK, one inside another; and none, where there is no network. It prints what is wrong, and a count, in
a minute. A path names another version to try. Run it after a change to that script, and when something does not start by
it, as Alpine moves its files now and then. It is here because the first version had been tried by hand on a dozen programs,
and was wrong on 8 of the first 19 (2026-12-29). The 20th is of 2026-12-31: of a program with a directory in /usr/lib that we have
too, as Firefox, it ran ours.

## The editor

`vis` types random keys to `vis`, each session in a terminal of its own, on copies of our own files, some of them with an empty
first line, in Latin-1, or cut short. It may not die, nor hang, and undoing all must give the file back. It takes 50 seconds, or
`SECS`, and prints the fewest keys of what goes wrong, and a count. `SEED` types others, and `VIS` names another editor. Where
`vis` hangs it hears no signal, and what one has typed is lost. On its first day, 2026-12-29, it hung in 14 sessions of 81, by two
faults. Give it another `SEED` each time that you run it by hand, as `makeall` always gives it the first: the sixth killed the
editor, by a macro that calls itself (2026-12-31), and the third hung it, by a count that had stayed from a key that did nothing
(2027-01-01).

## The pager

`less [program]` types random keys to `less`, on odd files, in windows that get their size as it starts, as `dwm` gives it. It
may not die, nor hang. It takes 35 seconds, and prints what goes wrong, and a count; `N` and `SEED` ask others. Run it after each
release on one that `checked` has made too, as the one that `makeall` asks hides most faults: our patch is not with its makers yet.

## The shell that you type to

`ksh` types keys to `ksh`, and holds the screen that they leave against a model of `st`'s: 24 cases, with letters of two columns
and of none, those that killed it once, and random ones, which must look the same once Ctrl+L draws them anew, and be the line
that it holds. It prints what is wrong, and a count. `ksh new old` compares two of them, colours too. `N` asks more, 40 unless
you say, and `SEED` others. `makeall` runs the first, and the second is for you to run after each release of oksh, whose patches
0001 to 0003 are OpenBSD's own: they go by themselves, or by `git rebase --skip`.

## Our own commands

`cmd` asks the commands that lie in `cmd` itself what they must answer, in three places at once. Most of the questions go to our
system, booted by `uml/ask`: to `init`, `mount`, `pgrep` and others. 25 end in a password, where a copy of `/etc` covers the
real one for the test alone. And `sdhcp` and `hotplugd` run in a kernel of their own, with a cable of two ends: at the other
one sits a server that answers, or not, or talks nonsense, while the link comes and goes. It takes some 30 seconds, and
prints what is wrong, and two counts. It asks the installed ones, or those in the `bin` and `etc` of a directory, and `makeall` has
it ask each new build, as nobody can start the computer or log in without these. Not in `/tmp`, which takes no
setuid program. Most were suckless's `ubase` until 2026-12-30: now no maker sees a fault before we do.

## Mail

`mail` builds `cmd/mail` and tries it on a mailbox of its own, in five seconds: each command, 60 senders
at once, a full disk, an interrupt at a bad moment, and letters to an address and from it, by two pretend servers of the
internet. It prints what is wrong, and a count. The program is setuid root, and your letters
are in its hands. `rmail` reads what strangers send. On 2026-12-29 it took 10,325 letters of nine lists of GNU's
(lists.gnu.org/archive/mbox/<list>/2026-12), and 14,000 damaged at random, without a failure or a control character left,
and it read 2,140 as mblaze does (`try mshow`). A letter built to cost time holds it up for some 10 seconds, once.

## The phone

`mtpfs` builds `cmd/mtpfs.c`, and tries it on a phone that it plays itself, inside `uml/linux`, whose USB
port is its own device: the kernel's real usbfs and FUSE, and no root. It takes some 90 seconds, and
prints what is wrong, and a count. The phone answers as Android's own source does, and says when it
is asked for what would hang a real one, or lose its files: to write past an end, to delete a full
directory, to make `A.TXT` where `a.txt` is. It also lies, breaks off, fills up, and is unplugged; and
`mtpfs` is killed in the middle. `SRC` names another source to try, `SEED` another chance, and its
arguments the tests, if not all. Run it after a change to that program, and try a real phone too:
`mtpfs same` makes the same random calls to a phone and to a directory in memory.

## The lessons

`learn/try` types to each lesson of `cmd/learn` a wrong answer, and then the right one, which is in
`learn/answers`, as a student would. That of a lesson on C is the program that it prints itself once it
is passed. `learn/try` also goes through the courses, and tries interrupts and a window that closes. It
takes some fifteen seconds, and prints what is wrong, and a count. `makeall` runs it after a change to `learn` or
its lessons, and you after one to what they teach: `ed`, sbase, `dash`, `cc`. A new lesson needs its answer.
`learn/try 'editor 9.1a'` tries one.

`git diff 'HEAD^{/^learn.s lessons, to the byte}' -- ../cmd/learn/lib` shows what in the lessons is not
v7's, and with `course in C` or `course in macros` in the place of `lessons`, what is not in those. On 2026-12-26 v7's own
`learn` got the answers of the first three courses, and refused eleven: three that nobody could pass
there, two that we had changed, and six where its commands answer otherwise, or the lesson before had
left files.

## Comparing the disk with hier(7)

`hier` prints each file that hier(7) leaves out, each name in it that is not on the disk, and each
program that has no page: write one, or add its name to firefox(1), the page of those that explain themselves.
`makeall` runs it each time it builds or removes something, so silence is the normal answer.
It reads the page in `../root`, not the installed one, or the page you name: `./hier <page>`.

Then it runs `pages`, which reads our own pages: each option that the source of sbase and of our own C takes must have a word
in its page, and each reference, as ls(1), must lead to a page that is here. Our pages of sbase's commands are v7's text, in
`../root/usr/man`, as the makers' own are lists of options: on 2026-12-28 the page of `rm` did not name its `-i`, and 74
references led nowhere. When a release brings an option, write it there. What sections 2 and 3 say of a function goes to `cc`
beside its header, which refuses a type that is not its own. It does not see if a sentence is true: for that, run what the
sentence says. Last, `troff` sets each paper of `/usr/doc`, and must not complain.

It reads the pages of others too, and names each request and letter in them that `nroff` does not know, as `nroff` passes over
those without a word. `../cmd/troff/toman` puts each page into v7's language as it is installed: teach it what is new, or add
the macro to `tmac.an`, or the letter to `tab`, and then `makeall -r <package>`. On its first day, 2026-12-29, 363 pages of
`nroff` were held against mandoc's: of two million words 1,845 differed, by a hyphen or a foot.

## v7

- `v7/v7.tar.gz` is v7 itself: its programs, their source (`usr/src`) and their pages
  (`usr/man`; hier(7) is `usr/man/man7/hier.7`), and its papers, as troff source (`usr/doc`;
  `usr/doc/summary` lists what the system had). Sixteen of them are in our `/usr/doc` too. The
  archive isn't in git. To get it, here:

  ```
  curl -o v7/v7.tar.gz https://www.tuhs.org/Archive/Distributions/Research/Henry_Spencer_v7/v7.tar.gz
  ```
- `v7/commands.md` says what v7's shell and commands support, for scripts in its style, and
  where ours differ.
- `v7/layout.md` says why each directory of v7 is there, and what that means here.
- `v7/ask 'command' ...` boots v7 in SIMH, on a copy of its disk, and prints what it answers, in
  some six seconds: for what neither its pages nor its source make plain, and what the archive can't show, as
  `v7/ask 'ls -al /dev' 'ps -alx'`.
  `WAIT` is the seconds that an answer may take, 10 unless you say, and `DISK` another disk with v7.
  A command is typed at v7's terminal, where `#` erases a letter, and `@` the line.
  With `-t in out` it takes the files of the directory `in` to v7 on a tape, and what the commands
  leave in `out` there comes back into yours, which must exist: for what is too long to type.
  v7's own `learn` first wants `cd /usr/lib/learn; mkdir play log files; cd files; ar x ../files.a`.
  Then `learn files -` asks which lesson, some fifteen times: it closes no file, and v7 gives it 20.
- To add a paper to `/usr/doc`, join its parts as `usr/doc/run` there does, take out a `.fp` of a font that is not
  here, and look at it: `/usr/doc/run -t`. `refer` is in v7 alone, and prints each entry of its own list empty: so in `awk`,
  `shell` and `cacm` the entries of `usr/dict/papers/Rv7man` were first written out between `.[` and `.]`. And of
  `uprog/cwscript` only its first four rules hold here, as the others are for the letters of one typesetter. `tbl` says by
  itself which of its references to a page is wrong, as on another size of paper. Our `nroff`
  prints the same words as v7's did (2027-01-01): eleven of them lay here as its text until then.
- `v7/ls [directory ...]` lists each directory of v7 beside ours, as the two disks have them, in some nine seconds: what v7 alone
  has, and where ours has it elsewhere, and what is ours alone. Its hier(7) names a quarter of the files.
- `v7/tuhs name` names each file called so in all the trees that the Unix Heritage Society keeps, from the PDP-7's to
  System V's, and `v7/tuhs V8/etc/shutdown` prints that file, or the names in that directory. So for what v7 did not have:
  what its authors did next (V8, V9, V10), what the others did (PWB1, SysIII, V7M, 4BSD), and who copied whom. A name has
  13 letters at most, and 1,000 answers. It does not look inside the files.
- v7's shell itself runs here: [REFERENCES.md](../REFERENCES.md) says where it is, and what to know of it. It also has all else
  that there is to read on v7.
