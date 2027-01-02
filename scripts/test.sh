#!/bin/bash
# All of npkcee's tests, or a shorter round of them.
#
#     scripts/test.sh            what every commit passes: about 12 minutes
#     scripts/test.sh --long     the real programs, more random ones and the whole of the torture tests too
#
# scripts/suites.sh fetches what isn't npkcee's own, once.
set -u
cd "$(dirname "$0")/.."
long=no
[ "${1:-}" = --long ] && long=yes
[ -d build/suites ] || { echo "run scripts/suites.sh first"; exit 2; }
out=$(mktemp -d)
bad=0
steps=0
# Several at a time, and what each says is shown when it ends. Most of them keep a few processors busy: three on a small machine, and one for every three.
most=$(($(nproc) / 3))
[ $most -ge 3 ] || most=3
step() {
    while [ "$(jobs -rp | wc -l)" -ge $most ]; do wait -n; done
    steps=$((steps + 1))
    alone "$@" &
}
alone() {
    local name=$1 said=$out/$steps; shift
    local from=$SECONDS
    { echo "== $name"; "$@" || { touch "$out/bad"; echo "== $name FAILS"; }; echo "   $((SECONDS - from)) s"; } > "$said" 2>&1
    grep -q "^nothing is tested" "$said" && touch "$out/$steps.nothing"
    cat "$said"
}
pick() { [ $long = yes ] && echo $2 || echo $1; }

alone "the compiler that builds it" scripts/toolchain.sh
step "build" scripts/build.sh src/npkcee_core.npk
step "build the command" scripts/build.sh src/npkcee.npk
step "build the number tests" scripts/build.sh tests/tools/softfloat_bits.npk
wait
[ -e "$out/bad" ] && { rm -r "$out"; exit 1; }
step "npkcee's own programs" tests/programs.py tests/run/*.c
step "programs for the i386, with -m32" tests/i386.py $(pick 1/20 1/1)
step "the command" tests/command.py
step "npkcee stopped half way" tests/stopping.py $(pick 6 40)
step "mistakes in C" tests/errors.py
step "programs of one line, against Clang and GCC" tests/lines.py
step "the headers on this machine" tests/headers.py $(pick 1/40 1/1)
step "limits" tests/limits.py
step "damaged C" tests/malformed.py $(pick 1000 20000)
step "c-testsuite" tests/programs.py build/suites/c-testsuite/tests/single-exec/*.c
step "floating constants, against Clang" tests/softfloat.py $(pick 20000 1000000)
step "what <math.h> gives in a constant, against GCC" tests/mathematics.py $(pick 2000 40000)
step "structs and calls, against Clang" tests/abi.py $(pick 200 10000)
step "structs and calls, against GCC" tests/abi.py $(pick 50 1000) 5000 --other gcc
step "structs and calls with -m32, against GCC" tests/abi.py $(pick 50 5000) 1 --m32 --other gcc
step "calls with -m32 that give back floating-point numbers in whole registers" tests/abi.py $(pick 50 2000) 1 --m32 --other gcc --no-387
step "attributes and options about calls with -m32, against GCC" tests/called.py $(pick 40 1000)
step "structs and calls in Windows' way, against GCC" tests/abi.py $(pick 50 1500) 1 --other gcc --ms
step "structs and calls with AVX, against Clang" tests/abi.py $(pick 100 3000) 1 --avx
step "structs and calls with AVX, against GCC" tests/abi.py $(pick 50 1000) 5000 --avx --other gcc
step "structs and calls with AVX-512, against GCC" tests/abi.py $(pick 50 1000) 500 --avx512 --other gcc
step "bit-fields without a name in calls" tests/unnamed.py
step "sums with complex numbers, against Clang" tests/complex.py $(pick 2000 40000)
step "macros and #if, against Clang and GCC" tests/random_pp.py $(pick 100 1000)
step "programs with a stack in pieces, against GCC" tests/pieces.py $(pick 30 400)
step "assertions, against GCC" tests/assertions.py $(pick 200 3000)
step "headers of its own and the system's, against Clang and GCC" tests/random_headers.py $(pick 200 3000)
step "what the -W options and #pragma say of warnings, against GCC and Clang" tests/diagnostics.py $(pick 200 3000)
step "warnings, against GCC and Clang" tests/doubts.py $(pick 1000 20000)
step "warnings that few ask for, against GCC" tests/seldom.py $(pick 300 6000)
step "warnings of conversions that nobody wrote, against GCC" tests/conversions.py $(pick 2000 20000)
step "warnings in macros, beside a #pragma and for aliases, against GCC and Clang" tests/macros.py
step "types in messages, against Clang" tests/type_texts.py $(pick 1000 10000)
step "what GCC only compiles" tests/compiles.py $(pick 1/12 1/1)
step "what came with which C, against GCC" tests/pedantic.py
step "is what an argument does done, and once, against GCC and Clang" tests/effects.py
step "what the built-in functions give, against GCC and Clang" tests/values.py $(pick 4 100)
step "what's C and what isn't, against GCC and Clang" tests/takes.py $(pick 1/40 1/1)
step "what GCC takes and refuses" tests/diagnoses.py $(pick 1/25 1/1)
step "long programs that programs write" tests/long.py $(pick 3000 20000)
step "what atomic work promises, against Clang" tests/atomics.py
step "what accesses to memory promise" tests/accesses.py 500
step "pointers that move" tests/steps.py 200
step "conditions that are settled without optimization, as GCC does" tests/conditions.py $(pick 60 1500)
step "what asm asks for" tests/asm_words.py 500
step "asm that runs, against GCC" tests/asm_runs.py $(pick 40 2000)
step "which names a file has" tests/linkage.py 200
step "which operator goes first, against Clang" tests/precedence.py $(pick 1000 5000)
step "types beside types, against Clang" tests/type_pairs.py $(pick 3000 40000)
step "every operator between every two types of number, against Clang" tests/number_pairs.py $(pick 1 6)
step "volatile things that nothing shows, against Clang and GCC" tests/unseen.py
step "whole numbers of any width, against GCC" tests/wide.py $(pick 40 2000)
step "decimal floating point, against GCC" tests/decimals.py $(pick 20 1000)
step "OpenMP, and GCC's tests for it" tests/openmp.py $(pick --some "")
step "OpenACC, and GCC's tests for it" tests/openacc.py $(pick --some "")
step "lengths that have declarations in them" tests/declaring.py $(pick 200 3000)
step "functions inside others, against GCC" tests/nested.py $(pick 40 1500)
step "questions about the bits of numbers, against GCC" tests/bits.py $(pick 20 500)
step "rounding in four ways, against Clang" tests/number_pairs.py $(pick 2 20) 1 rounds
step "the values of bit-fields, against Clang" tests/bitfields.py
step "structs that are packed and aligned, against Clang and GCC" tests/layouts.py $(pick 400 10000)
step "structs with Windows' bit-fields, against GCC" tests/layouts.py $(pick 400 10000) 1 ms
step "structs whose size varies, against GCC" tests/varying.py $(pick 200 5000)
step "where the members of a struct are with -m32, against GCC" tests/layouts.py $(pick 400 10000) 1 low
step "the same with Windows' bit-fields" tests/layouts.py $(pick 400 10000) 1 ms low
step "structs inside others, against GCC" tests/layouts.py $(pick 400 10000) 1 inside
step "the same with -m32" tests/layouts.py $(pick 400 10000) 1 inside low
step "structs whose highest bytes come first, against GCC" tests/storage.py $(pick 100 3000)
step "MMX, SSE and AES, against Clang" tests/sse.py $(pick 4 30)
step "AVX, AVX2, FMA and F16C, against Clang" tests/avx.py $(pick 4 30)
step "AVX-512 and later, against Clang" tests/avx512.py $(pick 3 30)
step "all elements of a vector as one, against GCC" tests/avx512.py $(pick 6 40) 1 --other gcc --only reduce_
step "GCC's own names for instructions, and rare ones" tests/gnu_names.py $(pick 1 20)
step "the headers for AVX-512, as the script writes them" scripts/avx512.py --check
step "what the headers have only for x86-64" scripts/only64.py --check
step "every way out of a block, against Clang and GCC" tests/leaving.py $(pick 150 1500)
step "work with vectors, against Clang" tests/vectors.py $(pick 2000 40000)
step "how far things are promised to be aligned, against Clang" tests/aligned.py $(pick 2000 20000)
step "what gdb sees, against Clang" tests/debug.py
step "what variables hold, against Clang" tests/data.py $(pick 200 5000)
if python3 -c "import z3" 2> /dev/null; then step "proofs, for all values" tests/proofs.py $(pick operators "operators bits floats"); else echo "== no proofs without z3's Python package"; fi
step "random programs" tests/random_c.py $(pick 100 3000)
step "random structs, unions and arrays, against Clang and GCC" tests/shapes.py $(pick 60 2000)
step "the rarer parts of C inside each other, against GCC and Clang" tests/together.py $(pick 150 3000)
step "the same with -m32" tests/together.py $(pick 80 1500) 1 low
step "the same with functions inside others, and OpenMP" tests/together.py $(pick 80 1500) 1 nested openmp
step "designators, against Clang and GCC" tests/designators.py $(pick 200 5000)
step "large tables, against GCC and Clang" tests/tables.py $(pick 60 2000)
step "what time it is, in time zones and by rules, against the C library" tests/clock.py $(pick 300 9999)
step "the C library's checks of lengths, against Clang and GCC" tests/fortified.py $(pick 40 1000)
step "warnings of calls that write past the end, against GCC and Clang" tests/overflows.py $(pick 40 400)
step "what -fsanitize= finds, against Clang and GCC" tests/checks.py
step "how often each part of a program runs, against GCC" tests/coverage.py
step "options that make a program safer" tests/safer.py $(pick 50 1000)
step "options about processors, macros, sizes and profiles, against GCC" tests/options.py $(pick 400 5000)
step "programs with mixes of options that change nothing, against GCC" tests/mixes.py $(pick 250 5000)
step "what an object file says of each name, against GCC and Clang" tests/objects.py $(pick 60 2000)
step "a compiler that builds itself" tests/bootstrap.sh
if [ $long = yes ]; then
    step "real programs" tests/projects.sh
    [ -e build/nikos/bin/ikos-analyzer ] && step "NIKOS on npkcee's code" tests/nikos.py
    step "DOOM's pictures, against Clang" tests/doom.py
    step "programs by Csmith" tests/csmith.py 200
    step "GCC's torture tests" tests/torture.py
    [ -d build/suites/fujitsu ] && step "a tenth of Fujitsu's tests" tests/fujitsu.py --some
    [ -d build/suites/gcc-tests/gcc/testsuite/gcc.target/i386 ] && step "GCC's tests for x86" tests/gcc_x86.py
fi
wait
[ -e "$out/bad" ] && bad=1
nothing=$(find "$out" -name "*.nothing" | wc -l)
rm -r "$out"
[ $nothing = 0 ] || echo "$nothing of them had nothing to test with here: look for \"nothing is tested\"."
[ $bad = 0 ] && echo "All of them pass." || echo "Something FAILS."
exit $bad
