# Tests

What Claude Code checks and improves in the system, one test a session. Each numbered file
is a test: what to do, in full. `log` holds a line for each one done, the last at the end.
To run one, tell Claude "do the next test", or name it: "do test 03".

## What Claude does

1. Read `../principles.md` and `../concrete_examples.md`, unless they're loaded already, as
   the global `CLAUDE.md` does.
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
6. Correct what the test's file says that is no longer true. Then put a short note in the
   place of `begun`, what was done and what was found, and commit and push. The repo is
   public, so nothing private goes in the note.

A new test is a new file, with the next number.

## Comparing old and new

A script rewritten must do what it did. Two tools show whether it does; each prints what
differs, and nothing but a count when nothing does. Break the new version on purpose once,
to see the difference show.

- `compare/script old new [arg ...]` runs both versions of a script with stand-ins for the
  programs it calls. Its first lines say how to tell it which, and what they answer:

  ```
  git show HEAD:local/bin/linkhandler >/tmp/old
  STUBS='setsid curl xdg-open dl transadd' compare/script /tmp/old ../local/bin/linkhandler https://a/b.png
  ```
  With `WITH`, the second runs in another shell, and may be the same script:

  ```
  WITH=~/local/src/v7_shell/sh compare/script ../root/bin/man ../root/bin/man 8 rc
  ```

  A script that names files or programs by their paths, as `/etc/rc` does, needs `FAKE`,
  which puts them in the home, or it would reach the real ones.
- `compare/makeall old new` takes both versions of `makeall` through twenty-five steps in a
  small `/usr/src` of its own: new releases, a changed soname, your commits, a conflict,
  packages that fail, an upload offline, a removal, a version gone back to. It takes some
  seconds, and nothing it does leaves `/tmp`.

## What the updates will bring

Test 06 starts from these two. Each says nothing of what is well.

- `patches [package ...]` tries our commits on each upstream's development branch, and
  names those that the next release would stop on, and those that upstream has already,
  which `makeall` will drop by itself. It touches nothing in `src`, and takes a minute.
- `alpine` names each package that Alpine has in a newer version. `makeall -n` says the same,
  but not of an upstream that renamed its tags, or that publishes its fixes elsewhere: ours
  then stays on the old release, and nothing says so. It takes three seconds.

## After a boot

`boot` names what did not come up: a daemon, a disk, the sound, an error in the kernel's log
or X's. Silence is health. It does not run by itself: Claude runs it first when you ask for a
check after a reboot, half a minute after you log in, when all has started.

## Comparing the disk with hier(7)

`hier` prints each file that hier(7) leaves out, and each name in it that is not on the disk.
`makeall` runs it each time it builds or removes something, so silence is the normal answer.
It reads the page in `../root`, not the installed one, or the page you name: `./hier <page>`.

## v7

- `v7/v7.tar.gz` is v7 itself: its programs, their source (`usr/src`) and their pages
  (`usr/man`; hier(7) is `usr/man/man7/hier.7`), and its papers, as troff source (`usr/doc`;
  Bourne's shell tutorial is `usr/doc/shell`, and `usr/doc/summary` lists what the system
  had). It isn't in git. To get it, here:

  ```
  curl -o v7/v7.tar.gz https://www.tuhs.org/Archive/Distributions/Research/Henry_Spencer_v7/v7.tar.gz
  ```
- [03-bloat-tour](03-bloat-tour.md) has what the archive can't show, from v7 booted in SIMH: `/dev`, and the
  processes.
- `v7/commands.md` says what v7's shell and commands support, for scripts in its style.
- v7's shell itself runs here: Geoff Collyer's port, `v7sh.tar`, from his site or its copy
  on [Sven Mascheck's page](https://www.in-ulm.de/~mascheck/bourne/index.html). It's built
  in `~/local/src/v7_shell`. A script written as v7's is run in it, not judged by eye, and
  compared with itself in dash (see below). It isn't v7's to the letter: it takes `#`
  comments and `set -a`, and its `*` matches `.profile`, as the 9th Edition's did, where
  v7's wanted the dot written. Not with its `-n`: that runs no command, `read` neither,
  so a `while read` never ends.
