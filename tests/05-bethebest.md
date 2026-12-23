# 05: be the best

Do your best to beat absolutely everything else available (a core goal of the project), but also be aware of how other people do it in case you're missing something. Just for referencing, because we have to go above and beyond these various and diverse attempts:

- <https://git.2f30.org/fs/files.html>
- <https://github.com/oasislinux/etc>
- <https://troubleshooters.com/linux/diy/suckless_init_on_plop.htm> (saved as ~/projects/distro/doc/init; random info I found while googling)
- <https://suckless.org/faq/> (about why they don't like autoconf; the three pages it links are saved as ~/projects/distro/doc/autoconf)
- <https://github.com/oasislinux/oasis>
- <https://git.2f30.org/morpheus/>
- <https://git.2f30.org/fs/>
- <https://github.com/kisslinux/>

`git://git.2f30.org` answers no clone (2026-12-23): read its files on the web. The other three clone in seconds. What to compare: how each gets its sources and knows they are the right ones, what runs at boot, what is static, and the size of what does our `makeall`'s job.

## Overcome our own limits

To be the best is also to overcome what limits the system today. "Work in progress", in [the README](../README.md), lists it: the reliance on glibc, which keeps the system from being static throughout; on bad software, such as D-Bus, GLib and GTK, and systemd's interfaces; on programs that come already built. The reasons there say why each one stays for now, not that it must stay forever. Take them one at a time, the one that holds back the most first:

- Is its reason still true? Look at the disk and at upstream today, not at the table.
- What needs it, in the end? Follow the chain to the programs that we really use: one of them replaced, or built without an option, can free all that was there only for it.
- How do the others live without it? oasis is static throughout, and Alpine builds Firefox on musl.
- What is the smallest way out: an option, a patch, another program, a small one that answers in its place (as libudev-zero does for systemd's library), or to do without what it gives?

A step that only brings the end nearer counts too. If a limit can't be overcome yet, write in its row of the README what would have to change first.
