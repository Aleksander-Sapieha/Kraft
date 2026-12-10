#!/bin/sh
set -eu

binary=$(realpath "${1:?Pass the path to the kraft binary}")
tmpdir=$(mktemp -d)
trap 'rm -f "$tmpdir/project/main.c" "$tmpdir/project/main.o" "$tmpdir/include/test.h" "$tmpdir/work/app"; rmdir "$tmpdir/project" "$tmpdir/include" "$tmpdir/work" "$tmpdir"' EXIT

mkdir "$tmpdir/project" "$tmpdir/include" "$tmpdir/work"

if output=$("$binary" 2>&1); then
    echo "Expected missing arguments to fail" >&2
    exit 1
fi
case "$output" in
    *"Usage: kraft <directory>"*) ;;
    *) echo "Missing usage message: $output" >&2; exit 1 ;;
esac

if output=$("$binary" "$tmpdir/missing" 2>&1); then
    echo "Expected missing directory to fail" >&2
    exit 1
fi
case "$output" in
    *"Failed to open directory."*) ;;
    *) echo "Missing directory error: $output" >&2; exit 1 ;;
esac

printf '#define TEST_VALUE 1\n' > "$tmpdir/include/test.h"
printf '#include <test.h>\nvoid _start(void) { for (;;) {} }\n' > "$tmpdir/project/main.c"

cd "$tmpdir/work"
output=$(CPATH="$tmpdir/include" "$binary" "$tmpdir/project" 2>&1)
case "$output" in
    *"Build successful:"*) ;;
    *) echo "Missing success message: $output" >&2; exit 1 ;;
esac
test -f app
