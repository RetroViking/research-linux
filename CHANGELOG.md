# Changelog

How Research Linux has grown: what was there before, what is there now, and why that is better. An
entry is here if it changed how we work, or if it showed what the project wants. `git log` has all
the rest.

There are seven parts, with the numbers of the [tests](tests/README.md). In each part, what changed
the most comes first. Read this before you propose something: a good proposal looks like one of
these. When you have made such a change, add it: what was there before, what is there now, and why
that is better, in three or four lines.

## What growth looks like

Nearly every entry has one of these forms:

1. **The work goes to the one part that can do it for all.** Each program opened a link in its own
   way, or not at all. Now the terminal does it, for all of them.
2. **A small part takes the place of a large one.** What was there only for the large one goes too:
   its libraries, its wrapper, its settings.
3. **Nobody has to remember a step any more.** The next ordinary run does it, or the computer finds
   the answer by itself.
4. **A rule takes the place of a list.** The list had to be right, and somebody had to keep it so.
5. **What has a name of v7's does what v7's did.**

A mended fault is no growth, unless it brought a new way to find faults.

## 01: nearer to v7

- **A person can read how the computer starts** (2026-12-13 to 30). On Arch, systemd did it. Now
  `/etc/init` runs `/etc/rc`, which has 53 lines, and then a login on each terminal that `/etc/ttys`
  names. `init` itself is ours, and has 153 lines.
- **The manual says what v7's said** (2026-12-28 and 29). The pages of the core commands were
  suckless's, lists of options: that of `rm` did not name `-i`, and 74 references led to no page.
  Now they are v7's text, with what ours add, and each sentence was tried here first. So we saw that
  `rev` reversed nothing. `nroff` prints them, in 14,800 lines of C, where mandoc had 45,800.
- **Our commands are asked, and not only read** (2026-12-26). A command passed for right if its
  source looked right. Now it gets thousands of random questions, and so does v7's own, or GNU's. On
  the first day ours answered 880 of 6,000 wrongly, and some lost data.
- **Our own commands are files of `cmd`** (2026-12-30 to 2027-01-01), such as `cmd/mount.c`, as v7's were.
  `mount`, `login`, `ps`, `init` and 21 others came from suckless's `ubase`, whose people had stopped working
  on them, and we carried patches. Now they are ours, and so is `cron`, 125 lines after v7's, for 504. Whoever
  writes a command puts it there, with its page, and needs neither a directory nor a recipe.
- **Two scripts build the system, as in v7** (2026-12-28). There was one, of 866 lines, and nobody
  could read a part of it alone. Now `makeall` goes through the packages, and `cmake` makes one of
  them.
- **A script is its own source, as v7's were** (2027-01-01). v7's `cmake` knows only what is compiled, and
  `man` or `spell` had no second copy among the sources. Ours had, and what one changed in a script ran only
  after `makeall root`, 10 seconds that copied 250 files. Now `/bin` has a link to each, and what you save runs.
  So with our pages, as v7's had one place too: `man` shows what you have just written.
- **One writes a letter here, and sees it in type** (2027-01-01). Word on the web was the only way. Now one
  writes it in `vis`, by v7's macros: `troff -ms letter | proof` shows it, and `pdf` makes the file to send.
  `man -t ls` shows a page of the manual as it was printed, and `/usr/doc/run -t shell` v7's own papers, whose
  sources lie there again, and not the text that somebody had printed once.
- **One can learn C here, and look it up** (2027-01-01). The manual had commands alone. Now `learn C` has
  v7's 57 lessons, put into the C of today, and sections 2 and 3 have 88 pages, v7's text made true for our
  kernel and our library. The test types the very program that each lesson shows as right, and holds each page
  against the headers.
- **v7 itself says what v7 did** (2027-01-01). GNU's commands judged most of ours, also where v7 had it
  otherwise. Now v7 is asked in the forms that it alone has, all in one boot. On the first day `date`, `grep`,
  `uniq`, `wc` and four more were not as v7's.
- **What v7 had for people is back** (2026-12-25 to 2027-01-01). `learn` teaches by 429 lessons. `mail`
  writes to any address, as v7's did by telephone. `calendar` reminds you of dates, and `/usr/doc`
  has the papers. `fortune` takes a line of a file at random, and so `setbg` takes a picture with
  it, as a game does in the paper on Plan 9's shell. In `setbg` it took the place of four lines of
  `awk`.
- **A script needs no `#!`** (2026-12-26). `nice`, `time` and `xargs` could not start one without
  it. Now `execvp` gives such a file to `sh`, as v7's did: 20 lines in musl, the one place that they
  all use.

## 02: what others had found already

- **A right click opens what is under it, in every program** (2026-12-29). `st` had a key that
  listed the addresses on the screen, and each program with links had its own way. Now the terminal
  opens an address, a page such as ls(1), or a line of a file such as x.c:12, whatever program shows
  it. This is Plan 9's plumber, and oasis has one too. The first ash, from which our `sh` comes, had
  no history of commands for the same reason: Kenneth Almquist, its author, wanted that in the
  terminal driver, where every program would have it.
- **A new program is tried before it is installed** (2027-01-01). Our tests were there, and their page said "run it
  after each release", so somebody had to remember it, and in December four bad builds were in use for days. Alpine, Void
  and Chimera have a `check()` in each recipe. Now ours have it too: `makeall` asks it of each new build, and keeps the
  old one if the answer is wrong. The four of December, given to it again, were all refused.
- **Sound, headphones and messages, without a desktop** (2026-12-25 to 27). PipeWire, WirePlumber,
  BlueZ, `dunst` and the bus of D-Bus did it. Now OpenBSD's `sndiod` does, with `btd`, 1,700 lines
  after a program of FreeBSD's, and `notify-send`, 560. The two BSDs had shown that it needs no
  more.
- **Wi-Fi with WPA3** (2027-01-01). Some new routers and phones take nothing else, and every other system could join
  them. `wpa_supplicant` had a small crypto of its own, without the curves that this wants. Now it has LibreSSL's, which
  was here already, and the menu asks for the password as before.
- **One C library, musl** (2026-12-24 to 26). glibc stayed for a few programs that come already
  built. But Void Linux had a Firefox for musl, and the others went, or are built here now. The C
  library is one file of 0.6 MB, for all.
- **A library has one name** (2026-12-18). For each one, `/lib` had a file and two links with
  shorter versions of its name, 191 links in all. Now the linker takes the newest library by itself,
  as OpenBSD's does.
- **What is of one computer is in its `/etc`** (2026-12-27 to 30): the people, the disks, and now
  the drivers. v7 had a file of six lines for each machine, and Plan 9 has `/cfg`. So two computers
  can follow this repository.
- **You can see a program before you build it** (2026-12-29). The recipe came first, and the opinion
  after it. Now `try tmux` gets it from Alpine, with all that it needs, into a root of its own, and
  it goes when nobody has used it for a month.
- **What we build is a release** (2026-12-27). KISS tells Meson `--buildtype=release` 45 times, and
  we never had. With it, the graphics driver takes 15% less of the processor. 741 patches of others
  had not shown this, and their options, read beside ours, did in an hour.
- **A hole in a library is told, wherever the library is** (2026-12-31). Other systems have a package
  for each, and see it. Ours has 70 of them inside of others, as libwebp in libpng, and nobody could
  say which release was there. Now each build writes that down, and `makeall` names the hole.

## 03: easier

- **To install takes an hour and five answers** (2026-12-18 to 30). The first `install` built all
  from source, twice, in 12 to 18 hours. Now the packages come built, and only the kernel is made
  there. It finds the graphics card and the firmware by itself, where a stranger had to read about
  them, and remember a command.
- **One command brings an update, and one takes it back** (2026-12-13 to 27). `makeall` gets each
  new release, with our changes on it. A bad compiler took 44 minutes to undo, and `makeall -b`
  takes a second.
- **`setmail` asks three questions** (2026-12-30): your address, its password, your name. Then it
  tries them. Before, one read a page, and wrote a file by hand.
- **A song and a film go on where you left them, however you left** (2027-01-02). Only a closed window kept the place. A shutdown
  or a logout lost it, and where two songs had one, `mpv` took the first in the list: so Super+M played now this and now that, and
  the user could not say what was meant. Now the end of X and of the computer are as a closed window, and the last place counts.
- **The list of songs says what they are** (2027-01-02). It had the names of files, and a folder looked like a song. Now it has the
  title and the artist, read from each file as the player starts, and a sign before each folder, in the same list as before.
- **The tests learn from what the user finds** (2027-01-01). It was mended, and its test got one more question, about that thing
  alone, so the user had to find the next of its kind too. Now `tests/misses` has each by its kind, the rest of the kind is
  looked for at once, and a visit begins where the most were missed. On the first evening that showed four keys that did
  nothing without a word, 39 files that were kept the same by hand, and 230 pages.
- **"Do the next test" is all that one has to type** (2026-12-22). Each session began with a long
  explanation of what to look for. Now seven files say it, and this one says what came of it.
- **A key opens each menu** (2026-12-21 to 28): to join a network, connect headphones, mount a disk,
  choose a screen, or leave. Before, a key only turned Wi-Fi or Bluetooth on and off, and the rest
  was typed, with options to remember.
- **Nothing is compiled twice** (2026-12-19 to 27). `cc` keeps what it has made. The kernel takes 2
  minutes to build, from 40, and FFmpeg 9, from 54.
- **A command that fails here does not run** (2026-12-27). Claude typed GNU's options from habit,
  wrote itself a note, and typed them again the next day. Now a hook stops the command, and says
  what to type.
- **A trial never reaches your screen** (2026-12-31). Claude had started a hidden one by hand 181 times
  in a week, by some eight lines from memory. Trials had once hidden your terminal, played a book
  aloud, and put messages on your screen. Now `. tests/hidden` is one line. It gives a screen, a home
  and silence, and all of it goes as that shell ends.
- **A habit ends where its tool is given** (2026-12-31). A hook refused `sed -i` and its like 83 times in
  four days, and each day it was typed again. GNU's `sed` was on the disk all along, for builds. Now what
  Claude types itself has it, and scripts still get the system's.
- **A new computer gets nothing that was only tried** (2026-12-31). What was built went to GitHub at
  once, and from there to each new computer. Now it waits until git has its recipe. And `makeall -cmp`
  is the first step for a new program: it builds it, and installs and sends nothing.
- **The kernel knows where its root is** (2026-12-31), as v7's did. Only the firmware said it, by an
  entry that it can lose, and then nothing started without the ISO. Now it is built in, from the line
  of / in /etc/fstab, and a copy of the kernel lies where every firmware looks.
- **What is noted twice is mended** (2026-12-30). Claude had 96 notes, 43 of them the report of a
  day. Their list no longer fitted into a session, and what they warned of came back all the same:
  `makeall` was changed while it ran, 13 days after the first note against it. Now `makeall` allows
  it, `pgrep -f` no longer finds the shell that asks, and 20 notes, by subject, say only what no
  script can.
- **Claude hears what other makers answer, whenever we work** (2026-12-31). It looked only in test 07,
  when its turn came. Now a hook names each answer once, from the mailbox and from GitHub, by `tests/answers`.
- **A build gives way to what you do** (2027-01-01). A heavy page took Firefox 26 seconds beside a build, and takes 15
  now. `nice` alone did nothing, as the kernel shares the processor out by terminal: one line tells it so.
- **What is new comes to you** (2026-12-30). `cron` brings the letters each hour, and the bar shows
  an envelope. On Saturday a letter says what `makeall` would update, because nobody types `makeall`
  by habit.
- **A disk goes to /mnt, and nobody asks where** (2026-12-31). The menu asked each time, and never named
  /mnt, which is there for this. And a disk that was pulled out kept its directory until the next start.
  Now one choice mounts it, and a disk that is gone lets go by itself.

## 04: less

- **The terminal shows pictures by itself** (2026-12-12). ueberzugpp drew them over it. It brought
  125 MB of packages that nothing else needed, a wrapper to start it, and a script to clean up after
  it. Now `st` reads sixel, a standard of the 1980s, in 140 lines, far fewer than the patches that
  others had for it. The program was not the whole cost: what stood around it went with it.
- **One program shows films and pictures, and plays music** (2027-01-02). `nsxiv` and `cmus` did two of
  these, with lists, marks and keys of their own, in 61,195 lines of C, and the music keys reached `cmus`
  alone. `mpv` was here for films. Now a script of 343 lines shows its pictures as a grid, where one marks some,
  its own list has the songs, and `dwm` sends the music keys to the `mpv` that one looked at last. The user
  had asked for it, and heard a no at first, as Claude had counted somebody else's script, and not what would go.
- **We count the files that a person sees, and not megabytes** (2026-12-27 to 29). Three visits had
  counted megabytes, and passed by 28 small files that one could hold. In files, 9,100 became 2,000,
  and `ls /lib` is one screen.
- **One subject, one library** (2026-12-27 and 28). X had thirteen, and has one. So have letters,
  pictures, films and sound. What one program alone needs is inside that program, and is no package
  any more.
- **One small program for the phone** (2026-12-26). There were four packages, 118,763 lines. `mtpfs`
  has 1,200, because the kernel already has both halves of the work, the cable and the directory. It
  copies 28 MB to the phone in a second, where it was 4.
- **`films` shows films to the television** (2026-12-24). rclone did it, the largest program here,
  which held 68 MB of memory from each login on. It had come for cloud drives, which nobody had used
  for 11 months. `films` has 96 lines.
- **A network card is one line** (2026-12-31). Two scripts switched a card on by `ip`, 57,768 lines with
  15 pages, which had wanted seven repairs in three weeks. Now `ifconfig` does it, 111 lines of ours after
  Berkeley's of 1983, and it says which address the computer has.
- **Sound without ALSA's library** (2027-01-01). 130,414 lines stood between `sndiod` and the sound card, of which it
  called 49 functions. Twelve calls of the kernel's do all that they did, in a file of 337 lines, and not one sample
  of what the card plays is another.
- **Our own `xdo` types and clicks** (2027-01-02). `xdotool` has 7,277 lines, and wanted parts of two
  libraries more. Of its words our tests use thirteen, and the system one. `xdo` has those, in 227 lines, and did
  each of the 165 steps that test `dwm`, `dmenu` and `st` as `xdotool` had.
- **What had one user here is gone** (2026-12-20 to 27). Perl was 1,681 files, in the end for one
  script of the kernel, npm 1,650 for one command a week, and util-linux 122 MB of source for six
  commands. `jq`, `gh`, `rsync` and `scrot` had one job each. A program that was here already does
  each of these jobs.
- **What every desktop has, and nobody here used, is gone** (2026-12-24): OnlyOffice, GIMP and the
  system for printers. Word on the web shows a document as its author sees it, which was the only
  thing asked.
- **OpenBSD's `ksh` is the shell to type in** (2026-12-18), one file of 243 KB. zsh was 1.67 MB and
  1,045 files.
- **`/usr/lib` shows each program once** (2026-12-31). X had four directories there, and Firefox's GTK two
  more, with a variable of the login to say where. Now each has its own alone: `ls` shows 21 names, from 27.
- **A library is shared where somebody asks for it so, and nowhere else** (2026-12-31). Each was shared that
  had two users. But only Firefox, which comes built, and plugins ask for one as they run. So four more are
  archives, as all of v7's were, and 18 shared ones are left, of 22.
- **Claude Code comes and goes as any program** (2026-12-31). It had an updater of its own, which kept it in
  a hidden directory of the home. Now it is one file in /bin: `makeall claude` brings the next one, and
  `makeall -b claude` takes it back.
- **`pkg-config` is a script** (2026-12-29). Each library had a file that said where it is, and
  which version. Here the answer is always `/lib`, and the newest: so 72 files went, for one rule.
- **The kernel has what this computer has** (2026-12-16 to 27). Its settings were Arch's, made for
  all computers. 206 lines are left of 389, and it sets 4 MB of memory aside at each start, not 64.

## 05: one hand

- **Good style is written down** (2026-12-18 to 27). Each session of Claude's cleaned by ear, and
  each otherwise. Now [STYLE.md](STYLE.md) shows the good beside the bad, and says which of four
  manners a script keeps to. A hook reads each changed script before it is pushed.
- **What serves everybody is in `/bin`** (2027-01-01). Our scripts lay in each home, from a habit older than
  the system. So the volume keys and the cable of a screen, which are root's, ran `ch` and `menu` out of
  whoever's home it was, and a second person would have had copies that grow old. Now 15 of them are commands,
  each with its page, and what they lean on went along: the pictures to `notify-send`, which draws them, and
  the emoji to `/usr/pub`, beside v7's `ascii`. What is of use to some, as `dl`, is in `/usr/lib/useful`.
- **The idea is two paragraphs and 14 rules** (2026-12-27). It was an essay and eight principles,
  and nobody could keep them in mind. The [README](README.md#the-idea) has them.
- **What three recipes do by hand is a rule** (2026-12-30). Each of the 98 recipes was clean by
  itself. Read in one sitting, they said the same things again and again: an address was written
  twice, 52 times, and 58 libraries were built in three ways. Now a `*` in an address, `part` and
  `whole` say it.
- **A word of `stty` is other words of `stty`** (2026-12-31). `sane`, `raw` and 40 more were nine
  functions, and a column of flags that said which bits belong to each, in 858 lines. Now each is a
  line of text, such as `nl`, which is `-icrnl -onlcr`, and the program has 537. So a new one is a
  line, and one reads there what it does.
- **C and Python are read before they are pushed, as the shell is** (2026-12-31 and 2027-01-01). The
  hook saw scripts alone. Our C had 23 headers of which it used nothing, and our Python, 4,600 lines,
  had no rule at all, so that each session wrote its own. Now STYLE.md has one, and the hook names what
  a program can see in all three.
- **`makeall` is one road** (2026-12-27). It had 37 functions, and has 17. Each phase stands once,
  in its order. Written out so, it showed a fault that the names had hidden.
- **A comment is there to stop a hand, and for nothing else** (2026-12-22 to 28). 479 lines of them
  are left, of 789. How to use a script is in its page, where people look.

## 06: sound

- **A player is used before it is given** (2027-01-02). The new `mpv` had been read, timed and photographed. In
  its first hour the user saw each picture jump before the next one came, the wheel turn the volume up, and no
  key go down the list of songs. Now `tests/mpv` presses the keys, turns the wheel and drags, and counts how often
  the screen changes from one picture to the next: once. `makeall` asks it of each new release.
- **What only the graphics card shows is filmed** (2027-01-02). The hidden screen has no card, and there all was well.
  On the real one each picture opened as a small piece of itself, for a second, by a patch of ours, and the user saw
  it. Now `tests/film.c` runs a program there, in a window that nobody sees, and prints each change, and how much of the
  window it was: 6%, and only then the rest. `makeall` asks it of each new `mpv`.
- **Nothing that is open is cut off** (2027-01-02). At a logout or a shutdown all programs got their signal at once, and X with them.
  So Firefox was stopped as it wrote, and `vis` lost what was not saved. Now `dwm` asks each window to close, as Super+Q does, and
  waits until the programs have ended, and what asks back gets an answer. `vis` leaves name.hup, as v7's `ed` left ed.hup.
- **An update can stop at any moment** (2026-12-23 to 30). A power cut or a full disk could leave an
  empty program, or the old source under the name of the new release. Now the next run ends as one
  that nobody stopped, and a test proves it by some 300 cuts.
- **A command that fails in the middle is heard** (2027-01-01). `makeall` had been cut at each moment,
  and on full disks, but no single command in it had ever failed. Where `find` did, the list of a
  package's files was empty: the package was deleted, and `makeall` said that all was well. Now a test
  has one after the other fail, and each time `makeall` stops, or has done all.
- **The system starts in a window** (2026-12-23 and 27). A change to `init`, the kernel or X waited
  for the next restart, and in six days 21 sessions began with a look at one. Now `uml/ask` starts a
  copy in seconds, and `uml/vm` the whole computer in a minute, with X.
- **Nothing is deleted before its copy is on the disk** (2026-12-30). `mv`, `gzip` and `mail` said
  that all was done, and a power cut some seconds later lost both the file and its copy.
- **What fails says so** (since 2026-12-22). The worst faults had made no noise: for five days `mpv`
  heard no letter outside ASCII, and a script said "Done" and made no file. Now `makeall` names each
  program that no longer starts, a login whose X fails says why and leaves a shell, and `tests/vain`
  shows what a program looks for and does not find.
- **A disk says that it begins to fail** (2027-01-01). It counts its own faults, and nobody read them, but a test, now
  and then. `hdparm`, 7,765 lines, was here to keep its heads from parking. Now `disk`, 60 lines, does both as the
  disk comes, and what it finds stands above the login.
- **A library does not go without a word** (2027-01-01). `makeall` deleted one as soon as nothing was linked
  with it. That a program can also open one by its name, as it runs, was a note in test 04, to be remembered. So
  for four days the driver of the graphics card looked for a library that was gone, and `mpv` decoded films on
  the processor, and said nothing. Now `makeall` names each file that still has the name.
- **A start says if the graphics card is idle** (2027-01-01). Three times in December `mpv` or Firefox had lost it,
  each time in another way. A film plays all the same, on the processor, so nobody heard of it. Now `boot` asks for the
  card as each of the two does, in a fifth of a second, and names the one that does not get it.
- **A program stops at its first wrong access to memory** (2026-12-31). A test had to know the right
  answer, and what went well by chance passed all of them. `tests/checked` is a compiler that needs no
  answer, and nearly every test takes what it makes. In its first hour `find`, `awk` and `less` had a
  fault each that no question had shown: `less` could open a file at line 924.
- **We ask how long it takes, too** (2026-12-31). All our questions were short. `tests/compare/speed` gives
  each command four times as much, and names what needs sixteen times as long: `sed` took a minute for a
  line of 232 KB, and takes 11 ms now, because a string there knows its length. Then it names what takes
  three times as long as GNU's. `sort -n` took 4.8 seconds for 250,000 numbers, and takes 0.4: it compares
  their digits, as v7's did, which also ended wrong answers for long ones.

## 07: true to what it says

- **The README says what we want, and why** (2027-01-02). It gave the rules, and not where they come from. So
  Claude took "no library is there twice" for a matter of the disk, and found a letter that spoke against it.
  Now it begins with the two looks that began all, and a thing that is there twice is a symptom: one asks for
  the illness, and not for the price. The user had to say it.
- **A report to other makers is a letter, ready to go** (2026-12-31). 67 of them waited in a list, in
  our own words, and a quarter were out of date. Now each is seen on its makers' newest source, and
  written as they want it. And what we send is the very patch that we carry, so that ours goes by
  itself once they take it.
- **Each file has a meaning** (2026-12-22). hier(7) named the directories. Now it says of each file
  what it is for, and `makeall` holds the page against the disk. A file that nobody can explain
  goes.
- **The pages are held against the programs** (2026-12-28). `tests/pages` reads each option in the
  source, and each reference, and names what a page leaves out.
- **What runs as root comes from its makers** (2026-12-27 and 28). musl is in every program, and
  came from a stranger's copy, because the makers' server had once been slow. It is not.
- **Each thing that is left to do has one place** (2026-12-30). A list stood beside the tests. Each
  test added to it, and nobody emptied it. Now a thing waits in the file of the test that will do
  it. What to read is in [REFERENCES.md](REFERENCES.md), and what has grown is here.
