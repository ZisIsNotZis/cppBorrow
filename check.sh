#!/bin/sh
set -eu
export LC_ALL=C

baseline=
if [ "$#" -ne 0 ]; then
    if [ "$#" -ne 2 ] || [ "$1" != --baseline ]; then
        echo 'Usage: sh check.sh [--baseline PUBLIC_CHECKOUT]' >&2
        exit 2
    fi
    baseline=$(cd "$2" && pwd -P)
fi
cd "$(dirname "$0")"
cxx=${CXX:-g++}
std=${STD:-c++17}
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

compile() {
    "$cxx" "-std=$std" -Wall -Wextra -pedantic -Werror -fno-elide-constructors "$@"
}

"$cxx" --version | sed -n '1p'
echo "Mode: $std; -fno-elide-constructors"
awk '{ sub(/\r$/, "") }
     /^```cpp$/ && !inside { inside = 1; next }
     /^```$/ && inside { exit }
     inside { print }' README.md > "$work/readme.cpp"
test -s "$work/readme.cpp"
compile -I. "$work/readme.cpp" -o "$work/readme"
output=$("$work/readme")
[ "$output" = '42 7' ]
printf 'PASS: README example printed %s\n' "$output"

compile -I. tests/normal.cpp -o "$work/normal"
"$work/normal"
compile -I. tests/rvalue.cpp -o "$work/rvalue"
"$work/rvalue"

if compile -I. -fsyntax-only tests/borrow-move-rejected.cpp > "$work/negative.log" 2>&1; then
    echo 'Unexpected: .move() on a borrow compiled' >&2
    exit 1
fi
cat "$work/negative.log"
grep -q 'error:.*no member named.*move' "$work/negative.log"
echo 'PASS: .move() on a borrow rejected'

compile -I. -fsyntax-only tests/lifetime-unchecked.cpp
echo 'PASS: escaping and temporary borrows both compile (not executed)'

if [ -n "$baseline" ]; then
    compile -I"$baseline" tests/rvalue.cpp -o "$work/baseline-rvalue"
    status=0
    "$work/baseline-rvalue" || status=$?
    if [ "$status" -ne 42 ]; then
        echo "Unexpected baseline status: $status; expected 42" >&2
        exit 1
    fi
    echo 'PASS: public baseline failed the rvalue-source control safely'
fi
