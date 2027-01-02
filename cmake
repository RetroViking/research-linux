#!/bin/sh
# S the sources, P the directory of package p there, N lists
# D what it installs, I what it alone needs, for its build
# v its version, b the one that is here
# in braces, as makeall is
{
S=/usr/src
cd $S || exit

opt=
case $1 in
-*)	opt=$1
	shift
esac
P=${1%/} p=${P##*/}
# what is its own: in cmd lie the other packages too
F=$P
case $P in cmd) F=':(glob)cmd/*'; esac

# the lock, which makeall has already, and hands on
case $opt in
-n)	;;
*)	flock 9 2>/dev/null || { exec 9<.; flock 9; }
esac
N=`mktemp -d`
trap 'rm -r $N' 0
trap 'exit 1' 1 2 15

set -a
# C, as comm needs one order everywhere
LC_ALL=C CC=cc CFLAGS=-O2 CXXFLAGS=-O2 CPPFLAGS= LDFLAGS=
MAKEFLAGS=-j`grep -c ^processor /proc/cpuinfo` PATH=/usr/lib/build:$PATH
# or samu starts two more, which can fill the memory
SAMUFLAGS=$MAKEFLAGS
# or a silent server, or a repository that is gone, stops a night's run
GIT_HTTP_LOW_SPEED_LIMIT=1 GIT_HTTP_LOW_SPEED_TIME=30 GIT_TERMINAL_PROMPT=0
# or git packs each source in the background too, beside our own git gc
GIT_CONFIG_COUNT=1 GIT_CONFIG_KEY_0=maintenance.auto GIT_CONFIG_VALUE_0=false
# or git takes this repository for that of a damaged src, and overwrites it
GIT_CEILING_DIRECTORIES=$S
set +a
mkdir -p obj

die() {
	echo "$*" 1>&2
	exit 1
}

# file is for tests/compare/makeall, and a page that a recipe has saved
curl() {
	command curl --proto =https,file --connect-timeout 30 -y 30 "$@"
}

# the token by stdin, as ps shows arguments
github() {
	printf 'protocol=https\nhost=github.com\n\n' \
	| git credential fill \
	| sed -n 's/^password=/Authorization: Bearer /p' \
	| curl -fsS --compressed -H @- "$@"
}
# the release that install unpacks
api=https://api.github.com/repos/`git config remote.origin.url |
	sed 's|.*github.com[/:]||; s|\.git$||'`/releases/tags/packages
# where it takes a file, and where it has that of p
sent='$2 == "upload_url" { print $4 }
	$2 == "url" { u = $4 }
	$2 == "name" && $4 == f { print u }'

# not in /tmp, which is RAM, as a package can take 100 MB
up() {
	# whoever only follows this repository has no token for it
	printf 'protocol=https\nhost=github.com\n\n' |
		git credential fill >/dev/null 2>&1 || return
	# first, as one cut short can leave the release without p
	touch $P/unsent
	# or a new computer gets what nobody has tried, and git does not know
	case `git status --porcelain "$F"` in
	?*)	echo "$p: not sent: the next makeall after its commit does it"
		return
	esac
	t=`mktemp -d $S/tmp.XXXXXX`
	set -- `github $api | tr ',{' '\012\012' |
		awk -F\" -v f=$p.tar.zst "$sent"`
	if	{	sed s/.// $P/files
			for f in $P/files $P/version $P/parts
			do	if test -f $f
				then	echo usr/src/$f
				fi
			done
		} | tar --zstd --numeric-owner -cnf $t/$p.tar.zst \
			-C / -T - &&
		test "$1" &&
		if test "$2"
		then	github -X DELETE $2
		fi &&
		github -o /dev/null -H 'Content-Type: application/zstd' \
			-X POST -T $t/$p.tar.zst "$1?name=$p.tar.zst"
	then	rm -f $P/unsent
	else	echo "$p: not uploaded: the next makeall sends it" 1>&2
	fi
	rm -r $t
}

listed() {
	curl -fsL $1 | sed -n "s|.*$2.*|\1|p" |
		sort -t. -k1,1n -k2,2n -k3,3n | tail -1
}

# a page and a name, or the address of a file with a * for its version
# on GitHub that is the last tag, and elsewhere the last name in the directory
latest() {
	case $1 in
	https://github.com/*\**)
		set -- ${1%%\**}
		tag `echo $1 | cut -d/ -f-5` ${1##*/};;
	*\**)	set -- ${1%%\**}
		latest ${1%/*}/ `basename $1 -`;;
	*)	listed $1 "$2-\([0-9][0-9a-z.]*\)\.tar\."
	esac
}

# "ref commit"; 3.8a is a release
# 2.0-rc1, 3.15.0a3, 2_46-branchpoint and X's 1.32.901 are not
release() {
	# refs/original/refs/heads/master matches heads/master too
	t='[0-9]([-_.][a-z]|[a-z][a-z0-9])[a-z0-9.]*|\.9[0-9]+'
	# alone, or the newest of half a list would be an old one
	l=`git ls-remote --sort=version:refname $1 "refs/$2"` || return
	l=`echo "$l" | grep "	refs/${2%%/*}/" | grep -Eiv "($t)(\^\{})?\$"`
	# v1.0^{}, the commit of tag v1.0, can sort after v1.0.1
	r=`echo "$l" | grep -v '\^{}$' | sed -n '$s/.*	//p'`
	c=`echo "$l" | sed -n "s|	$r^{}\$||p"`
	# or an empty line would pass for an answer
	test "$r" && echo $r ${c:-`echo "$l" | sed -n "s|	$r\$||p"`}
}

# the number after a prefix, or the whole name, if it has a *
tag() {
	case $2 in
	*\**)	release $1 "tags/$2" | sed 's|refs/tags/||; s| .*||';;
	*)	release $1 "tags/$2[0-9]*" | sed "s|refs/tags/$2||; s| .*||"
	esac
}

# saved first, as tar takes a failed download for an empty archive
# UTF-8, as in C it fails on names that are not ASCII
# top is the directory that came, for part
unpack() (
	u=$1
	shift
	case $u in
	*\**)	u=`echo $u | sed "s|\*|\`latest $u\`|g"`
	esac
	curl -fLo $D/a $u
	LC_ALL=en_US.UTF-8 tar -xf $D/a "$@"
	tar -tf $D/a | sed 's|/.*||; q' >$N/top
	rm $D/a
	echo $u >>$N/parts
)

# pages that only Perl or Python could make here, as Arch has them
# or the last one, as no release should wait for its page
page() {
	for m
	do	s=usr/man/man${m##*.}
		curl -fLo $D/$s/$m https://man.archlinux.org/man/$m.raw ||
		cp /$s/$m $D/$s
	done
}

void=https://repo-default.voidlinux.org/current/musl
void() {
	mkdir $D/x
	curl -fsL $void/x86_64-musl-repodata |
		tar -xOf - index.plist >$D/i
	for q
	do	f=`sed -n "s|.*<string>\($q-[0-9][^-<]*_[0-9]*\)<.*|\1|p" $D/i |
			head -1`.x86_64-musl.xbps
		curl -fLo $D/a $void/$f
		grep -q `sha256sum $D/a | sed 's/ .*//'` $D/i ||
		die "$p: $f is not what Void's index says"
		tar -xf $D/a -C $D/x ./usr
	done
	rm $D/i $D/a
}

# a header that is asked for only once is a piece of what asks for it
# more often can be on purpose, with other macros each time
# $@: their names, from where the compiler looks
pieces() (
	i='^[ 	]*#[ 	]*include[ 	]*[<"]'
	while	n=$#
		for f
		do	shift
			u=`grep -r "$i$f[>\"]" . | sed 's/:.*//'`
			case `echo $u` in
			''|*' '*)
				set -- "$@" $f;;
			*)	# nor does a piece ask for what it is in
				sed -i "\%$i${u#./}[>\"]%d" $f &&
				sed -i "\%$i$f[>\"]%{
					r $f
					d
				}" $u &&
				rm $f
			esac
		done
		test $# != $n
	do	:
	done
)

std() {
	eval set -- $conf
	# configure first, as the makers of a release test it
	if test ! -f configure -a -f meson.build
	then	# nofallback, or meson downloads what is missing
		# release, or it is the build that developers debug
		meson setup build --buildtype=release \
			--wrap-mode=nofallback --prefix=/usr \
			--bindir=/bin --sbindir=/bin \
			--libdir=/lib --libexecdir=/usr/lib \
			--datadir=/usr/lib --localedir=/usr/lib/locale \
			--mandir=/usr/man --sysconfdir=/etc \
			--localstatedir=/tmp "$@"
		meson compile -C build
		meson install -C build --destdir $D
	elif test -f configure
	then	# one kind, or libtool compiles each file twice
		k=--disable-static
		case $static$conf in
		musl*|*--disable-shared*)	k=--disable-shared
		esac
		./configure \
			--prefix=/usr --bindir=/bin \
			--sbindir=/bin --libdir=/lib \
			--libexecdir=/usr/lib --datarootdir=/usr/lib \
			--mandir=/usr/man --sysconfdir=/etc \
			--localstatedir=/tmp --runstatedir=/tmp \
			--disable-nls $k "$@"
		# libtool drops -static, and calls it -all-static
		if test "$static" -a -f libtool
		then	make LDFLAGS="$LDFLAGS -all-static"
		else	make
		fi
		make install DESTDIR=$D
	elif test "$git$url"
	then	make PREFIX= MANPREFIX=/usr/man CC=$CC "$@"
		make install PREFIX= MANPREFIX=/usr/man DESTDIR=$D CC=$CC "$@"
	else	# written here: a page names a program, its section the place
		for m in *.[1-8]
		do	n=${m%.*}
			case $m in
			*.6)	d=usr/games;;
			*.8)	d=etc;;
			*)	d=bin
			esac
			if test -f $n.c
			then	$CC $CFLAGS $LDFLAGS -o $D/$d/$n $n.c "$@"
			else	ln -s $PWD/$n $D/$d
			fi
			ln -s $PWD/$m $D/usr/man/man${m##*.}
		done
	fi
}

# $1 is a library, its directory or its address, the rest its options:
# an archive, in I
# -fPIC, as a shared one may take it in
part() (
	case $1 in
	https:*)	unpack "$1"
			cd "`cat $N/top`";;
	*)	cd $1
	esac
	shift
	if test -f configure
	then	conf="$* --disable-shared"
	else	conf="$* -Ddefault_library=static"
	fi
	D=$I CFLAGS="$CFLAGS -fPIC"
	std
	# each says that it is in /lib already, and libtool would believe it
	rm -f $D/lib/*.la
)

# the archives here become one library, whose soname is $1
whole() (
	n=$1
	shift
	$CC -shared -Wl,-z,defs -Wl,-soname,$n -o $n \
		-Wl,--whole-archive *.a -Wl,--no-whole-archive "$@"
	rm *.a
)

# in src: your commits, as patches
# makeall.saved: HEAD and the sum of the patches, when both are right
# or patches, when they alone are, or nothing, when src alone is
# a sync before both, as a power cut empties new files
save() {
	git config makeall.saved ''
	rm -f ../*.patch
	git format-patch -N -q --zero-commit --no-signature -o .. upstream
	sync
	set -- `git rev-parse HEAD
		cat ../*.patch 2>/dev/null | git hash-object --stdin`
	git config makeall.saved "$*"
}

git= ref= url= ver= conf= static= rm= skip= tar=
build() { std; }
# one that git pull took away has none
case $opt in
-d)	;;
*)	. ./$P/build
esac

case $opt in
-n)	# twice, as a server can fail for a moment
	for i in 1 2
	do	if test "$git"
		then	release $git "$ref"
		elif test "$ver"
		then	eval "$ver"
		elif test "$url"
		then	latest $url
		else	git ls-files -co --exclude-standard "$F" | sort |
				xargs cksum | cksum
		fi | grep . && break
	done
	exit;;
-u)	up || echo "$p: git has no token for github.com: man intro" 1>&2
	exit
esac

for f in */files */*/files
do	test $f = $P/files -o ! -f "${f%files}build" || cat $f
done | sort >$N/others
# files on stdin, the deepest first; a directory only once empty
del='while read f
	do	rmdir "$f" 2>/dev/null || rm -f "$f"
	done; :'

case $opt in
-d)	case `echo $P/*/build` in
	*/\*/build)
		;;
	*)	die "makeall: $P has the other packages in it"
	esac
	# deps can miss a library that is linked, or loaded by name
	# but not one that the package brings itself
	l=`sed -n 's|^/lib/\(lib[^/]*\.so\)|\1|p' $P/files 2>/dev/null`
	case $l in
	?*)	f=`grep -raosF "$l" /bin /etc /lib /usr/lib | sort -u |
			while IFS=: read f b
			do	grep -lxF "$f" */files */*/files |
					xargs cat | grep -q "/$b$" ||
					echo "$f"
			done | sort -u`
		case $f in
		?*)	die "makeall: these need $p's libraries:" $f
		esac
	esac
	# what may still name it, or run what it has in /bin and /etc
	c=`echo $p
		sed -n 's|^/bin/||p; s|^/etc/||p' $P/files 2>/dev/null`

	test -f $P/files &&
	comm -23 $P/files $N/others | sort -r | doas sh -c "$del"
	set -- `github $api | tr ',{' '\012\012' |
		awk -F\" -v f=$p.tar.zst "$sent"`
	test "$1" &&
	if test "$2"
	then	github -X DELETE $2
	fi ||
	echo "$p: its file stays in the release named packages" 1>&2
	doas rm -rf $P
	find home root -name old -prune -o -type f \
		-exec grep -IowHF "$c" {} + | sort -u |
		sed "s/^/$p: still named in /"
	exit
esac

b=`cat $P/version 2>/dev/null`
v=${2-$b}
set -e
w=`date +%s`
cd $P
case $opt in
-b)	# static programs alone, as musl's libc.so may be what is bad
	PATH=/bin
	test -d back -o -d old || die "$p: no version before it is kept"
	# back is what is still to go there, so one cut short goes on
	test -d back || doas mv old back
	v=`doas cat back/.version`
	doas cat back/.parts 2>/dev/null >$N/parts || :
	doas cat back/.files >files.new
	D=$S/$P/back;;
*)	# one name, so that obj has what was compiled with it
	D=$S/tmp.$p
	trap 'doas rm -rf $D $N' 0
	doas rm -rf $D
	mkdir $D
esac

case $opt in
-r)	test -f files || die "$p: not installed"
	# what is there, as one cut short has deleted some already
	# a file first, as a pipe hides what tar could not read
	# --uid, or tar drops the setuid bit
	while read f
	do	test -f "$f" -o -d "$f" -o -h "$f" && echo "${f#/}"
	done <files | tar --uid `id -u` --gid `id -g` -cnf $D/a \
		-C / -T -
	tar -xpf $D/a -C $D
	rm $D/a
esac

if test "$git$url" -a "$opt" != -b -a "$opt" != -r
then	# init each time, as a cut or a full disk can leave half of it
	mkdir -p src/.git
	find src/.git -name '*.lock' -exec rm -f {} +
	git init -q src
	cd src
	# reset, as checkout fails before the first commit
	undo='test -d .git/rebase-merge &&
		git symbolic-ref HEAD refs/heads/master
		git reset -q --hard &&
		rm -rf .git/rebase-merge .git/rebase-apply'
	# building: empty, what lies here is of a run cut short, and not yours
	# or it says failed, and what you changed since then is
	if [ -f .git/building ]
	then	test -s .git/building || eval "$undo"
		git clean -ffdxq
		rm .git/building
	fi
	# uncommitted, a change would be built, then lost
	s=`git status --porcelain | sed 3q`
	case $s in
	?*)	die "$p: commit or undo your changes in $P/src: $s"
	esac
	if [ -d .git/rebase-merge -o -d .git/rebase-apply ]
	then	die "$p: finish the rebase or git am in $P/src"
	fi

	# whether your commits are on the release
	# not in a new clone, or where a run was cut
	on='git merge-base --is-ancestor upstream HEAD'
	# nor where git revert or git pull changed the patches since:
	# they go in again, as in a new clone
	set -- `git config makeall.saved`
	case $1,$2 in
	,|*,`cat ../*.patch 2>/dev/null | git hash-object --stdin`)
		;;
	patches,|`git rev-parse HEAD`,*)
		on=false;;
	*)	die "$p: its patches changed, and so did $P/src:" \
			'undo one of the two'
	esac
	if test "$v" != "`git config makeall.version`"
	then	if $on 2>/dev/null
		then	save
		fi
		if test "$git"
		then	# its tag, for git describe
			# the old ones would keep old commits
			r=${v% *}
			case $r in
			refs/tags/*)
				git tag | xargs git tag -d >/dev/null
				r=+$r:$r;;
			# the branch may have gone on since
			refs/heads/*)
				r=${v#* }
			esac
			# submodules can name theirs relative to origin
			git config remote.origin.url $git
			git fetch -q --depth 1 origin $r
			new=`git rev-parse FETCH_HEAD^{commit}`
		else	# in $D, as a large source overfills /tmp
			# --sparse, as skip's are outside the checkout
			# 1: into one pack at once, not a file for each
			mkdir $D/s
			url=`echo "$url" | sed 's/\*/$i/g'`
			for i in $v
			do	eval "unpack \"$url\" -C $D/s \
					${tar:---strip-components 1}"
			done
			new=`export GIT_INDEX_FILE=$D/i \
					GIT_WORK_TREE=$D/s
				git -c core.bigFileThreshold=1 \
					add --sparse -Af \
				&& git write-tree \
				| xargs git commit-tree -m "$v"`
			rm -rf $D/s $D/i
		fi
		# quoted: empty, as a full disk leaves it, it is HEAD
		git branch -f upstream "$new"
		# not before: cut short, the old source would pass for v
		git config makeall.version "$v"
	fi
	>.git/building
	trap 'doas rm -rf $D $N
		cd $S/$P/src && test -f .git/building &&
		eval "$undo" && echo failed >.git/building' 0
	if ! $on 2>/dev/null
	then	# o: the release they are on, the first commit there is
		o=`git rev-list --max-parents=0 master 2>/dev/null` || :
		if [ "$on" != false -a "$o" ]
		then	git rebase -q --onto upstream $o master || {
				# which may say that its time is over
				git show -s REBASE_HEAD
				rm .git/building
				die "$p: fix the conflict in $P/src," \
					'then git rebase --continue'
			}
		else	git config makeall.saved patches
			git checkout -qfB master upstream
			set -- ../*.patch
			if [ -f "$1" ] && ! git am -q "$@"
			then	git config makeall.saved ''
				rm .git/building
				die "$p: fix the conflict in $P/src," \
					'then git am --continue'
			fi
			save
		fi
		# force: a cut leaves its number, which another may have now
		git gc -q --force
	fi

	# git's patterns, not the shell's
	case $skip in
	?*)	set -f
		k=`for s in $skip
			do	case $s in
				!*)	echo /${s#!};;
				*)	echo "!/$s/*"
				esac
			done`
		git sparse-checkout set --no-cone '/*' $k
		set +f
	esac
	git clean -ffdxq
	# one time for all, or made files look older than their sources
	# in git, a finished configure than its configure.ac
	if [ "$url" -o -f configure ]
	then	find . -exec touch -r . {} +
	fi
fi

case $opt in
-[br])	;;
*)	case $static in
	musl)	CC=/usr/lib/build/musl-gcc CPPFLAGS= LDFLAGS=-static
	esac
	# where /usr/lib/build/cc keeps what it compiled, for each compiler
	# apart: what gcc says of itself has the sum of its own parts in it
	# not OBJ, as make passes it on to a makefile that has its own
	CCOBJ=$S/obj/`{	for i in c c++
			do	/bin/gcc -v -x $i -S -o /dev/null /dev/null
			done
			as --version
		} 2>&1 | cksum | sed 's/ .*//'`
	mkdir -p $CCOBJ
	I=$PWD/i
	PKG_CONFIG_PATH=$I/lib/pkgconfig:$I/usr/lib/pkgconfig:$D/lib/pkgconfig
	export CCOBJ PKG_CONFIG_PATH
	# those of / that a recipe copies to
	l='bin etc lib usr/games usr/lib/build usr/man/man1 usr/man/man5
		usr/man/man6 usr/man/man7 usr/man/man8'
	(cd $D; mkdir -p $l)
	# its source is no part of it
	>$N/parts
	# apart, as a recipe may use these names
	(build)
	# where it copied nothing
	(cd $D; rmdir -p $l 2>/dev/null) || :
	cd $S/$P
	if test "$git$url"
	then	git -C src checkout -qf
		git -C src clean -ffdxq
		rm src/.git/building
	fi
esac

if test "$opt" != -b
then	cd $D
	# the release moved or dropped them, or never had them
	for f in $rm
	do	test -f "$f" -o -d "$f" -o -h "$f" -o "$opt" = -r ||
		echo "$p: rm: no $f"
	done
	# -h, as a link may have lost its program (captoinfo, tic)
	for f in $rm
	do	test -f $f -o -h $f &&
		rm -f usr/man/man?/${f##*/}.[0-9]*
	done
	rm -rf usr/lib/locale usr/lib/doc usr/lib/info usr/lib/gtk-doc \
		usr/lib/help lib/systemd usr/lib/systemd \
		lib/udev usr/lib/udev usr/lib/sysusers.d \
		usr/lib/tmpfiles.d etc/bash_completion.d \
		usr/lib/bash-completion usr/lib/fish usr/lib/zsh \
		etc/profile.d usr/lib/metainfo usr/lib/gdb \
		usr/lib/gettext usr/lib/vala lib/cmake lib/pkgconfig \
		usr/lib/aclocal tmp/* bin/*-config \
		usr/man/man1/*-config.1 $rm
	find . -name '*.la' -exec rm {} +
	# what stays needs its names, not its debugging tables
	# D: nor the dates of its members, by which it would always differ
	for a in `find . -name 'lib*.a' ! -name libc.a -print`
	do	if [ -f ${a%.a}.so ]
		then	rm $a
		else	strip -gD $a
		fi
	done
	# whatever its build passed the linker: libtool drops -s
	# strip refuses a script, harmlessly
	# writable, or strip fails on it
	find . -type f \( -perm -100 -o -name '*.so*' \) \
		-exec chmod u+w {} + \
		-exec strip --strip-unneeded {} + 2>/dev/null || :

	# a makefile can have options of its own
	for f in `test -z "$static" || find . -type f -perm -100 -print`
	do	readelf -d $f 2>/dev/null | grep -q NEEDED &&
		die "$p: static, says its recipe, and it is not: ${f#.}"
	done

	# libz.so.1, its soname, not libz.so.1.3.1
	for f in lib/lib*.so*
	do	test -h $f && continue
		s=`readelf -d $f 2>/dev/null |
			sed -n 's/.*(SONAME).*\[\(.*\)\]/\1/p'`
		test "`readlink lib/$s 2>/dev/null`" = ${f#lib/} ||
		continue
		# or mv sees one file, and does nothing
		rm lib/$s
		mv $f lib/$s
	done
	# no libz.so: ld, patched, takes -lz to the newest libz.so.N
	find . -path './lib/lib*.so' -type l -exec rm {} +

	# a link has the page of its program
	for f in bin/* etc/*
	do	test -h $f || continue
		t=`readlink $f`
		for m in usr/man/man?/${t##*/}.[0-9]*
		do	n=${m%/*}/${f##*/}.${m##*.}
			test -f $m -a ! -f $n && ln -s ${m##*/} $n
		done
	done
	# what is written here has nothing without a reason
	# section 3 of others is of their libraries, and ours of C's
	case $git$url in
	?*)	rm -rf usr/man/man3
		find . -depth -type d -exec rmdir {} + 2>/dev/null || :
	esac
	for m in usr/man/*
	do	case $m in
		usr/man/man*|*\*)	;;
		*)	rm -r $m
		esac
	done
	# BSD's language for a page, and groff's, become that of man(7)
	for m in usr/man/man?/*
	do	test -f $m -a ! -h $m || continue
		$S/cmd/troff/toman $m >$N/page
		cmp -s $N/page $m || cp -f $N/page $m
	done
	cd $S/$P
	# text is its own source, as in v7, and not the result of a build: what
	# lies beside the recipe as in / is a link there, if build made none
	# files alone: what later came into a link would go into the sources
	find bin etc usr ! -type d -print 2>/dev/null | while read f
	do	test -f $D/$f && continue
		mkdir -p $D/${f%/*}
		ln -sf $S/$P/$f $D/$f
	done
fi

# or a list that breaks off would pass for whole: what it lacks is deleted
# not before, as a recipe may end a pipe early
set -o pipefail
if test "$opt" != -b
then	(cd $D; find . ! -name . -print | sed s/.// | sort) >files.new
	test -s files.new || die "$p: its build has made no files"
	grep -Ev -e '^/(bin|boot|etc|lib)(/|$)' \
		-e '^/usr/(doc|games|include|lib|man|pub|spool)(/|$)' \
		-e '^/(dev|mnt|proc|sys|tmp|usr|usr/bin)$' files.new &&
	die "$p: these files break the layout"
	c=`(cd $D; find . ! -type d -print) | sed s/.// | sort |
		comm -12 - $N/others`
	case $c in
	?*)	die "$p: other packages install these too:" $c
	esac
	# chown clears the setuid bit
	s=`find $D -type f -perm -4000 -print`
	doas chown -R 0:0 $D
	case $s in ?*) doas chmod u+s $s; esac
fi
case $opt in
-[bfr])	;;
*)	# can the system do with it what it does now
	# as after a login, and with a full share of the processor
	# or what is slow would pass for what hangs
	trap 'rm -r $N files.new
		echo "$p: not installed, but left in $D" 1>&2' 0
	echo 0 2>/dev/null >/proc/self/autogroup || :
	(cd $S; unset CC LC_ALL MAKEFLAGS; PATH=/bin; tests/new $D)
	trap 'doas rm -rf $D $N' 0
esac

# what is there, and the same: tar has \040 for a blank, \133 for [
o='!all,mode,uid,gid,type,link,size,cksum'
for i in $D /
do	sed s/.// files.new | tar -cnf - --format=mtree \
		--options "$o" -C $i -T - 2>/dev/null || :
done | sort | uniq -d | sed -n '/^\.\//{
	s|^\.\([^ ]*\) .*|\1|
	s/\\040/ /g; s/\\133/[/g
	p
}' | sort >$N/same
case $opt in
-cmp)	# one that is new here has no files yet
	{	cat files 2>/dev/null || :
		cat files.new
	} | sort -u | comm -23 - $N/same >$N/differ
	rm files.new
	test ! -s $N/differ && exit
	sed "s/^/$p: differs: /" $N/differ
	# as v7's did, it leaves the new ones to look at
	# the next makeall clears them
	trap 'rm -r $N' 0
	die "$p: the new files are in $D"
esac

# links take no time, but FAT, in /boot, has none
# 700, as an old setuid program may have a hole
# no version, where the last run was cut before it wrote one
# a -b that was cut short has it in old already
# and a turn leaves there the release before
test -f files && doas sh -ec 'case $1 in
	-[bt])	if [ -s old/.files ]
		then	exit
		fi;;
	*)	rm -rf back
	esac
	rm -rf old
	mkdir -m 700 old
	while read f
	do	if [ -d "$f" -a ! -h "$f" ]
		then	mkdir -p "old$f"
		elif [ -f "$f" -o -h "$f" ]
		then	ln -P "$f" "old$f" 2>/dev/null ||
			cp -P "$f" "old$f"
		fi
	done
	cat version 2>/dev/null >old/.version || test ! -f version
	if [ -f parts ]
	then	cp parts old/.parts
	fi
	# last, and whole: it says that all is there
	cp files old/.new
	mv old/.new old/.files' sh $opt <files
# a new directory moves whole, with its files
# what is the same stays: no cut may find /bin/sh, a link, not there
# and no program that runs it seems to need a new start
# a link that mv follows goes first: to a directory, or the same file
# in /boot, a FAT: the old kernel first, each synced before the next
{	grep ^/boot/o files.new || :
	comm -23 files.new $N/same
} | doas sh -ec 'while read f
	do	test -d "$f" -a -d "$1$f" -a ! -h "$1$f" && continue
		test -f "$1$f" -o -d "$1$f" -o -h "$1$f" || continue
		if test ! -h "$f" -o ! -h "$1$f"
		then	test "$1$f" -ef "$f" && continue
		else	case `readlink "$f"` in
			`readlink "$1$f"`)	continue
			esac
		fi
		test -h "$f" -a -d "$f" -o "$1$f" -ef "$f" && rm "$f"
		mv -f "$1$f" "$f"
		case $f in
		/boot/*)	sync
		esac
	done' sh $D
# what others have stays, and so do libraries, in gone, till the end
# but with -b, as ld takes the newest
if [ -f files ]
then	comm -13 files files.new | comm -23 - $N/others >$N/new
	comm -23 files files.new | comm -23 - $N/others >$N/gone
	l='^/lib/lib[^/]*\.so\.'
	# 1 is none found, 2 a disk with no room for the list
	grep $l $N/gone >>$S/gone || test $? = 1
	sort -u $S/gone | comm -23 - files.new >$N/libs
	cat $N/libs >$S/gone
	case $opt in -b) l='^$'; esac
	grep -v $l $N/gone >$N/libs || test $? = 1
	mv $N/libs $N/gone
	sort -r $N/gone | doas sh -c "$del"
	for k in new gone
	do	d=x
		while read f
		do	case $f in
			$d/*)	;;
			*)	echo "$p: $k: $f"
				d=$f
			esac
		done <$N/$k
	done >>${NEWS-/dev/fd/1}
fi
mv files.new files
# what its recipe unpacked, for tests/alpine
test "$opt" = -r || grep . $N/parts >parts || rm -f parts

case $opt in
-b)	x=`doas cat old/.version`
	test "$x" = "$v" || echo "$x" >bad;;
-r)	;;
*)	test "$v" = "$b" || rm -f bad
	# a turn does not say how long a release takes
	case $opt in
	-t)	touch time;;
	*)	expr `date +%s` - $w >time || :
	esac
	if test "$git$url"
	then	cd src
		save
		cd ..
	fi
esac
# last, and on the disk: a power cut empties new files for half a minute
sync
# with -r, and in its turn, it keeps its time
# or what holds a copy of p is built again
case $opt in
-[rt])	;;
*)	echo "$v" >version
esac
case $opt in
-b)	# at once, or what is left of it would pass for work to do
	doas mv back old/.back
	doas rm -rf old/.back
esac
cd $S
up || :
exit
}
