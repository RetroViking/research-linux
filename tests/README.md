# Tests

What Claude Code checks and improves in the system, one test a session. Each numbered file
is a test: what to do, in full. `log` holds a line for each one done, the last at the end.
To run one, tell Claude "do the next test", or name it: "do test 03".

## What Claude does

1. Read `../README.md` and `../STYLE.md`, unless they're loaded already, as `CLAUDE.md` does.
2. Pick the test: the one named, or else by the last line of `log`. If it says `begun`, that
   test was cut short: go on with it, from its notes (`PLAN.md`, if it wrote one) and
   `git log` since that day. If not, take the test after it, and the first one after the
   last, or when `log` is empty. Do one test a session, no more.
3. If the test is a new one, and `PLAN.md` is here from an earlier one, move what is still
   open in it to the project's `TODO.txt` (in `~/projects/distro`), but for what was decided
   against, and delete it.
4. Add a line to `log`, such as `2026-12-22 01 begun`, and commit it.
5. Do the test, by the global `CLAUDE.md`'s rules: fix the bugs, and put what waits for the
   user's word in `TODO.txt`, under DECIDE. Before proposing a change, see that it wasn't
   decided against: `git log -i --grep=<name>` says so, as does your memory.
   What changes in `home/local` goes to the user's own `~/local` too, as a patch, before the commit:
   `git diff HEAD -- home/local ':!home/local/etc/claude' | patch -V none -d ~/local -p3`. Never as a copy,
   which twice has erased lines that only the live file had. The hooks run from here.
6. Correct what the test's file says that is no longer true. Then put a short note in the
   place of `begun`, what was done and what was found, and commit and push. The repo is
   public, so nothing private goes in the note.

A new test is a new file, with the next number.

## Lines that habit writes

`muscle-memory` holds the ones found to do nothing, each as a pattern and the reason.
`home/local/etc/claude/style <script> ...` looks for them, and for what else a program can see of
[STYLE.md](../STYLE.md): lines over 80 columns, a comment that the shell reads or that breaks off inside a
phrase, crowded options, a function used once or twice. A hook, `home/local/etc/claude/tidy`, notes the files
at each prompt, and runs `style` as the turn ends on the scripts that Claude has changed. [04-beautification](04-beautification.md) says how to find more habits, and what goes in.
The hook also names each script in your `~/local` that lost its execute bit, which the copy in
`home/local` has: with `xinitrc`, X does not start. And where the C of a command changed, in a patch or
here, and its page did not, it asks if the page is still true: many a fix changes nothing that it says.

## Commands that fail here

`slips` holds the forms that Claude types from habit, and that this system does not have: `cat -n`,
`sed -i`, `timeout`. Each line has a pattern, a proof, and what to type. It also names the trees that take
minutes to search, such as your settings, where Firefox keeps 17,000 files. A hook,
`home/local/etc/claude/recall`, looks there before each command of Claude's, and refuses it, with what to type
in its place. A search of such a tree may run in the background. `style` asks it about scripts.

Until 2026-12-27 it only put a note beside the result, and half of its notes were false alarms: Claude passed them
over, and searched the whole disk again in each session, 150 minutes in eleven days. So a new line has to be right
wherever it matches. To try a change of `recall`, give it the commands of old transcripts, and read what it refuses.

`reruns [day]` says what `slips` lacks, from the transcripts of Claude's sessions since that day, or
else since test 06 was last done. It also runs each proof: one that no longer fails is a line to
delete. It takes some seconds. `tidy` runs it on each turn of Claude's as it ends, so that a mistake is on the list
before it can come again. [06-qualityoflife](06-qualityoflife.md) says what to do with the answer.

`tidy` also names what is new in the home and begins with a dot. Such a directory comes from a program that ran
without the variables of a login (`env -i`, `doas -u`, a chroot). Two did on 2026-12-27: Claude's tests, and
`/etc/vol`, by which each press of a volume key made `~/.cache`. Deleting it is no cure: find who ran the program,
and give it the variables. The date of the directory says when.

## Comparing old and new

What is rewritten must do what it did. Seven tools show whether it does; each prints what
differs, and nothing but a count when nothing does. Break the new version on purpose once,
to see the difference show.

- `compare/layout old new` says what differs in two versions of a script or a recipe beside their
  layout and their comments. Where it says nothing, there is nothing more to try.

- `compare/script old new [arg ...]` runs both versions of a script, each in a fresh home, with
  stand-ins for the programs it calls, and says what differs in what they ran, printed and left:

  ```
  git show HEAD:home/local/bin/linkhandler >/tmp/old
  STUBS='setsid curl xdg-open dl transadd' compare/script /tmp/old ../home/local/bin/linkhandler https://a/b.png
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

- `compare/makeall old new` takes both versions of `makeall` through some fifty steps in a
  small `/usr/src` of its own: new releases, a changed soname, your commits, a conflict,
  packages that fail, an upload offline, a removal, a package trimmed, a version gone back
  to, a run cut short, the turns of old packages. It takes a minute, and nothing it does leaves `/tmp`.

- `compare/cuts [makeall]` stops `makeall` at some 40 moments of an update, of `-r`, of `-b` and of
  two turns, as a power cut would, runs it again, and names the moments whose end is not that of a run that nobody
  cut. It takes some 40 seconds, in the same small `/usr/src`, which `compare/sandbox` makes. Run it
  after each change to `makeall`. `STEP` is the milliseconds between two cuts, where you want others.
  On its first day, 2026-12-26, `-b` lost the good version at 21 of 76 moments, and `-r` a link, as
  `/bin/sh` is one.

- `compare/screen old new steps` runs two builds of an X program, each on a server of its own,
  through the same steps, a line of commands each, and says after which of them the screens
  differ, or what was printed. `compare/steps` has those for dwm, st and dmenu, some 20 seconds
  each: for a change to our patches, and for a release that moved them.

  ```
  cd compare; ./screen /bin/dwm ../../cmd/dwm/src/dwm steps/dwm
  ```
  In a line of the steps, `P` is the program. `W` is the seconds from a step to its picture, `.15`
  unless you say, and `OUT` where the first two pictures that differ go.

- `compare/commands [name ...]` asks our core commands, and a judge, the same random questions,
  some 6,000 in half a minute. v7 itself judges `ed`, and the file that should come out judges `diff`
  and `patch`; for the others it is GNU's commands, which it makes once, in four minutes, from what
  `cmd/coreutils` has here. Run it after each change to sbase, to OpenBSD's programs or to musl, and
  after a release of theirs. `SEED=2` asks others, `N` is how many of each, 300 unless you say, and
  `OURS` where our commands are. On its first day, 2026-12-26, twenty of our commands answered 880 of
  them wrongly, and some lost data.

- `compare/shells [shell]` gives `dash`, `ksh` and `bash` the same random scripts, 1,500 in 15 seconds,
  and prints those in which `dash`, or the shell you name, stands alone, made as small as they can be.
  Run it after each release of `dash`, which is `/bin/sh`: `DASH=` names another one, not yet installed,
  and `SEED` and `N` ask others, or more. `ksh` is often alone: it counts bytes, not letters. On its
  first day, 2026-12-26, it found that `"$@"$a` passed an empty argument where `a` has two blanks in a
  row.

## The compiler that remembers

`cc` holds `/usr/lib/build/cc`, by which `makeall` compiles nothing twice, against the compiler itself: the object,
the list for `make`, what it says and how it ends, in 20 cases, the first time and the second, when it copies. It
takes seven seconds, and prints what differs, and a count. Run it after a change to that script, and after a release
of gcc: a wrong object, given without a word, would be the worst fault of all. A directory names another one to try.
If you doubt what a build got, delete /usr/src/obj, and all is compiled anew.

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
installed yet. On its console `swapon` and `keyd` (`inotify:`) complain, as it has no swap file
and no keys, and nothing else should. `wlan0` is there, and `eth0`, whose cable goes in with
`doas ip link set cable up`. `doas ip link add eth1 type veth` plugs in a second card. `/dev/sda` is a disk to pull out
(`echo 1 >/sys/block/sda/device/delete`).
`uml/mklinux` makes the kernel, once, in some ten minutes.

`uml/install [dir]` runs `../install` whole in the same kernel, on a blank disk, with Arch's own `sfdisk`,
`mkswap`, `bsdtar` and `chroot`; then on another, where the network drops in the clone, and again after
that. It boots both, logs in as the new user, and says what is wrong. Run it after a change to `install`,
`init`, `rc` or the way packages are sent. It takes some five minutes, and two more the first
time, for the 500 MB of Arch's image and the release, which it keeps in `dir`, or else in
`~/local/var/cache/install`: delete that after. Only the kernel is not built.

The real kernel starts in QEMU, so that a new `sys/config` need not wait for the user's restart either. QEMU is not
here, but Alpine's, built for musl, runs from any directory `q`, 140 MB, to delete after. `apk.static` is in the
package `apk-tools-static` of https://dl-cdn.alpinelinux.org/alpine/edge/main/x86_64/, and `q/etc/apk/repositories` names
`edge/main` and `edge/community`, each on a line of its own:

```
export SSL_CERT_FILE=/usr/lib/ssl/cert.pem
apk.static --usermode --allow-untrusted --arch x86_64 --root $PWD/q --no-scripts --initdb --update-cache \
	add qemu-system-x86_64 ovmf
q/lib/ld-musl-x86_64.so.1 --library-path q/usr/lib:q/lib q/usr/bin/qemu-system-x86_64 -L q/usr/share/qemu \
	-machine q35 -accel tcg -cpu max -smp 2 -m 512 -bios q/usr/share/OVMF/OVMF.fd -kernel /boot/linux \
	-append 'root=/dev/sda ro' -display none -monitor unix:mon,server,nowait -device qemu-xhci \
	-netdev user,id=n -device usb-net,netdev=n -drive if=none,id=d0,format=raw,file=a.img -device ide-hd,drive=d0,bus=ide.0 ...
```
The disks are those that `make()` in `uml/ask` makes, with `/dev/sd` for `/dev/ubd` and no `veth`. It shows the login in
40 seconds. The kernel has no serial line, so type by the monitor's `sendkey`, look by its `screendump`, and have a script
in the home write its answers to one more disk (`>/dev/sdd`). Ask the old kernel the same, and compare. On its first day,
2026-12-27, the two differed in what had been taken out, and in nothing else; `-m 5000` showed `swiotlb` at work.

For X, the whole of `/bin`, `/lib` and `/usr/lib` goes on the disk, 1.5 GB in one minute and a half, and `home/local` into the
home; `tar` drops the setuid bits, so `chmod` puts them back. With `-m 900`, your login starts X, and dwm, the bar and
`st` are there a minute later (`sendkey meta_l-ret`). It has no GPU: what mesa draws is seen on the real one alone.

## What the updates will bring

Test 06 starts from these two. Each says nothing of what is well.

- `patches [package ...]` tries our commits on each upstream's development branch, and
  names those that the next release would stop on, and those that upstream has already,
  which `makeall` will drop by itself. It touches nothing in `src`, and takes a minute.
- `alpine` names each package that Alpine has in a newer version, but for those that follow a
  branch. `makeall -n` says the same,
  but not of an upstream that renamed its tags, or that publishes its fixes elsewhere: ours
  then stays on the old release, and nothing says so. It takes three seconds.

## After a boot

`boot` names what did not come up: a daemon, a disk, the sound, the volume keys, an error in
the kernel's log or X's. Silence is health. Claude runs it by itself, at your first message once the
computer has been on for 90 seconds, as `boot once`, a hook in `home/local/etc/claude/settings.json`.
Run it by hand half a minute after a login, when all has started.

## Wi-Fi

`wifi` has the Wi-Fi menu join a pretend network, by the real `wpa_supplicant`, in the system that boots
without a reboot: a new network, a wrong password, one that is too short, Esc, a password that changed,
off and on, leave and forget. It says what is wrong, and a count, in 40 seconds, and needs `uml/mklinux`
first. The first time it takes a minute and a half more, to make the network: `uml/ap`, our `wpa_supplicant` with
one option more. Run it after each release of `wpa_supplicant`, before you turn the computer off, and
after a change to `menu`: `MENU` names another one to try.

## The messages

`notify` builds `cmd/notify-send` and tries it on hidden screens, in five seconds: clicks, the
end of a message, many at once, odd text. It prints what is wrong, and a count. Run it after a
change to that program, and look at a message too: it does not see letters that are missing.

## Mail

`mail` builds `cmd/mail` and tries it on a mailbox of its own, in five seconds: each command, 60 senders
at once, a full disk, an interrupt at a bad moment. It prints what is wrong, and a count. Run it after a
change to that program: it is setuid root, and your letters are in its hands.

## The phone

`mtpfs` builds `cmd/mtpfs`, and tries it on a phone that it plays itself, inside `uml/linux`, whose USB
port is its own device: the kernel's real usbfs and FUSE, and no root. It takes some 90 seconds, and
prints what is wrong, and a count. The phone answers as Android's own source does, and says when it
is asked for what would hang a real one, or lose its files: to write past an end, to delete a full
directory, to make `A.TXT` where `a.txt` is. It also lies, breaks off, fills up, and is unplugged; and
`mtpfs` is killed in the middle. `SRC` names another source to try, `SEED` another chance, and its
arguments the tests, if not all. Run it after a change to that program, and try a real phone too:
`mtpfs same` makes the same random calls to a phone and to a directory in memory.

## The lessons

`learn/try` types to each lesson of `cmd/learn` a wrong answer, and then the right one, which is in
`learn/answers`, as a student would. It also goes through the courses, and tries interrupts and a
window that closes. It takes some five seconds, and prints what is wrong, and a count. Run it after a
change to `learn`, to its lessons, or to what they teach: `ed`, sbase, `dash`. A new lesson needs its
answer. `learn/try 'editor 9.1a'` tries one.

`git diff 'HEAD^{/^learn.s lessons, to the byte}' -- ../cmd/learn/lib` shows what in the lessons is not
v7's. On its first day, 2026-12-26, v7's own `learn` got the same answers, and refused eleven: three
that nobody could pass there, two that we had changed, and six where its commands answer otherwise, or
the lesson before had left files.

## Comparing the disk with hier(7)

`hier` prints each file that hier(7) leaves out, each name in it that is not on the disk, and each
program that has no page: write one, or add its name to firefox(1), the page of those that explain themselves.
`makeall` runs it each time it builds or removes something, so silence is the normal answer.
It reads the page in `../root`, not the installed one, or the page you name: `./hier <page>`.

## v7

- `v7/v7.tar.gz` is v7 itself: its programs, their source (`usr/src`) and their pages
  (`usr/man`; hier(7) is `usr/man/man7/hier.7`), and its papers, as troff source (`usr/doc`;
  `usr/doc/summary` lists what the system had). Eleven of them are printed in `/usr/doc`. The
  archive isn't in git. To get it, here:

  ```
  curl -o v7/v7.tar.gz https://www.tuhs.org/Archive/Distributions/Research/Henry_Spencer_v7/v7.tar.gz
  ```
- [03-bloat-tour](03-bloat-tour.md) has what the archive can't show, from v7 booted in SIMH: `/dev`, and the
  processes.
- `v7/commands.md` says what v7's shell and commands support, for scripts in its style, and
  where ours differ.
- `v7/layout.md` says why each directory of v7 is there, and what that means here.
- `v7/ask 'command' ...` boots v7 in SIMH, on a copy of its disk, and prints what it answers, in
  some six seconds: for what neither its pages nor its source make plain. It also printed the papers
  of `/usr/doc`, as `usr/doc/run` says for each: `WAIT=90 v7/ask 'cd /usr/doc; nroff -ms sed >/tmp/x' 'cat /tmp/x'`.
  `WAIT` is the seconds that an answer may take, 10 unless you say, and `DISK` another disk with v7.
  A command is typed at v7's terminal, where `#` erases a letter, and `@` the line.
  With `-t in out` it takes a directory of files to v7 on a tape, and brings one back: for what is
  too long to type.
  v7's own `learn` first wants `cd /usr/lib/learn; mkdir play log files; cd files; ar x ../files.a`.
  Then `learn files -` asks which lesson, some fifteen times: it closes no file, and v7 gives it 20.
  To add one, take out its `.if n .ls 2`, which leaves every second line empty, put it through `col -b`,
  and compare each backslash, `>>` and `"` with the source: `nroff` lost some.
- v7's shell itself runs here: [STYLE.md](../STYLE.md) says where it is, and what to know of it.
