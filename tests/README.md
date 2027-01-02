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
   two before, unless the user has given it something to do since. Do one test a session, no more.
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
9. Run `boot`: it names what a trial of this visit has broken for the user. On 2027-01-02 one had taken their sound, unheard, for
   34 minutes. Then put `done` in the place of `begun`, with nothing after it but the numbers that the next visit compares, and commit and
   push. One of them is the lines that `misses` got since the last visit of any test, as `misses 2`: the tests work if it falls.

A new test is a new file, with the next number.

## What a program here may ask

Besides the seven tests, this directory holds programs. Until 2027-01-02, 27 of its 70 files, 6,700 lines, knew one program or one script by its name, and most had written down what it must answer. Each had found faults on the day that it was written. After that they said that all was well, or were wrong themselves, as the computer was busy, or as we had changed something on purpose. So a program stays here only if both are true:

- **It asks one thing of all programs, or of the system as a whole.** Then a new program is asked without a line of ours, and one that goes leaves none behind.
- **It does not say what is right.** The system as it runs is the judge of the next one, or a second program that does the same job. So nothing has to be rewritten because the user wants another colour.

What you need to try one program goes into your scratch directory, and is not kept. What left is in git, for the day that one of those programs is changed: `git show 48e57187:tests/mail` prints one, and `git ls-tree -r --name-only 48e57187 tests` names them all.

## What the user finds

What the user has to point out, though a test is there for it, is a fault of that test, in any session, and not only in a visit.
The test learns by it, and does not grow: a better question takes the place of a worse one. Until 2027-01-01 the thing was
mended, and its test got one more question, about that thing alone. So the user had to find the next of its kind too. The
scripts of `/bin` were copies of those in `root/bin`, and that was in front of Claude six times in 13 days. The user had asked
about such copies three times.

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

What is left to do stands in the file of the test that will do it, whatever session it comes from, and in no other list.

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

The order has changed twice, so `log` has names, and in a commit a number means the one of its day.

## What a new build is asked

`new directory` lays the files of a new build over the system, in a root that it makes by links in an instant (`try` does it), and
asks there what it asks of the system as it runs. `makeall` runs it on each build before it installs it. What the system can do
now, and could not do with the new one, is named, and the old one stays:

- **Each program**: those that are new, those that load a library which is, and those whose directory in /usr/lib gets a file.
  `alive` starts each, without an argument, on a terminal and a screen that nobody sees, where nothing of yours and no device is to be had.
  Does it start, say or show something, and stay? Is a second one well, beside the first? Does it live through a second of random keys?
- **The graphics card**: `card` asks for it as `mpv` and as Firefox do. A film plays without it too, so nobody hears of it, and it was
  lost three times in December 2026. `boot` asks it at each start.
- **The core commands**: those questions of `compare/commands` that have one of the new commands in them, if it has been run before.
- **The start, and makeall**: where the build has a file in /etc, or a command that the start or `makeall` names. `uml/ask` starts
  the system and turns it off, if `uml/mklinux` has been run. And `compare/makeall` has the same `makeall` get, build, change and take
  back a small package, by the old commands and by the new ones. Whoever can do neither could not go back.

It takes some ten seconds, and a minute for the core commands. What is lost is asked twice, as something else can be in
the way once. On its first day, 2027-01-02, it refused what December had brought unseen: an `awk` that lost
statements, as its makers had released it, an `mpv` without the graphics card, and a driver that asked for a library that was gone.
To see for yourself what `makeall -cmp` has built, use it: `try /usr/src/tmp.st st`.

## Comparing old and new

What is rewritten must do what it did. Each of these prints what differs, and nothing but a count when nothing does. Break the new
version on purpose once, to see the difference show.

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

  It refuses a script that would write to a real device, or to a file of the system, as a menu under test once turned the real
  Wi-Fi off. A stand-in fails only by `exit 1`: read with `SHOW=1` what ran, as one that always answers yes tests nothing.

- `compare/makeall [commit [directory]]` takes `makeall` and its `cmake`, as they were in that commit, the last one
  unless you say, and as they are here, or in that directory, side by side, through 94 steps in a small `/usr/src` of its own:
  new releases, your commits, a conflict, packages that fail, an upload offline, a removal, a version gone back to, a run cut
  short, a server that is gone. It takes half a minute, and nothing it does leaves `/tmp`. With `-` for the commit both are
  those of here, and `WITH` holds what the second runs by, as `try /usr/src/tmp.dash`: then the first ten steps are enough.

- `compare/cuts [directory]` stops `makeall` at some 40 moments of each of seven jobs, as a power cut would, runs it again, and names
  the moments whose end is not that of a run that nobody cut. Then it fills the disk instead, but for 0, 12, 24 ... 228 KB. Last, it
  has one command after the other fail, some 60 on each of three roads, and names those after which `makeall` says that all is well,
  and / is not. It takes some two minutes. Run it after each change to `makeall` or `cmake`: it has found the worst faults of all, as
  that of 2026-12-30, by which a disk that was full had `makeall` overwrite `/usr/src`. `STEP` is the milliseconds between two cuts.
  Both tools work in the `/usr/src` that `compare/sandbox` makes.

- `compare/screen old new steps` runs two builds of an X program, each on a server of its own, through the same steps, a line of
  commands each, and says after which of them the screens differ, or what was printed. Write the steps for what you have changed:

  ```
  : P is the program, and W the seconds from a step to its picture
  $P & xdo sleep .3
  st -e man ls & xdo sleep .5
  xdo key super+j
  ```
  `git show 48e57187:tests/compare/steps/dwm` has 79 steps for `dwm`, and there are some for `st` and `dmenu`. `OUT` is where the first
  two pictures that differ go.

- `compare/commands [name ...]` asks our core commands, and a judge, the same random questions, some 7,900 in a minute, or only
  those that have one of these commands in them. v7 itself judges `ed`, `rev`, `col`, `cmp`, `tee`, `ls`, `find` and `nroff`, and the
  forms that it alone has, such as `sort +1 -2`, all in one boot. For the others it is GNU's commands, whose source it gets, and
  makes once, in four minutes, and for `awk` GNU's, by `try`. Each kind of question says, in a comment, what it does not ask.
  By hand it belongs after a change to musl. `SEED=2` asks others, `N` is how many of each, 300 unless you say, `OURS` where our
  commands are, and `MEM` the KB that each may have. On its first day, 2026-12-26, our commands answered 880 of them wrongly, and some lost data.

- `compare/shells [shell]` gives `dash`, `ksh` and `bash` the same random scripts, 1,500 in 15 seconds, and prints those in which
  `dash`, or the shell you name, stands alone, made as small as they can be. `DASH=` names another one, not yet installed, and
  `SEED` and `N` ask others, or more. `ksh` is often alone: it counts bytes, not letters. It has found three faults of `dash`.

## A judge that sees memory

`checked` is a `cc`, Alpine's gcc by `try`, whose programs stop, with 99, as soon as they read or write where they should not.
What nobody has set holds a pattern in them, and not the zero that chance gives. It needs no question whose answer is known: any
input will do.

```
./checked -D_GNU_SOURCE -o /tmp/new/id ../cmd/id.c ../cmd/util.c
MEM=unlimited OURS=/tmp/new compare/commands
```
The reports are files, `/tmp/checked.*`, with the line and who called it: look there after each run, as a test can swallow what a
program says. For a package, copy what git has of its `src`, and give its `make` or `configure` this `CC`, `-O1`, and
/usr/lib/build in `PATH`. In `uml/ask` it wants musl's loader and libgcc_s in the `lib` of its directory. Some need a larger stack
(`ulimit -s`). On its first day, 2026-12-31, it found a fault each in `find`, `awk` and `less`, which had passed every other test.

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
Use it for `vis` too, though it opens no window: what is deleted in it goes into X's clipboard. It hides neither your mailbox nor
your home from a program that looks for them in /etc/passwd, as `mail` and `lf` do: what `alive` starts cannot reach them.

What is there for 30 ms no picture shows, and a person sees it: `ffmpeg -f x11grab -framerate 50 -i $DISPLAY -t 1 -f framemd5 -`
writes a sum for each moment, and `uniq` leaves one for each change. As raw frames it wants `-fps_mode passthrough`. What a window
manager uncovers for a moment stays to be seen if the program stands still meanwhile, by `kill -STOP`. What only the graphics card
shows was filmed on the real screen, far outside of what one sees: `git show 48e57187:tests/film.c`.

What to know there: each home is new, so time the second run of a program, as the first makes its caches. It has no OpenGL, so `mpv`
needs `--vo=x11`. Wait for a window by `xdo search`, some ten times and no more: `--sync` has no end, and with a program that does
not start, `makeall` would wait for ever (2027-01-02). At a TERM `dwm` asks the windows to close, so there `kill -9` ends it at once.
On a real screen X is root, and mesa writes `/.cache`, unless `HOME` is elsewhere.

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
(`inotify:`) complains, as it has no keys, and nothing else should. `wlan0` is there. `/dev/sda` is a disk to pull out
(`echo 1 >/sys/block/sda/device/delete`).
`uml/mklinux` makes the kernel, once, in some ten minutes.

`uml/vm 'command' ...` starts the real kernel, by UEFI, in QEMU, which emulates the whole computer, and then your login, X,
`dwm` and the bar, on copies, with `home/local` for a home. It opens a terminal, runs the commands there, turns the computer
off, and prints what they answered. So a new kernel, X, `profile` or `xinitrc` waits for no restart of the user's, and never
takes their login from them. It needs two minutes, best in the background, and leaves its screen in
`~/local/var/cache/vm/session.png`: look at it. What you leave running there wants `>/dev/null 2>&1`, or the test waits for it, and
never comes to turn the computer off.

```
uml/vm 'echo $DISPLAY' 'ps -ef' 'sh boot'
```
`boot`, in that home, is that of `tests`. It misses the Wi-Fi, Bluetooth, the graphics card and a driver for
GLX there, and should miss nothing else. `-n` is as for `ask`. `SETUP` holds shell that changes the copies before
they become disks, `$R` the root and `$H` the home: `SETUP='rm $R/bin/dwm'` shows what a login does without it, and
`SETUP='rm -rf $H/local'` what it does in a home with nothing in it. `KERNEL` is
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

## Installing it

`uml/install [dir]` runs `../install` whole in `uml/linux`, on a blank disk, with Arch's own `sfdisk`,
`mkswap`, `bsdtar` and `chroot`; then on another, where the network drops in the clone, and again after
that. It boots both, logs in as the new user, and says what is wrong. Run it after a change to `install`,
`init`, `rc` or the way packages are sent. It takes some five minutes, and two more the first
time, for the 500 MB of Arch's image and the release, which it keeps in `dir`, or else in
`~/local/var/cache/install`: delete that after. Not in `/tmp`, which is RAM, and which its 3 GB fill.

Only the kernel is not built, and `fit` runs that part, up to the build, on the notes that Arch would leave on another computer, a
desktop of AMD's: the search for its drivers, `/etc/drivers`, its firmware and the whole configuration. It
prints what is wrong, in 30 seconds. Run it after a change to `sys/build`, `sys/fit` or `sys/streamline`, after a release of
the kernel, and when a tool of the builds goes. It is here because `install` could build no kernel for four days, as `bison`
had left on 2026-12-26 and `fit` still asked for it, and nothing said so.

## A copy of the system, to build in

`root make` copies the system, but not the sources, into `~/local/var/cache/root`, a gigabyte in four minutes, and
`root command ...` runs a command there, as you. For a change that touches many packages at once: `makeall` builds all of them
there, and sends nothing, while the system that runs stays the old one, for every comparison. It has the real `/usr/src/obj`, so
that what is compiled there takes a third of the time here afterwards.

```
root make
root sh -c 'cd /usr/src && ./makeall zlib curl'
```
A program from there runs here too: `LD_LIBRARY_PATH=$R/lib $R/bin/dwm`, in a script, is a new version for `compare/screen`.
`R=~/local/var/cache/root uml/vm 'command'` boots it. Delete it after, with `doas`. On its first day, 2026-12-28, 48 packages
went through it, and some twenty faults stayed there.

## What the updates will bring

Quality of life starts from these two. Each says nothing of what is well.

- `patches [package ...]` tries our commits on each upstream's development branch, and
  names those that the next release would stop on, and those that upstream has already,
  which `makeall` will drop by itself. What they mend in another way stops nothing, and ours stays beside it. So such a patch
  has a last line in its message, as `Until src/var.c has setenv`, and `patches` says when it has. It touches nothing in
  `src`, and takes half a minute, nearly all of it for the kernel: `patches vis musl` tries two alone.
- `alpine` names each package that Alpine has in a newer version, but for those that follow a branch. `makeall -n` says the
  same, but not of an upstream that renamed its tags, or that publishes its fixes elsewhere. It also names the security holes
  that Alpine mended by a patch in the very release that is here (secdb.alpinelinux.org), and those of each library that is
  inside a package, by the package's `parts`. A patch or a recipe of ours that has the number of a hole on a line of its own, as
  CVE-2026-6042, says that it is mended, or not here. It takes three seconds, and `makeall` runs it, with `-n` too, if you name
  no package. When a package comes, change its version by hand to an old one with a hole, and see it named.

## After a boot

`boot` names what did not come up: a daemon, a disk, the sound, the graphics card, the volume keys, an error in
the kernel's log or X's. Silence is health. Claude runs it by itself, at your first message after each
start, as `boot once`, a hook in `home/local/etc/claude/settings.json`.

What a change can prove only at a real start goes into `~/local/var/state/boot`, as commands that say what is wrong, and
nothing when all is well: `boot` runs them too, and deletes the file once they are silent. So ask nobody to restart, and to
come back and say so.

## What others answer

`answers` names the letters in your mailbox that answer one of ours, by its title, or come from a list itself, and what has
changed on GitHub in all that is yours there, or has your name in it: a comment, a merge, a close. It runs as each of your
messages to Claude comes, by a hook in `home/local/etc/claude/settings.json`, and says each thing once. Silence is no news. It
takes a fifth of a second, and asks GitHub once an hour. So Claude hears of an answer whenever you work together, and not in
test 07 alone: tell the user, and do what [07](07-cleanup.md) says of it.

## Lines that habit writes

`muscle-memory` holds the ones found to do nothing, each as a pattern and the reason. `home/local/etc/claude/style <script>
...` looks for them, and for what else a program can see of [STYLE.md](../STYLE.md): lines over 80 columns, a comment that
the shell reads or that breaks off inside a phrase, crowded options, a function used once or twice, a `trap` on 0 that Ctrl+C
passes over. In C it sees the columns too, `sizeof` without its parentheses, and a header of which the file uses nothing. In
Python it sees those that are wide, two statements on one, the wrong quotes, an f-string, and an import that nothing uses.
A hook, `home/local/etc/claude/tidy`, notes the files as each turn begins. Before a `git push`, it names those that changed since,
asks whether the work is done as the global `CLAUDE.md` wants it, and runs `style` on all three: `recall` holds
the push back for it, once, and the same push then goes through. As the turn ends, it asks about what changed after that, or was
never pushed. [05-beautification](05-beautification.md) says how to find more habits, and what goes in. The hook also names each
script in your `~/local` that lost its execute bit, which the copy in `home/local` has. And where the C of a command changed, in a
patch or here, and its page did not, it asks if the page is still true: many a fix changes nothing that it says.

## Commands that fail here

`slips` holds the forms that Claude types from habit, and that this system does not have: `cat -n`,
`ls --color`, `timeout`. Each line has a pattern, a proof, and what to type. It also names the trees that take
minutes to search, such as your settings, where Firefox keeps 17,000 files. A hook,
`home/local/etc/claude/recall`, looks there before each command of Claude's, and refuses it, with what to type
in its place. A search of such a tree may run in the background. `style` asks it about scripts.

What Claude types itself has GNU's `sed` and `grep`, and a `sleep` that takes half a second, by `home/local/etc/claude/env`, which
Claude Code reads before each command. In a script, and behind `xargs` and `doas`, all of them are the system's, and there `slips`
still refuses. So it does for what a Python script types to a copy of the system, as bytes: `b'sed -i ...'`. A new line has to be right wherever it matches. To try a change of `recall`, give it the commands of old
transcripts, and read what it refuses now and did not before, or the other way round: each as `{"command":"..."}`, on its
input, as it takes a file for a script.

`reruns [day]` says what `slips` lacks, from the transcripts of Claude's sessions since that day, or
else since quality of life was last done. It also runs each proof: one that no longer fails is a line to
delete. It takes some 20 seconds, and a third of one for the session of now. `tidy` runs it on each turn of Claude's
as it ends, so that a mistake is on the list before it can come again. [03-qualityoflife](03-qualityoflife.md) says what to do with the answer.

`tidy` also names what is new in the home and begins with a dot. Such a directory comes from a program that ran
without the variables of a login (`env -i`, `doas -u`, a chroot). Deleting it is no cure: find who ran the program,
and give it the variables. The date of the directory says when.

## Comparing the disk with hier(7)

`hier` prints each file that hier(7) leaves out, each name in it that is not on the disk, and each
program that has no page: write one, or add its name to firefox(1), the page of those that explain themselves.
`makeall` runs it each time it builds or removes something, so silence is the normal answer.
It reads the page in `../root`, not the installed one, or the page you name: `./hier <page>`.

Then it runs `pages`, which reads our own pages: each option that the source of sbase and of our own C takes must have a word
in its page, and each reference, as ls(1), must lead to a page that is here. Our pages of sbase's commands are v7's text, in
`../root/usr/man`, as the makers' own are lists of options. When a release brings an option, write it there. What sections 2 and
3 say of a function goes to `cc` beside its header, which refuses a type that is not its own. It does not see if a sentence is
true: for that, run what the sentence says. Last, `troff` sets each paper of `/usr/doc`, and must not complain.

It reads the pages of others too, and names each request and letter in them that `nroff` does not know, as `nroff` passes over
those without a word. `../cmd/troff/toman` puts each page into v7's language as it is installed: teach it what is new, or add
the macro to `tmac.an`, or the letter to `tab`, and then `makeall -r <package>`.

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
  itself which of its references to a page is wrong, as on another size of paper.
- `v7/ls [directory ...]` lists each directory of v7 beside ours, as the two disks have them, in some nine seconds: what v7 alone
  has, and where ours has it elsewhere, and what is ours alone. Its hier(7) names a quarter of the files.
- `v7/tuhs name` names each file called so in all the trees that the Unix Heritage Society keeps, from the PDP-7's to
  System V's, and `v7/tuhs V8/etc/shutdown` prints that file, or the names in that directory. So for what v7 did not have:
  what its authors did next (V8, V9, V10), what the others did (PWB1, SysIII, V7M, 4BSD), and who copied whom. A name has
  13 letters at most, and 1,000 answers. It does not look inside the files.
- v7's shell itself runs here: [REFERENCES.md](../REFERENCES.md) says where it is, and what to know of it. It also has all else
  that there is to read on v7.
