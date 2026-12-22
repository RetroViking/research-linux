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

## v7

- `v7/v7.tar.gz` is v7 itself: its programs, their source (`usr/src`) and their pages
  (`usr/man`; hier(7) is `usr/man/man7/hier.7`), and its papers, as troff source (`usr/doc`;
  Bourne's shell tutorial is `usr/doc/shell`, and `usr/doc/summary` lists what the system
  had). It isn't in git. To get it, here:

  ```
  curl -o v7/v7.tar.gz https://www.tuhs.org/Archive/Distributions/Research/Henry_Spencer_v7/v7.tar.gz
  ```
- `03-bloat-tour` has what the archive can't show, from v7 booted in SIMH: `/dev`, and the
  processes.
- `v7/commands.md` says what v7's shell and commands support, for scripts in its style.
