# What the commands of v7 support

From v7's man pages and source, for the session that rewrites RL's scripts in v7's forms. What isn't listed, v7 didn't have.

What a page leaves in doubt, v7 itself answers: `./ask 'expr length abcde' who` boots it in SIMH, on a copy of its disk, and prints what each command does, in some six seconds.

**sh** (the Bourne shell, 17 KB):
- control: `if … then … elif … else … fi`, `for i in …`, `for i do` (the arguments), `while`, `until`, `case … in a|b) …;; esac`, `{ … }`, `( … )`, `&&`, `||`, `&`. `^` is a pipe, as `|`.
- it isn't a guess: v7's shell runs here ([REFERENCES.md](../../REFERENCES.md)).
- built in: `: . break continue cd eval exec exit export login newgrp read readonly set shift times trap umask wait`. `set` takes `-e -k -n -t -u -v -x`.
- not built in: `test` (`/bin/test`, whose source answers to `[` too, though v7 had no link of that name; here `/bin/[` is that link), `echo` (`/bin/echo`), `pwd`, `kill`.
- an error ends the line it is in: `${x:-y}` is a `bad substitution`, `$((1+1))` and `f() {` are syntax errors, `! true` is `!: not found`, `export Q=1` is `not an identifier`, and `set -f` a `bad option`.
- not there at all: functions, `$(…)` (backquotes only), `unset`, `return`, `local`, `getopts`, `type`, `command`, `printf`, `read -r`, `!` before a pipeline, arithmetic `$((…))`, `~`.
- parameters: `$1`…`$9`, `$*`, `$@`, `$#`, `$-`, `$?`, `$$`, `$!`; `${x-word}`, `${x=word}`, `${x?word}`, `${x+word}`, only without the colon: `${x:-word}` (unset or empty) is System III's. A blank in `word` needs quotes: `${1+"-d $1"}`. No `${#x}`, `${x#…}`, `${x%…}`.
- `read` takes one blank between two words, and the rest go into the second. A line that begins with a blank gives an empty first word. No builtin can be redirected (`read x <file` is `illegal io`), but a loop can (`done <file`).
- a loop, an `if` or a `{ }` whose input or output is redirected runs in a shell of its own, as the end of a pipe does in ours too. So `a=old; { a=new; } >/dev/null; echo $a` prints `old`, and what a `while read` sets is lost after its `done <<!` (asked 2027-01-01).
- patterns: `*`, `?`, `[a-z]`. In `[!a]`, System III's, `!` is only a character.
- several assignments on one line are made from the last to the first: `x=1 x=2` leaves 1, and `x=$y y=2` gives 2 to both. Ours go from the first, as POSIX's.
- separators beside each other count as one, whatever they are: with `IFS=:`, `a::b` is two words, and three here. And `IFS` splits what is written in the script too, not only what a variable gives: `echo a:b` has two arguments then.
- `for i in; do` is a syntax error.
- an `if` that takes no branch answers with the status of its test, and not 0: `if false; then :; fi; echo $?` prints 1.
- not among `set`'s: `-f`, and `--`, which is System III's.
- redirection: `<`, `>`, `>>`, `<<word` (no `<<-`), `<&n`, `>&n`, `<&-`, `>&-`, with a digit before (`2>&1`).
- a script has no `#!`, which came later: the shell runs what the kernel refuses, and `execvp` gives it to `sh`, for `nice`, `time`, `nohup` and `find -exec`. Ours do both.
- comments: none. Its source has no comment character, and v7's scripts have none; `:` lines do it, which is why `: text` comments work everywhere.

**test**: `-r -w -f -d -s -t [fd] -z -n`, `s1 = s2`, `s1 != s2`, `s1`, `n1 -eq -ne -gt -ge -lt -le n2`, `! -a -o ( )`. Not: `-e`, `-x`, `-h`/`-L`, `-b -c -p -u -g -k`, `-nt -ot`. Undocumented: `-l string` gives its length, for the number tests (`test -l "$x" -gt 5`). `!` binds tighter than `-a`, and `-a` than `-o`: `[ ! x -o y ]` is true if y is. So it is in `/bin/[` and in ksh, but dash, with a `test` of its own, takes those four words as POSIX does, for not (x or y): write `[ y -o ! x ]`, which is the same in all. v7's own refused a string alone before `-a` or `-o`: `-n "$x"` there.

**expr**: `| & < <= = != >= > + - * / % :` (ed's regular expressions, `\(…\)` to keep a part) and `( )`. Its source has more, which its page leaves out, and v7 answers: `==`, `length s`, `substr s from n`, `index s chars` and `match s re`. Ours has none of them.

**echo**: `-n` only, and any first word that starts with `-n` is taken for it (`echo -nothing here` prints `here`, with no new line). No escapes (`\n`, `\c`), which came later, and which dash's and Korn's have.

**The rest** (options as their pages give them):

| Command | Options | Not there (often used today) |
|---|---|---|
| awk | `-F c`, `-f file`; `print`, `printf`, `sprintf`, `split`, `substr`, `index`, `length`, `log`, `int`, `exp`, `sqrt`, `while`, `for`, `for (i in a)`, `if`, `next`, `exit`, `break`, `continue`, `#` comments | `sub`, `gsub`, `match`, `getline`, `system`, `delete`, `tolower`, `toupper`, functions, `-v` (all 1985's awk) |
| sed | `-n`, `-e`, `-f`; not in its page: `-g`, as if each `s` ended in `g`; `a b c d D g G h H i l n N p P q r s t w x y = !`, `{ }`, labels | `-i`, `-E`, `+` |
| grep | `-v -c -l -n -b -s -h -y -e -f`, `-x` (fgrep only); egrep (full regular expressions) and fgrep (strings) apart | `-i` (it's `-y`), `-q` (it's `-s`), `-E`, `-F`, `-o`, `-r`, `-w` |
| find | `-name -perm -type [bcdf] -links -user -group -size -inum -atime -mtime -newer -exec -ok -print`, `! -o ( )`; not in its page: `-ctime`, `-a`, `-cpio` | `-maxdepth`, `-path`, `-prune`, `-type l`, `-iname`, `-print0`, `-delete`, `-exec … +` |
| sort | `-mubdfinrtx -c -o -T`, keys as `+pos1 -pos2` (`m.n`, fields counted from 0) | `-k`, `-s`, `-V`, `-h` |
| tr | `-c -d -s`, ranges `a-z`, octal `\012` | classes (`[:alpha:]`), `\n` |
| ls | `-l -t -a -s -d -r -u -c -i -f -g`. Without `-a` it hides `.` and `..` alone, and shows `.profile`. The 5th and the 6th Editions had hidden all that begins with a dot, by a short cut in the source; v7 mended it, and the 8th to the 10th kept that. Berkeley's hid them again, with `-A` for v7's way: hence today's, but not ours, since 2026-12-29. `-l` has the owner, or with `-g` the group, and not both | `-h`, `-1`, `-A`, `-F`, `-R` |
| tail | `+n` or `-n`, with `l`, `b` or `c` after: `tail -20`, `tail +3c`; not in its page: `r`, the lines in reverse (`tail -r`) | `-n 20`, `-f` |
| date | prints, or sets (`date yymmddhhmm.ss`, and what stands first may be left out); not in its page: `-u` | `+format` (it prints one fixed form, ctime's) |
| uniq | `-u -d -c`, `-n` (skip fields), `+n` (skip chars) | `-f`, `-s`, `-i` |
| diff | `-e -f -b -h` | `-u`, `-c`, `-r`, `-q` |
| od | `-b -c -d -o -x`, together too (`-bc`), offset `+n[.][b]` | `-t`, `-A`, `-j`, `-N` |
| pr | `-n` (columns), `+n`, `-h`, `-w`, `-l`, `-t`, `-s c`, `-m` | numbered lines: v7's `-n` is n columns; `pr -n` numbering lines, the README's example, is System V's (and POSIX's, and OpenBSD's) |
| cp, mv | two files, or files into a directory | `-r`, `-p`, `-f`, `-i` |
| rm | `-f -r -i` | |
| ln | `ln name1 [name2]`; not in its page: `-f`, by which root links a directory | `-s` (no symbolic links until 4.2BSD), `-f` as it is now |
| mkdir | names only | `-p` |
| kill | `-signo` as a number | names (`-TERM`), `-s`, `-l` |
| cat | `-u` | everything else (the README's point) |
| wc | `-l -w -c` | `-m` |
| du | `-s -a` | `-h`, `-k` |
| ps | `a k l x` | `-e`, `-o`, `-p` |
| random | `-e`, and the 1 in 1/n; not in its page, as it has none: `-r` | |
| tee | `-i -a` | |
| touch | `-c` | `-t`, `-r` |
| cmp | `-l -s` | |
| comm | `-1 -2 -3` | |
| join | `-a -e -j -o -t` | |
| split | `-n` | `-l`, `-b` |
| who | `who`, `who file`, `who am i` (any two words do) | `-m` |
| nice, nohup | `nice -n cmd`; nohup at nice 5 | |
| look | `-d -f` | |
| basename | `string [suffix]` | `-a`, `-s` |
| as | `-`, `-o file` | |
| bc, dc | `-l`, `-c` (prints the program for dc); a file. After an error it goes on with the next line, and ours stops there | `last`, `else` |
| cc | `-c -p -f -O -S -P -E -o file -Dname=def -Uname -Idir -B -t`; `-P` leaves the text after the preprocessor in `x.i`, where ours wants `-E -o` | `-g`, `-W`, `-std` |
| ar | one of `d r q t p m x`, with `v u a i b c l` | `s` (it's `ranlib`) |
| cal | `[month] year`: the year is needed | |
| chmod | octal, or `[ugoa][+-=][rwxstugo]`, with commas | `-R`, `X` |
| chown, chgrp | `owner file ...`, `group file ...` | `-R`, `-h`, `owner:group` |
| col | `-b -f -x` | |
| dd | `if of ibs obs bs cbs skip files seek count`, `conv=ascii,ebcdic,ibm,lcase,ucase,swab,noerror,sync`; sizes in `k b w`, and `2x4` | `status`, `notrunc` |
| df | `[filesystem ...]`: free blocks | `-h`, `-k` |
| file | names; not in its page: `-f list` | `-b`, `-i`, `-L` |
| login, su, passwd | `[name]` | `su -`, `su -c` |
| m4 | files alone; `^` in `eval` is a power, and POSIX's exclusive or here | `-D` |
| make | `-f -i -k -n -t -r -s`; not in its page: `-d -p -q -S`, and `NAME=value` as an argument | `-j`, `-C`, `:=`, `?=`, `include`, `%` rules |
| man | `[chapter] title ...`, `-t -n -k -e -w` | |
| mount, umount | `[special name [-r]]`, `special` | `-t`, `-o`, `-a` (its `rc` names each) |
| nm | `-g -n -o -p -r -u` | `-D`, `-C` |
| pwd, sync, tty, yes | nothing; `tty -s` works, though not in its page | `pwd -P` |
| rev, size, strip, ranlib, tsort | names | |
| sleep | seconds | fractions, `m`, `h` |
| stty | `even odd raw cooked cbreak nl echo lcase tabs ek hup` and most with `-`, `erase c`, `kill c`, `cr0 nl0 tab0 ff0 bs0` and up, a speed | `sane`, `-a`, `-g`, `size`; ours has all but `even`, `odd` and the names of terminals |
| sum | `file`: a checksum and blocks | `cksum` |
| tar | one of `r x t u c`, with `v w f b l m` | `z`, `C`, `-` before the key is not needed |
| time | `command` | `-p` |
| at | `time [day] [file]` | |
| cron | six fields. Sunday is 7 in its page, but 0 in its source. What follows a `%` is the job's input, says its page, but v7 itself ran it as more commands (asked 2027-01-01). In ours a `%` is a character like any other, as `date +%d` needs it | `*/5`, names, `#` |

**What v7 took, and ours takes otherwise.** All that its pages give works here, beside POSIX's: 155 of these forms were run on both on 2026-12-24, and since 2027-01-01 v7 itself judges the forms that only it has, in hundreds of random calls (`../compare/commands ways`). Where nobody loses anything, v7's way was taken that day: `grep -s`, `date`'s order, `ls -g`, `uniq -c`, `wc -cl`, `ps` with the arguments, a `tr` without its second set, and a `basename` of a name that begins with `-`. What follows stays, each for its reason. At the user's word:

- `ls -l` shows the owner and the group, where v7's shows one of the two;
- `sed`'s `l` ends each line with `$`, so that blanks at its end are seen, and writes `\033` where v7's wrote `\33`;
- `ed`'s `u` takes back any last command, where v7's takes back an `s`, on the line where one is. What else OpenBSD's does otherwise goes with it: `0i` works, `l` ends a line with `$`, `P` turns a prompt on, where v7's printed, and a line that `s` changes loses its mark.

And because v7's way would do harm, or nobody would see it:

- `tr -s a` squeezes what is in its only set, as each script today wants it, where v7's squeezes what is in the second. With `-c`, all goes to the last letter of the second set, where v7's pairs them one by one;
- `pr -t` ends where the text ends, as `pr -tn`, our `cat -n`, must, where v7's fills the page; and `-2` makes two columns of one length on the last page too. `-h` after a file is a name;
- `basename a/` and `basename /` give the last name, where v7's gives nothing: each `configure` asks for it;
- `dd seek=2` keeps what stands before in the file, where v7's begins with an empty one;
- `od -d` has blanks before a number, where v7's has zeros: for the shell of today, `010` is 8;
- `grep -y` takes a capital in the pattern for both cases, as `-i`, where v7's takes it for a capital alone: twelve lines, for an option that nobody types;
- `bc` and `dc` end a file at its first error, where v7's go on with the next line;
- `size` prints the table of binutils, where v7's printed `3392+340+1572 = 5304b = 012270b`;
- a block is the disk's: `ls -s` and `du` say 8 for a small file, where v7 said 1;
- only v7's source has them, not its pages, and ours refuse them: `expr length`, `substr`, `index`, `match` and `==` (with them, `expr $f : ...` fails for a file named `index`); `sed -g`, `test -l`, `find -cpio`. `tail -r`, `join -a` alone, `od -h` and `tty -s`, which its source has too, work;
- a command is not here: see the end.

**Not in v7, which RL's scripts run** (each conversion has to keep, or find v7's way around): `head` (it's `sed 10q`), `cut` (awk, or `expr :`), `paste`, `xargs`, `printf`, `dirname` (`expr "$f" : '\(.*\)/'`), `readlink`, `mktemp`, `env`, `id`, `install`, `seq`, `setsid`, `tput`, `flock`, `pgrep`/`pkill` (v7: `ps` and `kill`), `which` (`command -v`, itself not v7's), `hostname`, `uptime`, `free`, `zcat`, `chroot`, `locale`, and the modern daemons' own clients (`wpa_cli`, `bluetoothctl`, `ip`, …), which have no v7 counterpart.

**In the 8th Edition**, of 1985, the next system of the same laboratory: `/bin/[`, `cut`, `paste`, `dirname`, `seq`, `id`, `expand`, `fold`, `uptime`, `printenv` and `compress`, with `zcat`, among its commands. Its shell has functions, `return`, `unset`, `#` comments, `${x:-y}` and the like, and two builtins of its own, `builtin` and `whatis`. It has no `$(...)`, no `$((...))` and no `${x#y}`: these are Korn's.

## Not here

Each program that v7 had on its disk and that is not here, with the reason. More than ten of v7's
programs have no page, and the first three walks went by the pages, so they never met `1` and
`random`, until the user asked (2026-12-26). This prints each name that is neither here nor below,
which means that nobody has looked at it:

```
tar -tf v7.tar.gz bin etc usr/games | sed -n 's,.*/\([^/][^/]*\)$,\1 &,p' | while read n f
do	case $f in */*/*/*) continue; esac
	test -e /bin/$n -o -e /etc/$n -o -e /usr/games/$n || grep -q "\`$n\`" commands.md || echo $f
done
```

| Programs | Why not |
|---|---|
| `roff` `neqn` `checkeq` `deroff` `refer` `lookbib` `ptx` `prep` `tc` `tk` | the helpers of `troff` that nobody has asked for, and `roff`, which is older. `nroff` and `tbl` are here since 2026-12-29, and print v7's papers line for line as v7's did, `troff` and `eqn` since 2027-01-01. `pdf` draws what the phototypesetter did, and `mupdf` shows it, as `tc` did on a Tektronix |
| `plot` `graph` `spline` `t300` `t300s` `t450` `tek` `vplot` `vpr` | for plotters and terminals of the time |
| `bas` `f77` `ratfor` `struct` `pcc` `lint` `lorder` `prof` | other languages, and what `cc -Wall`, `ar` and `ld` do. `lex`, `yacc` and `m4` are in `/usr/lib/build`, for builds alone. For `adb`, its debugger: `/etc/dmesg` says at which address a program crashed, and `objdump -d` what is there |
| `mkfs` `icheck` `dcheck` `ncheck` `clri` `quot` `update` | v7's file system: `e2fsck` mends ours, and the kernel writes it by itself |
| `dump` `dumpdir` `ddate` `restor` `tp` `arcv` | its tapes, and the archives of the 6th Edition |
| `cu` `uucp` `uulog` `uux` | other computers, by telephone |
| `ac` `accton` `sa` `mesg` `write` `newgrp` | other users: there is one |
| `crypt` `enroll` `xsend` `xget` | ciphers that hide nothing any more |
| `iostat` `pstat` | the tables of v7's kernel: `/proc` has ours |
| `sp` | it put short lines beside each other, to save paper: `pr -4 -t` makes columns |
| `egrep` `fgrep` `sum` `tabs` | `grep -E` and `-F`, `cksum`; a terminal has its tabs |
| `osh` | put off, with `jsh`: [01](../01-v7ification.md), "Waits" |
| `cb` | it lays C out as v7 wrote it. Our C is written so by hand, and `./ask 'cb </tmp/a.c'` shows how v7 would (2026-12-31) |
| `diff3` | `git merge-file -p mine old yours` does its work, and `git` itself wherever two people change one file. v7's was a script of 17 lines, before a program of 421 in C, `/usr/lib/diff3`. 9front has one again, `merge3`, 223 lines, on the page of its `diff` (2026-12-31) |
| `at` | not weighed to the end: it does a thing once, at an hour, and nothing here does. `tsp` is no such thing, but a queue: it does one after another, from now on, and can be asked how each went. v7's is 413 lines of C, with a line in the crontab each five minutes (2026-12-31) |
| `factor` `primes` `look` `spell` `units` | nobody has asked for them |
| `arithmetic` `backgammon` `banner` `bcd` `bj` `checkers` `chess` `ching` `cubic` `hangman` `maze` `moo` `ppt` `quiz` `reversi` `ttt` `ttt.k` `words` `words1` `wump` | games, half of them without their source; `fortune` is here, as `setbg` runs it |
