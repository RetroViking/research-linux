#!/bin/sh
# man [section] name ...: each name's pages, from every section unless one is given, as
# v7's man showed them, with mandoc in nroff's place and less to page them
sec= all=
cd /usr/man
for i
do	case $i in
	[0-9]*)	sec=$i ;;
	*)	fil=`echo man$sec*/$i.[0-9]*`
		case $fil in
		*\*)	echo $i not found >&2 ;;
		*)	all="$all $fil"
		esac
	esac
done
case $all in ?*) mandoc $all | less; esac
