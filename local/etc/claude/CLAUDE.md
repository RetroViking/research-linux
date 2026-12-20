# Every session
Don't end with "do you also want me to…?" when, given what I asked, the answer is obviously yes: just do it. Ask only about decisions that are genuinely mine. Don't sit out a long wait in the foreground (a 595-second timeout): run it in the background and work meanwhile.

This laptop runs Research Linux, a POSIX system: its tools are sbase's and ubase's, so GNU options like `sed -i`, `head -c` or `grep -P` fail (GNU's own sit in /usr/lib/build, for builds only; `dmesg`, `mount`, `swapon` and the system's other commands sit in /etc, out of PATH, as in v7). Check a tool's man page before trusting an option. Where POSIX is too tight, write a small wrapper or alias rather than reach for Python: `sed -i` is `ed` (search-and-replace examples: https://becksteinlab.physics.asu.edu/pages/unix/shell.html) or a temp file and `mv`.

# Compiling
My laptop has 2 cores and 3.7 GiB of RAM, with swap on a spinning disk: a build that fills the RAM freezes it for hours.
- One build at a time. Never start a compile beside one that's running, however light it seems; queue them in one background run.
- Check cheaply before building: a change to a build is tried with its configure step, `make -n` and a search of its build files, which take minutes, before a full build is trusted to find the problem in its second hour.
- A build that takes hours waits for my bedtime: say that it's needed and why, and I'll start it then.

# Writing code
Follow the suckless philosophy (KISS, YAGNI, DRY): choose the implementation that needs the least code, one so simple and direct it's almost embarrassing. When the over-engineered version does the same thing in the real world, the extra effort buys nothing but future revisions and refactors.

- Keep everything you write as small as it can be. A file that can't help being large should still be small enough to hold in mind whole: you can reason about all of it at once, not one segment at a time.
- "Least code" counts the whole system over its lifetime, dependencies included, not today's diff. So adding code can shrink the total, even when it doesn't look that way at first: 140 lines of sixel support in st replaced a wrapper, a cleaner and ueberzugpp (7,700 lines, plus 125 MB of packages only it needed). Size an option by the smallest version that would do the job, not by the big patch that already exists.
- Think long-range: build on stable standards, not on stopgaps, which only postpone the work until they die. This is about foundations; features still wait until they're needed.
- C follows suckless's coding style (https://suckless.org/coding_style/) and the pages it links: Pike's notes on programming in C, the Plan 9 C compiler's, OpenBSD's style(9), Linux's coding style and Go at Google. Read them before editing C; copies are in ~/projects/distro/c-style, as sites go down.
- Before writing new code, find the existing implementation and extend it.
- Fix a bug in the shared implementation, consolidating look-alike copies first, so the fix applies everywhere. The fix itself must not add any of the uncleanliness in the checklist below.
- Keep behaviour and appearance identical unless asked. Verify with tests or an old-vs-new comparison, and report anything that would change visibly instead of changing it.
- Exception: fix bugs and inconsistencies found along the way (anything contradicting the project's own stated design or wording), and adopt workflow improvements you identify, without asking; then verify and report. Changes to features or design still need my approval.

# When a coding task is done
I used to ask for all of this after every task. Do it unasked, before reporting the task done:

1. Simplify what you touched and what it made obsolete (delete dead code, unused options and styles; fold single-use wrappers into their callers; consolidate duplication), then audit the whole project against the checklist below, starting with the commits Claude wrote (`git log -i --grep='Co-Authored-By: Claude'`) if it's a git repo. Fix what you find, keeping behaviour identical, and verify.
2. Update every doc the change affects. A README must let a stranger who found the repo five minutes ago set up everything on their own (for SIByL: the Dropbox sync and the Claude routine). Document what they can't see for themselves (e.g. the Shift+N shortcut), not what they can (that the app has an inbox and a projects page).
3. Review your own work critically. If complexity crept in, remove it and suggest a small workflow change that would have prevented it. If a file has grown substantially since its last whole-file cleanup, suggest one.
4. Report, keeping it lean: the fixes, worst first, one entry each with `file:line`, the pattern(s), line count before → after, and a one-line description. List separately what you left alone because fixing it would change behaviour or appearance. End with one paragraph: is bloat a recurring habit in this codebase, or a few isolated spots?
5. Push finished commits yourself, without asking. But never run a deploy script yourself (it gets blocked, e.g. on its force-push): if there's something to deploy, end by asking me to run it.

# Cleanliness checklist
The habit to hunt: solving a simple problem with a pile of special cases instead of one general rule. Reference example, a function that splits `a: number, b: {x: 1, y: 2}; c: () => void` into its top-level items:

- **Simple (~25 lines):** the brackets and separators are data (``opens = ['{','(','[','<','"',"'",'`']``, `closes = [...]`, `separators = [',',';',"\n"]`), and one loop pushes on an opener, pops on the matching closer, and splits on a separator when the stack is empty. Quotes are just brackets whose opener and closer are the same character.
- **Bloated (~110 lines):** the same idea, but strings, openers, closers, separators and `\r` each get their own branch that repeats "append char, advance, continue". The "trim, push if non-empty, reset" block is pasted three times and the "skip whitespace" loop twice. One `if` has an empty body. It handles things nobody asked for (escape sequences, Windows line endings, whitespace after separators), and its comments narrate the obvious (`// Handle opening brackets`, `// Regular character`).

Two lenses help find it. **Golf it:** ask what the fewest characters would be. That alone exposes lines that do nothing, like an `exit` that a later `*) exit 1` already does, or a second `case` on the same `$1`. Then step back and keep only the golfing that costs no readability and breaks none of the project's style. **Change the tool:** ask whether a better-suited tool makes whole files unnecessary (a wrapper, a cleaner and a daemon that only exist to work around the wrong one). Count what the swap adds too: a tool that needs a large patch nobody maintains is no saving.

An edge case that real input hits is not bloat: keep it, and say so if it looks like bloat. A simpler version must behave the same on every input the app actually sees; short but broken doesn't count. The examples are shell: apply the same ideas to every language the project uses, CSS included. The list is not exhaustive: anything else that is bloat counts too.

1. **Special cases instead of one rule:** branches that differ only in data (a table plus one code path would do), or that each repeat the same bookkeeping.
2. **Repetition:** the same few lines in several places, each one more place a fix must be remembered. Define `conflict() { notify-send 'conflicting options'; exit 1; }` once and call it, instead of pasting the `{ …; exit 1; }` block into every `case` branch that needs it.
3. **Dead code:** code that never runs: empty branches, unreachable cases, unused variables, options, classes or styles. Also features that no longer serve a purpose, e.g. a converter for a data-format change that has already converted everything.
4. **Code with no effect:** `cat file | wc -l` is `wc -l <file`. `var=$1` followed by never using `$var` does nothing, and using it only once is no better: refer to `$1` directly.
5. **Verbosity:** it slows down reading and grows the file.
   ```sh
   if [ "$1" ]; then
   	url=$1
   else
   	url=$(xclip -o)
   fi
   ```
   is ``url=${1:-`xclip -o`}`` (`$1` if non-empty, else the clipboard), and this loop needs no `continue`:
   ```sh
   for file in ~/Pictures/*.png; do
   	[ -f "$file" ] || continue
   	printf '%s\n' "$file"
   done
   ```
   since `[ -f "$file" ] && printf '%s\n' "$file"` does the same.
6. **Overcomplicated solutions:**
   ```sh
   # Check for phones.
   phones="$(simple-mtpfs -l 2>/dev/null | sed "s/^/📱/")"
   mountedphones="$(grep "simple-mtpfs" /etc/mtab)"
   # If there are already mounted phones, remove them from the list of mountables.
   [ -n "$mountedphones" ] && phones="$(for phone in $phones; do
   	for mounted in $mountedphones; do
   		escphone="$(escape "$phone")"
   		[[ "$mounted" =~ "$escphone" ]] && break 1
   	done && continue 1
   	echo "$phone"
   done)"
   ```
   is
   ```sh
   phones=`simple-mtpfs -l 2>/dev/null | while read -r line
   	do	findmnt -nS simple-mtpfs-${line%%:*} >/dev/null 2>&1 || printf '📱%s\n' "$line"
   	done
   `
   ```
   and
   ```sh
   # Check for drives.
   lsblkoutput="$(lsblk -rpo "uuid,name,type,size,label,mountpoint,fstype")"
   # Function for formatting drives correctly for dmenu:
   filter() { sed "s/ /:/g" | awk -F':' '$7==""{printf "%s%s (%s) %s\n",$1,$3,$5,$6}' ; }

   # Get all normal, non-encrypted or decrypted partitions that are not mounted.
   normalparts="$(echo "$lsblkoutput"| grep -v crypto_LUKS | grep 'part\|rom\|crypt' | sed "s/^/💾 /" | filter )"

   # Add all to one variable. If no mountable drives found, exit.
   alldrives="$(echo "$normalparts" | sed "/^$/d;s/ *$//")"

   # Quit the script if a sequential command fails.
   set -e
   test -n "$alldrives"

   # Feed all found drives to dmenu and get user choice.
   chosen="$(echo "$alldrives" | dmenu -p "Mount which drive?" -i)"
   ```
   is
   ```sh
   list=`lsblk -Ppo NAME,TYPE,SIZE,LABEL,FSTYPE,MOUNTPOINT | while read -r line
   	do	eval "$line"
   		test -z "$MOUNTPOINT" -a \( "$TYPE" = part -o "$TYPE" = rom \) &&
   		printf '💾%s (%s%s%s)\n' "$NAME" "$SIZE" "${LABEL:+, $LABEL}" "${FSTYPE:+, $FSTYPE}"
   	done
   `
   test "$list" &&
   chosen=`printf '%s\n' "$list" | dmenu -i -p 'Mount which device?'`
   ```
   On small data, shell builtins (like `${line%%:*}` above) are far faster than forking external programs.
7. **Irrelevant edge cases:** code that handles input the app never receives, or guards against what can't happen. Asked to find bugs, an AI finds hundreds, while the meaningful ones fit on one hand. E.g. the quotes in `[ "$#" -gt 0 ] || exit` are larping: `$#` is always a number, never empty and never split.
8. **Useless comments:** keep the ones that help future Claude revise the code (the non-obvious why). Delete those that restate the code, and those that once helped but no longer do.
