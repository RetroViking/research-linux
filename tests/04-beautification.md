# 04: beautification

The philosophy, the mantles, the rules and the list of what to read are all in [STYLE.md](../STYLE.md).

## Your goal

To use STYLE.md, and what it says to read, to clean up the codebase of Research Linux. Since we mostly had to fix problems and bugs until now, and add new features in a haste, this had to be postponed till the initial work was done; not to say RL is complete or bug-free by any stretch of the imagination, but at least now we can start from *something*, whereas before we started ex-nihilo and had to create this 'first draft' from there.

It's now time for looking at what we did in a haste, cleaning up and polishing it according to the philosophy expressed here.

Important: from this episode of our RL journey, two things should follow: the improved, cleaned-up system, and a hook that will make it easy and non-mysterious for you to apply these cleanups as soon as you finish drafting the code you write. I say, non-mysterious, because up till now you lacked the concrete information from this document and had to play 'by ear', as it were, knowing to look out for bloat, but lacking the reference for doing it properly.

When both goals have been accomplished, then it is understood that: the hook will prevent the need of future revisions when new code will be written, and if not, the revisions will be much better, Claude will 'get it' so to speak; it won't be guessing, as before. If you think these principles need to be added to the repo, so that Claude is less likely to miss them, you can do that as well, acknowledging that too much information can cause Claude to perform worse, so: make sure the 'how to code' stuff is compact, and the 'philosophy of code' is clear and impossible to misinterpret.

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
- mpv's two Lua scripts, which are others'.

