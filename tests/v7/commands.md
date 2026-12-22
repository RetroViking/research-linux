# What the commands of v7 support

From v7's man pages and source, for the session that rewrites RL's scripts in v7's forms. What isn't listed, v7 didn't have.

**sh** (the Bourne shell, 17 KB):
- control: `if … then … elif … else … fi`, `for i in …`, `for i do` (the arguments), `while`, `until`, `case … in a|b) …;; esac`, `{ … }`, `( … )`, `&&`, `||`, `&`. `^` is a pipe, as `|`.
- it isn't a guess: v7's shell runs here (`../README.md`).
- built in: `: . break continue cd eval exec exit export login newgrp read readonly set shift times trap umask wait`. `set` takes `-e -k -n -t -u -v -x`.
- not built in: `test` (`/bin/test`, whose source answers to `[` too, though v7 had no link of that name; here `/bin/[` is that link), `echo` (`/bin/echo`), `pwd`, `kill`.
- not there at all: functions, `$(…)` (backquotes only), `unset`, `return`, `local`, `getopts`, `type`, `command`, `printf`, `read -r`, `!` before a pipeline, arithmetic `$((…))`, `~`.
- parameters: `$1`…`$9`, `$*`, `$@`, `$#`, `$-`, `$?`, `$$`, `$!`; `${x-word}`, `${x=word}`, `${x?word}`, `${x+word}`, only without the colon: `${x:-word}` (unset or empty) is System III's. A blank in `word` needs quotes: `${1+"-d $1"}`. No `${#x}`, `${x#…}`, `${x%…}`.
- `read` takes one blank between two words, and the rest go into the second; and no builtin can be redirected (`read x <file` is `illegal io`), but a loop can (`done <file`).
- patterns: `*`, `?`, `[a-z]`. In `[!a]`, System III's, `!` is only a character.
- not among `set`'s: `-f`, and `--`, which is System III's.
- redirection: `<`, `>`, `>>`, `<<word` (no `<<-`), `<&n`, `>&n`, `<&-`, `>&-`, with a digit before (`2>&1`).
- comments: none. Its source has no comment character, and v7's scripts have none; `:` lines do it, which is why `: text` comments work everywhere.

**test**: `-r -w -f -d -s -t [fd] -z -n`, `s1 = s2`, `s1 != s2`, `s1`, `n1 -eq -ne -gt -ge -lt -le n2`, `! -a -o ( )`. Not: `-e`, `-x`, `-h`/`-L`, `-b -c -p -u -g -k`, `-nt -ot`. Undocumented: `-l string` gives its length, for the number tests (`test -l "$x" -gt 5`). `!` binds tighter than `-a`, and `-a` than `-o`: `[ ! x -o y ]` is true if y is. So it is in `/bin/[` and in ksh, but dash, with a `test` of its own, takes those four words as POSIX does, for not (x or y): write `[ y -o ! x ]`, which is the same in all. v7's own refused a string alone before `-a` or `-o`: `-n "$x"` there.

**expr**: `| & < <= = != >= > + - * / % :` (ed's regular expressions, `\(…\)` to keep a part) and `( )`. No `length`, `substr`, `index` or `match` words.

**echo**: `-n` only, and any first word that starts with `-n` is taken for it (`echo -nothing here` prints `here`, with no new line). No escapes (`\n`, `\c`), which came later, and which dash's and Korn's have.

**The rest** (options as their pages give them):

| Command | Options | Not there (often used today) |
|---|---|---|
| awk | `-F c`, `-f file`; `print`, `printf`, `sprintf`, `split`, `substr`, `index`, `length`, `log`, `int`, `exp`, `sqrt`, `while`, `for`, `for (i in a)`, `if`, `next`, `exit`, `break`, `continue`, `#` comments | `sub`, `gsub`, `match`, `getline`, `system`, `delete`, `tolower`, `toupper`, functions, `-v` (all 1985's awk) |
| sed | `-n`, `-e`, `-f`; `a b c d D g G h H i l n N p P q r s t w x y = !`, `{ }`, labels | `-i`, `-E`, `+` |
| grep | `-v -c -l -n -b -s -h -y -e -f`, `-x` (fgrep only); egrep (full regular expressions) and fgrep (strings) apart | `-i` (it's `-y`), `-q` (it's `-s`), `-E`, `-F`, `-o`, `-r`, `-w` |
| find | `-name -perm -type [bcdf] -links -user -group -size -inum -atime -mtime -newer -exec -ok -print`, `! -o ( )` | `-maxdepth`, `-path`, `-prune`, `-type l`, `-iname`, `-print0`, `-delete`, `-exec … +` |
| sort | `-mubdfinrtx -c -o -T`, keys as `+pos1 -pos2` (`m.n`, fields counted from 0) | `-k`, `-s`, `-V`, `-h` |
| tr | `-c -d -s`, ranges `a-z`, octal `\012` | classes (`[:alpha:]`), `\n` |
| ls | `-l -t -a -s -d -r -u -c -i -f -g` | `-h`, `-1`, `-A`, `-F`, `-R` |
| tail | `+n` or `-n`, with `l`, `b` or `c` after: `tail -20`, `tail +3c` | `-n 20`, `-f` |
| date | prints, or sets (`date yymmddhhmm`) | `+format` (it prints one fixed form, ctime's) |
| uniq | `-u -d -c`, `-n` (skip fields), `+n` (skip chars) | `-f`, `-s`, `-i` |
| diff | `-e -f -b -h` | `-u`, `-c`, `-r`, `-q` |
| od | `-b -c -d -o -x`, offset `+n[.][b]` | `-t`, `-A`, `-j`, `-N` |
| pr | `-n` (columns), `+n`, `-h`, `-w`, `-l`, `-t`, `-s c`, `-m` | numbered lines: v7's `-n` is n columns; `pr -n` numbering lines, principles.md's example, is System V's (and POSIX's, and OpenBSD's) |
| cp, mv | two files, or files into a directory | `-r`, `-p`, `-f`, `-i` |
| rm | `-f -r -i` | |
| ln | `ln name1 [name2]` | `-s` (no symbolic links until 4.2BSD), `-f` |
| mkdir | names only | `-p` |
| kill | `-signo` as a number | names (`-TERM`), `-s`, `-l` |
| cat | `-u` | everything else (principles.md's point) |
| wc | `-l -w -c` | `-m` |
| du | `-s -a` | `-h`, `-k` |
| ps | `a k l x` | `-e`, `-o`, `-p` |
| tee | `-i -a` | |
| touch | `-c` | `-t`, `-r` |
| cmp | `-l -s` | |
| comm | `-1 -2 -3` | |
| join | `-a -e -j -o -t` | |
| split | `-n` | `-l`, `-b` |
| who | `who`, `who am i` | |
| nice, nohup | `nice -n cmd`; nohup at nice 5 | |
| look | `-d -f` | |
| basename | `string [suffix]` | `-a`, `-s` |

**Not in v7, which RL's scripts run** (each conversion has to keep, or find v7's way around): `head` (it's `sed 10q`), `cut` (awk, or `expr :`), `paste`, `xargs`, `printf`, `dirname` (`expr "$f" : '\(.*\)/'`), `readlink`, `mktemp`, `env`, `id`, `install`, `seq`, `setsid`, `watch`, `tput`, `flock`, `pgrep`/`pkill` (v7: `ps` and `kill`), `which` (`command -v`, itself not v7's), `hostname`, `uptime`, `free`, `zcat`, `chroot`, `locale`, and the modern daemons' own clients (`wpa_cli`, `bluetoothctl`, `ip`, …), which have no v7 counterpart.
