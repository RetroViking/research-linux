# 06: the doctor

Inspect the whole codebase for health, starting in order of priority with critical things like the etc folder and init system, that could brick the system, and moving down to other errors like: misconfigurations within the live system (mirrored in the git repo), silent errors that would never otherwise be spotted, because silent, things not working even though it looks as if they do so they never raise suspicion, awareness of things other people do right and are educated about but of which the system is oblivious to.

[REFERENCES.md](../REFERENCES.md) names what other people have made, "The other small systems" first: how do they do what is sick here?

## Waits

- *First*, at each visit: ask the user what has seemed odd since the last one, and also what they were not sure of. On 2027-01-01 they had seen four faults in `mpv` that no test knew, one for a week, and had thought that they were imagining it.

## Stress the programs

Don't only read the programs: try to break them, on purpose. Put each one in a situation that real life could bring, chosen to trip it, and see whether it stops safely or does something disastrous: deletes or overwrites the wrong files, leaves half a file where a good one was, fills the disk, stops the boot, locks you out. Start with those that can do the most harm (makeall, install, rc, shutdown, hotplug, `menu mount`, safe, sendto). For example:

- the disk fills up, or the power goes, in the middle of an update or a move;
- the Wi-Fi drops halfway through a download, or the server sends an error page in place of the file;
- a USB disk is pulled out while something writes to it;
- the same program is started twice, or its key is held down;
- a name has blanks, quotes, a newline or a `-` at its start; a file is empty, or huge; a link points nowhere;
- a command fails and prints nothing, and its empty answer becomes part of a path that is then deleted.

Do it where nothing can be lost: on copies, with stand-ins (`compare/script`), on a small disk image that is easy to fill, in a namespace for rc and shutdown. Never do it on the real disk or home, and never fill this laptop's RAM, which freezes it for hours.

Begin with what asks by itself, two at a time, some five minutes in all: `compare/commands` (our core commands, and v7's or GNU's, the same 7,900 random questions), `compare/shells` (random scripts), `compare/cuts` (`makeall`, stopped at each moment, and on full disks), `SECS=30 SEED=2 alive vis less ksh lf htop newsraft` (random keys for what lives in the terminal), and `uml/install`, if `install`, `init`, `rc` or the home changed. The first found on its first day what no reading had: a program can be short, and in use for ten years, and still lose a line when nobody has asked it to move three. `pr`, `col`, `bc`, `dc` and `tar` were asked by hand. `make` has been asked by nobody yet.

What breaks is mended at its cause, not with a guard for each case. A situation that can't happen here proves nothing. And a fault that no test had seen shows that a test lacks a question: add it there, and see it fail on the old program. So did Johnson and Ritchie with their compiler: if a bug was mended, and none of the saved programs showed a difference, "the testing process is incomplete".

What to use:

- `uml/ask` boots the system on copies of its disks, cuts its power and turns it off: for init, rc, shutdown, getty, login, cron, and for what a power cut leaves on a real ext4 and FAT. For the kernel itself, and X, there is QEMU: [README.md](README.md#our-system-booted-without-a-reboot).
- For a program that changes files in steps (makeall), cut it at every moment of a run, not at one, and ask of each: does the next run end as an uncut one does? Then the same with 40, 60, 80 KB of disk left. Each found what the other did not.
- **Have one command after the other fail**, once in each run, by a stand-in of its name that does nothing and ends with 2: each run must say so, or have done all the same. In a pipe, `set -e` hears only the last, so an empty list passed for a whole one, and `makeall` deleted a package and said that all was well (2027-01-01). `compare/cuts` does it for `makeall`. In another script, look by eye for what is made by a pipe or backquotes, and then decides what is deleted: so `pypi`, without a network, took each program for one that has no command.
- For what may run twice, run it twice, 200 times.
- For a program that reads what it cannot trust (st, dwm, dmenu), a copy built with -fsanitize=undefined -fsanitize-trap=all, which needs no library, and with a malloc whose blocks end at an unmapped page. One of dwm must not start programs: the keys pressed at random would reach poweroff.
- Break the test first. Half of the tests of one visit said that nothing was wrong because they did nothing: an empty variable, an option sbase lacks, a check that could not fail.

## How fast, and how much memory

GNU's commands are two to five times the size of ours, though ours have their library in them, and some of that buys speed: a case of its own for what is asked most. On short input nobody sees the difference. So give a command a text of 80 KB, and one four times as long, as one line and as many: what needs sixteen times as long grows with the square. And give it 2 MB, and GNU's, which `compare/commands` leaves in `compare/gnu`. All 126 such questions were asked on 2026-12-31. A program did it, and is in git: `git show f2cb154c:tests/compare/speed`.

Of each slow one ask three things. Who waits for it? How long is the cure? And does the cure leave the program short enough to hold in mind? It is most often a few lines, as the five of 2026-12-31 were: ASCII read in one step (`tr`, `wc`), a buffer that doubles (`tail`), a pattern without a special character that needs no regex (`grep`), digits compared as digits (`sort -n`), and a merge in the place of musl's `qsort`, which compares three times as often. The digits are v7's own way, and mended wrong answers too: two numbers of twenty digits had passed for equal. So look at v7's source first here as well. What costs more than it gives goes under "Weighed", below.

Each such patch takes sbase a step away from its makers. How far it may go, and what comes then, is in [quality of life](03-qualityoflife.md), "Weighed".

## Read what waits for harm

What waits in the seven files looks harmless, as nothing runs it. But whoever reads it does what it says, so read each item as you would a script: followed to the letter, what does it break, and what does it cost? This prints them all, and 07's list of devices is one too:

```
for f in 0*.md; do sed -n "/^## Waits/,/^## [^W]/s,^- ,$f: ,p" $f; done
```

The usual harm is wasted time, of three kinds. The examples are of 2026-12-25:

- It waits, though nothing makes it wait. "When", "the next time", "at night": for what, and can't that be had today? A job of cron can be run by hand, one package built without the rest, and `uml/ask` boots the system at any hour. One item waited for the battery to run down by itself, to see the laptop turn itself off below 5%. With the charger out and a higher number in the crontab, that takes two minutes.
- Its check takes hours, where a small one would say the same. What exactly is still in doubt, and what is the least that shows it? To prove a new `yacc`, the kernel was to be built again, 40 minutes. But our kernel makes one parser (`find ../sys/obj -name '*.tab.c' -print`), and that one had been compared already.
- It is no longer true. What it names has gone, the release that it waits for is out, or it was decided otherwise since. Look up each path, version, number and date. One item still watched for a fault that `aria2c` caused in `yt-dlp`, eight days after `aria2` had gone.

Do at once what can be done at once, mend what is wrong, and delete what serves nothing. An item that stays says what it waits for, and why nothing sooner will do. Look for harm of other kinds too: a command that would delete something else today, or a key that lies on the disk for as long as its item waits.

## Where to look

What was changed, and by whom:

- **What Arch did for us.** Its packages count on each other: its kernel config turns off what systemd turns on at boot (SysRq). For each setting taken from Arch, who finished the job there? And what was made to work there, and asks a program for what its build here has not: `mpv`'s ENCODE gave `ffmpeg` the options of x264, which was never here, and said Done each time.
- **What went with something else.** The kernel knows what a program asks for and does not get: X had lost the `Compose` of the C locale, and `mpv` every letter outside ASCII. Look for what has nothing in its place. `strace` is that of `try`, run out of its root, or it sees Alpine's files:

  ```
  try strace -V; d=~/local/var/cache/try/strace/usr
  LD_LIBRARY_PATH=$d/lib $d/bin/strace -E LD_LIBRARY_PATH -f -Z -e trace=file,connect -o /tmp/vain mpv a.mkv
  sed -nE 's/^[0-9]* *(\w+)\(.*"(.*)".* = -1 (E[A-Z]*).*/\3 \1 \2/p' /tmp/vain | sort | uniq -c | sort -rn
  ```
  What a static program looks for in itself it cannot see, as no file is asked for: `ip` had known no kind of link, as `vlan`, since it is static, as it asks `dlopen` for them, which musl refuses there. Each such program has musl's words in it, `Dynamic loading not supported`: of 260 only `ip`, `ld`, for plugins that are off, and `htop`, for systemd's library. `grep -la` finds them; without the `a` it skips programs, and says nothing.
- **What falls back to something worse** works, so nobody looks. Ask which road a program took, and not if it arrives. `i` in `mpv` shows `HW: vaapi` while the card decodes the film, and `boot` asks for the card as `mpv` and Firefox do.
- **What a part did beside its job**, and the one in its place does not. PipeWire folds six channels into two by what each of them is, and `sndiod` by their numbers: for a week the voices of a film with 5.1 came from the left alone, in `mpv` and in Firefox. Ask with an input whose answer you know: a tone in one channel, and what `sndiod` is given to play, by a second one with `-m mon` on a port where nothing hangs. And `mpv`, in the place of `cmus`, kept the screen lit for as long as a song played, and stopped for good at the first picture that lay among the songs (2027-01-02).
- **A new release of what was sound.** `awk`'s of November lost statements, and said nothing. So what asks at random stays, for each release to answer.
- **The day after names change**: `uml/install` still called `bsdtar`. Look for an old name in the tests too, and in what Python hands to the shell.
- **A program that looks for its libraries in the directory it was built in** works until the next build, which breaks it halfway: eleven of binutils' did, the assembler too. This names them, and should name none:

  ```
  find /bin /etc /lib /usr/lib -type f -print | xargs readelf -d 2>/dev/null | grep 'R.*PATH.*/usr/src'
  ```

What a program says, and what it hears:

- **An answer that is not looked at.** Read each program's exit codes, and what its caller does with them (`e2fsck`'s 2). `transmission-remote` ends with 0 when it refuses, so `transadd` said that it had added nothing. rc's `e2fsck` spoke to /dev/null.
- **A message that says success, whatever the answer was** (Done, Joining): put a failure in its way, and read what it says.
- **An empty answer that is still a valid word**: `git branch -f upstream $new` with nothing in `$new` means HEAD, so the old source passed for the new release. And "nothing found" is not "no room to write" (`grep`'s 1 and 2).
- **A program in a `while read` loop that reads the same stdin** (`ffmpeg`): try it with large files, as small ones are done before it looks.
- **A field that a parser could not read** keeps what was there before (`ps`): give each program two records, the first good, the second odd.
- **What goes on after a mistake of the user's**: a Wi-Fi password mistyped once was kept, and never asked for again. Two answers in a row, the first wrong.

- **A letter of several bytes**, in each question that has text. In `sh`, no pattern of a `case` matched what `${f##*/}` had left of a name with an accent, and `uniq -s` counted bytes. GNU's commands cannot judge that, but what should come out is a line of Python, or what `bash` says.
- **A letter that two programs do not measure alike.** `lf` counts the cells of the screen by its own table, and `st` by musl's. So a soft hyphen, an accent after its letter, an emoji with a skin tone and a U+FFFF that nobody saw each left a piece of the last file on the screen (2027-01-01). Show such a program a file with a line of each kind, and then an empty one: what is still there is the fault. `xterm`, by `try`, says which of the two is right: `printf 'a\u00adb\033[6n'` has a terminal answer where its cursor is.
- **A mend of ours that the makers have made in another way** stops nothing, and stays beside theirs: `Until`, in [README.md](README.md#what-the-updates-will-bring).

What is deleted, and when:

- **Who deletes a thing once it is written elsewhere, and does not wait for the disk.** ext4 has a deletion on the disk after 5 seconds, and what was written after 30, so a cut between the two loses both. Each program had passed every test that cut the power in the middle, as this is just after the end. It takes 20 seconds to ask, and 8 lies between 5 and 30:

  ```
  cd uml; ./ask 'doas mkdir -m 777 /d; echo a >f; sync; mv f /d; sleep 8' cut 'cat /d/f'
  ```
  A disk that is pulled out does the same, 9 times of 10. `/dev/sda` comes back with what it had by `echo "- - -" >/sys/class/scsi_host/host0/scan`.
- **An error that is told only as a file is closed**: a full phone does so, as each file system by FUSE can. `cp` did not look, and `mv` then deleted the original.
- **What takes away before it gives**: `rm` and then `mv` left a moment without `/bin/sh`.
- **A step noted before it was done.** What says "done" comes last, after a sync, and whole: try a disk with 0, 12, 24 KB left at each step. What must outlive the run is a file: that a library changed its name, so what links it must be built again.
- **A list of what to keep**, where what is not on it is deleted: the list must be of what to delete.
- **The way back, cut short**: `-b`, `-r`, and a second run of `install` had each been tried whole. The last resort deserves the hardest test.

And how a person meets it:

- **The road that a person takes**, and not the one beside it: Firefox knew which program opens a film, but a click on a finished download asked something else. Its own code answers, by Marionette, with `MOZ_REMOTE_ALLOW_SYSTEM_ACCESS=1`: `ChromeUtils.importESModule`, and then what the button calls.
- **A home as a new user has it.** `~/local/var` had been made by hand here, once, and nobody made it elsewhere. A test that makes itself what the system should make hides that it does not.
- **The same work, begun by cron and by you**: whoever opened `mail` as the letters came had them twice. Ask it of a server that is slow, as a quick one hides it.
- **Every script and helper on made-up input**, with stand-ins for dmenu, xclip and the like, and each option asked of the program that is here today.

How to ask:

- **Without knowing the answer**: a program that `checked` has made stops at the first wrong access to memory, so any input will do, and what goes well by chance shows ([README.md](README.md#a-judge-that-sees-memory)). Three faults in its first hour, 2026-12-31, and it led to two more. After a release of `awk` or sbase, `compare/commands` goes over a checked one too.
- **How long it takes**: the questions here were all short, and `sed` needed a minute for a line of 232 KB.
- **The same test with another seed.** `vis` had passed random keys at each build, always with the first one, and the sixth killed it. And `sh` passed `compare/shells` with one seed of 2027-01-01, and failed two of its scripts with the next.
- **A question that is too rare is none.** Once a fault is known, give the old program the test that should have seen it, and count: 3,000 scripts passed it still, though `case` and é were both in them. A kind of its own, for that, had it fail 8 of 1,500.
- **The disk's own count** of what went wrong, as the kernel hears of a bad sector only once something reads it. Reallocated, pending and uncorrectable sectors should be 0, and disk(8) says at each start if they are not. Where `hotplug` has told a disk not to park its heads, `Load_Cycle_Count` stands still:

  ```
  try smartctl,smartmontools -V; d=~/local/var/cache/try/smartctl,smartmontools/usr
  doas env LD_LIBRARY_PATH=$d/lib `find $d -name smartctl -type f` -H -A /dev/sda
  ```
- **A judge need not be a program**: the kernel's own `/proc` for `ps`, Python for `tar`, the file that should come out for `diff` and `patch`, and v7's own for a program that has just come: `nroff` answered 40 random pages, and 5 showed that it did not hyphenate.
- **Ask what no test has asked.** `compare/commands` had 102 of the 295 options that sbase and ubase take, and `tail -m` printed everything.
- **Start a kernel fifty times, and not once.** With two SATA disks, `sda` was the second one in 2 of 32 starts, and the root was not found. In QEMU without its firmware a start takes 8 seconds, and four of them go side by side: a root that `mke2fs` makes, of `sh`, `dd` and `halt`, whose `init` writes a word to the other disk.
- **Random keys want patience**: an Escape is an Alt for 50 ms after it is read, not after it is typed; a program waits only if the kernel says that it sleeps; and what hangs outlives the test that is stopped, and slows the next ones until they fail too.
- **A fix that seems obvious is tried too**: rclone's `--addr 0.0.0.0` still answered over IPv6.
- **Call each program here as its page says**, now and then: one failed so.

## Sound, as tried

So look elsewhere first:

- `btd` (18 million turns of headphones that lie), `sdhcp`, `mail`, `mtpfs`, `file` (240,000 files), `notify-send`, `tar`, `menu mount` with odd names and a disk pulled out;
- rc, init, getty, login and shutdown (24 power cuts, full disks, a missing home, a broken one, 30 poweroffs), a USB disk pulled out, passwd with a full /tmp, vis and strip on a full disk, st (2,000 files of garbage), dwm (110,000 hostile acts), dmenu;
- `less` (1,000 sessions, odd files), `newsraft` (290 sets of damaged feeds), Firefox's films, sounds, letters, printing to a file, messages and clipboard, the screen that stays lit while a film plays, a clock that is sixteen years late (`cron`, `e2fsck`), the player's cuts, the pictures of the screen, and the release, which holds what is installed;
- under the memory checker, on 2026-12-31: all of our own C (`ubase` with `init` as process 1, `sdhcp` and `hotplugd`, `mail`, `mtpfs`, `btd` with headphones that lie, `notify-send`, `file`, `st-sixel` on 400 pictures), sbase and OpenBSD's five (16,000 questions, and 27,000 runs of sbase's with any options), `dash`, `ksh`, `nroff`, and `st` with 120 sessions of garbage; Python, by its own 10,473 tests, and musl, by its makers';
- `nroff` (1,000 pages, against v7's), `install` whole, with its new home, `try`, the X programs and those of the terminal after the bloat tour (`vain`), the phone (248 cases);
- on 2027-01-01: `menu mount` and `unmount` on a real disk in `uml/ask`, pulled out too, the settings that `rc` and `hotplug` write (asked of the kernel), the names of libraries in 331 programs, Firefox's own question to the graphics card, `yt-dlp` with node, and `cut`, `tr`, `fold` and 14 others with letters of several bytes.

## Weighed, and left as they are

Raise one again only if its reason no longer holds:

- The CPU's mitigations are off at my word (1b18ee8e).
- fs.protected_symlinks, hardlinks, fifos and regular, which systemd and Alpine turn on, guard one user from another: there is one, who is root by doas without a password.
- No random seed is kept from one boot to the next: the kernel has the CPU's own generator, and waits for none.
- The kernel's log misses regulatory.db: without it, Wi-Fi follows the rules that hold everywhere, which this card, 2.4 GHz only, loses nothing by.
- rc doesn't check /boot, a vfat, which only makeall sys writes, and which holds the old kernel too.
- The log of X names fbdev and vesa as missing: it tries them after modesetting, which draws.
- When the RAM fills, the kernel doesn't stop the biggest program (/sys/kernel/mm/lru_gen/min_ttl_ms, 0): that would be a long build. What prevents the freeze is building with care, one at a time.
- Nothing here copies your home elsewhere: I back up what I care about myself.
- Where a package has a link for what was a directory, `makeall` puts the link inside of it. And where it has a directory for what was a link to one, its files go through the link, and take the place of what lies there (both tried in the sandbox of `compare/makeall`, 2027-01-01). No release has done either, and no recipe of ours makes a link to a directory but for `/usr/bin` and the kernel's headers.
- cp leaves half a file on a full disk, as v7's, GNU's and the BSDs' do, for the target may be a device, or have been there before. mv and safe do not.
- A disk that fills in the middle of git's own checkout leaves a src that makeall asks you to undo: it cannot tell git's half work from yours.
- st puts the cursor on the wrong line after ESC[2147483647B, and nothing worse: upstream's sum overflows, and is then kept on the screen.
- `st` shows no accent that comes after its letter, as in names from a Mac (`e` and U+0301), since a cell holds one character: of 23,143 names in the user's home, one had any (2027-01-01). To draw both would be some 30 lines more, at a guess.
- At the critical temperature, 127 degrees here, the kernel runs `/sbin/poweroff`, which is not here, and so writes the disks and cuts the power at once: at that heat, the better way.
- `vis` draws the whole screen for each of a thousand cursors, and hears no signal meanwhile. The report of its other faults says so.
- `awk` takes `[[:alpha:]]` for ASCII's letters alone, and refuses a `^` in the middle of an expression, as its authors have it.
- `cp` says that it is done before the disk has the copy, as v7's and all others do: it deletes nothing. Before you pull out a disk, `menu unmount` lets go of it.
- After an error of the disk, the next start checks all of it, and then starts once more. It says nothing meanwhile, but it takes 23 seconds here, for 866 GB (2027-01-01).
- `nroff` dies of a macro's argument of some thousand letters, and reads past its table where `.tl` has more than four quotes.
- What was still slow on 2026-12-31, 13 of 126 questions, for texts of 2 MB. `tr` and `wc` need 0.1 seconds, as they read letter by letter, and GNU's by the block. `grep -i`, and a pattern with a star, need as much, which is musl's regex, and `sed` half of it. `awk` splits all of a line before it prints one field: 0.4 seconds, for a line of 500,000. And `ls -l` reads /etc/passwd again for each file, 14 µs. Nobody here waits for any of them.

## When you're done

How long a start took, the kernel still knows: `doas /etc/dmesg | grep 'as init'` has the seconds until `init` began, 1.0 here, and field 22 of /proc/PID/stat when each program did, in hundredths. On 2027-01-01 the bar was there after 4.0 seconds, and the programs of a fresh session held 68 MB.
