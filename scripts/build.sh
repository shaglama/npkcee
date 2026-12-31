#!/bin/sh
# Build one program: scripts/build.sh PROGRAM.npk [-O0]
#
# The result is build/PROGRAM, or build/PROGRAM.O0 for the unoptimised build. This is
# the build of record: npkg can only build Nitpick itself (WORKSPACE.md).
set -eu
. "$(dirname "$0")/common.sh"

[ $# -ge 1 ] || die "usage: scripts/build.sh PROGRAM.npk [-O0]"
scripts/toolchain.sh
LLC=$(llvm llc)
LLD=$(llvm ld.lld)
out=build/$(basename "$1" .npk)
mkdir -p build
if [ "${2:-}" = -O0 ]; then
    out=$out.O0
    .nitpick/build/npkc "$1" -o "$out.ll" --extra-picky=no-wildx
    $LLC -O0 -filetype=obj -relocation-model=static "$out.ll" -o "$out.o"
else
    OPT=$(llvm opt)
    SPLIT=$(llvm llvm-split)
    .nitpick/build/npkc "$1" -o "$out.ll" --extra-picky=no-wildx
    $OPT -O2 "$out.ll" -o "$out.bc"
    # Once it's optimized, each function is translated by itself, and llc is several times as fast with parts of the program side by side. There
    # are eight on every machine, so that the same program comes out.
    rm -f "$out".part*
    $SPLIT -j 8 "$out.bc" -o "$out.part"
    running=
    for i in 0 1 2 3 4 5 6 7; do
        $LLC -O2 -filetype=obj -relocation-model=static "$out.part$i" -o "$out.part$i.o" &
        running="$running $!"
    done
    for one in $running; do wait "$one" || die "llc couldn't translate a part of $1"; done
    $LLD -static -o "$out" "$out".part?.o .nitpick/build/npkrt.o
    exit 0
fi
$LLD -static -o "$out" "$out.o" .nitpick/build/npkrt.o
