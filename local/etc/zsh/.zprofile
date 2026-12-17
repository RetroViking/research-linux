set -a

: DOTS, XDG dirs and ZDOTDIR are set in /etc/security/pam_env.conf
PATH=$PATH:`find "$DOTS/bin" -type d -print | paste -sd ':' -`
EDITOR=vis
TERMINAL=st
BROWSER=firefox

. "$XDG_CONFIG_HOME/user-dirs.dirs"

: Clean-up:
XINITRC=$XDG_CONFIG_HOME/x11/xinitrc
XAUTHORITY=$XDG_RUNTIME_DIR/Xauthority # This line will break some DMs.
CLAUDE_CONFIG_DIR=$XDG_CONFIG_HOME/claude
PIPX_BIN_DIR=$DOTS/bin
PIPX_MAN_DIR=$XDG_DATA_HOME/man
PIPX_COMPLETION_DIR=$XDG_DATA_HOME
INPUTRC=$XDG_CONFIG_HOME/shell/inputrc
GNUPGHOME=$XDG_DATA_HOME/gnupg
KODI_DATA=$XDG_DATA_HOME/kodi
WL=${XDG_VIDEOS_DIR:-$HOME/videos}/Watchlist
PIX=$XDG_DATA_HOME/icons
NOTES_DIR=$XDG_DATA_HOME/notes
NOTES_FILE=$XDG_DATA_HOME/capture
PASSWORD_STORE_DIR=$XDG_DATA_HOME/password-store
CARGO_HOME=$XDG_DATA_HOME/cargo
GOPATH=$XDG_DATA_HOME/go
GOMODCACHE=$XDG_CACHE_HOME/go/mod
NPM_CONFIG_CACHE=$XDG_CACHE_HOME/npm
SQLITE_HISTORY=$XDG_STATE_HOME/sqlite_history
PYTHON_HISTORY=$XDG_STATE_HOME/python_history
_JAVA_OPTIONS=-Djava.util.prefs.userRoot=$XDG_CONFIG_HOME/java

: Other program settings:
TS_SLOTS=3
FZF_DEFAULT_OPTS='--layout=reverse --height 40%'
LF_COLORS=`awk '$3 ~ /^..;..$/ { printf "%s=%s:", $1, $3 }' $XDG_CONFIG_HOME/lf/icons` # see the top of that file
MOZ_USE_XINPUT2=1			# Mozilla smooth scrolling/touchpads.
_JAVA_AWT_WM_NONREPARENTING=1		# Fix for Java applications in dwm
#wmname LG3D				# Older fix (pacman -S wmname) if Java windows stay blank

shortcuts 2>/dev/null

: Hardware acceleration
MOZ_DISABLE_RDD_SANDBOX=1

: Start Xorg after login
test -z "$DISPLAY" -a "`tty`" = /dev/tty1 && exec startx >/dev/null 2>&1
