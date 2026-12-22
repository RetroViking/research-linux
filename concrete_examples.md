# Concrete examples

Approximations of [principles.md](principles.md), there only to orient you toward understanding it correctly. Its idea, the system as one body whose programs are organs that each do their own job, is abstract and hard to turn into code on its own: these rules and examples show it applied to the cases met so far. None is a law of its own, and none is complete. Where one is unclear, seems to go against principles.md, or doesn't cover a case, principles.md decides, and a rule followed to the letter against the idea is still a mistake.

The questions principles.md asks of every change, and of everything you come across: which part of the system already does this job? Does this make a part do another's, or bring in one that serves only itself? Do two parts do one job? Does a dependency bring its own copy of what the system has? Does a part exist for a reason that doesn't hold here (Xorg's setuid wrapper, kept "as there's no logind", while X drops root anyway on a kernel graphics driver)?

## Writing code

Choose the implementation that needs the least code, one so simple and direct it's almost embarrassing (suckless: KISS, YAGNI, DRY). Code is short because a program does little: its one job, with the rest left to other programs (principles.md §5). When an over-engineered version does the same thing in the real world, the extra effort buys nothing but future revisions and refactors.

- Simple means sensible, not "whatever works". Where POSIX `sort` lacks `-V`, use `-n`, not a 10-line awk script that makes up for it: both are lazy, but `-n` is the laziness of sense, the awk script that of "if it works, it works". Brevity is beautiful; 10-line awk scripts are not.
- Keep everything you write as small as it can be. A file that can't help being large should still be small enough to hold in mind whole: you can reason about all of it at once, not one segment at a time.
- "Least code" counts the whole system over its lifetime, dependencies included, not today's diff. So adding code can shrink the total: 140 lines of sixel support in st replaced a wrapper, a cleaner and ueberzugpp (7,700 lines, plus 125 MB of packages only it needed). Size an option by the smallest version that would do the job, not by the big patch that already exists.
- Think long-range: build on stable standards, not on stopgaps, which only postpone the work until they die. This is about foundations; features still wait until they're needed.
- Before writing new code, find the existing implementation and extend it. Before writing a new program, see whether existing ones, glued by the shell, already do the job.
- Fix a bug in the shared implementation, consolidating look-alike copies first, so the fix applies everywhere. The fix itself must not add any of the uncleanliness in the checklist below.
- C follows suckless's coding style (https://suckless.org/coding_style/) and the pages it links: Pike's notes on programming in C, the Plan 9 C compiler's, OpenBSD's style(9), Linux's coding style and Go at Google. Read them before editing C; copies are in ~/projects/distro/doc/c-style, as sites go down.

## The cleanliness checklist

The habit to hunt: solving a simple problem with a pile of special cases instead of one general rule. Reference example, a function that splits `a: number, b: {x: 1, y: 2}; c: () => void` into its top-level items:

- **Simple (~25 lines):** the brackets and separators are data (``opens = ['{','(','[','<','"',"'",'`']``, `closes = [...]`, `separators = [',',';',"\n"]`), and one loop pushes on an opener, pops on the matching closer, and splits on a separator when the stack is empty. Quotes are just brackets whose opener and closer are the same character.
- **Bloated (~110 lines):** the same idea, but strings, openers, closers, separators and `\r` each get their own branch that repeats "append char, advance, continue". The "trim, push if non-empty, reset" block is pasted three times and the "skip whitespace" loop twice. One `if` has an empty body. It handles things nobody asked for (escape sequences, Windows line endings, whitespace after separators), and its comments narrate the obvious (`// Handle opening brackets`, `// Regular character`).

Two lenses help find it. **Golf it:** ask what the fewest characters would be. That alone exposes lines that do nothing, like an `exit` that a later `*) exit 1` already does, or a second `case` on the same `$1`. Then step back and keep only the golfing that costs no readability and breaks none of the project's style. **Change the tool:** ask whether a better-suited tool makes whole files unnecessary (a wrapper, a cleaner and a daemon that only exist to work around the wrong one). Count what the swap adds too: a tool that needs a large patch nobody maintains is no saving.

An edge case that real input hits is not bloat: keep it, and say so if it looks like bloat. A simpler version must behave the same on every input the app actually sees; short but broken doesn't count. The examples are shell: apply the same ideas to every language the project uses, CSS included. The list is not exhaustive: anything else that is bloat counts too.

1. **Special cases instead of one rule:** branches that differ only in data (a table plus one code path would do), or that each repeat the same bookkeeping.
2. **Repetition:** the same few lines in several places, each one more place a fix must be remembered. Define `conflict() { notify-send 'conflicting options'; exit 1; }` once and call it, instead of pasting the `{ …; exit 1; }` block into every `case` branch that needs it. Across scripts, the same holds: put shared boilerplate in one script and source it.
3. **Dead code:** code that never runs: empty branches, unreachable cases, unused variables, options, classes or styles. Also features that no longer serve a purpose, e.g. a converter for a data-format change that has already converted everything.
4. **Code with no effect:** `cat file | wc -l` is `wc -l <file`. `var=$1` followed by never using `$var` does nothing, and using it only once is no better: refer to `$1` directly.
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
8. **Useless comments:** keep the ones that help future Claude revise the code (the non-obvious why). Delete those that restate the code, and those that once helped but no longer do.

## Shell scripts, the v7 way

What v7's own code shows, mostly about shell scripts. Incomplete: more rules exist than are written here.

### The shell a script plays

dash runs every script, but each is written for one of three shells, and keeps to that
one's ways from its first line to its last. Why not take whatever dash has? For the reason
baroque music is played without vibrato: `$((1+1))` works, but it's Korn's, who made the
shell a second C, and beside Bourne's `case` and backquotes it's a wrong note. Take the first
that will do:

1. **v7's**, for a simple job that needn't be fast (`/etc/rc`, `/bin/man`, `watchlater`).
   No functions. `:` comments. `case` before `test`. `expr`, `basename`. `A=b` and then
   `export A`. v7's commands, with the options v7 gave them (`tests/v7/commands.md`), until
   the job needs a later one. Easily taken for v7's, and not: `${x:-y}` (it's `${x-y}`),
   `[!a]`, `~`, `set -f`, `read -r`, `read x <file`, and a blank in `${x+a b}` without quotes.
   v7's shell itself says so, as it runs here: see `tests/README.md`. And it's all or
   nothing. One later form, and there's nothing left to be true to: the script is
   Heirloom's, and `[!a]` and the rest are its own (`empty`).
2. **Heirloom's**, Bourne's shell as System V left it, for a job that needs functions, or is
   mostly modern programs (`menu`, `dl`, `makeall`). v7's ways, and: functions, `#` comments
   if you like, `[ ]` after `if`, `${x:-y}`. Also `${x#y}` and `${x%y}`, where `expr` would be
   longer: its programs are modern already. Still `expr` for sums, and backquotes.
3. **Korn's**, for what runs at each key press, each second or each event (`ch`, `status`,
   `hotplug`, lf's `previewer`), and for nothing else. `#` comments, as `:` is a command.
   Builtins for all they can do (`$((…))`, `read`), a here-document in a pipe's place, and
   each fork justified.

Whichever it is, it looks like this:

```
#!/bin/sh
: sendto mv, or sendto cp: the files on stdin, to a directory picked in dmenu
case $1 in
mv)	p=Move;;
cp)	p=Copy;;
*)	echo usage: sendto mv or sendto cp >&2
	exit 1
esac
for i
do	if [ ! -d "$i" ]
	then	echo "$i"
	fi
done
```

- A comment is a label. `spell`'s only one shows how:
  `: B flags, D dictionary, F files, H history, S stop, V data for -v`. What spell does you
  know, what `sort` does you can read, but not what the letters stand for. So the first line
  gives the arguments, the next names the letters, if they need it, and the rest say only
  what neither the code nor the README does: a trap, why that number, why something is
  missing. No story of what was there before.
- One fact a line, and the line ends where the fact does, not at column 80, with no full
  stop. What spills a word onto the next line is reworded, not wrapped.
- 80 columns, a tab being 8, but for an address that can't be broken. A line breaks after a
  `|` or `&&`, or before an option.
- `do`, `then` and `else` are followed by a tab and the first command; a pattern by a tab,
  and `;;` touches what it ends. A loop or a `case` of one short command may be one line.
- A `:` comment is worded without quotes, backquotes, `;`, `&`, `|`, `<`, `>` or
  parentheses: the shell reads it, and one apostrophe swallows the code up to the next one.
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
  network's or a phone's name), a file's text, and what `wpa_cli`, `lsblk -P` and
  `findmnt -P` print, who write one for each letter that isn't ASCII (`printf %b` turns
  them back, but after any `eval`). Not for file names: of 70,000 here, none has one.
- What is printed again and again, or fails in the same way, is a function (`die`, `say`),
  as is each phase of what won't fit on a screen.

A script rewritten does what the old one did: `tests/compare/script` runs both with
stand-ins for the programs they call, and `tests/compare/makeall` does the same for
`makeall`. What reading won't show: `expr` fails when its answer is 0, which ends a script
under `set -e`, and so does ``x=`cmd` `` when `cmd` fails, where ``case `cmd` in`` doesn't.

### 1. Think like a PDP-11

Golfing, making code as tiny as possible, finds the lines that do nothing (the checklist's lens), but on its own writes ugly code. The useful frame is to assume ridiculously poor resources, poorer than an embedded Alpine system expects: a PDP-11 of the 1970s or early 80s. Then you think not only of saving bytes, but of drawing water from stone. Unix showed in the 70s that far less is needed for a whole system. Modern Unix and Linux are people bringing a fork, a knife and a measuring device to eat a Snickers bar; v7 shows people eating it straight, and once you've seen that, the disjointed modern world can't be unseen.

The smaller and terser a script, the more delightful. But there is ugly tininess, golfing with no care for anything else, and there is beautiful, elegant simplicity: the rules below describe the second. When in doubt, read v7's own source and scripts, and copy their mannerisms while understanding them, so they don't look like oddities. When v7 writes `$*` instead of `$@`, understand why that made sense there; see how it names variables, in C and in the shell, and the rest follows.

### 2. Use `test` sparingly

It was an external binary. Use it for the unavoidable: `test -f`, `-d`, `-x`. For anything else, prefer `case`.

### 3. Write `if [ ... ]`, after Thompson's `/bin/if`

The Thompson shell's `/bin/if` did `if ! -d something`, which in the Bourne shell becomes
```
if [ ! -d something ]
then	something...
fi
```
or, for a short test and a short command, `test shorttest && shortcommand`. Never `[ shorttest ] && shortcommand`: it looks like a glob, as in `[a-d]* && something`.

### 4. Don't let scripts stretch sideways like snakes

Use short variable names (https://doc.cat-v.org/bell_labs/pikestyle): the shell's syntax was shaped for them (principles.md §5).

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

`var="$(something)"` is ugly next to ``var=`something` ``: the "POSIX nose", whose quotes look like eyes and whose closing parenthesis like a nose, `")`. An assignment isn't word-split, so its quotes do nothing but clutter. v7 has barely any quotes: even where they'd avoid `test` bugs, it writes `$1x = x` instead. Needless quotes, like snake-long names, ruin readability and make one run from the shell. Quote only what can really split or be empty, such as a file name.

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

Colons for comments, instead of `#`, are good in scripts that needn't be fast, and bad in those that must (volume scripts). But `: In this command, avoid 2>/dev/null because...` still performs the redirection: quote it, `: 'In this command, avoid 2>/dev/null...'`.

Whether a modern POSIX extension belongs depends not only on speed, but on whether it makes sense as part of the shell. The Unix philosophy has a sweet spot; go too far either way, and you lose:

- The Thompson shell had `/bin/if` for conditions, `/bin/glob` for expanding globs, `/bin/fd` for error redirection and `/bin/goto` for control flow: too far, driven by pragmatism (the shell had to be tiny) rather than practicality (C has those built in: is C against the Unix philosophy?).
- At the other end is Emacs, which can edit text or play your show's new episodes.
- In between is the sweet spot. A built-in `[` is useful, as scripts check for files so often that Bourne left commented-out code for a bracket command in his first version, though for years only `/bin/test` existed. Whether the shell should do arithmetic, as C does, or leave it to `expr` is one of the debates this leads to: Plan 9 would keep `test` and `expr` external; others, traumatized by fork's cost, welcome the built-ins.

### 12. One thing will always be true

A short script, like those in oasis's `/etc`, delights the eye and the soul more than anything: all of it is within human comprehension, with no chunking needed. The same goes for the number of files: a foundational directory like `/etc` or `/lib` holding only as many files as you can count on your fingers feels like true computing, and like modernity is sick. An 80-year-old grandma can understand v7, while a smart Linux beginner is overwhelmed by Arch's file vomit and fragmented filesystem, contradictory standards scotch-taped into one system. That frustration is the catalyst for Research Linux.

For what POSIX sh can do without bash, and the traps on the way, read Rich Felker's [sh tricks](http://www.etalabs.net/sh_tricks.html). The site is often down: a copy is `~/projects/distro/doc/sh-tricks`.
