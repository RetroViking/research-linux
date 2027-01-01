# v7's directories, from inside

v7's hier(7) says what is in each directory. This says what forced it to be there, for test 01, and for whoever asks where a file goes. Each claim is from v7's archive, from the editions before it ([tuhs.org](https://www.tuhs.org/Archive/Distributions/Research/)), or from McIlroy, who was there ([A Research UNIX Reader](https://www.cs.dartmouth.edu/~doug/reader.pdf), 1987).

## Two disks

One fact explains most of the tree: the machine had two kinds of disk. "We have user files on an RP, the root on an RF fixed-head disk", say Thompson and Ritchie of their own (Setting Up UNIX, 6th Edition). The root was small and fast, and `/usr` was large and slow.

So `/usr` was not made because the system had no room. It was there first, and it is the disk of the *users*: in 1971 a person is, for `mail`, "the name of an entry in the directory /usr". The system went into it later, bit by bit:

| Edition | What changed |
|---|---|
| 1st, 1971 | There are `/bin`, `/etc` and `/usr`, beside `/dev` and `/tmp`. `/etc` is *et cetera*, all that is no command: `init` and `passwd`, but also the libraries (`/etc/liba.a`), the passes of the assembler and the compilers (`/etc/as2`, `/etc/f1`), `roff`'s table of suffixes, and a map of the keyboard (`cat /etc/kbd`) |
| 2nd, 1972 | The libraries go to `/usr/lib`, C's passes with them, and what people read to `/usr/pub` |
| 3rd, 1973 | "/bin overflowed the small (256K), fast fixed-head drive. Thus was /usr/bin born, and the idea of a search path reinstated" (McIlroy). C's passes and library come to `/lib` |
| 5th, 1974 | `as2` follows them, from `/etc`. The tapes of the 5th and 6th have an empty `/mnt`, and the 7th's has none |
| 7th, 1979 | `/usr/src`, `/usr/include`, `/usr/doc`, `/usr/spool`. The tape has every program in `/bin`, and tells the buyer to move most of them to `/usr/bin`, "leaving only the ones required for system maintenance (such as icheck, dcheck, cc, ed, restor, etc.) and the most heavily used" (Setting Up Unix) |

`/etc` is thus what was left once each other kind of thing had a place of its own: "essential data and dangerous maintenance utilities".

`mount` shows how it came to the second half of that (read 2027-01-01). In the 1st Edition it is a command like any other, in section I, and its page says under BUGS: "Should be usable only by the super-user". By the 3rd, of January 1973, it is `/etc/mount`, in section VIII, and the page adds: "Mounting file systems full of garbage can crash the system". So the danger was whoever typed it, and `/etc` was where no shell looked. Each shell looked into your own directory first, so that a file of yours called `mount` would have run in its place; but that was so for every command, and no page gives it as a reason.

Nor were the data only settings. Of the six files of data in v7's `/etc`, programs write three, and nobody edits them: `utmp`, who is logged in, `mtab`, what is mounted, and `ddate`, when `dump` last ran. Our `brightness` and `btkeys` are of that kind.

## Three questions place a file

1. **Must it be there when `/usr` is not?** Then it is on the root: what starts the system, and what mends it. To mend was also to compile, as the kernel has its devices compiled in, and `df` the names of the disks. So `cc` is on the root, and `/lib` is there for it, for `as` and for `ld`: their passes, `libc.a`, `crt0.o`.

   Each half is whole by itself. In the 5th and 6th Editions no program of `/bin` names a file of `/usr/lib` (57 and 63 read). Those that do are in `/usr/bin`, but for `cron`, which v7's `rc` starts last, once `/usr` is mounted. v7's tape hides this, as it has them all in `/bin`.
2. **Who opens it?**
   - a person, as a command: `/bin`, `/usr/bin`, the only directories in `PATH`
   - `init`, `rc` or the super-user: `/etc`, out of the way of everybody else
   - one program, by itself: `/lib`, `/usr/lib`. So `cron`'s `crontab` is there, as `diff`'s `diffh` and `units`' table are
   - a person, by its name: `/usr/pub`, `/usr/man`, `/usr/doc`
   - several programs, and people too: a directory of its own. `look` and `hangman` read `/usr/dict/words`, `spell` the lists beside it, and so can you, with `grep`
   - the compiler: `/usr/include`
3. **Does it grow with use?** Then it is on `/usr`: the homes, `/usr/spool`, `/usr/adm`, `/usr/tmp`. `utmp`, who is logged in now, is in `/etc`, and `wtmp`, who ever was, in `/usr/adm`. The root has to keep room for `/tmp`, where the editor and the compiler write.

## Place by place

What the questions don't make plain, or what is easily taken for something else.

- **/usr/bin, /usr/lib, /usr/tmp**: second halves, "to keep /bin/ small". The code shows it: `ld -lx` opens `/lib/libx.a`, or else the same name with `/usr` in front, and `PATH` is `:/bin:/usr/bin`. `/usr/lib` is the older half of its pair: `/lib` came a year after it, for `cc`.
- **/usr/bin/env**: not v7's, and nor is `#!`: both came about 1980, one with System III, to run a program in another environment, the other between the 7th Edition and the 8th. The kernel takes the path after `#!` as it is, so scripts borrowed `env` for its search in `PATH`, and had to write down one place for `env` itself.
- **/lib**: not what a library is today, code that programs need to run. v7's programs had theirs in them. It is what `cc` needs to make them.
- **/tmp**: "usually on a fast device". `sort` and `plot`, whose files are large, used `/usr/tmp`. `rc` emptied both.
- **/boot, /unix, /hptmunix and the like**: `/boot` is a program. The first block of the disk has room, in its 512 bytes, to load a small program and no more; `/boot` is that program, and loads the kernel that you name. The four kernels were for the tape alone: each has its disk (`hp`, `rp`) and its tape drive (`ht`, `tm`) compiled in, and the buyer renames his to `/unix`. A new one was tried with the old beside it, as `/ounix`.
- **/usr/sys, /usr/lib/uucp**: homes too. `passwd` gives them to `sys` and `uucp`, as it gives `/bin` to `bin`, who owns nearly every file, and in 1972 `/usr/adm` to `adm`. A role is a user.
- **/usr/src**: only what must be compiled. `man`, `calendar`, `spell`, `/etc/rc` and `units`' table have no copy there: the file in its place is its own source, and one edits that. Nobody asked for a change to be merged: the group `bin` can write 1,103 of its 1,121 files, Ritchie is in it, and the rule was "You touched it last; it's yours" (McIlroy).
- **/usr/include**: not only for new programs. 103 of the 115 commands that are one C file need it to be compiled again. Its `sys/` is a copy of the kernel's own headers, and two of the 28 had already drifted.
- **/usr/man, /usr/doc**: the two volumes of the manual. The first is to look things up, a page for each. The second is papers, to learn from. Before there was a manual, "one literally had to work beside the originators to learn" the system (McIlroy).
- **/usr/pub**: public, it seems. No program needs these files: the page of `ascii` gives `cat /usr/pub/ascii` as its synopsis, and `eqn` reads `eqnchar` when you name it.
- **/usr/games**: not in `PATH`, so one types `/usr/games/chess`. It has a `lib` of its own.
- **/usr/spool**: work that waits, for the printer (`lpd`), the hour (`at`), the telephone (`uucp`) or the reader (`mail`). Mail had moved each time: `mailbox` in the home (1st Edition), `.mail` (6th), and `/usr/spool/mail` in v7's `mail.c`, while v7's own hier(7) and login(1) say `/usr/mail`.
- **/usr/mdec**: programs for the bare machine, which run with no system: the boot blocks, one for each kind of disk, that `dd` copies to block 0. They are needed once in the life of a disk. What the letters stand for, nobody who was there has said. The editions say this much (read 2026-12-27):
  - The first `mdec` is the 3rd Edition's, in January 1973: `/sys/mdec/20.o`, a program for a second PDP-11, the 11/20 that drew on a display (20boot(VIII)). The boot blocks come with the 4th, in `/usr/mdec`.
  - On the tape of the 4th, of June 1974, it is a kit for a bare machine: `tboot` and `uboot` start it from a DECtape and from a disk, `dtf` formats a DECtape and `rkf` a disk pack, `mcopy` copies a magtape to a disk, `dldr` runs "DEC loaders", which read DEC's own paper tapes, and `list` names the others on the console.

  So of the [guesses](https://www.tuhs.org/pipermail/tuhs/2022-November/026724.html), the one that fits all of it is *MAINDEC*, DEC's name for its own programs that test a bare machine, which came on paper tapes, as `dldr` reads. Two who had such tapes think so (Horsfall, Chiappa). *Magtape and DECtape*, the other (Papenhoff's, and Stack Exchange's), is true of `mboot` and `tboot`, one for each, but not of the program for the 11/20, which the manual names before them, nor of what formats a disk.

## After v7: what the same people did next

v7 had no network, no windows and no disk that comes and goes, so "in v7's spirit" can be made to mean anything there. The next editions of the same laboratory are evidence: the 8th (1985) and the 10th (1989), `Dan_Cross_v8` and `Dan_Cross_v10` in the same archive.

| What v7 did not have | Their answer | Ours |
|---|---|---|
| Processes as files | `/proc`, in the 8th: `rc` mounts it | the same |
| A table of disks, a table of jobs | `/etc/fstab` and `/etc/crontab`, in the 8th | the same |
| Disks that mend themselves | In the 8th, `rc` runs `fsck -p`, and restarts when it answers 4. `/lost+found` | the same, with `e2fsck` |
| A network | Programs that set up each card and wait on it, in the background. `rc` starts them by their full names, as nobody types them: `/usr/ipc/mgrs/ipconfig`, in the 10th | `/etc/sdhcp` and `/etc/wpa_supplicant`, started by `/etc/hotplug` |
| Windows | They ran in the terminal, another computer. So their programs were loaded into it, and had a section of the manual, 9, with sections of its own | X is a program of this computer, so it is in `/bin`, and its pages in section 1 |
| The system's source with the rest | `/usr/sys` in the 8th, `/usr/src/sys` in the 10th | `/usr/src/sys` |
| What only the super-user should run | `chown`, `chgrp`, `su`, `login`, `renice` and `reboot` left `/bin` for `/etc`, and section 1 for 8 | `/bin`, as in v7: makefiles and people call them by their short names |
| `[` | `/bin/[`, in the 8th: Bourne's, at last | the same |

So the second of the three questions, who opens it, went on placing files when the first, the two disks, had begun to lose its reason. [commands.md](commands.md) has what their shell and commands got.

## What follows here

- There is one disk, so the first question is gone, and the second halves with it: one `/bin`, and no `/usr/tmp`. To bring them back would be the letter without its reason. Nor is there a place for programs that people share, as `/usr/public` was in 4.2BSD ("binaries of user programs - write permission to everyone"): there is one person.
- `/lib` and `/usr/lib` stay two by the second question alone: what the compiler, the linker and the loader take, and what one program keeps for itself.
- `/tmp` in memory is v7's, to the letter: small, fast, and empty after each start.
- `/usr/doc` and `/usr/spool` came on 2026-12-25, for the reasons that v7 had: a paper teaches where a page answers, and mail waits.
- `/usr/games` came back on 2026-12-26, with `fortune` alone, and `games` beside `cmd` in the source, as v7 had it. `setbg` runs it by its full name, as v7's `1` did.
- v7's tape had two file systems: one of binaries, "so UNIX will run", and one with "all of the source and documentation". Ours are the release named `packages`, and this repository.
- `/usr/src/root` has a second copy of what v7 kept once: `/etc/rc`, `man`, the pages. v7's `dump` saved a whole disk, and git saves a directory.
