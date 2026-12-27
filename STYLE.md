# Style

How to write code here, and all that concerns it, in one place. These are approximations of
["The idea"](README.md#the-idea) in the README, there only to orient you toward understanding it
correctly. That idea, the system as one body whose programs are organs that each do their own
job, is abstract and hard to turn into code on its own: these rules and examples show it applied
to the cases met so far. None is a law of its own, and none is complete. Where one is unclear,
seems to go against the idea, or doesn't cover a case, the idea decides, and a rule followed to
the letter against it is still a mistake.

The questions the idea asks of every change, and of everything you come across: which part of the system already does this job? Does this make a part do another's, or bring in one that serves only itself? Do two parts do one job? Does a dependency bring its own copy of what the system has? Does a part exist for a reason that doesn't hold here (Xorg's setuid wrapper, kept "as there's no logind", while X drops root anyway on a kernel graphics driver)?

## Writing code

Choose the implementation that needs the least code, one so simple and direct it's almost embarrassing (suckless: KISS, YAGNI, DRY). Code is short because a program does little: its one job, with the rest left to other programs. When an over-engineered version does the same thing in the real world, the extra effort buys nothing but future revisions and refactors.

- Simple means sensible, not "whatever works". Where POSIX `sort` lacks `-V`, use `-n`, not a 10-line awk script that makes up for it: both are lazy, but `-n` is the laziness of sense, the awk script that of "if it works, it works". Brevity is beautiful; 10-line awk scripts are not.
- Keep everything you write as small as it can be. A file that can't help being large should still be small enough to hold in mind whole: you can reason about all of it at once, not one segment at a time.
- "Least code" counts the whole system over its lifetime, dependencies included, not today's diff. So adding code can shrink the total: 140 lines of sixel support in st replaced a wrapper, a cleaner and ueberzugpp (7,700 lines, plus 125 MB of packages only it needed). Size an option by the smallest version that would do the job, not by the big patch that already exists.
- Think long-range: build on stable standards, not on stopgaps, which only postpone the work until they die. This is about foundations; features still wait until they're needed.
- Do not guess: look. All of v7 is here, its source, its papers and the system itself ([how to ask it](tests/README.md#v7)), and [oasis's `/etc`](https://github.com/oasislinux/etc) is written with great taste. A form that looks odd has a model in one of them, or it goes.
- Before writing new code, find the existing implementation and extend it. Before writing a new program, see whether existing ones, glued by the shell, already do the job. One we do write is evergreen: it stands only on [what is made not to move](tests/06-qualityoflife.md#our-own-programs), or it stays someone else's.
- Fix a bug in the shared implementation, consolidating look-alike copies first, so the fix applies everywhere. The fix itself must not add any of the uncleanliness in the checklist below.
- A patch is as small as it can be: the next release can stop on each line more. A setting is changed in upstream's own file, its makefile and its docs stay, and what is ours alone is a file beside the recipe, where it is seen and checked.
- C follows suckless's coding style (https://suckless.org/coding_style/) and the pages it links: Pike's notes on programming in C, the Plan 9 C compiler's, OpenBSD's style(9), Linux's coding style and Go at Google. Read them before editing C.

## The cleanliness checklist

The habit to hunt: solving a simple problem with a pile of special cases instead of one general rule. Reference example, a function that splits `a: number, b: {x: 1, y: 2}; c: () => void` into its top-level items:

- **Simple (~25 lines):** the brackets and separators are data (``opens = ['{','(','[','<','"',"'",'`']``, `closes = [...]`, `separators = [',',';',"\n"]`), and one loop pushes on an opener, pops on the matching closer, and splits on a separator when the stack is empty. Quotes are just brackets whose opener and closer are the same character.
- **Bloated (~110 lines):** the same idea, but strings, openers, closers, separators and `\r` each get their own branch that repeats "append char, advance, continue". The "trim, push if non-empty, reset" block is pasted three times and the "skip whitespace" loop twice. One `if` has an empty body. It handles things nobody asked for (escape sequences, Windows line endings, whitespace after separators), and its comments narrate the obvious (`// Handle opening brackets`, `// Regular character`).

Two lenses help find it. **Golf it:** ask what the fewest characters would be. That alone exposes lines that do nothing, like an `exit` that a later `*) exit 1` already does, or a second `case` on the same `$1`. Then step back and keep only the golfing that costs no readability and breaks none of the project's style. **Change the tool:** ask whether a better-suited tool makes whole files unnecessary (a wrapper, a cleaner and a daemon that only exist to work around the wrong one). Count what the swap adds too: a tool that needs a large patch nobody maintains is no saving.

An edge case that real input hits is not bloat: keep it, and say so if it looks like bloat. A simpler version must behave the same on every input the app actually sees; short but broken doesn't count. The examples are shell: apply the same ideas to every language the project uses, CSS included. The list is not exhaustive: anything else that is bloat counts too.

1. **Special cases instead of one rule:** branches that differ only in data (a table plus one code path would do), or that each repeat the same bookkeeping.
2. **Repetition:** the same few lines in several places, each one more place a fix must be remembered. In the shell, a function is the cure from the third use on, and only if its code has to be the same in all of them. The first shells had none, and a phase that runs once needs a blank line before it, not a name. What stops a script from two places is a variable, as `USAGE` in System III's [install](https://www.tuhs.org/cgi-bin/utree.pl?file=SysIII/etc/install): `conflict="eval notify-send 'conflicting options'; exit 1"`, then `test "$flag" && $conflict`. So is a command, as makeall's `on='git merge-base --is-ancestor upstream HEAD'`, then `if $on`, or a formula, as ch's `f='((p+16)*...'`, then `$(($f))`. What runs for two things in turn is a loop of two rounds: `for v in old new`. Across scripts, put shared boilerplate in one script and source it.
3. **Dead code:** code that never runs: empty branches, unreachable cases, unused variables, options, classes or styles. Also features that no longer serve a purpose, e.g. a converter for a data-format change that has already converted everything.
4. **Code with no effect:** `cat file | wc -l` is `wc -l <file`. `var=$1` followed by never using `$var` does nothing, and using it only once is no better: refer to `$1` directly. Most of it is muscle memory: ask of each wait, guard, quote and option what happens without it, and look the answer up. `tests/muscle-memory` has those found so far.
5. **Verbosity:** it slows down reading and grows the file.
   ```sh
   if [ "$1" ]; then
   	url=$1
   else
   	url=$(xclip -o)
   fi
   ```
   is ``url=${1:-`xclip -o`}`` (`$1` if non-empty, else the clipboard), and this loop needs no `continue`:
   ```sh
   for file in ~/Pictures/*.png; do
   	test -f "$file" || continue
   	printf '%s\n' "$file"
   done
   ```
   since `test -f "$file" && printf '%s\n' "$file"` does the same.
6. **Overcomplicated solutions:**
   ```sh
   # Check for phones.
   phones="$(simple-mtpfs -l 2>/dev/null | sed "s/^/📱/")"
   mountedphones="$(grep "simple-mtpfs" /etc/mtab)"
   # If there are already mounted phones, remove them from the list of mountables.
   [ -n "$mountedphones" ] && phones="$(for phone in $phones; do
   	for mounted in $mountedphones; do
   		escphone="$(escape "$phone")"
   		[[ "$mounted" =~ "$escphone" ]] && break 1
   	done && continue 1
   	echo "$phone"
   done)"
   ```
   is
   ```sh
   phones=`simple-mtpfs -l 2>/dev/null | while read -r line
   	do	findmnt -nS simple-mtpfs-${line%%:*} >/dev/null 2>&1 || printf '📱%s\n' "$line"
   	done
   `
   ```
   and
   ```sh
   # Check for drives.
   lsblkoutput="$(lsblk -rpo "uuid,name,type,size,label,mountpoint,fstype")"
   # Function for formatting drives correctly for dmenu:
   filter() { sed "s/ /:/g" | awk -F':' '$7==""{printf "%s%s (%s) %s\n",$1,$3,$5,$6}' ; }

   # Get all normal, non-encrypted or decrypted partitions that are not mounted.
   normalparts="$(echo "$lsblkoutput"| grep -v crypto_LUKS | grep 'part\|rom\|crypt' | sed "s/^/💾 /" | filter )"

   # Add all to one variable. If no mountable drives found, exit.
   alldrives="$(echo "$normalparts" | sed "/^$/d;s/ *$//")"

   # Quit the script if a sequential command fails.
   set -e
   test -n "$alldrives"

   # Feed all found drives to dmenu and get user choice.
   chosen="$(echo "$alldrives" | dmenu -p "Mount which drive?" -i)"
   ```
   is
   ```sh
   list=`lsblk -Ppo NAME,TYPE,SIZE,LABEL,FSTYPE,MOUNTPOINT | while read -r line
   	do	eval "$line"
   		test -z "$MOUNTPOINT" -a \( "$TYPE" = part -o "$TYPE" = rom \) &&
   		printf '💾%s (%s%s%s)\n' "$NAME" "$SIZE" "${LABEL:+, $LABEL}" "${FSTYPE:+, $FSTYPE}"
   	done
   `
   test "$list" &&
   chosen=`printf '%s\n' "$list" | dmenu -i -p 'Mount which device?'`
   ```
7. **Irrelevant edge cases:** code that handles input the app never receives, or guards against what can't happen. Asked to find bugs, an AI finds hundreds, while the meaningful ones fit on one hand. E.g. the quotes in `test "$#" -gt 0 || exit` are larping: `$#` is always a number, never empty and never split.
8. **Comments:** one stays only if it keeps the next Claude from changing what looks odd and is meant: a trap, why that number, why something is missing. All the others go. v7's eighteen scripts have one between them, `spell`'s. What a script does is in its code, and how to use it in its page.

## Shell scripts, the v7 way

What v7's own code shows, mostly about shell scripts. Incomplete: more rules exist than are written here.

### Why the shell looks as it does

How you write follows from what you think the shell is. Three people thought three things:

- **Thompson** (v1 to v6): it runs programs, and nothing else. `if`, `goto`, `glob` and `fd` (error redirection) were programs in `/bin`, as `sleep` still is, though C has its own `if`, `goto` and `sleep`. Too far: it was pragmatism, as the shell had to be tiny.
- **Bourne** (v7): `sort` has its sorting in itself, so the shell, whose job is to run programs and make them work together, has the control of programs in itself. Its `if` and `while` aren't quite C's: it has them only for that job.
- **Korn**: a full language for production. It takes in what `expr` does, for speed, and even `sleep`: a second C. At the end of that road is Emacs, which can edit text or play your show's new episodes.

Bourne's is the sweet spot of the Unix philosophy: go too far either way, and you lose. Its borders are open to debate. Plan 9 would keep `test` and `expr` outside; others, traumatized by fork's cost, welcome them as builtins.

So `expr` or `$((1+1))` isn't a matter of what comes to mind first. The goal here is v7, of 1979: its tools wherever possible, or a practical likeness of them, each in the style of its time. A v7 script has `expr` not because v7 lacks arithmetic, though it does, but because arithmetic in the shell belongs to another era and another man, Korn. The limit is one of integrity, not of what works. Baroque music is played without vibrato, not like Rachmaninoff, and here we go back to 1979, and *are* those people.

Pragmatism can't be defeated, though: Bluetooth, sound and graphics need modern tools. Hence the mantles.

### The four mantles

dash runs every script, as it's as small as Bourne's shell and safe for today, but it plays
four parts. A script wears one mantle, from its first line to its last. `$((1+1))` works in
all of them, but beside Bourne's `case` and backquotes it's a wrong note. Take the first that
will do:

1. **v7's, to the letter.** The goal, for a simple job that needn't be fast (`/etc/rc`,
   `/bin/man`, `watchlater`). No functions. `:` comments. `case` before `test`, and `if test`,
   as there's no `[`. `expr`, `basename`. `A=b` and then `export A`. v7's commands, with the
   options v7 gave them (`tests/v7/commands.md`), until the job needs a later one. What v7 had
   itself (`true`, `man`, `/etc/rc`) has no `#!`, as there: our `execvp` too gives such a file
   to `sh`. The rest keep it, as Go and Python start no file without one, and `pkill` knows a
   script by its name only with one. Easily taken for v7's, and not: `${x:-y}` (it's `${x-y}`),
   `[!a]`, `~`, `set -f`, `read -r`, `read x <file`, `test -e`, and a blank in `${x+a b}` without
   quotes. v7's shell itself says so, as it runs here: see "What to read".
2. **v7's, in spirit.** Where the letter brings more trouble, or code that is harder to
   understand (`sendto`, `transadd`, `xdg-open`). What v7 lacks by design stays out. What it
   lacks by accident comes in: what its makers meant to have, as their own source shows. One
   such thing is known, `[`. v7's shell has the code for it, commented out (`SYSTST`, in
   `msg.c` and `xec.c`), and its `test.c` answers to that name already: Bourne didn't finish in
   time, and the 8th Edition has it. So `if [ ... ]` belongs, and functions, `#` and `$((...))`
   don't, as nothing shows that they were on their way. Before you add another, find it in the
   source.
3. **Heirloom's**, Bourne's shell as System V left it, for a job that needs functions, or is
   mostly modern programs (`menu`, `dl`, `makeall`). One form later than v7's is enough to be
   here: the purity is gone, and there's nothing left to be true to. The rest of the script may
   then follow, where that helps it, so that it's all of one time (`empty`, with `[!a]`). v7's
   ways, and: functions, `#` comments if you like, `[ ]` after `if`, `${x:-y}`. Also `${x#y}`
   and `${x%y}`, where `expr` would be longer: its programs are modern already. Still `expr`
   for sums, and backquotes. Its `test` has no `-e` either, but in a build for the later standard
   (`#ifdef SUS`): `-f`, `-d` and `-h` are in both, and say what is there. sbase plays its tools,
   as dash plays its shell.
4. **Korn's**, for what runs at each key press, each second or each event (`ch`, `status`,
   `hotplug`, lf's `previewer`), and for nothing else. `#` comments, as `:` is a command.
   Builtins for all they can do (`$((…))`, `read`), a here-document in a pipe's place, and
   each fork justified, by a measurement.

Whichever it is, it looks like this, which is v7's in spirit:

```
#!/bin/sh
case $1 in
mv)	p=Move;;
cp)	p=Copy;;
*)	echo usage: sendto mv or sendto cp 1>&2
	exit 1
esac
for i
do	if [ ! -d "$i" ]
	then	echo "$i"
	fi
done
```

- A comment stays only if it keeps somebody from changing what looks odd and is meant. It is
  then a label, as `spell`'s: `: B flags, D dictionary, F files, H history, S stop, V data
  for -v`. What spell does you know, what `sort` does you can read, but not what the letters
  stand for. How to use the script is in its page, and what was there before in git.
- One fact a line, and the line ends where the fact does, not at column 80, with no full
  stop. One that needs two lines breaks between two phrases, never inside one. But then it is
  most often no label any more, but a sentence of our century: shorten it.
- A function is for what the script runs three times or more, the same each time (`die`,
  `say`). For less, the code stays where it runs, and `eval` in a variable stops the script
  (the checklist, 2).
- Long options go one to a line, or two if they are short, as in `dl`. A recipe's `conf` takes
  them on lines of their own, without a `\`. In a variable of a script they save lines, and hide
  what each command is:
  ```
  ./configure \
  	--disable-btyacc \
  	--enable-stdnoreturn
  ```
- 80 columns, a tab being 8, but for an address that can't be broken. A line breaks after a
  `|` or `&&`, or before an option.
- `do`, `then` and `else` are followed by a tab and the first command; a pattern by a tab,
  and `;;` touches what it ends. A loop or a `case` of one short command may be one line.
- A `:` comment is a command, and the shell reads its words. So it's worded without
  apostrophes, `"`, backquotes, `;`, `&`, `|`, `<`, `>` or parentheses: a `>` would write a
  file, and one apostrophe swallows the code up to the next one. A glob goes in single
  quotes, or the shell reads the directory for files that match: `: '??-??' is no name`, and
  `: setbg '[-s] [file or directory]', else the last one`.
- An error goes to `1>&2`, with the digit, as v7 wrote it each time.
- `echo` prints, as in v7, which had no `printf`. `printf` is for two cases. One is a text
  that isn't known, as a file name or a download: dash's `echo`, like Korn's, takes a `-n`
  at its start for the option, and acts on a backslash in it (`\1` became a control
  character in `tests/compare/script`, whose `sed` then redirected nothing). The other is a
  format that `echo` would make harder: `%02x`, or one line for each of many words.
- Several lines of text are an `echo` each: inside one pair of quotes, all but the first
  would fall to column 0, out of the code's indentation, and `\n` isn't v7's. A line too
  long for the script is an `echo -n` for each part but the last.
- `ls` is for the eye, and its output isn't parsed ([why](https://mywiki.wooledge.org/ParsingLs)).
  A pattern names files (`for f in *`, `printf '%s\n' *`), `test` asks about one, `readlink`
  says where a link goes, and `who` who is on a terminal.
- `read`, but `read -r` where a backslash really comes: what someone typed (a password, a
  network's or a phone's name), a file's text, and what `wpa_cli` and `/proc/mounts`
  say, which write a backslash and a number for some letters (`printf %b` turns
  them back). Not for file names: of 70,000 here, none has one.

A script rewritten does what the old one did: `tests/compare/script` runs both with
stand-ins for the programs they call, and `tests/compare/makeall` does the same for
`makeall`. What reading won't show: `expr` fails when its answer is 0, which ends a script
under `set -e`, and so does ``x=`cmd` `` when `cmd` fails, where ``case `cmd` in`` doesn't.

### 1. Think like a PDP-11

Golfing, making code as tiny as possible, finds the lines that do nothing (the checklist's lens), but on its own writes ugly code. The useful frame is to assume ridiculously poor resources, poorer than an embedded Alpine system expects: a PDP-11 of the 1970s or early 80s. Then you think not only of saving bytes, but of drawing water from stone. Unix showed in the 70s that far less is needed for a whole system. Modern Unix and Linux are people bringing a fork, a knife and a measuring device to eat a Snickers bar; v7 shows people eating it straight, and once you've seen that, the disjointed modern world can't be unseen.

The smaller and terser a script, the more delightful. But there is ugly tininess, golfing with no care for anything else, and there is beautiful, elegant simplicity: the rules below describe the second. When in doubt, read v7's own source and scripts, and copy their mannerisms while understanding them, so they don't look like oddities. When v7 writes `$*` instead of `$@`, understand why that made sense there; see how it names variables, in C and in the shell, and the rest follows.

### 2. Use `test` sparingly

It was an external binary. Use it for the unavoidable: `test -f`, `-d`, `-x`. For anything else, prefer `case`.

`case` also takes any word as it is, where `test` can take one for an operator. With `!` or `(` in `$1`, dash, ksh and bash all fail on `[ $# -lt 3 -o "$1" != mv ]`, and the script goes on as if it were false. `test -e "$t" -o -h "$t"` fails with a file named `=`, so `safe` overwrote it. dash, which runs our scripts, reads up to four words as POSIX says (ksh fails on `test -e =` already). So a name goes alone in its `test`, with `||` between two of them, and never into one with `-a` or `-o`. In v7 even `test "$1" = mv` fails with those two, and with `-f` it says no without a word.

Where neither will do, there is the old trick: `test "x$1" = xmv` ([its history](https://www.vidarholen.net/contents/blog/x-hack/)). It was never the rule: v7 has it once, in `lookbib`, for a word that can be empty; PWB's `sccsdiff` and System III's `install`, for one that can be an option; and the other 18 scripts of System III that compare words do without (counted 2026-12-27). Ask first if it is needed: not in a script that nobody types at a terminal, nor in one that an old shell could not run anyway, as it has forms of Korn's.

### 3. Write `if [ ... ]`, after Thompson's `/bin/if`

The Thompson shell's `/bin/if` did `if ! -d something`. Bourne's own form is `if test ! -d something`, which is the one for the first mantle, where there's no `[`. From the second on, it's the nearest to Thompson's:
```
if [ ! -d something ]
then	something...
fi
```
or, for a short test and a short command, `test shorttest && shortcommand`. Never `[ shorttest ] && shortcommand`: it looks like a glob, as in `[a-d]* && something`.

### 4. Don't let scripts stretch sideways like snakes

Use short variable names (https://doc.cat-v.org/bell_labs/pikestyle): the shell's syntax was shaped for them.

### 5. Prefer ancient Unix over POSIX

POSIX goes in and out of fashion; old Unix doesn't. That POSIX calls something "obsolescent" removes it from no program: `test`'s `-a` and `-o` are obsolescent, and so are backquotes, yet nobody has removed them, which makes v7's man pages more portable than the POSIX specification itself.
```
if [ test1 ] && [ test2 ] && [ test3 ]; then
	something
fi
```
is ugly and silly next to
```
if [ test1 -a test2 -a test3 ]; then
	something
fi
```
and on an old machine it ran three `/bin/test` processes instead of one. The very existence of `-a` and `-o` shows the second is the natural form.

`var="$(something)"` is ugly next to ``var=`something` ``: the "POSIX nose", whose quotes look like eyes and whose closing parenthesis like a nose, `")`. An assignment isn't word-split, nor is the word of a `case` or the file after `<` or `>` (but in bash), so quotes there do nothing but clutter. v7 has barely any quotes: even where they'd avoid `test` bugs, it writes `$1x = x` instead. Needless quotes, like snake-long names, ruin readability and make one run from the shell. Quote only what can really split or be empty, such as a file name.

### 6. Don't abuse programs that weren't meant for the job

On a PDP, `awk` was one of the heaviest programs you could run, the GIMP or LibreOffice of its day. Running it for minuscule jobs is cutting one blade of grass with a lawn mower: it carries the modern mindset, where better hardware is a reason to stop caring, into the code, and from there to today's fragmented, unprincipled Linux world. Assume a PDP: draw water from stone.

### 7. Ignore the mess that came after Research Unix

systemd above all, and the million standards. Study every file of v7, and change, remove or add to it only where it's truly unavoidable. v7 is so small there's little in it to critique.

### 8. Readability is king

Readability is not only for understanding code, but for avoiding bugs.
```
test "$1" = mv && cmd=mv || cmd=cp
```
looks like a clever golf, but its intention has to be decoded ("copy unless the command is mv?"), and worse, typing `ov` for `mv` starts copying a 5 GB file instead of renaming it. Better:
```
case $1 in
mv|cp)	cmd=$1;;
*)	exit 1
esac
```

Nor say no twice. `empty` had this line, which is golf without a principle:
```
test ! -e "$f" -a ! -h "$f" || exit 1
```
"If it fails that `$f` is not there and is no link, leave." It means: if `$f` is there, leave. A `||` after a test that begins with `!` or `-z` always hides such a sentence, and `if` says it straight:
```
if [ -f "$f" -o -d "$f" -o -h "$f" ]
then	exit 1
fi
```
What tempts one to the short form is that `test x && command` leaves a 1 behind where `x` is false, which ends a function badly, and a script under `set -e`. `if` leaves none. Better still, find the form that needs no test: `empty` compares what a pattern became with the pattern itself, as one that matches nothing stays as it is.

Minimalism is contextual.
```
something && {
	cmd1
	cmd2
	cmd3
}
```
saves nothing over
```
if something; then
	cmd1
	cmd2
	cmd3
fi
```
as it only swaps `then` and `fi` for braces: the `if` is better, as there's no reason to pretend the shell is C. The Bourne shell took ALGOL's syntax, not C's, which drew much chagrin from the C people; making the shell look like C is better left to Plan 9's rc, or to C itself. Own your `if` and `then`, unless an alternative brings a real benefit. `smth && { cmd1; cmd2; cmd3; }` on one line can be smart, when the commands are really that short and the script otherwise long, or monumentally stupid, when they're long and the eye must hunt for where each starts. These make complicated code readable:
```
long command... \
&& something \
	| while loop
	done
```
```
if	command &&
   	other command &&
   	final command
then
	something
fi
```
better, in any case, than
```
if command && other command && final command; then
	something
fi
```
which the eye can't break into units.

Spacing follows how the eye clusters information.
```
case $1 in
first)	one command;;
second)	second command;;
third)	third command
esac
```
looks right. Blank lines inside it don't:
```
case $1 in

first)	something;;
second)	something;;
third)	something

esac
```
as they keep the eye from seeing that the branches belong to the `case`: nothing here calls for setting `case` and `esac` apart. Worse still:
```
case $1 in

first)	something;;

second)	something;;

third)	something

esac
```
looks like four separate commands, as that's what the mind expects of this spacing. Nor is this right:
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
as each branch is split over two lines while `case` and `esac` aren't set apart. But when each branch holds a hefty block, blank lines help the eye cluster it: "here's the line that starts the `case`, here's the first block, here's the second, and here's the end":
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
But the same layout for branches of one command each is excessive: what is it helping the eye break down?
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
And a block that starts on its branch's line looks bad too, as the eye bundles each block with its name, and everything looks fragmented, between the branches and between `case` and `esac`:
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
Space also speaks. "The most complex file in the default configuration", says [oasis](https://github.com/oasislinux/oasis), is [`/etc/rc.init`](https://github.com/oasislinux/etc/blob/master/rc.init), "at only 16 lines". Nine of them are commands, and six are blank:
```
#!/bin/rc

path=/bin

umask 022

mkdir /dev/pts
mkdir /dev/shm

mount -t proc none /proc
mount -o remount,rw /
mount -a

/etc/rc.local

exec perpboot /etc/perp
```
They say that the system is built so well that it can afford them. So a short script gives each group of commands its own air. In a long one they would only make it longer: make it short first.

v7 has few blank lines, and gets the same by indentation, inside a `sed` script too. System III's [diffmk](https://www.tuhs.org/cgi-bin/utree.pl?file=SysIII/usr/bin/diffmk) does so, and oasis inherited it ([prune-config.sed](https://github.com/oasislinux/oasis/blob/master/scripts/prune-config.sed)):
```
:next
/\\$/ {
	N
	b next
}

/#/p
```
The v7 programmers saw this by eye, without rules: the eye is the lawgiver, and not every rule can be put on paper. Capitalized names, like `UNIX=`, sometimes make variables easier to spot, and sometimes hurt, when the two styles are mixed.

### 9. Own up to the shell's quirks

The shell is very human, and has many undocumented things:

- Terminators can be chained without separators: `esac fi done`, instead of `esac; fi; done`.
- Functions can sometimes do without `{ ; }`.
- In the traditional Bourne shell, you could sometimes leave a command substitution unterminated:
  ```
  var=`command
  ```
- Some shells accept `for i do` but not `for i; do`, contrary to every other kind of command. `"$@"` and `${1+"$@"}` behave differently too, on purpose.
- `chdir` is an undocumented alias for `cd`: the Thompson shell's name for it since the first edition, kept in v7 for compatibility, deactivated in System III, and reactivated in SunOS 4 and SVR4, where it has stayed: even dash and zsh have it, though OpenBSD's ksh doesn't ([Sven Mascheck's history of the Bourne shell](https://www.in-ulm.de/~mascheck/bourne/index.html)). Use it sparingly, e.g. where it fits beside `mkdir` and `rmdir`.
- `trap` was sometimes used for locks: `trap "" 1 2 3 15`, then `trap 1 2 3 15` to reset.

Flaunting these too often looks try-hard, but a well-timed quirk is gold: across all the scripts, show every facet of the shell, known and unknown.

### 10. Prefer what performs

Forks and pipes are expensive. Before writing a "pipe of death" (`sed | awk | sort`), see whether one program can do all three jobs: it often can, so that a single `find ... \( something -o other \)` is all that's needed. On small data, shell builtins are far faster than forking external programs: `${f##*/}` and `${f%/*}`, not `basename` and `dirname`; the checklist's `${line%%:*}`.

### 11. Decide where performance matters, and where portability or aesthetics do

Colons for comments, instead of `#`, are good in scripts that needn't be fast, and bad in those that must (volume scripts). But `: In this command, avoid 2>/dev/null because...` still performs the redirection, and a bare glob still reads the directory: quote it, `: 'In this command, avoid 2>/dev/null...'`.

Whether a modern POSIX extension belongs depends not only on speed, but on whether it makes sense as part of the shell (see "Why the shell looks as it does"). A builtin `[` does: scripts ask about files so often that Bourne wrote one, though for years only `/bin/test` existed.

### 12. One thing will always be true

A short script, like those in oasis's `/etc`, delights the eye and the soul more than anything: all of it is within human comprehension, with no chunking needed. The same goes for the number of files: a foundational directory like `/etc` or `/lib` holding only as many files as you can count on your fingers feels like true computing, and like modernity is sick. An 80-year-old grandma can understand v7, while a smart Linux beginner is overwhelmed by Arch's file vomit and fragmented filesystem, contradictory standards scotch-taped into one system. That frustration is the catalyst for Research Linux.

## What to read

All that helps with style is named here, so that none is missed. Read what your job needs, before you write.

**For scripts:**

- v7's own: `calendar`, `lorder`, `man`, `nohup`, `plot`, `rc` and `spell` are the ones to copy. They're in v7's archive (`tests/README.md` says how to get it): `bsdtar -xOf /usr/src/tests/v7/v7.tar.gz bin/spell`.
- Bourne's shell tutorial, `/usr/doc/shell`. His layout is second to none: it's part of the shell's philosophy, as indentation is of Python's.
- [tests/v7/commands.md](tests/v7/commands.md): what v7's shell and commands had, what is often taken for theirs, and where ours differ. For the first two mantles. What it leaves in doubt, v7 itself answers in some six seconds: `tests/v7/ask 'command'`.
- v7's shell itself, which runs here: Geoff Collyer's port, `v7sh.tar`, from his site or its copy on [Sven Mascheck's page](https://www.in-ulm.de/~mascheck/bourne/index.html), built in `~/local/src/v7_shell`. A script of the first two mantles is run in it, not judged by eye, and compared with itself in dash (`WITH`, in `tests/README.md`). It isn't v7's to the letter: it takes `#` comments and `set -a`, and its `*` matches `.profile`, as the 9th Edition's did, where v7's wanted the dot written. Not with its `-n`: that runs no command, `read` neither, so a `while read` never ends.
- `jsh`, Heirloom's shell, for the third: `jsh -n` refuses what Korn added, and `${x#y}` and `${x%y}` too, which this mantle has: take those out of a copy first. It's for checking, not for use. It builds in seconds from github.com/eunuchs/heirloom-project (`heirloom/heirloom-sh`), with `CC='gcc -std=gnu89 -fcommon -w -D_GNU_SOURCE -Dsbrk=xsbrk'`, `sigsegv_stack[SIGSTKSZ]` in `fault.c` given a number, and, as musl's sbrk gives no memory, this line at the end of `setbrk.c`: `void *xsbrk(intptr_t n) { static char a[1<<24], *p = a; return (p += n) - n; }`. It passes much that isn't v7's.
- `bourne`, Sven Mascheck's history: which feature came with which Bourne shell.
- `sh-tricks`, Rich Felker's [sh tricks](http://www.etalabs.net/sh_tricks.html): what POSIX sh can do safely, without bash: printing, reading lines, quoting, `find` with odd names. Before a script that takes input or file names it doesn't control.
- `mistakes`, Pádraig Brady's [common shell script mistakes](https://www.pixelbeat.org/programming/shell_script_mistakes.html): `$?` where `if` would do, a file tested for what its program does by itself, and what a loop costs beside one program. He writes for every system, so his `$( )`, `>&2`, `printf` and quotes on everything are not for here.
- [oasis's `/etc`](https://github.com/oasislinux/etc), and Morpheus's rc: their authors have very good taste, and write from old Unix, not from a man page.

**For C:** the guides named in "Writing code", v7's own source and makefiles, and 9base, whose C is prettier than sbase's, though both are good.

`bourne`, `sh-tricks`, `mistakes`, `x-hack` and the C guides (`c-style/`) are saved in `~/projects/distro/doc`, as sites go down.
