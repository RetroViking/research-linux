# 04: beautification

## The philosophy of coding style

1. A first principle: your choice of code is the direct consequence of your philosophy. The shell of unix v1 through v6 used /bin/if, /bin/goto, /bin/fd, /bin/glob instead of having those builtin. This is consistent with, e.g. 'sleep', which is external to the shell, and yet, the shell calls /bin/sleep whose C code invokes... its own sleep. So too that shell has 'if', 'goto', 'fd', 'glob' as external, while C has them built into itself.

A more mature version of the shell was Bourne's, with v7 marking its inauguration. Just as sort, being a sorting program, has its sorting powers within its own self, so too the shell, which causes programs to run and interact, has its program-control features within itself: the 'if', 'while' of the shell doesn't quite mean the same thing as in C. The shell gains them only conditionally, on account of its function as the controller of programs.

Yet another, third conception, is Korn's shell: he now sees the shell as a full blown programming language for production. He incorporates what 'expr' does into itself, for speed. He bakes 'sleep' into the shell. He in effect creates a second C.

The moral of this story is: the choice of whether to use `expr` or "$((1+1))" is random for most, who just unthinkingly use whatever they can remember. In Research Linux, though, it's not random, because it has a clear goal: similarity with unix v7 of 1979. As such:

- The rule of thumb is that wherever possible, we use the *1979 tools*, or modern practical approximations of, on account of the overall project goal. Whenever we do use such a tool, we also code in the expected style of that tool. A single, clear example should make this as clear as the sun: if you use the v7 Bourne shell, use `expr`, but *not because it lacks builtin arithmetic* (which is true), but rather, because *builtin arithmetic is stylistically part of another era, person and shell, namely mr. Korn who created ksh*. That much should be clear: limitation regarding what we are allowed to use and aren't allowed to use, has as reason stylistic integrity, truthfulness to the era and its tool; it is not pragmatically driven. Just as one wants to play baroque with no vibrato, and a certain 'swelling' of the sound on bowed instruments, rather than playing it romantically like a Rachmaninoff piece, we are in this project travelling back to 1979, and *being* those personalities of that era.

## Consequences and applications

The force of pragmatism, though, cannot be defeated, and as such we have to use modern tools as well: bluetooth, audio, graphics, dependencies of various programs which force us to comply. In this case, entering the historical spirit of 1979 will change as follows:
- Wherever possible: 1979 tools. The v7 shell was ported already by Geoff Collyer, who only added 'set -a', '#' comments and a different behaviour of when '.' and '..' are shown. The rest is original. The most modern of traditional Bourne shells, with the things the v7 shell is missing, is the Heirloom shell, available from the heirloom project. The POSIX shell has their feature, plus a limited set of ksh extensions; bash is ksh, fattened to the point where it cannot move two inches without needing to rest (it's the slowest available shell).

We will be using, wherever possible, a single shell, `dash`, which shares with the Bourne shell a small size (roughly 100kb, same as Heirloom shell), but is also ready for modern developments and challenges, so its internal code is safer. We will call dash /bin/sh; but we will also use this one shell to impersonate several shells throughout:

- First scenario: if *performance* is an issue, e.g. we write a volume notification script which must be ready for spam-pressing the volume keys, or pressing and holding them, we adopt the ksh mantle: '#' comments, builtins as much as possible, the minimum possible forking and piping, benchmarking etc. so that our goal of performance is accomplished.

- Second scenario: if performance is not an urgent issue, but still requires a lot more than the bareness of v7 shell, we adapt the 'Heirloom' mantle; the Heirloom suite of the shell and associated utils (Heirloom find, grep etc.) will be our guide. NOTE: you will have already caught on, from what you already read, that just as we use `dash` throughout to play the role of different eras, so too we will be using just the suckless or similar tools to play the Heirloom ones; the Heirloom suite is only installed *for verification purposes*, not for actual production use, as that might be unsafe in this rapidly moving world.

- Third scenario: if performance is not an urgent issue, and requires just the barest shell features there are, we then imitate the 'real', v7 shell. What this means: no functions; only ':' for comments, not '#'. Assuming that '/bin/test' is external, thus preferring `case`, and, if we want to be nuanced, knowing the trivia that a code for '[ ]' test existed in the code, but was commented out, meaning mr. Bourne could not get the feature done in time. The letter would tell us not to use 'if [ cond ], but the spirit would tell us 'if [ cond ]' couldn't happen for contingent, accidental reasons -- it was not intentional. Therefore, the *spirit* takes precedence here, and in other places, over the letter. Now, the external tools used by such script should too be kept at the 1979 stage, which can only be referenced by the v7 man pages, and thus a way to download and reference them is needed (they are in v7/v7.tar.gz, and v7/commands.md sums them up) (for even POSIX and sbase is way ahead of them). If this is not possible, then we have to relent and use POSIX extensions -- and then the restraint of the 'merely shell language' part, the shell's own control flow syntax and features, can be either kept bare or, if using more modern, heirloom (or POSIX) era stuff (depending on the case), would bring benefits (in conciseness, readability, speed), then the modernity of the external tools justifies the modernity of the shell.

Of the three scenarios, the third is preferred, the second should be used if the former isn't possible. The first scenario is case-by-case dependent. If it's needed, then it's needed.

## Beautification

The visual beautification of shell and C code, should be done with the help of references. So far I have found these to be good:
- The v7 scripts themselves, and its C code and makefiles.
- Oasis linux - for a suckless dev, the author's oasis /etc repo has very good taste.
- Morpheus linux - just as surprising, the author, sin, has very good taste, and you can tell he doesn't code from a 'man page', but rather is steeped in old unix scripts and culture.
- Stephen Bourne's own shell scripting tutorial (usr/doc/shell in v7/v7.tar.gz): his styling is second-to-none, as 'baked into' the shell philosophy as python's indentation is baked (albeit by force) into its itself.
- 9base utilities are prettier, C-language wise, than the suckless sbase ones, but they are both good.
- The resources to which CLAUDE.md (global) points you (and whatever they reference in turn) will provide valuable information and context.

## Your goal

To use the previous resources and CLAUDE.md rules to clean up the codebase of Research Linux. Since we mostly had to fix problems and bugs until now, and add new features in a haste, this had to be postponed till the initial work was done; not to say RL is complete or bug-free by any stretch of the imagination, but at least now we can start from *something*, whereas before we started ex-nihilo and had to create this 'first draft' from there.

It's now time for looking at what we did in a haste, cleaning up and polishing it according to the philosophy expressed here.

Important: from this episode of our RL journey, two things should follow: the improved, cleaned-up system, and a hook that will make it easy and non-mysterious for you to apply these cleanups as soon as you finish drafting the code you write. I say, non-mysterious, because up till now you lacked the concrete information from this document and had to play 'by ear', as it were, knowing to look out for bloat, but lacking the reference for doing it properly.

When both goals have been accomplished, then it is understood that: the hook will prevent the need of future revisions when new code will be written, and if not, the revisions will be much better, Claude will 'get it' so to speak; it won't be guessing, as before. If you think these principles need to be added to the repo, so that Claude is less likely to miss them, you can do that as well, acknowledging that too much information can cause Claude to perform worse, so: make sure the 'how to code' stuff is compact, and the 'philosophy of code' is clear and impossible to misinterpret.

## How the first run went (2026-12-22)

What was read as v7's: its scripts (calendar, spell, man, lorder, plot, nohup and rc are the ones to copy), Bourne's tutorial, oasis's /etc and Morpheus's rc.

What found the most:

- Heirloom's shell itself, as a checker: `jsh -n` refuses what Korn added, and so says which shell a script really plays. It builds in seconds from github.com/eunuchs/heirloom-project (heirloom/heirloom-sh), with `CC='gcc -std=gnu89 -fcommon -w -D_GNU_SOURCE'` and `sigsegv_stack[SIGSTKSZ]` in fault.c given a number.
- v7's own shell, already built in ~/local/src/v7_shell, where the first pass hadn't looked. Of the twenty scripts written as v7's, ten weren't, and jsh had passed them all: `${1:-x}`, `${1%%:*}`, `read -r`, `~`, `set -f`, `[!.]`, printf, a blank in `${1+-d $1}`, `read` taking two blanks for two separators. `sendto` came out shorter for it. shutdown was only parsed: a run needs stand-ins for all that it stops.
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

## The laws of scripting, in short

The full text, with its examples, is "Shell scripts, the v7 way" in
[concrete_examples.md](../concrete_examples.md). These are signs of one idea, not laws of
their own: when one does not agree with [principles.md](../principles.md), the idea decides.

1. **One script, one mantle,** from its first line to its last. Take the first that will do:

   | Mantle | For | How to know it |
   |---|---|---|
   | v7's | a simple job that need not be fast | no functions, `:` comments, `case` before `test`, `expr` and `basename`, backquotes, v7's commands with v7's options |
   | Heirloom's | a job that needs functions, or is mostly modern programs | the same, and functions, `#` comments, `${x:-y}`, `${x#y}`, `printf` |
   | Korn's | what runs at each key press, each second or each event | `#` comments, builtins, `$((...))`, a here-document in the place of a pipe |

2. **Think like a PDP-11.** Use the smallest program that does the job. `awk` is not for what
   `sed` or `case` can do. Each fork and each pipe has a cost.
3. **Old Unix before POSIX.** Write backquotes, and `-a` in one `test`, not `&&` between three.
4. **`case` compares words.** `test` is for what `case` cannot do. Write `if [ ... ]`, or
   `test ... && command`, but never `[ ... ] && command`.
5. **Quote only what can split or be empty,** as the name of a file. Each guard needs a real
   case that it guards from.
6. **The eye decides the layout.** One fact on a line, 80 columns, short names, a tab after
   `do` and `then`. Blank lines go between large blocks, not between short ones.
7. **A comment is a label.** It gives the arguments, the meaning of a letter, or a trap. It does
   not say again what the code says.
8. **`echo` prints.** `printf` is for a text that is not known, or a format. `read -r` is for
   input that really has backslashes. No script reads the output of `ls`.
9. **What is there twice is a function.** What two scripts share is a script that both source.
10. **The shell's oddities are its own.** Use them, but not often. Do not make it look like C.
11. **A new version does what the old one did.** `compare/script` runs both and shows what
    differs.
