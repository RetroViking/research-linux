The laws of coding (mostly shell scripting) according to my observations of ancient v7 code:

1. There are two useful ways to think about coding in the v7 style; the less useful one is the 'golfing' heuristic, that says code should be as tiny as possible. The more useful, sensible and true-to-life heuristic is to assume ridiculously, incredibly poor computing resources, even poorer than what an Alpine system (usually run embedded) would expect: 70s and early 80s PDP11 gear. Why is this more useful? Because the latter allows us not to think solely in terms of saving precious bytes on a limited machine, but also how we would create water from rock, or how a rose can rise from concrete: it demonstrated, even as early as the 70s, that you that there's far, far, far less necessary for having a full system. The complexity of the modern unix/linux world is akin to seeing people always bringing a fork and knife and measuring device when eating a snickers bar. There is a deeply seated, inward intuition that the snickers bar can be eaten straight. But only seeing unix v7 and the earlier unixes *shows* you people eating snickers normally, and once you see it, you can no longer accept the mindless, disjointed world of modern unix. Hence:

Top rule: whether it's a shell script, the smaller and terser it is, the more delightful. But there is ugly tininess and beautiful, elegant simplicity: the ugly version is mindless golfing without a care in the world for anything else. The beautiful one has probably too many rules to mention, but the following is my attempt to outline some I have observed by studying the code.

*WHEN IN DOUBT*: inspect the original source code and scripts of unix v7; copy the mannerisms, while understanding them, such that they don't look like oddities or idiosyncracies. If you see '$*' instead of '$@', understand why that wasn't incorrect, but made quite a lot of sense there. When you see how variables are name, in C and in the Bourne shell, things will make sense. So on and so forth.

Without further ado, an incomplete and tentative set of rules:

2. Use `test` sparingly, because it was an external binary. Use it only for the unavoidable: `test -f`, '-d', '-x'. For anything else, prefer `case`.
3. Use the `if [ something ]; then...` version, in imitation of the Thompson shell's /bin/if, which did:
```
if ! -d something
```
Which in the Bourne era translates to
```
if [ ! -d ]
then	something...
fi
```
or
```
test shorttest && shortcommand
# Never `[ shorttest ] && shortcommand`; don't use this, it looks like a shell glob, e.g. `[a-d]* && something`.
```

3. Do not allow scripts to horizontally stretch like snakes. Use short variables. (https://doc.cat-v.org/bell_labs/pikestyle)

4. Prefer ancient UNIX over POSIX.
POSIX comes and goes out of fashion, but old unix won't. By this is simply meant that even in the situation where UNIX calls something 'obsolescent', its doing so won't cause any program to remove it. So, for example, the -a and -o operators for test are considered obsolescent, and so are the backtick command substitutions. No one has removed it, regardless, which means that ironically, the man pages of unix v7 are still more portable than the POSIX specification itself.
```
if [ command ] && [ command ] && [ command ]; then
	something
fi
```
Is incredibly ugly and silly compared to:
```
if [ command -a command -a command ]; then
	something
fi
```
Aeshtetics is not even the sole concern. The wasteful, modern-hardware assuming 'POSIX approved' version would have spawned three /bin/test executables on an old machine; the second version is plainly the natural one, proven by the existence of -a and -o in the first place.

And:
```
var="$(something")"
```
Is ridiculously ugly compared to
```
var=`something`
```
The issue is the 'POSIX nose', as I call it: the double quotes look like eyes, and the terminating paranthesis looks like a nose: ")".

Note also the braindead tendency of people to unnecessarily introduce such quotting ugliness, since variable assignments aren't even subject to word-splitting. Cluttering the visual field with needless quotations (unix v7 barely ever has any quotations, and even when they'd avoid `test` bugs, you sometimes see something like `$1x = x` instead; that's how unnatural quoting was for them. Needless quoting is equivalent to snake-lenght variables: it messes up readability big time, introduces visual disharmony, and hence makes one run away as fast as he can from coding and the shell.

5. Don't abuse programs that weren't meant to be used like that
`awk` used to be one of the heaviest programs you could run on the PDP, equivalent to GIMP and LibreOffice. Invoking it to do minuscule jobs is like eating a snickers bar with fork and knife, or cutting one blade of grass with a lawn mower. Throwing it carelessly and liberally at anything is carrying the modern mindset (which believes improved hardware to be a reason to stop caring) into any code base and contaminates it to the point of reaching today's fragmentation and unprincipled Linux world. The antidote is: assume a PDP-like machine. Draw water from concrete.

5. Ignore the mess that came after Research Unix
Specifically systemd, and the million different standards. Religiously inspect every file on unix version 7, and then only modify or remove or add to that insofar as it is truly inevitable. Unix v7 is so small that there isn't much to attach critiques to.

6. Readability is king.
Readability is not only important for understanding code, but also for avoiding bugs. For instance:
```
test "$1" = mv && cmd=mv || cmd=cp
```
seems like a clever golf, at the expense of needing its meaning and intention decoded: "default to copying if the command isn't mv? I guess he meant that the program should check whether the user wants to copy or move the files.". But having to guess/infer the meaning is hardly even the biggest offender. If you accidentally type 'ov' instead of 'mv', you'll start copying your 5gb file instead of renaming it, which is not a good thing in the slightest.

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

The number of lines is the same, and you've simply replaced 'then' with '{' and 'fi' with '}'. What's more minimal by using brackets? Nothing - using if was better, because there was no reason to pretend the shell was C; the shell is ALGOL inspired, which is what made it stick out from the rest of the unix system.

Using
```
smth && { cmd1, cmd2, cmd3; }
```
instead can be smart, or monumentally stupid, depending on context. If the commands really are that short, name-wise, it saves space in an otherwise long script, and perhaps can be called unwasteful. But if the commands are long, the whole thing will be infinitely worse to read than the 'if' version shown above. It is very hard to read; the brain needs to constantly track which command starts where).

There's also a style nitpick here: the Bourne shell's quirk, which attracted much chagrin from the 'C' people, is it's departure from c syntax in favor of ALGOL. Trying to make the shell look like C is something better suited for Plan 9's rc shell, or for the C language itself. For the Bourne shell, own your 'if' and 'then' unless real benefit is gained from an alternative. Also:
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
can be some of the many tricks to make complicated code more readable; better in any case than:
```
if command && other command && final command; then
	something
fi # hard for the eye to break down the information into units
```

Next, readability is determined by visual laws:
```
case $1 in
first)	one command;;
second)	second command;;
third)	third command
esac
```
Looks decent. So why doesn't
```
case $1 in

first)	something;;
second)	something;;
third)	something

esac
```
Look good? It's because the spaces in this context cause the eye to not understand that the branches belong to a case statement. It's something to do with how the mind clusters pieces of info togheter: there's no natural reason *for this situation* to visually separate the initiator and terminator keywords from everything else. Even worse is:
```
case $1 in

first)	something;;

second)	something;;

third)	something

esac # Everything looks disjointed, as if four separate commands. That's what the mind expectes for a spacing pattern like this.
```

Now, on the other hand, even this looks bad:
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
Why? Because the 'case' and 'esac' lines are not split in two rows, but the branches are.

On the other hand, this looks excellent:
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
How come? It's because the command blocks of each branch are 'hefty', in this example three lines of commands per branch. The spacing around `case` and `esac` and after the `branch)` allows the eye to cluster togheter the multi-line command blocks of each branch, as if saying 'no worries, I'll help you break this monstruosity down into parts: here's the line starting the case statement, here's the first large block of commands, here's the second one etc. and here's the terminator' It gives 'zen' to the eye, where:
```
case $1 in

first)	
	Random command;;

second)
	something;;
	
third)	
	somethin;;

esac
```
Would look quite excessive, because you're trying to help the eye break down what: case branches of one command each? Odd and wrong.
Now,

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
Would also paradoxically look bad, because now the eye bundles the command blocks with the branch names, and it looks as if everywhere there is fragmentation: between the branches, and between the initiator and terminator of the case sequence. It looks ugly on immediate sight, but hard to explain to LLM's, but this is something the unix v7 coders intuitively saw, just by looking, when calculating the identation and styling of their scripts.

Sometimes capital letter variables, like 'UNIX=' make it easier to scan for variables visually, other times it can hurt if there's a mixture of both styles. Again, the law giver is the human eye. Hardly can every rule be put on paper.

# Own up to the shell's quirks
The shell is very 'human'. It has many undocumented things:
terminators can be chained without separators: `esac fi done`, instead of `esac;fi;done`.
Functions can in some cases have no '{ ; }'
In the traditional Bourne shell, you could get away sometimes with not terminating a command substitution, e.g. `command ### ` (need to terminate for markdown to properly render)
In some shells, 'for i do' is accepted but not 'for i; do', in complete contradiction to other types of commands. "$@" and "${1+"$@"} behave differently too: on purpose (no not a bug).
chdir is an undocumented alias for cd, present in first edition unix v7, disabled in the next, re-added (up to today) in the next one. Even dash and zsh have it. Can be used sparingly, e.g. where it fits well with 'mkdir', 'rmdir' -> 'chdir'.
trap was sometimes used for locks: `trap "" 1 2 3 15`, then resetting with `trap 1 2 3 15`

So on and so forth. Flaunting these too often is not good (because then you look try hard), but a properly timed quirkiness is gold. A work-in-progress is to show, across all scripts combined, all of the wonderful facets, known and unknown, of the shell.

# Prefer performant options.
Forking and piping are expensive sins. Before writing a 'pipe of death' (`sed | awk | sort`), consider if a program cannot do all three things by itself; often times it does, so that only a `find -option \(something -o other)` is ever required.

Unfortunately, the part of my global CLAUDE.md, that says 'pick the embarasingly simple' option, will often translate in 'do whatever works, without having to think about rules and standards like the ones in this document'. This frustration caused me to write this guide. Just because a 10-line awk script can work around POSIX `sort` not having `-V` doesn't mean you shouldn't use `-n` instead, rather than the awk vomit. This, too, is lazy, but it is the lazyness of a person posessed by sense, not just pragmatism and 'if it works, it works;' mentality. Brevity is beautiful, 10-line awk scripts is not.

# Decide where performance matters more, or portability/aesthetics matter more

Shell builtins are almost always prefered, e.g. ${var##string}. instead of basename/dirname.

Using colons for comments instead of `#` is great for scripts that require no performance, bad for those that do (like volume scripts).

Whether a modern, POSIX extension can be used depends not only on whether speed is important or not; it also depends on whether it makes sense as a shell extension. The general rule is:

The unix Philosophy has a sweet spot. Go too much in either direction, and you lose.
* The original Thompson shell had '/bin/if' for control flow, '/bin/glob' for expanding globs, '/bin/fd' for error redirection, '/bin/goto' for control flow. That's too much, and driven by pragmatism (the shell had to be tiny) versus practicality (for then, why does C have those builtin? Is C against the unix philosophy?). In the other extreme, you have emacs, which can be used either to edit text or to watch new episodes of your tv show. In the middle is the sweet spot: a builtin in '[' command is useful, because the shell language does expect to check for the existence of files, so often that Bourne himself added commented-out code for the bracket command in the first version (not also a builtin test, and in the end only /bin/test could be used until unix v8, I believe). Whether the sweet-spot of Unix says 'delegate arithmetic, it's not the shell's job; use expr', OR, 'the shell needs arithmetic, like C does' is one of the many debates that unfortunately can result from this. Plan 9 would be of the opinion that `test` and `expr` should be external. Others don't care, because they are so traumatized by the abyssimal performance of Fork that they welcome the builtin versions.

Beware of situations like
```
: In this command, avoid 2>/dev/null because yada-yada
```
Because the redirection is still executed; for situations like these,
```
: 'In this command, avoid 2>/dev/null....'
```
Uses quoting to prevent it.

# One thing that will always be true:
A short script, like the ones in oasis's /etc/ directory, always bring more delight to the eye and soul than anything else. Everything is within the scope of human comprehesion: no chunking, clustering required. Same applies to the number of files: entering a major, foundational directory of the system, like /etc/ or /lib, and only seeing enough files to count on your fingers, simply feels like this was always true computing, and that modernity is sick. No complexity: a 80 year old grandma can understand unix v7, but a rather smart Linux beginner might be utterly overwhelmed by simply browsing Arch's file-vomit and fragmented filesystem, trying to pacify mutually contradictory opinions and standards into one scotch-tape system. This frustration is the catalyst for creating Research Linux.

# After all of this is considered:
The 'golfing' metaphor of CLAUDE.md is still valid, but quite useless without knowing these rules (and more that I can't remember now). This file is therefore probably a work in progress.
