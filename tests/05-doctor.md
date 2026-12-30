# 05: the doctor

Inspect the whole codebase for health, starting in order of priority with critical things like the etc folder and init system, that could brick the system, and moving down to other errors like: misconfigurations within the live system (mirrored in the git repo), silent errors that would never otherwise be spotted, because silent, things not working even though it looks as if they do so they never raise suspicion, awareness of things other people do right and are educated about but of which the system is oblivious to.

Some links for convenience; your search is not limited here, I'm just providing the links for convenience:

- <https://github.com/oasislinux/oasis>
- <https://git.2f30.org/morpheus/>
- <https://git.2f30.org/fs/>
- <https://codeberg.org/kiss-community>

## Stress the programs

Don't only read the programs: try to break them, on purpose. Put each one in a situation that real life could bring, chosen to trip it, and see whether it stops safely or does something disastrous: deletes or overwrites the wrong files, leaves half a file where a good one was, fills the disk, stops the boot, locks you out. Start with those that can do the most harm (makeall, install, rc, shutdown, hotplug, mountctl, safe, sendto). For example:

- the disk fills up, or the power goes, in the middle of an update or a move;
- the Wi-Fi drops halfway through a download, or the server sends an error page in place of the file;
- a USB disk is pulled out while something writes to it;
- the same program is started twice, or its key is held down;
- a name has blanks, quotes, a newline or a `-` at its start; a file is empty, or huge; a link points nowhere;
- a command fails and prints nothing, and its empty answer becomes part of a path that is then deleted.

Do it where nothing can be lost: on copies, with stand-ins (`compare/script`), on a small disk image that is easy to fill, in a namespace for rc and shutdown. Never do it on the real disk or home, and never fill this laptop's RAM, which freezes it for hours.

Begin with what asks by itself, two at a time, some five minutes in all: `compare/commands` (our core commands, and v7's or GNU's, the same 7,000 random questions), `compare/shells` (random scripts), `compare/cuts` (`makeall`, stopped at each moment, and on full disks), `vis` (random keys for the editor), and `uml/install`, if `install`, `init`, `rc` or the home changed. Then the tests of our own programs, all of them, if a library or a command under them changed: one that is itself broken says nothing of the program. The first found on its first day what no reading had: a program can be short, and in use for ten years, and still lose a line when nobody has asked it to move three. `pr`, `col`, `bc`, `dc`, `tar`, `less` and `newsraft` were asked by hand. `make` has been asked by nobody yet.

What breaks is mended at its cause, not with a guard for each case. A situation that can't happen here proves nothing.

How it was done the second time, and what to use again:

- `uml/ask` boots the system on copies of its disks, cuts its power and turns it off: for init, rc, shutdown, getty, login, cron, and for what a power cut leaves on a real ext4 and FAT. For the kernel itself, and X, there is QEMU: [README.md](README.md#our-system-booted-without-a-reboot).
- For a program that changes files in steps (makeall), cut it at every moment of a run, not at one, and ask of each: does the next run end as an uncut one does? Then the same with 40, 60, 80 KB of disk left. Each found what the other did not.
- For what may run twice, run it twice, 200 times.
- For a program that reads what it cannot trust (st, dwm, dmenu), a copy built with -fsanitize=undefined -fsanitize-trap=all, which needs no library, and with a malloc whose blocks end at an unmapped page. One of dwm must not start programs: the keys pressed at random would reach poweroff.
- Break the test first. Half of the second visit's tests said nothing was wrong because they did nothing: an empty variable, an option sbase lacks, a check that could not fail.

## Read TODO.txt for harm

TODO.txt looks harmless, as nothing runs it. But whoever reads it does what it says, so read each item as you would a script: followed to the letter, what does it break, and what does it cost? The usual harm is wasted time, of three kinds. The examples are from the list of 2026-12-25:

- It waits, though nothing makes it wait. "When", "the next time", (night): for what, and can't that be had today? A job of cron can be run by hand, one package built without the rest, and `uml/ask` boots the system at any hour. One item waited for the battery to run down by itself, to see the laptop turn itself off below 5%. With the charger out and a higher number in the crontab, that takes two minutes.
- Its check takes hours, where a small one would say the same. What exactly is still in doubt, and what is the least that shows it? To prove a new `yacc`, the kernel was to be built again, 40 minutes. But our kernel makes one parser (`find ../sys/obj -name '*.tab.c'`), and that one had been compared already.
- It is no longer true. What it names has gone, the release that it waits for is out, or it was decided otherwise since. Look up each path, version, number and date. One item still watched for a fault that `aria2c` caused in `yt-dlp`, eight days after `aria2` had gone.

Do at once what can be done at once, mend what is wrong, and delete what serves nothing. An item that stays says what it waits for, and why nothing sooner will do. Look for harm of other kinds too: a command that would delete something else today, or a key that lies on the disk for as long as its item waits.

## What found the most, the first time (2026-12-22)

- Arch's packages count on each other: its kernel config turns off what systemd turns on at boot (SysRq). For each setting taken from Arch, who finished the job there?
- Run every script and helper on made-up input, with stand-ins for dmenu, xclip and the like: st's URL picker called a command and two options of grep's that sbase hasn't, and only exited.
- Read each program's exit codes and what its caller does with them (e2fsck's 2).
- A fix that seems obvious is tried too: rclone's --addr 0.0.0.0 still answered over IPv6.

## What found the most, the second time (2026-12-23)

- An empty answer that is still a valid word: `git branch -f upstream $new` with nothing in $new means HEAD, so the old source passed for the new release.
- What one run remembers and the next cannot know: that a library changed its name, so what links it must be built again. What must outlive the run is a file.
- A step noted before it was done: the version, written before the source had moved, and before the files were on the disk. What says "done" comes last, after a sync.
- A list of what to keep, where what is not on it is deleted (watchlater): the list must be of what to delete.
- Errors that nobody can see: an exit status not looked at, a message sent to /dev/null (rc's e2fsck).
- A program that looks for its libraries in the directory it was built in works until the next build, which breaks it halfway: eleven of binutils' did, the assembler too (found by test 03, 2026-12-24). This names them, and should name none:

  ```
  find /bin /etc /lib /usr/lib -type f | xargs readelf -d 2>/dev/null | grep 'R.*PATH.*/usr/src'
  ```

## What found the most, the third time (2026-12-26)

- What was made to work on Arch, and asks a program for what its build here has not: `mpv`'s ENCODE gave `ffmpeg` the options of x264, which was never here, and said Done each time. For each script of the user's, does the program know each option, today?
- A message that says success, whatever the answer was (Done, Joining): put a failure in its way, and read what it says.
- A program in a `while read` loop that reads the same stdin (`ffmpeg`): try it with large files, as small ones are done before it looks.
- What goes on after a mistake of the user's: a Wi-Fi password mistyped once was kept, and never asked for again. Two answers in a row, the first wrong.
- The way back, cut short: `-b`, `-r`, and a second run of `install` had each been tried whole. The last resort deserves the hardest test.
- What takes away before it gives: `rm` and then `mv` left a moment without `/bin/sh`.
- A judge that is not a program: the kernel's own `/proc` for `ps`, Python for `tar`, the file that should come out for `diff` and `patch`.
- A field that a parser could not read keeps what was there before (`ps`): give each program two records, the first good, the second odd.

It is sound, as tried, so look elsewhere first: `btd` (18 million turns of headphones that lie), `sdhcp`, `mail`, `mtpfs`, `file` (240,000 files), `notify-send`, `tar`, `mountctl` with odd names and a disk pulled out; and, of the visits before, rc, init, getty, login and shutdown (24 power cuts, full disks, a missing home, a broken one, 30 poweroffs), a USB disk pulled out, passwd with a full /tmp, vis and strip on a full disk, st (2,000 files of garbage), dwm (110,000 hostile acts), dmenu.

## What found the most, the fourth time (2026-12-29)

- What a program asks for in vain (`vain`): a library or a list that went with others, on an earlier visit, leaves one line that nobody reads. X had lost the `Compose` of the C locale, and `mpv` every letter outside ASCII.
- A new release of what was sound: `awk`'s of November loses statements, and says nothing. So what asks at random stays, for each release to answer.
- The road that a person takes, and not the one beside it: Firefox knew which program opens a film, but a click on a finished download asked something else. Its own code answers, by Marionette, with `MOZ_REMOTE_ALLOW_SYSTEM_ACCESS=1`: `ChromeUtils.importESModule`, and then what the button calls.
- A home as a new user has it. `~/local/var` had been made by hand here, once, and nobody made it elsewhere. A test that makes itself what the system should make hides that it does not (`uml/vm` made `~/pictures`).
- A disk with 0, 12, 24 KB left, at each step: what says "all is there" must be written last, and whole, and "nothing found" is not "no room to write" (`grep`'s 1 and 2).
- The day after names change: `uml/install` still called `bsdtar`. Look for an old name in the tests too, and in what Python hands to the shell.
- An answer that is not looked at, once more: `transmission-remote` ends with 0 when it refuses, so `transadd` said that it had added nothing.
- Random keys want patience: an Escape is an Alt for 50 ms after it is read, not after it is typed; a program waits only if the kernel says that it sleeps; and what hangs outlives the test that is stopped, and slows the next ones until they fail too.

Sound too, as tried: `less` (1,000 sessions, odd files), `newsraft` (290 sets of damaged feeds), Firefox's films, sounds, letters, printing to a file, messages and clipboard, the screen that stays lit while a film plays, a clock that is sixteen years late (`cron`, `e2fsck`), the player's cuts, the pictures of the screen, and the release, which holds what is installed.

## What found the most, the fifth time (2026-12-30)

- Who deletes a thing once it is written elsewhere, and does not wait for the disk: `mv` between two disks, `gzip`, `mail` as it saves or deletes a letter, and `post`, which told the server that a letter was here. ext4 has a deletion on the disk after 5 seconds, and what was written after 30, so a cut between the two loses both. Each had passed every test that cut the power in the middle, as this is just after the end. It takes 20 seconds to ask, and 8 lies between 5 and 30:

  ```
  cd uml; ./ask 'doas mkdir -m 777 /d; echo a >f; sync; mv f /d; sleep 8' cut 'cat /d/f'
  ```
  A disk that is pulled out does the same, 9 times of 10. `/dev/sda` comes back with what it had by `echo "- - -" >/sys/class/scsi_host/host0/scan`.
- An error that is told only as a file is closed: a full phone does so, as each file system by FUSE can. `cp` did not look, and `mv` then deleted the original.
- The same work, begun by cron and by you: the envelope in the bar came with the first letter, and whoever opened `mail` then had the others twice. Ask it of a server that is slow, as a quick one hides it.
- A program that has just come, with v7's own for the judge: `nroff` answered 40 random pages, and 5 showed that it did not hyphenate. Then pages damaged at random: a word of 500 letters killed it.
- A test that fails when it is called as its page says (`ksh/`): call each one so, now and then.

Sound too, as tried: `nroff` (1,000 pages, against v7's), `install` whole, with its new home, `try`, the X programs and those of the terminal after the bloat tour (`vain`), the phone (248 cases).

Two more from 02, the same day, each a way to ask:

- Start the kernel fifty times, and not once. With two SATA disks, `sda` was the second one in 2 of 32 starts, and the root was not found. One start of a new kernel shows nothing of that kind, nor does one computer with one disk. In QEMU without its firmware a start takes 8 seconds, and four of them go side by side: a root that `mke2fs` makes, of `sh`, `dd` and `halt`, whose `init` writes a word to the other disk.
- Ask what no test has asked. `compare/commands` had 102 of the 295 options that sbase and ubase take, and `tail -m` printed everything. It has that one now. The others were asked 157 questions by hand, against GNU's where it was there, and answered well.
- What a static program looks for in itself. `ip` had known no kind of link, as `vlan`, since it is static: it asks `dlopen` for them, which musl refuses there, and it said "Garbage". `vain` cannot see it, as no file is asked for. But each such program has musl's words in it, `Dynamic loading not supported`: of 260 only `ip`, `ld`, for plugins that are off, and `htop`, for systemd's library. `grep -la` finds them; without the `a` it skips programs, and says nothing, so try the search first on a program that you made so.

## Weighed then, and left as they are

Raise one again only if its reason no longer holds:

- The CPU's mitigations are off at my word (1b18ee8e).
- fs.protected_symlinks, hardlinks, fifos and regular, which systemd and Alpine turn on, guard one user from another: there is one, who is root by doas without a password.
- No random seed is kept from one boot to the next: the kernel has the CPU's own generator, and waits for none.
- The kernel's log misses regulatory.db: without it, Wi-Fi follows the rules that hold everywhere, which this card, 2.4 GHz only, loses nothing by.
- rc doesn't check /boot, a vfat, which only makeall sys writes, and which holds the old kernel too.
- The log of X names fbdev and vesa as missing: it tries them after modesetting, which draws.
- When the RAM fills, the kernel doesn't stop the biggest program (/sys/kernel/mm/lru_gen/min_ttl_ms, 0): that would be a long build. What prevents the freeze is building with care, one at a time.
- Nothing here copies your home elsewhere: I back up what I care about myself.
- cp leaves half a file on a full disk, as v7's, GNU's and the BSDs' do, for the target may be a device, or have been there before. mv and safe do not.
- A disk that fills in the middle of git's own checkout leaves a src that makeall asks you to undo: it cannot tell git's half work from yours.
- st puts the cursor on the wrong line after ESC[2147483647B, and nothing worse: upstream's sum overflows, and is then kept on the screen.
- At the critical temperature, 127 degrees here, the kernel runs `/sbin/poweroff`, which is not here, and so writes the disks and cuts the power at once: at that heat, the better way.
- `less` 710 reads two places past a table where a file is empty: its makers have mended it for the next release.
- `vis` draws the whole screen for each of a thousand cursors, and hears no signal meanwhile. The report of its other faults says so.
- `awk` takes `[[:alpha:]]` for ASCII's letters alone, and refuses a `^` in the middle of an expression, as its authors have it.
- `cp` says that it is done before the disk has the copy, as v7's and all others do: it deletes nothing. Before you pull out a disk, `mountctl` lets go of it.
- `passwd` writes in place, and waits for no disk: its hashes are all of one length, so after a cut the old password is there.
- `nroff` dies of a macro's argument of some thousand letters, and reads past its table where `.tl` has more than four quotes.
