# Stages

From the [round 2 plan](../research/round2/05-MASTER-PARALLEL-EXECUTION-PLAN.md), with what's done. What was changed from the plan, and why, is in [CHANGES.md](CHANGES.md).

| Stage | What | State |
|---|---|---|
| 0 | the build, and the tables all parts share | done, but for `npkg`, which can't build npkcee ([WORKSPACE.md](../WORKSPACE.md)) |
| 1 | a whole compiler for programs of numbers, pointers and calls | done |
| 2 | structs, unions, bit-fields, initializers, the calling rules, `va_arg`, inline assembly, labels as values | done |
| 3 | conformance: c-testsuite, the torture tests, debug information, NIKOS | c-testsuite 220 of 220, torture tests 1,673 of 1,695, debug information compared with Clang's in gdb, and NIKOS's own tests on npkcee's code |
| 4 | scale: random programs, Lua, SQLite, chibicc, DOOM | Lua, SQLite, chibicc, DOOM and random programs done. 100,000 damaged programs in one go: npkcee itself failed on none |
| 5 | chibicc through npkcee rebuilds itself, the `--elide` build, and the independent audit (WP-47), which is for another model family | the first is done, and the audit has been, on 26 December ([answers](AUDIT-ANSWERS.md)). `--elide` needs `npkg` |

## Next

1. Planted faults: mistakes put into npkcee on purpose, to see that the tests notice. In the second round of 111 they noticed 59 of the 107 that built. Tests for what got past them found seven mistakes of npkcee's own, all corrected: in `#embed`, the types of an enum's constants, `typeof_unqual` of arrays, the spaces that `#` shows, transparent unions, `goto` in a `({ })` with cleanups, and `__float128`. In the third round of 130, with those tests, they noticed 94 of the 123 that built (76 %), and in the fourth, other ones again, 92 of 124 (74 %). Tests for the rest that can matter are in `tests/run/small_things.c`, `tests/precedence.py`, `tests/type_texts.py`, `tests/long.py`, `tests/run/round_four.c`, `tests/run/letters.c` and `tests/command.py`.
2. Proofs with Z3: the operators, bit-fields and conversions of constants are done. Not yet: adding, multiplying and dividing constants, and the calling rules.
3. More random programs: 10,000 of npkcee's own have been compared, and 1,400 of Csmith's.
4. `-fstrict-aliasing` from `-O2` on without being asked, as in GCC and Clang? It makes loops over arrays in structs quicker, and programs that break C's rule about it do something else then, without a word. Now it's only there for those who ask.

## Open

What's known to be missing, on 1 January 2027. npkcee gives an error for what it doesn't have, but for the ones marked *quiet*.

| What | State |
|---|---|
| Adding, multiplying, dividing and rounding constants | tested with 1.2 million numbers and by `tests/softfloat.py`, and not proved: Z3 doesn't come to an end |
| The independent audit (WP-47) | done on 26 December for commit `269c5d5`, with [this brief](AUDIT.md). It found seven things, six of them *quiet* wrong results, which are corrected: [the answers](AUDIT-ANSWERS.md). The rebuild has yet to be done again by the auditor |
| `--elide` | needs `npkg`, which can't build npkcee ([WORKSPACE.md](../WORKSPACE.md)) |
| A struct of variable size among the arguments after `...` | not there: LLVM can't pass one as GCC does. As a parameter it's fine |
| What else C2y may get | `if` with a declaration, named loops, `0o17`, `_Countof`, escapes with braces and `_Defer` are there |
| Variables of the whole program that are a register: `register long sp asm("rsp");` | there for `rsp`. LLVM can't keep any other register of x86-64 out of use |
| AVX-512 and later | there, with all sets up to AMX and AVX10.2. As with Clang, a vector of 32 or 64 bytes that's a named parameter of a function with `...` isn't passed as GCC does it |
| `-Wpedantic` and `-pedantic-errors` | there, and the same as GCC's for 715 lines in five versions of C. Other rare extensions can still be taken without a word (*quiet*) |
| Warnings | those of `-Wall`, `-Wextra`, `-Wtraditional` and many more are there. Pointers are followed from one statement to the next, and numbers aren't, so GCC finds some that depend on those. Not yet: what `-fanalyzer` finds |
| OpenMP | there, with what GCC 15 has of 5.1, 5.2 and 6.0. Not yet, and not in GCC either: `interchange`, `begin declare variant`, and tiles of loops of which an inner one isn't as long every time |
| OpenACC | there, for the processor that the program runs on. Not yet: a vector of `long double`, which one of GCC's tests has |
| `-m32` and `-m16` | there. A `__float128`, `_Decimal128` or vector on the stack of a `stdcall` function is refused, since LLVM miscounts there |
| What's refused with a message: `-fgnu-tm`, `-fharden-control-flow-redundancy`, `-fstrub=`, `-gctf`, `-gbtf`, `-fstack-limit-register=`, `-mrecord-mcount`, `-mx32` and a few more | not there, mostly since LLVM has no words for them |
| GCC's `__builtin_apply`, `__builtin_apply_args` and `__builtin_return` | not there |
| The tests in `tests/*_known.txt` | each has its reason beside it |

After that: a game inspired by DOOM, once in Nitpick and once in C, with the C built by npkcee and by a standard compiler, and all of them compared.

## The contracts

The plan freezes `src/contracts/` with a tag, `v0.1.0-npkcee-contracts`. They've carried a whole compiler now, but the list above can still add to them, so nothing is frozen yet. Tags can't be pushed from where npkcee is being built.
