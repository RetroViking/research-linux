# 06: quality of life

Your task: find where the system makes our lives (the user's, yours, a stranger's) harder than they need to be, and take that work away.

The goal: adding, removing, patching and updating a program, going back when an update is bad, and moving to another computer each take one command or a few lines, and stay done. We don't come back to something only because upstream moved. Where upstream does force our hand, as in the "manual intervention" posts of Arch's news, we know before it stops us, and the work is small.

There is no limit to how simple and easy something can be. Even when we think we're doing it the easy way, it's probably still wayward and complicated. So the goal above is not where to stop: if something already takes one command, ask why it needs that one. The same goes for what this test has made easier before.

Test 05 looks for what is broken. This one looks for what works, but only because one of us remembers it, watches it, waits for it or mends it again and again. Two examples of what it's for: the kernel took 45 minutes to build each week, until its objects were kept in sys/obj (dfbcb939); and "do the next test" replaced long explanations of what to check.

[CHANGELOG.md](../CHANGELOG.md), under 06, has what this has meant so far, and [REFERENCES.md](../REFERENCES.md) what moves without us, near its end.

## Waits

- *First*: **the first Firefox of the day** (2026-12-30). It takes 14 seconds to show a page, and 2.4 once its files are in memory: the arm of the disk is what is slow. X with a terminal takes 1.8, and 0.2 from memory. The disk is idle while one types the name and the password. One line more at the end of /etc/rc would read those files then, 456 MB in 9.5 seconds:

  ```
  cat /bin/X* /bin/dwm /bin/st /lib/*.so* /usr/lib/font/Noto* /usr/lib/firefox/*.so* /usr/lib/firefox/*.ja \
  	/usr/lib/firefox/browser/*.ja >/dev/null &
  ```
  Tried on a hidden screen, from a cold disk: with a login after 8 seconds Firefox took 4, and after 3 seconds 9. It runs once, and ends. v7 did the same for its compiler, by the sticky bit. Against it speaks the user's rule, that nothing needless starts by itself, and that a login within the first second takes 4 seconds, not 2, as the two share the disk. An SSD would do more than this, for every program and every build, without a line. Shall the line go in?
- *First*, as it goes with the next build of musl: **a name asked for with no network** (2026-12-30). With the Wi-Fi off, each program that looks up an address waits 5 seconds before it says so: `mail`, `git`, `curl`. The kernel answers at once that the question cannot leave, but musl does not look, and waits for a reply. Some five lines in its `res_msend.c` mend this for all of them. Tried on a copy: 5.01 seconds became 0.00, and with a network nothing changed. Against it: one more patch to carry, and for good, as its makers take nothing that an AI wrote ([REFERENCES.md](../REFERENCES.md), "To send a patch"), unless they mend it themselves, as a like case in 2022; and 9 minutes for musl; a static program has it only once it is built again. And whoever asks just as the Wi-Fi comes back gets a no at once, where today musl asks again after 2.5 seconds, and can get through. Shall it go in?

- *First*: **`cmake` and a package that is new** (2026-12-31, seen by a Claude that knew nothing of the system). It waits only for a session with room for `compare/makeall` and `compare/cuts`. Three faults: `./cmake cmd/x 'refs/heads/master <older commit>'`, the very form that `-n` prints, builds the newest and files it under the older one, where the commit alone does as told; `-cmp` of a package that was never installed ends in an error of `sort`, and deletes what it built, where it would be the best first step, as it installs and sends nothing; and a program that comes out dynamic though its recipe says `static=musl` is not named. And one question for the user: `up` sends a package to the public release before its recipe is committed, or has been tried, and `install` then puts it on every new computer. Shall it wait until git knows the recipe?

## How to look

1. Start from what really happened, not from what could. Read `git log` since this test's last line in `log`, what waits in the other files, above all in [07](07-cleanup.md) (what needs a device is something we have to remember), and bugreports.md. List each time that something was done by hand, was done twice, stopped a run, or was found by the user rather than by the system. For each: what would have made it unnecessary, or told us sooner? Causes shared by several come first. Most of all, read what the user typed: their messages to Claude since then (`~/.claude/projects/*/*.jsonl`), and the history of their shell. What they ask each time is a cost, and so is what they never do. Nearly each session had begun with `/effort` and its slider, as `max` holds for one alone. Then count what the system itself says again and again: `makeall` said 79 times in three days that a program must start again, mostly of files that had not changed.
2. Then do each job below as a stranger would, with only the README. Count the commands, the decisions, and the waits.
3. Then leave the list. It holds what we know already, and the best find is a cost so familiar that nobody sees it as one. What do we do every week? What do we wait for? What must we remember? What do we explain to each other again and again? What needs no thought at all on Arch, Alpine, KISS, oasis or OpenBSD, but does here?

A fix takes a step away. A script, an option or a page that one of us must remember to use adds one: make the next ordinary run (makeall, install, rc) do the work, or say what's wrong. Checks belong where something changes on its own, such as a release or a download, not against our own typos. And makeall has to stay small enough to hold in mind whole: a rare nuisance that takes 30 lines to prevent is better left, and written down here as left.

## Where the problem begins

Don't make a problem by solving one. Shared libraries were to save space. They brought a linker that runs each time a program starts, versions of libraries, then versions of the functions in them, and updates of one program that break another: a cure that needs cures. Plan 9 has none of it. Its makers "were able to solve problems where we thought they should be solved", says the paper that presents it. What many programs need there is one server, which each of them opens as a file: `/net/cs` looks up names, where Unix put a library in every program that asks for one. A robot that picks clothes up from the floor has to be bought, charged and mended. A wardrobe leaves nothing to pick up.

So ask of each fix, those of this test included:

1. Where does the problem begin? Mend it there, once, for all who would meet it.
2. What will the fix need? Somebody who remembers it, a version to follow, a check that it still works. If that is more than the problem costs, leave the problem, and write it down here as left.
3. Is the problem still there? Shared libraries saved space when disks were small. Today fewer libraries, and programs built small, save more. A fix whose problem has gone goes too.

An example. Four notes, in Claude's memory and in test 01, said how to get around `tr`, which could not take a NUL, and some thirty commands had met it. POSIX says that `tr` must, and five lines in it ended all of that. `touch -d` had a note too: it took UTC for local time. Neither was a habit to remember: both were bugs to mend.

## What Claude types twice

Claude knows GNU's tools best, and types their options here from habit. It also searched whole trees, resolved to search less, and began again in the next session. `slips` has each such form, and each such tree, and a hook refuses the command: [README.md](README.md#commands-that-fail-here) says how. From 2026-12-27 to 12-30 it refused 260 of 5,990 commands, most of all `sed -i`, and options of GNU's `grep` in scripts, and two of them wrongly.

1. Run `./reruns`. It reads all that Claude ran since this test's last line in `log`, and prints the failures and the slow searches that `slips` doesn't know, and the lines of `slips` that are no longer true. Then type one on purpose, `date +%N`, and see it refused: the hook reads what Claude Code sends it, and that can change without a word.
2. Read Claude's memory (`~/.claude/projects/*/memory`) for commands that did something else than expected, and for what it only says to beware of. A note stops nobody: that `makeall` must not be changed while it runs was noted on 2026-12-17 and again on the 27th, and it was done twice on the 30th. Since then `sh` reads all of it before it begins, by two braces.
3. Of each, ask where it begins. If v7 or POSIX has the form, our tool falls short: mend it. If not, it's a habit, and gets a line in `slips`. Then the note goes from memory, and so does one that is no longer true.
4. Read what the hook refused, too. A wrong refusal is its worst fault, as it teaches Claude to go around it. Mend the pattern, and give `recall` the commands of old transcripts again, each as the JSON that the hook gets.

`tidy` runs `reruns` on each turn of Claude's as it ends, so most of this is done before the test comes.

This is a robot too, and it picks up after Claude. Once two visits find hardly a slip, `slips`, `recall` and `reruns` go.

## Patching

For every patch in cmd, lib and sys: will the next release make us touch it again?

- Is it still needed? Upstream may have fixed the same thing in another way: then ours goes, and theirs stays. Or the recipe changed, and with it the patch's reason. Or an option, a variable or another program does it already.
- Will it still apply? Don't wait for the release to say so: `./patches` tries them all now, on each upstream's development branch, in half a minute. That a patch applies doesn't mean that it's right: read what upstream changed around it. A conflict there may be with the next major version alone (transmission's): the branch of the next release says more.
- Can it be made to last? In this order: send it upstream (bugreports.md), as a patch they take never conflicts again; do the same with fewer lines, away from lines that upstream often edits; or keep one change to a commit, so that a conflict stops one small thing.

  What a patch waits for goes into its own message, as libxkbcommon's did: "it goes with 1.14: git rebase --skip". `makeall` shows it where the patch stops a release, and nobody has to remember it.

  Where upstream corrects a fix that we have as a patch already, the correction goes into that patch, and is none of its own. What comes out has to be upstream's own text, or the first of the two stops the next release.

  Three examples. mesa's took a file out of a list where upstream then added another: it names its own files now, and leaves upstream's list alone. mupdf's changed the end of a function, where upstream then added lines: it's one block of its own now, which does the same as the library loads. And another of mesa's changed the same line in three grammars, where their next release has a fourth: a line of `sed` in the recipe changes it in all that there are.
- What does it cost? Counted on 2026-12-30, for each commit that upstream made in two years: does it touch a line of ours? 3 of 81 of sbase's do, 2 of 76 of newsraft's, none of 119 of vis's and of 25 of nsxiv's. So 52 patches to sbase cost a conflict or two a year, and it is no reason to have it for ours. With c the commit, `git merge-tree --merge-base=$c master $c^` fails where it does, and `upstream` in the place of `master` where the commit was changed since.

## Our own programs

We use other people's programs above all because they keep them working for us. One that we write, as nothing that exists fits, gives this up. So it has to be evergreen: designed to last for decades with close to no updates. suckless says of sinit that it "is considered complete and no further development is expected to happen", and its last release is of 2018. If ours needs us each time that something moves, it has lost its reason, and is one more thing to come back to.

What decides this is what it stands on, more than how well it is written:

- Made not to move: the kernel's system calls, sockets and ioctls, `/proc`, and the files of `/sys` that its source describes in `Documentation/ABI/stable`; C and POSIX; X's protocol; a published standard that many devices or programs speak already, such as an RFC or Bluetooth's profiles.
- Moves: the kernel's log and debugfs; what a program prints for the eye; a library that breaks its interface from one version to the next; a web page; a name that one driver gives.

Some jobs can't be finished, as what they follow never stands still: `yt-dlp` follows YouTube, and Firefox the web. Those stay other people's, however large.

So before one is written, and for each that we have (`btd`, `mtpfs`, `notify-send`, `clipkeep`, `unmute`, `mail`, `films`, `ubase`, and the scripts): what does it stand on, and which of it can change without asking us? Then read its `git log`. A mistake of ours mended, or a wish of the user's, is no fault. A change because something moved under it is: put it on firmer ground, or give the job back to a program that others maintain.

`ubase`'s 25 commands, ours since 2026-12-30, stand on system calls, ioctls, `/proc` and `/sys`. `init`, `sdhcp` and `hotplugd` joined it that evening, as their makers had stopped in 2018, 2019 and 2023, and so did `pgrep`, for which 44,000 lines had come. What their makers mend now comes by hand, if at all: test 02 reads the log of oasis's, and REFERENCES.md names suckless's too.

An example: `menu` and `status` asked the `state` of rfkill whether Bluetooth and Wi-Fi are on. The kernel calls that file stable, but its page there adds that there will likely be another attempt to remove it. The bar would then have said `BT off` for ever. They read `soft` now, which the same page prefers. So read the page, not only the name of its directory.

All were gone through on 2026-12-25. `btd`, `unmute`, `clipkeep` and `notify-send` stand on the kernel's sockets and ioctls and on X, which hold. Two points are less firm. `btd` speaks the protocol between sndiod and its library, which is sndio's own, though its version is the same since 2012: after a release of sndio, try the headphones. And `xinitrc` knows the sound card by the word Analog, which its driver writes. `transadd` and `wp` read web pages, and can break any day, but break only themselves. `mtpfs`, of 2026-12-26, stands on usbfs, on FUSE, which speaks to each program in the version that it asks for, and on MTP, with five requests of Android's own, the same since its 4.0, of 2011. `try` follows Alpine, which moves by itself: it is for trials alone, and `tests/try` says in a minute what has moved.

## Updating

- What stops a run, and needs us? Read the release notes of what `makeall -n` lists before building it, those of the big ones above all (gcc, musl, Python, mesa, git, the kernel), for what they'll remove or require. Arch's news says for free what broke for others: for each post since the last time, would we have been hit, and would we have known?
- What changes, or stops changing, without a word? That's worse than what stops: a release that never comes looks like no news. A recipe's `ref`, `url` and `ver` each assume something of upstream (how it names tags, the look of a page, a series of versions), so ask what makeall would say on the day that's no longer true.
  `./alpine` compares our versions with Alpine's. It was itself blind to thirteen packages, Node and Python among them, which Alpine has under other names. And `makeall` took a letter at the end of a version for a test release, so tmux's 3.8a would never have come.
  On 2026-12-25 each of the 138 upstreams that have a git was asked for its last commit: only xclip has gone on for years without a release, and every system has the same old one.
- What do the makers mend, and not release? musl's 1.2.6 is of March 2026, and by December its branch had 88 commits more. On 2026-12-25 a visit read their titles, and saw nothing: two security fixes were there, one of them the second half of a fix that we had. `makeall` says it by itself since 2026-12-30, from Alpine's list.
- What is followed by the commit, and still has to be? X was, for one feature, and a year of it had 1,397 commits: each `makeall` built X anew, and `makeall -n` never fell silent. Its first release with that feature had been out for two weeks when a visit asked, on 2026-12-30. `grep heads/ */*/build` names the rest: suckless's have few releases, bash's master is its release with its patches, and vis waits for the one after 0.9.
- What waits for ever? On 2026-12-25 a server that fell silent held up `makeall -n` for minutes, and would have held a run at night until the morning. It is given up after 30 seconds now. On 2026-12-27 two were silent. That counted as a failure, so the laptop would have stayed on all night, and none of your own changes to those programs could be built. Now the release that is here stays, and is built.
- What did the last visit break? On 2026-12-27 eleven packages, `dwm`, `st` and sbase among them, could not be built since `cc` had learnt to copy, some hours before: it was told where its store is by a variable, `OBJ`, that their makefiles have too, and its test had tried it without `make`. So after a change to `cc` or `makeall`, `makeall -cmp` builds one package of each kind: suckless's, one with `configure`, one of Meson's. It installs nothing, as v7's `makeall -cmp` did.
- What does a recipe spell out that upstream adds to? Tesseract's gave each kind of SIMD file its flags, and 5.5.6 brought a new kind, which stopped the build. It leaves AVX-512 out now, where the new ones come.
- What builds, but doesn't run? How would we know before the user does? Since 2026-12-25 `makeall` ends by asking musl's `ldd` about each program of `/bin` and `/etc`, so a library that lost a function shows at once. Not covered: what a program loads while it runs, as GTK's modules and the graphics drivers.

## Adding and removing

Add a small program we don't have, then remove it. Was anything needed that the README doesn't say? Does anything stay behind? Which lines do many recipes repeat, that makeall could know by itself?

Tried with `entr`, `tmux`, and `tzdata`, which stayed: three to ten lines, some seconds, and `-d` left nothing behind, and named the pages that still spoke of it. Auto mode refuses to install a program that Claude chose and that comes already built: try such a one in the small system of `compare/makeall`.

## Going back

Suppose that today's update of a program, of a library that half the system links, of the kernel, or of makeall itself is bad. How long until we work again, and with what, if that computer is the only one?

Since 2026-12-23, `makeall -b <name>` puts the version before back in a second, with static programs alone, and passes over the bad release until the next. Tried with `/lib` hidden, as after a bad `libc.so`, on the small system of `compare/makeall`; and for the kernel, in `uml/ask`, on a `/boot` of its kind, back and forth. Not covered: a bad musl, which is in the shell, `doas` and `mv` themselves, so that the ISO is the way back; and what `-b` can't see, a bad change of our own in a recipe, a patch or makeall, which is `git revert`'s. For a patch, this was only said until 2026-12-27, when it was tried: the next build wrote the old patch back, and built it. So try what a page says, this one too.

A bad login is worse than all of these, as it takes the place from which one would mend it. It happened twice in ten days, and the user, back at the prompt without a word, logged in as root. Since 2026-12-27 a login whose X ends at once says why, and leaves a shell; and `uml/vm` tries a login, a kernel or X in a minute, before the user meets it.

## What anyone would expect

We work from what the user does today: one laptop, one screen, Wi-Fi. That says what comes first, not what may be missing. A gap that makes the system look like an amateur's is a fault, even if nobody here has met it yet: the user has one screen now, but doesn't rule out a second.

So go through what people ordinarily do with a laptop: plug in a screen, a projector, a cable, a mouse or another keyboard, close the lid, travel to another time zone. For each, does it work, does it fail and say so, or does nothing happen? The last is the worst. Ask the same when one program takes another's place: what did the old one do for others, that we never used?

This is no licence for the edge cases that STYLE.md's checklist hunts. The measure is whether an ordinary person would meet it in the first year. What the user has turned down is no gap either. Propose what takes a few lines, and put the rest under "Known", below, with its cure: a gap that we know of and wrote down is a choice, and one that a stranger finds is not.

Gone through on 2026-12-25, by reading the kernel's options and our scripts. What has a star was not tried on a real one.

| What people do | Here |
|---|---|
| plug in a screen or a projector | the computer uses it alone; Super+F3 has the rest* |
| plug in a cable | the computer uses it, before Wi-Fi* |
| plug in a USB network card, or a phone as a modem | the computer uses it* |
| plug in a mouse or a keyboard | works* |
| join them by Bluetooth | not possible, and the menu and `man btd` say so |
| plug in headphones | the speakers go quiet* |
| plug in a USB headset | nothing happens: see "Known" |
| plug in a disk, a stick, a card, a phone | Super+Shift+Z mounts FAT, exFAT, NTFS, ext4, an ISO, a card with its lock on and Android, and says when it can't |
| open a file from someone | `mupdf` shows PDF, EPUB and Word's; that nothing opens the rest is said, since that day |
| read a page in another script | letters, since that day, but for Tibetan; they were boxes |
| watch Netflix | not possible, and the README says why |
| accept the terms of a hotel's Wi-Fi | Firefox asks by itself* |
| travel to another time zone | a link and `makeall tzdata`, in environ(5); its laws come with `makeall` |
| restart, or log out | Super+Shift+Q, which only turned off until that day |
| close the lid, lock the screen, print, use the camera | nothing happens, and the user wants it so |

## Other computers

The long-term target is portability: the system on another kind of computer, without a headache. Thompson wrote Unix in the assembly language of the PDP-7, and then again in that of the PDP-11. C ended this, though it was not made for it: in 1977 the whole system moved to a computer of another make in some six months, and of the 7,000 lines of the kernel proper about 350 had to differ (Johnson and Ritchie). That work went into v7, "the first portable edition" (McIlroy). REFERENCES.md has both papers. The first says where to look: what was thought to be portable moved without trouble, and most of the faults were in the 800 lines of the kernel that were written anew for the machine. Here these are what `install` and `fit` make for each computer. Each v7 was still made for its machine, as ours is, but all of them from one source, and that is what we lack.

Two systems show how:

- v7 names the devices of a machine in one place. Each kind of machine is a file of six to nine lines in `usr/sys/conf`, such as `hptmconf`: its disk, its swap, its tape. `mkconf` makes the kernel's tables from it, and `make allsystems` makes six kernels from one source.
- Arch hardly names them at all. archinstall finds the maker of the CPU and the firmware of the sound card, and asks for the graphics driver (`archinstall/lib/hardware.py`). The kernel finds the rest at each boot: it has nearly all drivers, as modules, and udev loads those that the devices ask for. Ours has the drivers of one computer, so `sys/fit` looks for them once, as `install` runs.

So of each thing that another computer would have otherwise, ask where it is written. What the system finds is written nowhere: `hotplug` finds the network cards, and mesa's recipe could find its driver, as mesa's source lists the cards of each (`include/pci_ids`). What `install` has to ask belongs in a small file of that computer's own, as in v7. What it assumes sat in six files that all computers share, and since 2026-12-30 in none: the people, the disks and the drivers are in the `/etc` of each.

Today the system fits one laptop, and `install` fits it to others only in part. archinstall is the measure: go through what it asks, one menu at a time, as test 01 goes through hier(7). For each, does `install` ask it, find it by itself, take this laptop's answer without saying so, or leave the user to discover it? To find is better than to ask, and to ask better than to assume. Not every menu is worth having (LVM, a choice of bootloaders), so say which aren't, and why. Think of real cases: a desktop with an AMD card and a cable instead of Wi-Fi, a new Intel laptop, a disk shared with Windows, a virtual machine for someone who only wants a look. And of what comes after the install: a device bought next year, or a second computer that follows the same repo.

What archinstall asks, gone through on 2026-12-23:

| It asks | `install` |
|---|---|
| root's password, a user | asks |
| disk | asks, but takes all of it: no room beside Windows, no `/home` of its own |
| firmware | finds what the ISO loaded; not Intel's sound firmware (SOF), which linux-firmware lacks |
| graphics driver | finds: where the packed mesa does not know the card, it builds one that does, since 2026-12-30 |
| network | takes the ISO's Wi-Fi networks; each network card that is there asks for an address, by `hotplug` |
| time zone | asks, since 2026-12-28 |
| keyboard | assumes the US layout; the README has five lines for X, tried with a German one on 2026-12-30 |
| host's name | assumes `machine` |
| swap | assumes 8 GB, whatever the memory |
| language | English, as musl has no other |
| mirrors, bootloader, kernels, desktop, applications, clock | not worth asking: there is one of each, and that is the system |

Until 2026-12-25 a desktop with a cable installed, and then had no network. The rest, from the top, need not wait for a second computer: `sys/fit` can be run on the notes of any, such as an `lsmod` that somebody has posted, and two clones of the repo do for two computers. Three rows say "assumes", from five, and that number should fall.

## Time

`time`, in each package's directory, holds the seconds its last build took. What's slow, and slow more often than it has to be? gcc takes 57 minutes, ScanTailor 42, mesa 13, GTK 10 and ffmpeg 9, where it took 54 until `cc` kept what it had compiled, and the kernel 2, where it took 40; `makeall` says before each build how long the last one took. ffmpeg was weighed on 2026-12-25: without its encoders it would take less, but one that is missing shows only on the day that it's wanted. `makeall -n` takes 9 seconds, where it took 149 while it asked one upstream at a time, and 28 in groups of sixteen, each as slow as its slowest. `compare/makeall` takes 15, where it took a minute until the old and the new ran side by side.

## Known

Check that each still holds, and delete it once it's mended or decided against. They're a start, not the list.

- Nobody ran `makeall` by habit, so updates, those of security too, came only when a session of Claude's named a package. On 2026-12-30 it was still not once in the 2,833 lines of the user's shell. The entry for bedtime of Super+Shift+Q waits until `makeall` can be left alone, so Claude runs it. Since that day a letter says on Saturdays what is new, by `/usr/lib/updates`: see if it comes, and what follows it.
- Each patch that upstream takes is one that we never mend again: [07](07-cleanup.md) sends them.
- Two computers can follow one repository since 2026-12-30: `/etc/drivers` was the last thing that they shared, and mesa's recipe finds the card. What another one may lack is still in hier(7), as `/etc/brightness` or `/dev/rfkill`, and `hier` names it there each time. `git pull --rebase` brings an installed computer the repo's later changes, patches too, but `makeall` then builds a package whose recipe or patch changed only when it is named, and the README doesn't say how to follow. For the patches, `makeall.saved` in the git of each `src` holds the sum of those that it was built with, so some four lines would see a change.
- Two of ours stand on what moves. `films` is built on Python's `http.server`, and Python takes parts out of its library: `cgi` is gone, and so is a class of `http.server` itself, though not the one we use. `install` learns which firmware a computer needs from the kernel's log.
- An installed disk is tied to its computer: it starts only through the entry in the firmware there, which holds the `root=`. The disk itself is found by the numbers of its partitions since 2026-12-30; before, one that the ISO called `sdb`, as the stick was `sda`, was waited for for ever once the stick had gone. The kernel as `/boot/efi/boot/bootx64.efi`, which any firmware starts unasked, with its `root=` in `CONFIG_CMDLINE`, would need none (2026-12-23).
- The Wi-Fi menu gives a card 3 seconds to look around, enough for this one, with one band. One with three needs some 8, so the list would miss networks until it is opened again (seen on a pretend card, 2026-12-27).
- A network with WPA3 alone cannot be joined, and the menu says so. Most routers and phones still take WPA2 beside it. Probably the cure, not tried: `wpa_supplicant` with LibreSSL (`CONFIG_TLS=openssl`, `CONFIG_SAE=y`) in the place of its own cryptography, SAE in the menu, and a case in `wifi`.
- Two of twelve large sites give newsraft no feed: politico.eu, where Cloudflare wants a browser that runs its JavaScript, and reddit, which answers "too many requests". Cloudflare lets newsraft through elsewhere, by its own name. newsraft takes a feed from any command, `$(command)` in `feeds`, as `mdlrss` does, so it will take whatever gets through one day (2026-12-29).
- A USB headset does nothing: it needs `-F rsnd/2` before `-F snd,1/0` in xinitrc, and `pkill -HUP -x sndiod` in `hotplug`, at `snd/controlC*`.
- A card of Intel's newer than Haswell wants LLVM, to build its driver: `install` then says that mesa failed. It asks the packed mesa for the card by a C program of three lines, and `MESA_LOADER_DRIVER_OVERRIDE=radeonsi` has mesa take this card for one of AMD's, so both answers were tried here. But no other card has been; `intel-vaapi-driver` decodes only video of that age.
- Python 3.16 comes in October 2027, and does not see what 3.15 had: type `pypi`, alone, for the programs that it got. pip can compile no module in C since Python's headers went (2026-12-28), so `cffi`, which `yt-dlp`'s `curl_cffi` needs, must have a wheel for 3.16 by then: `python3 -m ensurepip --user`, then `pip3 install --user curl_cffi`.
- After the install, nothing says that a device has no driver, though the kernel knows: those in `/sys/bus/pci/devices` and `/sys/bus/usb/devices` with no `driver` link. `sys/fit` finds drivers only from the ISO's notes. (Here the webcam and Intel's MEI have none on purpose, and the kernel has none for the fingerprint reader.)

Weighed, and left as they are:

- The first patches of st, dwm and dmenu hold everything we changed there, in one commit each. Of the commits of two years, 5 of dwm's 24, 1 of st's 11 and none of dmenu's 11 would have met them, each in a line or three. Splitting 5,500 lines would save little of that.
- `makeall -n` says that a release is out, not whether our patches survive it. A conflict stops its own package alone, and the installed one stays.
- sbase stays suckless's, for all its 54 patches: "Patching" has the count. What made ubase ours was that its makers had stopped.
- Claude's check of its own commands knows only the repository in which a session starts, so it holds each `git push` in `/usr/src` once: 91 of 116 such answers in the three days to 2026-12-30. To start there should end it, by the documentation, but Claude's memory lies under the directory where it starts. So push once, when the work is done.
- `boot` does not run at each login, at the user's word: nothing needless should. The first session of Claude's after a boot runs it, by a hook, since 2026-12-25.

## When you're done

Four numbers go into the line of `log`, to compare with those of the last visits: how often we had to step in by hand since then (`by hand`), how many patches we carry, and how many of them conflict with upstream's development branch (`./patches` says these two), and how many slips there were in 100 commands of Claude's (`./reruns`). The test works if they fall. Of the 164 patches of 2026-12-30, 52 were sbase's, and 18 upstream's own, which their next release drops; the one conflict was transmission's, with the next major version.
