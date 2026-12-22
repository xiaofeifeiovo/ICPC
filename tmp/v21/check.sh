#!/bin/bash
# check.sh readable.cpp compressed.cpp : AGENTS.md section 6 items 1-4
cd "$(dirname "$0")/../.."; D=$(mktemp -d tmp/v21/chk.XXXX); RD=$1; SB=$2; set -e
echo "size LF $(wc -c < $SB) CRLF $(( $(wc -c < $SB) + $(wc -l < $SB) ))"; ! LC_ALL=C grep -nP '[^\x00-\x7F]' $SB
g++ -O2 -std=c++17 $RD -o $D/r & g++ -O2 -std=c++17 $SB -o $D/s; wait
for f in samples/sample{1,2}.in bench/cases/{01,02,03,04,05,22,30}_*.in; do $D/r < $f > $D/a; $D/s < $f > $D/b; cmp $D/a $D/b && echo "same $(basename $f)" || true; done
W="-Wall -Wextra -Wshadow -Werror -Wno-misleading-indentation"
for std in c++17 c++20 c++23; do g++ -O2 -std=$std $W -fsyntax-only $SB; done
for std in gnu++17 gnu++20; do g++ -O2 -std=$std -D_GNU_SOURCE $W -fsyntax-only $SB; done
for o in -pedantic -fsigned-char; do g++ -O2 -std=c++17 $W $o -fsyntax-only $SB; done; echo "static ok"
for tl in 0.12 1.5; do
g++ -O1 -g -std=c++17 -fsanitize=undefined,address -fno-sanitize-recover=all -D_GLIBCXX_ASSERTIONS -DTIME_LIMIT_SEC=$tl $SB -o $D/ub
L="samples/sample1.in samples/sample2.in $(ls bench/cases/{01,04,14,17,18,22,24,27,28,30,32}_*.in)"; [ $tl = 1.5 ] && L="$(ls bench/cases/{05,06,09,10,14,18,21,24,26,27,28,29,31}_*.in) $EXTRA"
for f in $L; do $D/ub < $f > $D/o 2> $D/e || echo "RC! $f"; [ -s $D/e ] && { echo "STDERR $f"; head -5 $D/e; }; ./local_scorer $f $D/o | grep -qx 'valid: yes' || echo "INVALID $tl $f"; done; echo "ubsan $tl done"; done
g++ -O2 -std=c++17 -DTIME_LIMIT_SEC=0.08 $SB -o $D/q; for f in bench/cases/{29,30,28,16,27}_*.in; do /usr/bin/time -f "%es" $D/q < $f > $D/o; ./local_scorer $f $D/o | grep -E "valid" ; done
rm -rf $D
