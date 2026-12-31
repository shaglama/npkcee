#!/bin/sh
# Build one program: scripts/build.sh PROGRAM.npk [-O0]
#
# The result is build/PROGRAM, or build/PROGRAM.O0 for the unoptimised build. This is
# the build of record: npkg can only build Nitpick itself (WORKSPACE.md).
set -eu
. "$(dirname "$0")/common.sh"

[ $# -ge 1 ] || die "usage: scripts/build.sh PROGRAM.npk [-O0]"
scripts/toolchain.sh
NPKC=.nitpick/build/npkc.fast
[ -x $NPKC ] || NPKC=.nitpick/build/npkc            # a checkout of somebody's own can have only that
out=build/$(basename "$1" .npk)
mkdir -p build
if [ "${2:-}" = -O0 ]; then
    out=$out.O0
    $NPKC "$1" -o "$out.ll" --extra-picky=no-wildx
    "$(llvm llc)" -O0 -filetype=obj -relocation-model=static "$out.ll" -o "$out.o"
    "$(llvm ld.lld)" -static -o "$out" "$out.o" .nitpick/build/npkrt.o
else
    $NPKC "$1" -o "$out.ll" --extra-picky=no-wildx
    "$(llvm opt)" -O2 "$out.ll" -o "$out.bc"
    in_parts "$out.bc" "$out" .nitpick/build/npkrt.o
fi
