#!/bin/sh
# Run from any directory; requires a POSIX shell and C99 compiler.
# Usage: sh examples/c/run-regression-tests.sh
# Optional: CC=clang sh examples/c/run-regression-tests.sh
set -eu
src=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
trap 'exit 1' HUP INT TERM
compiler=${CC:-cc}
for name in cia402_statusword_decoder cia402_position_decode cia402_controlword_decode; do
    printf 'Building %s\n' "$name"
    "$compiler" -std=c99 -Wall -Wextra -Werror -pedantic \
        "$src/$name.c" -o "$work/$name"
    printf 'Testing %s\n' "$name"
    "$work/$name"
done
printf '%s\n' 'All three offline diagnostic regression programs passed.'
# Synthetic vectors only: no fieldbus, drive access or safety validation.
# A nonzero compiler or test exit status fails the entire run.
