# 02: the doctor

Inspect the whole codebase for health, starting in order of priority with critical things like the etc folder and init system, that could brick the system, and moving down to other errors like: misconfigurations within the live system (mirrored in the git repo), silent errors that would never otherwise be spotted, because silent, things not working even though it looks as if they do so they never raise suspicion, awareness of things other people do right and are educated about but of which the system is oblivious to.

Some links for convenience; your search is not limited here, I'm just providing the links for convenience:

- <https://github.com/oasislinux/oasis>
- <https://git.2f30.org/morpheus/>
- <https://git.2f30.org/fs/>
- <https://github.com/kisslinux/>

## Stress the programs

Don't only read the programs: try to break them, on purpose. Put each one in a situation that real life could bring, chosen to trip it, and see whether it stops safely or does something disastrous: deletes or overwrites the wrong files, leaves half a file where a good one was, fills the disk, stops the boot, locks you out. Start with those that can do the most harm (makeall, install, rc, shutdown, hotplug, mountctl, safe, sendto). For example:

- the disk fills up, or the power goes, in the middle of an update or a move;
- the Wi-Fi drops halfway through a download, or the server sends an error page in place of the file;
- a USB disk is pulled out while something writes to it;
- the same program is started twice, or its key is held down;
- a name has blanks, quotes, a newline or a `-` at its start; a file is empty, or huge; a link points nowhere;
- a command fails and prints nothing, and its empty answer becomes part of a path that is then deleted.

Do it where nothing can be lost: on copies, with stand-ins (`compare/script`), on a small disk image that is easy to fill, in a namespace for rc and shutdown. Never do it on the real disk or home, and never fill this laptop's RAM, which freezes it for hours.

What breaks is mended at its cause, not with a guard for each case. A situation that can't happen here proves nothing.

## What found the most, the first time (2026-12-22)

- Arch's packages count on each other: its kernel config turns off what systemd turns on at boot (SysRq). For each setting taken from Arch, who finished the job there?
- Run every script and helper on made-up input, with stand-ins for dmenu, xclip and the like: st's URL picker called a command and two options of grep's that sbase hasn't, and only exited.
- Read each program's exit codes and what its caller does with them (e2fsck's 2).
- A fix that seems obvious is tried too: rclone's --addr 0.0.0.0 still answered over IPv6.

## Weighed then, and left as they are

Raise one again only if its reason no longer holds:

- The CPU's mitigations are off at my word (1b18ee8e).
- fs.protected_symlinks, hardlinks, fifos and regular, which systemd and Alpine turn on, guard one user from another: there is one, who is root by doas without a password.
- No random seed is kept from one boot to the next: the kernel has the CPU's own generator, and waits for none.
- The kernel's log misses regulatory.db: without it, Wi-Fi follows the rules that hold everywhere, which this card, 2.4 GHz only, loses nothing by.
- rc doesn't check /boot, a vfat, which only makeall sys writes, and which holds the old kernel too.
- ldd finds OnlyOffice's Qt and ICU missing: they are beside its programs, which look there.
- The log of X names fbdev and vesa as missing: it tries them after modesetting, which draws.
- When the RAM fills, the kernel doesn't stop the biggest program (/sys/kernel/mm/lru_gen/min_ttl_ms, 0): that would be a long build. What prevents the freeze is building with care, one at a time.
- Nothing here copies your home elsewhere: I back up what I care about myself.
