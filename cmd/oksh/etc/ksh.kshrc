PS1='\[\e[1;35m\]\w\[\e[m\] % '
HISTSIZE=100000 HISTFILE=$XDG_STATE_HOME/ksh_history
set -o vi -o vi-tabcomplete

# as login says in v7, but X covers what login says here
test -s "$MAIL" && echo You have mail.

# your bookmarks: shortcuts makes commands of them
alias ref='shortcuts; . $XDG_CACHE_HOME/shortcuts.ksh'
test -r $XDG_CACHE_HOME/shortcuts.ksh && . $XDG_CACHE_HOME/shortcuts.ksh

# not /etc/shutdown, which is init's: it would kill its own terminal, halfway
alias \
	mount='doas /etc/mount' \
	umount='doas /etc/umount' \
	su='doas su' \
	shutdown='doas poweroff' \
	poweroff='doas poweroff' \
	reboot='doas reboot'

mcd() { mkdir -p "$1" && cd "$1"; }
se() {
	c=`find $DOTS/bin /usr/src/root/bin /usr/src/root/usr/lib/useful \
		-type f -print | sort | vis-menu -l 20` &&
	$EDITOR $c
}
g() {
	l=${1:-`xclip -o`}
	test "$l" && git -c credential.helper= clone "$l" || return
	cd `basename "$l" .git`
	git config remote.pushdefault origin
	git config push.default current
}
u() {
	git rev-parse --is-inside-work-tree >/dev/null 2>&1 || return
	git add -A
	git commit -m "update `date +%Y%m%d_%H%M%S`" &&
	git -c credential.helper= push
}

alias \
	cp='cp -iv' \
	cp1='safe cp' \
	mv1='safe mv' \
	bc='bc -ql' \
	mkd='mkdir -p' \
	y='yt-dlp "`xclip -o`"' \
	t=tsp \
	ffmpeg='ffmpeg -hide_banner'

# claude as it has always looked here: st says truecolor, which changes it
alias \
	claude='COLORTERM= claude' \
	ls='ls -h'

alias \
	ka='pkill -x' \
	trem=transmission-remote \
	e='$EDITOR' \
	v='$EDITOR'

lfcd() { cd "`lf -print-last-dir "$@"`"; }

# Ctrl+O, A and E type these: \025 clears the line, \033v edits it in $EDITOR
alias _O="`printf '\025lfcd\r'`" _A="`printf '\025bc\r'`" _E="`printf '\033v'`"

# yours, which can change all of these
test -r $XDG_CONFIG_HOME/shell/kshrc && . $XDG_CONFIG_HOME/shell/kshrc
