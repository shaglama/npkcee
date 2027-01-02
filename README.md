# npkcee

[![CI](https://github.com/shaglama/npkcee/actions/workflows/ci.yml/badge.svg)](https://github.com/shaglama/npkcee/actions/workflows/ci.yml)

A C compiler written in [Nitpick](https://github.com/alternative-intelligence-cp/nitpick). It reads C, writes LLVM IR, and LLVM 20 makes the program from that. It's for Linux on x86-64, and with `-m32` on the i386.

**Experimental:** it compiles real programs and passes their tests, but it's new: its first commit is from 24 December 2026. [An audit](roadmap/AUDIT-ANSWERS.md) of its second day found seven mistakes, which are corrected. There's [a brief](roadmap/AUDIT.md) for whoever wants to look for more.

## What it has

- **C89 to C23**, by default C17 with GNU's additions, and what's known of C2y: `_Defer`, `if` with a declaration, `_Countof`, loops with names. `-pedantic` says what isn't in the one that's followed.
- **GNU C** as real programs use it: statement expressions, inline assembly, vectors, functions inside others, labels as values, over a hundred attributes, and the built-in functions of GCC and of Clang.
- **MMX, SSE, AVX, AVX2 and AVX-512**, AES, SHA, FMA and the other sets of instructions with their functions in `<immintrin.h>` and by GCC's own names, `target(...)` and `ifunc`.
- **OpenMP**, with what GCC 15 has of 5.1, 5.2 and 6.0, and GCC's `libgomp`. **OpenACC** too, all of it done by the processor that the program runs on.
- **Numbers**: `__int128`, `_BitInt` up to 65,535 bits, `_Float16`, `__bf16`, `__float128`, complex numbers, and decimal floating point.
- **Checks** that go into a program: `-fsanitize=` for addresses, threads, leaks, memory without a value and C's own rules, `_FORTIFY_SOURCE`, stack protectors, and `--coverage`.
- **Warnings** with GCC's names, over 150 of them, and messages in plain words.
- **The options of `gcc` and `clang`**, so that `make CC=npkcee` works. One that would change what a program does and isn't there is refused.
- **NIKOS**: `--nikos-verify` has a static analyser look for mistakes [without running anything](#finding-faults-without-running-anything).

## Try it

You need git, [LLVM 20](https://github.com/alternative-intelligence-cp/nitpick/blob/main/INSTALL.md), and a C library with its headers (`libc6-dev` on Debian and Ubuntu).

```sh
scripts/build.sh src/npkcee_core.npk    # the compiler
scripts/build.sh src/npkcee.npk         # the command, which runs it, LLVM and the linker
build/npkcee -O2 hello.c -o hello
./hello
```

The first build fetches and builds the pinned Nitpick compiler, about two minutes. After that the compiler takes two, and the command a few seconds.

`npkcee` takes the options that `gcc` and `clang` have for the same things: `-c -S -E -o -O0 … -O3 -g -I -D -U -L -l -MMD -std= -shared -static -fPIC -pthread -fopenmp` and more. So `make CC=/path/to/build/npkcee` works for many programs. With `--target=x86_64-linux-musl` it uses musl's headers and library in place of glibc's.

Another linker or assembler can take the place of LLVM's: `--ld-path=`, `-fuse-ld=`, `--as-path=` and `-B`. `npkcee -print-programs` says which programs it runs, and [TOOLS.md](TOOLS.md) what each of them is given.

## How it's tested

Mostly by comparing it with GCC and Clang, which are asked and not copied. Each link is the test.

### Real programs

| | |
|---|---|
| [Linux](https://kernel.org) 6.12 | the kernel with its usual settings for x86-64 (`x86_64_defconfig`), 2,900 files and every warning an error, starts and runs programs. So does one with all of the kernel's own tests: 1,688 pass, and the only one that doesn't fails with GCC as well |
| Lua 5.4.7, LZ4, xxHash, QOI | pass their own tests |
| SQLite 3.50.4 | gives the same answers as when Clang builds it, and passes its `fuzzcheck`. Of the 393,745 tests in Tcl of its `veryquick` all but three pass, which fail with GCC too: Tcl 9.2 is newer than they are |
| [chibicc](https://github.com/rui314/chibicc), another C compiler | passes its tests, and builds itself: three generations of it are the same, byte for byte, and the same as when Clang builds the first |
| zlib, zstd, Brotli, cJSON, Jansson, Expat, PCRE2, libpng, LibTomMath, QuickJS, Janet, Wren, Tcl 9.2, Redis, and TinyCC | pass [their own tests](tests/projects.sh), at `-O0` and `-O2`: all of them, or the larger part that's run here. Redis is tested by the Tcl that npkcee built. In TinyCC's `tcctest.c` there's one `asm` that LLVM's assembler refuses |
| Python 3.12, git 2.47, Mbed TLS 3.6 | pass [their own tests](tests/projects.sh) at `-O0` and `-O2`: the 29,420 of git's that run here, all 26,960 of Mbed TLS's, and 489 of Python's 490 files of tests. The last one, about sockets, fails on the machine that was used when GCC builds Python as well. At `-O0` nine of them need more than the usual stack, as they do with Clang |
| 49 of Ubuntu's packages, among them PostgreSQL, OpenSSL, PHP, Perl, Ruby, bash, coreutils, util-linux, rsync, tar and GMP | build at `-O2`, and 39 pass their own tests, but for [a few](tests/packages_known.txt) that fail with GCC on the same machine too, or for a reason that isn't the compiler. Of the others FreeType, HAProxy, less, musl, nginx, OCaml and strace were only built, bash's tests don't say what fails, and newer versions of curl and Vim pass theirs, as said below |
| 80 more, from their own sources: glib, binutils, LibreSSL, wolfSSL, GMP, MPFR, GSL, FFTW, dav1d, flac, Opus, libxml2, libarchive, libuv, jemalloc, mimalloc, MicroPython, mruby, NASM, tcpdump, wget and others, and newer versions of the 49 | build at `-O2`, and the 60 of them whose tests were run pass those, but for what fails with GCC as well |
| Emacs, Vim, Erlang/OTP, FFmpeg, Mesa, curl, SDL 3, OpenSSH, Tor, tmux, Unbound, AWS-LC, s2n, liboqs, libaom, libvpx, x264, SVT-AV1, OpenJPEG, ImageMagick, raylib, systemd, libgit2, nghttp2, zlib-ng, pixman, ACPICA, OpenBLAS, PARI/GP, FLINT, igraph, SUNDIALS, Gambit Scheme, LuaJIT, Duktape, BLAKE3, SIMDe, yyjson, cglm, HDF5, SWI-Prolog, Chez Scheme, CLAPACK, GLPK, libffi, Capstone, wasm3, MoarVM with NQP and Rakudo on it, Guile, the Boehm collector, Nettle | build at `-O2`, and pass their own tests but for those that fail with GCC on the same machine too |
| Ghostscript 10.05, MuPDF 1.26 | draw the same as when GCC builds them: 19 documents in nine formats, and 240 in seven |
| Languages whose compilers write C: [Nim](https://nim-lang.org) 2.2, [V](https://vlang.io) 0.5, [Chicken Scheme](https://call-cc.org) 5.4, [ECL](https://ecl.common-lisp.dev) 24.5, GnuCOBOL 3.2 | Nim's and V's compilers build themselves, and Nim's is the same program each time. Of the files of tests for V's library 578 of 583 pass; four need TinyCC, and one fails with GCC as well. Chicken passes its tests, ECL its 18,974 and GnuCOBOL its 1,226 |
| Python's main branch of December 2026 | passes its 52,490 tests, with the interpreter that goes from instruction to instruction by `musttail` |
| Firmware and what starts a computer: SeaBIOS, EDK2's OVMF, U-Boot, GRUB, iPXE, Xen | SeaBIOS and OVMF start Linux in QEMU, Xen starts with Linux on it, iPXE passes its 12,846 tests, and U-Boot the same of its own as with GCC |
| [glibc](https://sourceware.org/glibc/) 2.43 | builds, all of it, programs run with that library, and of its 6,850 tests 11 more fail than with GCC: they count on calls that LLVM leaves out, since nobody uses what they do |
| [Wine](https://www.winehq.org) 12.0 | builds, 588 libraries, and runs programs for Windows. Of its own tests 375 programs for 58 of the libraries were run, without a screen: 20.5 million checks, with the results that the Wine has that GCC builds, but for tests that go on with a variable nobody gave a value. Its `gdiplus` needs `-ftrapping-math` for that |
| Valgrind | builds, and finds mistakes in programs |
| With `-m32`: QOI, xxHash, LZ4, Lua, chibicc, SQLite, zlib, zstd, Brotli, Jansson, Expat, PCRE2, libpng, cJSON, LibTomMath, QuickJS, Tcl, Mbed TLS, Python, git and Redis | pass the same tests as 32-bit programs |
| [DOOM](https://github.com/ozkl/doomgeneric), with [Freedoom](https://freedoom.github.io)'s data | five games of 3,000 pictures each, and [every picture](tests/doom.py) is the same as when Clang builds it |
| Headers | Of the 3,070 on the machine that was used, there's none that Clang takes and npkcee doesn't |

### Other people's tests

| | |
|---|---|
| [c-testsuite](https://github.com/c-testsuite/c-testsuite) | 220 of 220, at `-O0` and `-O2` |
| GCC 13's torture tests (the ones that run) | 1,674 of 1,695. [The rest, with the reason for each](tests/torture_known.txt): Clang 20 refuses or fails most of those as well |
| The programs that GCC's tests only compile | 1,898 of 1,927 at `-O0 -g` and `-O2`. [The rest](tests/compiles_known.txt) are mostly mistakes that Clang refuses too |
| GCC's tests of what a compiler takes, refuses and says (`gcc.dg`) | 5,531 of 5,876 are taken or refused as they should be, and give what they should. Most of [the others](tests/diagnoses_known.txt) want something that Clang doesn't have either |
| The tests of other C compilers | none of LLVM's 172 larger programs gives a wrong result, and those of Clang, TinyCC, lacc, cproc, 8cc, cake and slimcc (some 10,000 files) show no wrong result any more. What's refused is under "What it doesn't do" |
| [Fujitsu's](https://github.com/fujitsu/compiler-test-suite) 29,819 tests in C, CompCert's, and musl's [libc-test](https://wiki.musl-libc.org/libc-test.html) | give what they should, or what GCC or Clang gives as well. Of Fujitsu's, 398 are for another processor |

### The language, beside GCC and Clang

| | |
|---|---|
| Structs, calls and `...` | 10,000 random functions, called between npkcee's code and Clang's in both directions: no difference |
| Complex numbers | 60,000 random sums give what Clang's do, bit for bit, infinities and minus zeros included |
| Macros | 50,000 random uses of macros and of `#if` give the tokens that Clang or GCC gives, and the same spaces where `#` shows them. 3,000 files with [GNU's assertions](tests/assertions.py) go as with GCC |
| Headers that ask for each other | in 3,000 [random programs](tests/random_headers.py), the program's own headers and the system's: of 29,744 lines npkcee says which file they're from, and if that's the system's, as GCC or Clang does |
| Types | Of 80,000 pairs of random types, npkcee says which go together as Clang or GCC does |
| Long programs | with 20,000 cases, `else if`s, functions, strings, members or values in a random order in one go, or an interpreter with 250 `goto *`: right, and in seconds |
| Which operator goes first | 45,000 random expressions with few brackets are read as Clang reads them |
| Numbers | [every operator between every two of 23 types](tests/number_pairs.py), 116,000 uses in constants and at run time, and [84 kinds of bit-field, each used in 37 ways](tests/bitfields.py), give the types and values that Clang's do |
| Ways out of a block | break, continue, goto and return in 1,200 random functions with cleanups and arrays of variable length do what Clang's and GCC's do, in the same order. With `-fexceptions` so do 300 that are left from within a call, as by an exception of C++ or a cancelled thread |
| Structs, unions, arrays and pointers | 700 random programs about them do what Clang's and GCC's do, at `-O0` and `-O2` |
| Where a struct's members are | 10,000 [random structs](tests/layouts.py) with bit-fields, `packed`, `aligned` and `#pragma pack` have every bit where GCC puts it. So have 10,000 with Windows' bit-fields, 10,000 made of each other, all of these with `-m32` too, 5,000 with [an array of variable size](tests/varying.py), and 3,000 whose numbers have [their highest byte first](tests/storage.py) |
| Pointers that move | 1,000 [random programs](tests/steps.py), by every type of index, up and down, do what GCC's do, and with `-fwrapv-pointer` a pointer can leave what it points into |
| Lengths and constants with declarations in them | 3,000 [random programs](tests/declaring.py) such as `int a[sizeof(({ char b[3]; b; }))];`, up to four deep, give what GCC's give |
| Conditions that are settled early | Of 221 that GCC settles without optimization, such as `x + 1 == x`, npkcee does all but [three](tests/conditions.py), and 300,000 random ones have the right value |
| Values for designators | 960 [random programs](tests/designators.py) give the same bytes as Clang's or GCC's, and so do 1,300 with [large tables](tests/tables.py) whose values are in any order, for ranges, or given twice |
| The rarer parts of C inside each other | 4,300 [random programs](tests/together.py), 1,900 with `-m32` and 3,000 with functions inside others and OpenMP, with values of `({ })`, atomics, `_BitInt`, arrays of variable length, `goto *`, vectors, complex numbers, `cleanup` and more, each made of the others, give what GCC's or Clang's do at four levels of optimization. They found four mistakes in npkcee, now corrected, and seven in GCC, Clang and LLVM |
| Random programs | 10,000 of npkcee's own and 1,400 by Csmith, each run as npkcee and Clang build it. They found one mistake in npkcee, now corrected |
| What variables hold | 72,000 with random types and values: the same bytes in the object file as Clang's, after three mistakes were corrected |
| Names in the object file | [4,092 mixes](tests/linkage.py) of `static`, `extern`, `inline`, attributes, aliases, `#pragma weak` and `redefine_extname`: the same names, bound in the same way, as in Clang's or GCC's file |
| What an argument does | is done, and once, whether a function needs it or not: [2,000 calls](tests/effects.py) of every function that GCC or Clang has built in, of macros and of what can be worked out early, count what GCC's or Clang's do |
| What the built-in functions give | [60,000 calls](tests/values.py) of 595 of them, with constants and with variables, give what GCC's or Clang's give |
| Programs of one line | [93,000 of them](tests/takes.py) are made from lists: every operator with every two kinds of types, every two words of a declaration, every form of a first value, and constants where one is needed. Where GCC and Clang agree on whether that's C, so does npkcee, but for 900 where it's more lenient, mostly about what can be a constant. And [611 others](tests/lines), right ones and wrong ones: npkcee takes and refuses what Clang or GCC does, variables start with the same bytes and programs print the same, but for one that says why. Of [2,350 more](tests/lines/told.txt), each with its options, it refuses, warns of or says nothing about the same ones as GCC 15, but for 143 that say why |

### What goes beyond it

| | |
|---|---|
| OpenMP | All 633 of [GCC 15's own tests](tests/openmp.py) for it that are programs for this machine are right, and of 893 that are only compiled npkcee takes and refuses all but [76](tests/openmp_known.txt) as GCC does. In 13,000 random loops with every kind of schedule, tiles, and code between them, each turn is done once, with the right values. 1,500 random programs with tasks, threads and regions in each other do what GCC's do. `-fsanitize=thread` finds [the races between such threads](tests/checks/openmp.c) and doesn't take the rest for one, as it does with GCC and Clang, whose libraries for OpenMP it can't look into. So does [`-fsanitize=memory`](tests/checks/openmp_memory.c) |
| OpenACC | 1,000 [random programs](tests/openacc.py) do what GCC's do where there's no other device, and so do all but [three](tests/openacc_known.txt) of GCC 15's own 245. Of its 210 sources that are only compiled npkcee takes and refuses all but three as GCC does |
| The i386, with `-m32` | 15,000 random functions called between npkcee's code and GCC's, and 13,000 random structs, are the same, and so are 40,000 functions with [mixes of the attributes and options](tests/called.py) that say how to call them. Of GCC 13's 1,695 torture tests 1,676 go, and [the rest](tests/i386_known.txt) are mostly those that don't for x86-64 |
| Decimal floating point | 4,800 [random sums](tests/decimals.py) and conversions give GCC's bytes, as constants and when the program runs, and so do GCC's own tests that are programs |
| MMX, SSE to SSE4.2, AES, AVX, AVX2, FMA, F16C | [each of the 555 functions](tests/sse.py) up to AES and of the [410 others](tests/avx.py) gives what Clang's gives |
| AVX-512 and what came after it | So does [each of 3,900 functions](tests/avx512.py) of its first five sets. The other 1,300 are for processors that the machine used doesn't have: they come to the same instructions as with Clang |
| GCC's own names, and rare instructions | [1,183 names](tests/gnu_names.py) such as `__builtin_ia32_paddb128` give what GCC's give. The functions of AVX10.2, XOP, FMA4, Key Locker and others come to GCC's instructions, 968 of them. Of [GCC's 6,000 tests for x86](tests/gcc_x86.py) npkcee takes all but [195](tests/gcc_x86_known.txt) |
| Functions inside others | 1,500 random programs with GNU's functions inside functions, up to four deep, that use each other's variables, call each other, are passed on as pointers and jump out to labels, give the same as with GCC |
| A stack in pieces | With `-fsplit-stack` a thread begins with a small stack, and gets more where it needs it: [400 random programs](tests/pieces.py), hundreds of calls deep, count what GCC's do with a large one. With that option GCC's own crash in functions inside others, and some count wrong |
| Vectors | 40,000 random statements give what Clang's do, and vectors go in and out of 8,000 random functions as Clang's and GCC's do |
| `-fsanitize=` | In [146 cases](tests/checks.py), each compiled in two to four ways, the checks for addresses, threads, leaks, memory without a value and C's own rules say what Clang's or GCC's say, in the same words and on the same line. In 1,627 of GCC's torture tests they complain where GCC's and Clang's do, but for 2 |
| `--coverage` | gcov gives [the same numbers](tests/coverage.py) as for GCC's programs, line for line, and with `-fcondition-coverage` for each condition of a decision (MC/DC). lcov and gcovr read it as well |
| Options that make a program safer | [80,000 random sums](tests/safer.py) with `-ftrapv` end the program when the result doesn't fit, and only then. In 344,000 looks at variables in random functions, with jumps past their declarations, `-ftrivial-auto-var-init` had given them the right bytes. After a call, the registers that `-fzero-call-used-regs` is asked to clear hold nothing but the result, with each of its 13 kinds |
| Processors, macros, sizes and profiles | In [6,000 random mixes](tests/options.py) of `-march=`, `-msse4.2` and their like, npkcee refuses the same names as GCC and tells a program of the same instructions, 105 sets of them. So it does for each processor with `-m32`, from the i386 on. Other options change the same macros, sizes, stack frames and tables, programs with 6 GB of arrays run, and gprof counts the same calls |
| Options together | [8,000 random programs](tests/mixes.py) whose result is known, each with up to seven options about position, sections, profiles, stacks, checks and rounding at once, still have that result |
| What an object file says of a name | [10,000 names](tests/objects.py) of random variables and functions with attributes and options have the kind, size, binding, visibility, alignment and section that GCC or Clang gives them |
| Checks of lengths | [1,000 random programs](tests/fortified.py) with `_FORTIFY_SOURCE` at levels 1 to 3 write up to the end of 30 places each and past it. npkcee's never stop where neither GCC's nor Clang's do, and they stop where both do, but for one rare kind of pointer |
| Atomic work, and what LLVM is told about memory | [917 kinds of atomic work](tests/atomics.py) keep the order that Clang's code keeps, and [86,000 random accesses](tests/accesses.py) are as wide as Clang's and promise no more about their address. Mistakes in these are seldom seen when a program runs: one was found in each, and both are corrected |
| Assembly in C | [4,000 random `asm` statements](tests/asm_words.py) ask LLVM for the same registers, memory and constants as Clang's, and 2,000 [random programs](tests/asm_runs.py) with others do what GCC's do |
| `<math.h>` in constants | 60,000 [random calls](tests/mathematics.py) such as `static const double x = atan2(1, 3);`, in five sizes of number: npkcee works out those that GCC does, with the same bytes |

### Warnings

| | |
|---|---|
| Warnings | [48,000 random functions](tests/doubts.py) of one line: of npkcee's 36,863 warnings there are 24 on lines where neither GCC nor Clang has one, and it has all but 49 of the 24,226 that both have. On 917 files of real programs with `-Wall -Wextra` it has 3,483 of GCC's 3,579, and 26 that are only its own |
| Warnings of conversions that nobody wrote | 17,000 [lines](tests/conversions.py) have the same of `-Wconversion`, `-Wsign-conversion`, `-Wfloat-conversion` and `-Warith-conversion` as with GCC: each of 18 kinds of variable and bit-field is given what comes of every operator with every kind of number. So have 97 of 100 random expressions, up to three deep |
| Warnings in macros | [1,480 uses](tests/macros.py) of 156 doubtful expressions as they stand, in a macro's arguments, in what a macro stands for, in `assert` and beside a `#pragma` have a warning where GCC or Clang has one |
| Warnings of what's written past the end | Of [60,000 random calls](tests/overflows.py) to variables, members and by pointers, npkcee warns of all that GCC and Clang both warn of. Where only npkcee warns, the call is too long. Of as many random formats for `sprintf` it knows how much they make |
| `-W` options and `#pragma GCC diagnostic` | in 3,000 [random programs](tests/diagnostics.py) with both, npkcee warns, refuses or says nothing on the same lines as GCC or Clang |

### Itself

| | |
|---|---|
| Proofs | [Z3 proves](tests/proofs.py) that every operator on every pair of C's integer types gives what the standard says, for all values, and that 6,720 writes to bit-fields and packed members leave the same memory as Clang's code. Of npkcee's own arithmetic for `float` and `double` constants, comparing and converting are proved, and adding, multiplying and dividing aren't yet |
| Debugging | gdb says the same of npkcee's programs as of Clang's, word for word, in [four talks](tests/debug) about lines, scopes, variables and types, one of them with a program in assembly |
| [NIKOS](https://github.com/alternative-intelligence-cp/nikos), a static analyser | reads npkcee's code. Its own 436 tests in C have the right answers, but for two where [npkcee's code says more or less than Clang's](tests/nikos.py) |
| Being stopped | INT, TERM and HUP at any moment, to npkcee alone or to all that it runs: [no folder, no program and no half of a file](tests/stopping.py) is left |
| Broken C | 2,933 [mistakes](tests/errors) get the right message on the right line. Of 55,000 files damaged at random, 4 made npkcee itself fail. Both causes are corrected, and none of another 100,000 did. What can be in itself, [34 kinds of it](tests/limits.py), can be so 30,000 times: npkcee takes that, or says that it's too deep |
| Date and time | `__TIMESTAMP__` is right at [278,000 times](tests/clock.py) from 1901 to 2242, in 1,198 time zones, by as many random rules and with as many made-up files: it's what the C library says |

Programs built by npkcee run as fast as Clang's and GCC's at `-O2` ([tests/speed.py](tests/speed.py)): the optimizer is LLVM's in both of the first two. npkcee itself turns SQLite's 263,000 lines into LLVM IR in a second, with 80 MB. With LLVM's part of the work that's as long as Clang takes at `-O2`, and at `-O0` half as long again, which is less than GCC.

## What it doesn't do

- Anything but Linux on x86 processors.
- What GPUs and other devices could do for OpenMP and OpenACC: it's done by the processor.
- Clang's `ext_vector_type` and `matrix_type`.
- Counting on traps of floating point without being asked: `-ftrapping-math` does that, as with Clang. GCC has it on.
- A few options of GCC, such as `-fgnu-tm` and `-fstrub=`. One that would change what a program does is refused, and not left out without a word.

It says so when a program needs one of these: it doesn't guess.

## Finding faults without running anything

```sh
scripts/nikos.sh                               # builds NIKOS, once: 20 minutes
PATH=$PWD/build/nikos/bin:$PATH build/npkcee --nikos-verify program.c
```

That compiles the program and has NIKOS look for reads past the end, null pointers, divisions by zero, overflows, memory used after it's freed and more. `--sarif FILE` writes what it finds as SARIF.

## The tests

`scripts/suites.sh` fetches the programs and test suites that aren't npkcee's own (once, about 420 MB), and `scripts/test.sh` runs everything that a commit has to pass, in about 12 minutes. With `--long` it runs the rest too. Clang 20 and GCC are needed for those that compare.

GitHub runs `scripts/test.sh` for each push to `main` and each pull request ([ci.yml](.github/workflows/ci.yml)). `--long` and NIKOS are run by hand.

## More

- [roadmap/STAGES.md](roadmap/STAGES.md): what's done and what's next. [roadmap/CHANGES.md](roadmap/CHANGES.md): what was changed from the plan, and why.
- [research/](research): the plan, by Gemini, and its second round.
- [FINDINGS.md](FINDINGS.md): what npkcee found out about Nitpick, and about LLVM.
- [TOOLS.md](TOOLS.md): the programs that npkcee runs, and with what words.
- [WORKSPACE.md](WORKSPACE.md): the versions of everything.

It's written from the C standard, the x86-64 ABI and public documentation. No code comes from another C compiler.

## License

[Apache 2.0](LICENSE). GCC, Clang and their test suites are used to compare with, and nothing of them is in here.
