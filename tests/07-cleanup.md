# 07: cleanup

Your task: clear up what the other six pass by, because it breaks nothing today: a server that will fail one day, a page that says what is no longer so, and a thing that has v7's name, but not its taste.

## The servers

A recipe is as reliable as the server that it asks. codeberg.org had failed us so often that on 2026-12-27 all that came from there moved to GitHub, to the mirrors that the makers keep themselves. This lists the servers that are left, by how many times they are named:

```
cat */build */*/build makeall | /usr/lib/build/grep -oE 'https://[^/"'"'"' `)$]*' | sort | uniq -c | sort -rn
```

- Which are slow, or silent? Time each three times, a dozen side by side: `curl -s -o /dev/null -m 12 -w '%{time_starttransfer} %{http_code}\n' <host>`. And ask the transcripts which packages `makeall` named under `no release found`.
- Is there something that fails less? A mirror on GitHub is, but only if its makers push to it: recipe(5) says how to see that. What comes from there runs as root in the end.
- So look the other way too: does anything come from a stranger, because the makers' own server was once slow?

## The pages

Read each page as somebody who has never seen this system, and then as somebody who wants to catch it in a lie: the README, STYLE.md, hier(7), makeall(8), recipe(5), intro(1), environ(5), rc(8), and these tests. For each sentence:

- **Is it so?** Ask the system about each number, name, path and date, or v7 (`v7/ask`), or upstream. A count goes stale by itself: the lines of `rc`, the files, the packages.
- **Is it so only for who knows already?** The README said that v7's `makeall` made all the commands. That is true, as those were what lay in `/usr/src/cmd`, but a reader took it for the whole system, as ours makes.
- **Does it raise a question, and leave it?** "Commit the patches" did not say how, nor why `makeall` doesn't.
- **Does it work?** Type each command, with nothing but the page.
- **Is something missing?** What is here and in no page, such as a test that no list names; and what a page names that is no longer here.

A detail of history that makes a thing easy to remember is welcome, once you have proved it.

## The real thing

This system is v7's in spirit, and not in the letter. But what it takes from v7 has to be the real thing: `learn`, `/etc`, `who`, the pages. Whoever types a name of v7's expects what v7 gave, in the small too: the words, the columns, the order. If something else comes, that is "we have McDonald's at home". What v7 could not have, as `btd`, pretends nothing, and is no part of this.

Sit at both. Type the same things to v7 and here, some forty of them, and read the answers side by side:

```
v7/ask who 'file /bin/ls /etc/rc' 'time sleep 1' 'cat /nothere'
```

Then the files: `/etc`, and the form of what is in it. For each difference, say which it is:

- **v7's is better, or as good.** Take it. No reason was ever given for ours: it came with the program.
- **Ours says more, and loses nothing.** It stays: `cat: open /nothere: No such file or directory` says why, where v7 had `cat: can't open /nothere`.
- **The name is v7's, and the thing is another.** This is the knock-off. It takes v7's meaning back, or it goes by a name of its own: the README's first rule.
- **It was weighed before.** [01](01-v7ification.md) and [v7/commands.md](v7/commands.md) say what stays, and why.

## The first visit (2026-12-28)

It came from a page of the user's, which also asked for this test.

The servers: 45, and each answered three times within 3.1 seconds. None is codeberg.org. Those with no mirror of their makers' own are git.suckless.org (6 packages), gitlab.freedesktop.org (7), and savannah (bash). One thing went against recipe(5): musl, which is in every static program, `sh`, `doas` and `login` too, came from `github.com/kraj/musl`, a stranger's, "as git.musl-libc.org is slow". It isn't: 3.7 seconds. The release that we have was musl's own, commit for commit and file for file, and the next one comes from its makers.

The pages: the README's numbers held, of v7 and of ours, but for the lines of `rc`. Two sentences were true only for who knew, and one cell of its tables spoke of what people use, where the column says what an installer leaves. 32 comments in recipes and scripts repeated what a page says already.

The real thing, in 41 commands:

| Command | v7 | Here |
|---|---|---|
| `who` | `root     console Dec 31 19:31` | had the date as `2026-12-28 10:33`: v7's now |
| `file` | `/etc/rc: ascii text`, `pure executable`, `c program text` | `text/plain`, `application/x-executable`: made for our scripts, and no longer v7's `file`. In TODO, for the user |
| `ls -l` | the owner, or with `-g` the group | both, as POSIX has it since: stays |
| `ps` | `PID TTY TIME CMD`, with the arguments in CMD | the name alone; `-f` has the rest: stays |
| `size` | `3392+340+1572 = 5304b = 012270b` | binutils' table: stays |
| `time` | `real        1.0`, on lines of its own | `real 1.000000`, but `ksh` has its own, which is what you see: stays |
| errors | `cat: can't open /nothere` | with the reason: stays |
| `cal` | `S  M Tu  W Th  F  S` | the whole month in the same places: weighed in 01 |

v7's crontab, which the user asked about, has three jobs. `calendar -`, once a night, is ours too, each ten minutes, as a laptop is off at night. `atrun`, each five, is for `at`, which nobody has asked for. And `dmesg - >>/usr/adm/messages`, each ten, kept what the kernel says of its hardware: ours keeps no log, at the user's word, and the bar shows an error of the disk. Its form is ours too, lists of minutes and all.
