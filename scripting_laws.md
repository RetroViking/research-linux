# The laws of scripting

The laws of coding, mostly shell scripting, as I've observed them in ancient v7 code.

## 1. Think like a PDP-11

There are two useful ways to think about coding in the v7 style. The less useful one is the "golfing" heuristic, which says code should be as tiny as possible. The more useful, sensible and true-to-life one is to assume ridiculously, incredibly poor computing resources, poorer even than what an Alpine system (usually run embedded) expects: 70s and early 80s PDP-11 gear. Why is this more useful? Because it makes us think not only of saving precious bytes on a limited machine, but of how to draw water from rock, or how a rose can rise from concrete. Unix showed, as early as the 70s, that far, far, far less is needed for a full system. The complexity of the modern Unix and Linux world is like people always bringing a fork, a knife and a measuring device to eat a Snickers bar. Deep down there's an intuition that the bar can be eaten straight, but only seeing v7 and the earlier Unixes *shows* you people eating Snickers bars normally, and once you've seen it, you can no longer accept the mindless, disjointed world of modern Unix. Hence:

**Top rule:** the smaller and terser a shell script is, the more delightful. But there is ugly tininess, and there is beautiful, elegant simplicity. The ugly kind is mindless golfing, without a care in the world for anything else. The beautiful kind probably has too many rules to list, but what follows is my attempt to outline some I've observed by studying the code.

**When in doubt,** inspect the original source code and scripts of v7, and copy their mannerisms while understanding them, so that they don't look like oddities or idiosyncrasies. If you see `$*` instead of `$@`, understand why it wasn't wrong there, but made a lot of sense. When you see how variables are named, in C and in the Bourne shell, things will make sense. And so on.

Without further ado, an incomplete and tentative set of rules.

## 2. Use `test` sparingly

It was an external binary. Use it only for the unavoidable: `test -f`, `-d`, `-x`. For anything else, prefer `case`.

## 3. Write `if [ ... ]`, after Thompson's `/bin/if`

The Thompson shell's `/bin/if` did:
```
if ! -d something
```
which in the Bourne era translates to
```
if [ ! -d something ]
then	something...
fi
```
or, for a short test and a short command,
```
test shorttest && shortcommand
```
Never `[ shorttest ] && shortcommand`: it looks like a shell glob, as in `[a-d]* && something`.

## 4. Don't let scripts stretch sideways like snakes

Use short variable names (https://doc.cat-v.org/bell_labs/pikestyle).

## 5. Prefer ancient Unix over POSIX

POSIX comes and goes out of fashion, but old Unix won't. Even where POSIX calls something "obsolescent", that doesn't make any program remove it. The `-a` and `-o` operators of `test` are obsolescent, for example, and so is backquote command substitution, yet nobody has removed them. Ironically, that makes v7's man pages more portable than the POSIX specification itself.
```
if [ test1 ] && [ test2 ] && [ test3 ]; then
	something
fi
```
is incredibly ugly and silly next to
```
if [ test1 -a test2 -a test3 ]; then
	something
fi
```
Aesthetics isn't even the only concern: on an old machine, the wasteful, "POSIX-approved" version would have spawned three `/bin/test` processes. The second version is plainly the natural one, as the very existence of `-a` and `-o` proves.

And
```
var="$(something)"
```
is ridiculously ugly next to
```
var=`something`
```
The trouble is what I call the "POSIX nose": the double quotes look like eyes, and the closing parenthesis like a nose: `")`.

Note also how people needlessly add such quoting, though variable assignments aren't even subject to word splitting. It clutters the visual field. v7 has barely any quotes, and even where they'd avoid `test` bugs, you sometimes see something like `$1x = x` instead: that's how unnatural quoting was to them. Needless quoting is like snake-length variable names: it ruins readability, brings visual disharmony, and so makes one run as fast as he can from coding and the shell.

## 6. Don't abuse programs that weren't meant for the job

`awk` used to be one of the heaviest programs you could run on a PDP, the equivalent of GIMP or LibreOffice. Invoking it for minuscule jobs is like eating a Snickers bar with a fork and knife, or cutting one blade of grass with a lawn mower. Throwing it carelessly at everything carries the modern mindset, which takes better hardware as a reason to stop caring, into a code base, and contaminates it all the way to today's fragmented, unprincipled Linux world. The antidote: assume a PDP-like machine. Draw water from concrete.

## 7. Ignore the mess that came after Research Unix

Systemd above all, and the million different standards. Religiously inspect every file of v7, and modify, remove or add to that only where it's truly inevitable. v7 is so small that there isn't much in it to attach a critique to.

## 8. Readability is king

Readability matters not only for understanding code, but also for avoiding bugs. For instance,
```
test "$1" = mv && cmd=mv || cmd=cp
```
looks like a clever golf, but its meaning and intention have to be decoded: "default to copying if the command isn't mv? I guess he meant the program to check whether the user wants to copy or move the files." Having to guess the meaning is hardly the worst of it, though: type `ov` instead of `mv` by accident, and you start copying your 5 GB file instead of renaming it, which is not good in the slightest.

Better:
```
case $1 in
mv|cp)	cmd=$1;;
*)	exit 1
esac
```

Minimalism is also contextual.
```
if something; then
	cmd1
	cmd2
	cmd3
fi
```
hardly looks any different from
```
something && {
	cmd1
	cmd2
	cmd3
}
```
The number of lines is the same: you've only replaced `then` with `{` and `fi` with `}`. What do the braces save? Nothing. The `if` was better, because there was no reason to pretend the shell is C: the shell is inspired by ALGOL, which is what made it stand out from the rest of the Unix system.

Using
```
smth && { cmd1; cmd2; cmd3; }
```
instead can be smart, or monumentally stupid, depending on context. If the commands really are that short, it saves space in an otherwise long script, and can perhaps be called unwasteful. But if they're long, it will be infinitely harder to read than the `if` version above: the brain has to keep track of where each command starts.

There's also a matter of style here. The Bourne shell's quirk, which drew much chagrin from the C people, is its departure from C's syntax in favour of ALGOL's. Making the shell look like C is better left to Plan 9's rc, or to C itself. In the Bourne shell, own your `if` and `then`, unless an alternative brings a real benefit. Also,
```
long command... \
&& something \
	| while loop
	done
```
and
```
if	command &&
   	other command &&
   	final command
then
	something
fi
```
are some of the many tricks that make complicated code more readable; better, in any case, than
```
if command && other command && final command; then
	something
fi # hard for the eye to break down into units
```

Next, readability follows visual laws.
```
case $1 in
first)	one command;;
second)	second command;;
third)	third command
esac
```
looks decent. So why doesn't
```
case $1 in

first)	something;;
second)	something;;
third)	something

esac
```
look good? Because the blank lines, in this context, keep the eye from seeing that the branches belong to a `case` statement. It has to do with how the mind clusters pieces of information together: nothing *in this situation* calls for setting the opening and closing keywords apart from everything else. Even worse is
```
case $1 in

first)	something;;

second)	something;;

third)	something

esac # everything looks disjointed, as if four separate commands: that's what the mind expects of this spacing
```

On the other hand, even this looks bad:
```
case $1 in
first)
	something;;
second)
	something;;
third)
	something
esac
```
Why? Because each branch is split over two lines, while `case` and `esac` aren't set apart.

This, however, looks excellent:
```
case $1 in

first)
	something
	other
	more;;

second)
	something
	other
	more;;

third)
	something
	other
	more

esac
```
How come? Because each branch's block of commands is hefty, three lines in this example. The blank lines around `case` and `esac`, and after each `branch)`, help the eye cluster the multi-line blocks, as if saying: "no worries, I'll help you break this monstrosity down: here's the line that starts the `case`, here's the first large block of commands, here's the second, and here's the terminator." It brings zen to the eye. Whereas
```
case $1 in

first)
	Random command;;

second)
	something;;

third)
	something;;

esac
```
looks quite excessive: what are you helping the eye break down, branches of one command each? Odd and wrong. And
```
case $1 in

first)	Random command
	Some more stuff here;;

second)	something
	more;;

third)	something
	other
	more

esac
```
paradoxically looks bad too: now the eye bundles each block with its branch's name, and everything looks fragmented, both between the branches and between the opening and closing of the `case`. It looks ugly at first sight, though it's hard to explain to LLMs; the v7 programmers saw it intuitively, just by looking, as they decided the indentation and style of their scripts.

Capitalized variable names, like `UNIX=`, sometimes make variables easier to spot, and sometimes hurt, when the two styles are mixed. Again, the eye is the lawgiver. Not every rule can be put on paper.

## 9. Own up to the shell's quirks

The shell is very human. It has many undocumented things:

- Terminators can be chained without separators: `esac fi done`, instead of `esac; fi; done`.
- Functions can sometimes do without `{ ; }`.
- In the traditional Bourne shell, you could sometimes get away with not terminating a command substitution:
  ```
  var=`command
  ```
- Some shells accept `for i do` but not `for i; do`, in complete contradiction to other kinds of commands. `"$@"` and `${1+"$@"}` behave differently too, on purpose (no, not a bug).
- `chdir` is an undocumented alias for `cd`: the Thompson shell's name for it since the first edition, kept in v7 for compatibility, deactivated in System III, and reactivated in SunOS 4 and SVR4, where it has stayed: even dash and zsh have it, though OpenBSD's ksh doesn't ([Sven Mascheck's history of the Bourne shell](https://www.in-ulm.de/~mascheck/bourne/index.html)). It can be used sparingly, e.g. where it fits well beside `mkdir` and `rmdir`.
- `trap` was sometimes used for locks: `trap "" 1 2 3 15`, then `trap 1 2 3 15` to reset.

And so on. Flaunting these too often is bad, as it looks try-hard, but a well-timed quirk is gold. A work in progress: to show, across all the scripts combined, every wonderful facet of the shell, known and unknown.

## 10. Prefer what performs

Forks and pipes are expensive sins. Before writing a "pipe of death" (`sed | awk | sort`), consider whether one program can do all three jobs by itself. It often can, so that a single `find ... \( something -o other \)` is all that's ever needed.

Unfortunately, the part of my global CLAUDE.md that says "pick the embarrassingly simple option" often turns into "do whatever works, without thinking about rules and standards like the ones in this document". That frustration made me write this guide. Just because a 10-line awk script can work around POSIX `sort` lacking `-V` doesn't mean you shouldn't use `-n` instead, rather than the awk vomit. That's lazy too, but it's the laziness of a person possessed by sense, not by pragmatism and an "if it works, it works" mentality. Brevity is beautiful; 10-line awk scripts are not.

## 11. Decide where performance matters more, and where portability or aesthetics do

Shell builtins are almost always preferable, e.g. `${var##string}` instead of `basename` and `dirname`.

Colons for comments, instead of `#`, are great in scripts that need no performance, and bad in those that do (like volume scripts).

Whether a modern POSIX extension can be used depends not only on whether speed matters, but also on whether it makes sense as part of the shell. The general rule: the Unix philosophy has a sweet spot. Go too far in either direction, and you lose.

- The original Thompson shell had `/bin/if` for control flow, `/bin/glob` for expanding globs, `/bin/fd` for error redirection and `/bin/goto` for control flow. That's too much, driven by pragmatism (the shell had to be tiny) rather than practicality (for then why does C have those built in? Is C against the Unix philosophy?).
- At the other extreme is Emacs, which can edit text or play the new episodes of your TV show.
- In the middle is the sweet spot. A built-in `[` is useful, because the shell language checks for the existence of files so often that Bourne himself left commented-out code for the bracket command in the first version (but no built-in `test`; in the end, only `/bin/test` could be used until v8, I believe). Whether the sweet spot says "delegate arithmetic, it's not the shell's job: use `expr`" or "the shell needs arithmetic, as C does" is one of the many debates this can lead to. Plan 9 would say `test` and `expr` should be external. Others don't care: they're so traumatized by the abysmal performance of fork that they welcome the built-in versions.

Beware of things like
```
: In this command, avoid 2>/dev/null because yada-yada
```
since the redirection is still performed. For these,
```
: 'In this command, avoid 2>/dev/null....'
```
uses quotes to prevent it.

## 12. One thing will always be true

A short script, like the ones in oasis's `/etc`, always brings more delight to the eye and the soul than anything else. Everything is within the scope of human comprehension: no chunking or clustering needed. The same goes for the number of files: entering a major, foundational directory of the system, like `/etc` or `/lib`, and seeing only as many files as you can count on your fingers simply feels like true computing, and like modernity is sick. No complexity: an 80-year-old grandma can understand v7, but a rather smart Linux beginner can be utterly overwhelmed just by browsing Arch's file vomit and fragmented filesystem, trying to reconcile mutually contradictory opinions and standards into one scotch-taped system. This frustration is the catalyst for Research Linux.

## After all of this is considered

The golfing metaphor of CLAUDE.md is still valid, but fairly useless without knowing these rules (and more that I can't remember now). This file is therefore probably a work in progress.

For what POSIX sh can do without bash, and the traps on the way, read Rich Felker's [sh tricks](http://www.etalabs.net/sh_tricks.html). The site is often down: a copy is saved in `~/projects/distro`.
