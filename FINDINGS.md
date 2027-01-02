# What npkcee found out

## About Nitpick

npkcee is a test of the language it's written in: 57,000 lines in 166 files, and programs of a quarter of a million lines to read. The compiler is the pinned one in [WORKSPACE.md](WORKSPACE.md).

**No wrong code has turned up.** Every wrong answer so far was npkcee's own mistake. When npkcee did go wrong inside, Nitpick's checks stopped it: 55,000 damaged C files ended in a message or a program, except for four, where the stack or the memory ran out, and there Nitpick's `failsafe` gave the exit code that says so.

1. **`npkg` can't build a project outside Nitpick's own tree.** The details are in [WORKSPACE.md](WORKSPACE.md). Without it there's no `npkg verify --record`, and so no way to an `--elide` build.
2. **A template takes `\n` as it stands.** In `` `…\n` `` the backslash and the n are two characters, and in `"…\n"` they're one. Nothing is said about it. npkcee writes `` `…` + "\n" ``. Every new writer of Nitpick is likely to meet this once, so a note from the compiler would save them the search.
3. **`is (c) : a : b` can't stand after an operator, or in a `for`'s range, without brackets.** nitsm83 found the same (its finding 2).
4. **A bare `break` in a `pick` arm is refused**, and the message says to name the loop. That's the opposite of C, where it would leave the switch without a word. It cost nothing, and saved at least one mistake.
5. **`raw f()` for functions that never fail.** Nearly all of npkcee's are `never fails`, so nearly every call has a `raw`, a `drop` or a `discard` in front: about 24,000 of them. It's clear and it's checked, but it's the largest part of the noise in the code.
6. **`nio_create` makes files that only their owner can write to**, whatever the umask: it asks for 0644, where C's `fopen` asks for 0666. So the group couldn't write to what npkcee made, even with a umask of 002. `nio_writer`, which would take a file that's opened in another way, isn't `pub`. npkcee takes the writer for standard output and gives it a file of its own (`src/driver/writing.npk`).
7. **An error of the system's can't be asked for its number.** Five of them have a name in the language, and "No space left on device" isn't one, so a program can only say that something can't be written, and not why. npkcee reads the number from the four bytes that such an `Error` is, through a `wild` pointer (`number_of` in `src/driver/writing.npk`). A cast, or a function in the library that gives the number or the words, would spare a program that.
8. **A writer whose last write failed keeps its memory**, and `nio` has nothing to let go of it. When the program then ends, the check for lost memory turns its exit code into 3. npkcee frees the buffer itself (`give_up`, in the same file).
9. **`pass is (c) : NIL : raw f();` in a function that returns NIL** isn't refused, and `npkc` writes LLVM IR for it that LLVM refuses: `alloca void`. An `if` does the same work.
10. **Two structs with one name in two modules, and a `List` of each.** Both can be there, as neither is `pub`. But `npkc` then writes two types called `List<Event>` into its LLVM IR, which LLVM refuses. Another name for one of them does.
11. **Two imported functions with one name** are only a warning (`NITPICK-RESOLVE-008`): the one that comes first is taken. If that isn't the one that was meant, the message after it is about its arguments.
12. **Giving a short string's memory back takes about 800 instructions**, by Valgrind's count for 5.3 million of them in one run of npkcee, more than it takes to get that memory. `npk_dalloc` looks for each address among the large blocks first, by halves (300 instructions), and then among the pieces for small ones (220), though nearly all are small. Asking in the other order, or remembering where the last one was, would save much of it. A program that makes a string of each character notices it: npkcee did in two places, and took twice the time for a file of Linux.
13. **What `+` makes of two strings is never given back, unless it's put in a variable.** In `t = a + b + c` that's what `a + b` gave, and in `f(a + b)` the argument. Nothing says so, not even the check for lost memory. A template, `` `&{a}&{b}&{c}` ``, or what a function returns is given back. [A program of ten lines](findings/lost_sums.npk) needs 1.6 GB where 8 MB would do. npkcee put its descriptions of checks together like that, and with `-fsanitize=undefined` and 20,000 of them it took all the memory there was.

What fitted well: `pick` over an enum that has to name every case, when a new kind of expression meant going through a list of errors rather than looking for the places; numbers that trap when they overflow, in a program that works out other programs' numbers; and the borrow checker, in code that grows lists while it reads them.

## About LLVM

**`va_copy` just before `va_end` loses the arguments.** [findings/va_copy.c](findings/va_copy.c). In LLVM 20.1.8, when a function copies its `va_list` and ends the first one with nothing between, the optimizer removes the `va_start` along with the `va_end`, and the copy is of nothing. The program is correct C: Clang 20 at `-O0` and GCC print 42, and Clang 20 at `-O1` and `-O2` prints whatever was in memory. npkcee isn't affected, since it copies a `va_list` as the 24 bytes it is. It isn't known here whether a later LLVM has it corrected, and it hasn't been reported from here.

**A product with zero that isn't zero.** [findings/times_nothing.c](findings/times_nothing.c). With vectors of two `int`s, one of them multiplied by a constant 0, LLVM 20.1.8's code generator can leave the other factor where the 0 should be. The optimizer's LLVM IR is still right, and `llc -O0` makes a right program of it; `llc -O2` doesn't. Clang 20 at `-O2` prints 2147483648 for 0, and so does npkcee. It turned up once in 40,000 random statements (`tests/vectors.py`), and npkcee does nothing about it. It isn't known here whether a later LLVM has it.

**`x - x` where numbers are rounded down.** [findings/minus_itself.c](findings/minus_itself.c). With `FENV_ACCESS` on and `FE_DOWNWARD` set, `3.0 - 3.0` is `-0.0`. LLVM 20.1.8's optimizer works it out early as `0.0`, since nothing had to be rounded, and it doesn't look at the sign. So Clang and npkcee print `0x0p+0` at `-O2`, and `-0x0p+0` at `-O0`. GCC 13 does the same at `-O2`.

**`-fzero-call-used-regs=all` clears a result too.** [findings/cleared_result.c](findings/cleared_result.c). To clear the registers of the x87, LLVM 20.1.8 puts eight zeros in them and takes them out again, whatever is there. A result of type `long double` is in one of those registers, so with Clang such a function gives NaN, at every level. With GCC 15 it's right. When such a function returns, npkcee asks LLVM only for the other registers, and clears these itself before the result goes there. It isn't known here whether a later LLVM has it corrected, and it hasn't been reported from here.

**The root of the wrong number.** [findings/masked_root.c](findings/masked_root.c). `_mm_mask_sqrt_ss(w, k, a, b)` is the root of `b`'s first element, with `a`'s others beside it. From `-O1` on LLVM 20.1.8 takes the masked `vsqrtss` for something whose operands can change places, as a sum's can, and gives the root of `a`'s element with `b`'s others. So do the functions with `maskz`, `_sd` and `_sh`. npkcee's headers name the instruction, so its programs are right.

**A `__bf16` that's lost between two calls.** [findings/lost_brain.c](findings/lost_brain.c). At `-O0`, for a processor without instructions for it, LLVM 20.1.8 rounds the `bfloat` that a call gives once more on its way into the next call, as if it were a `float`, and next to nothing is left. npkcee passes one as a `half` with the same bits, in the same register.

**A `__bf16` from the wrong register.** [findings/strict_brain.c](findings/strict_brain.c). With `FENV_ACCESS` on or `-frounding-math`, LLVM 20.1.8 has a `double` made into a `__bf16` by libgcc's `__truncdfbf2`, looks for the result in `eax`, and it's in `xmm0`. So 1.1 comes out as `000d` for `3f8d`, at every level and with Clang 20 too. From a `float` it's right. npkcee calls the function itself there.

**Numbers of more than 128 bits stop `llc` where the rounding can change.** `double f(_BitInt(200) x) { return x; }` with `FENV_ACCESS` on is "Unsupported library call operation!" with Clang 20.1.8, at every level, and so is the way back. npkcee has functions of its own for the first, and LLVM's plain instruction for the second, which only cuts off.

**Whether bits are zero.** [findings/zero_of_bits.c](findings/zero_of_bits.c). LLVM 20.1.8's optimizer takes the bits of one 16-bit type for the other, asks if that's zero, and makes an `and` of a floating-point number, which its code generator can't do. npkcee shifts such a number's bits into those of a `float`.

**Half of a union.** [findings/half_union.c](findings/half_union.c). A union of a `__float128` and a struct with a `double` and an `int` goes in one register for floating-point numbers and one for whole numbers, by the ABI's rules and with GCC. Clang 20.1.8 takes two for whole numbers, so code from the two compilers can't be put together. npkcee does as GCC.

**`urdmsr` with its registers the wrong way round.** For `urdmsr %rdi, %rax`, LLVM 20.1.8's assembler writes what GNU's has for `urdmsr %rax, %rdi`. By Intel's description GNU's is right. npkcee's `_urdmsr` has the bytes.

**A full disk kills LLVM's linker.** It writes to the program as a piece of memory, and when the disk has no more room, that's signal 7 or a request to report a bug, and a file such as `a.out.tmp73bd07e` stays. With `--no-mmap-output-file` it says "No space left on device". npkcee always asks for that. It costs nothing on a disk, and for a program of 120 MB in memory 0.06 seconds.

**Three mistakes on the i386.** With `-m32`, LLVM 20.1.8 calls the library for sums of `__float128` with the stack four bytes off after a function that returned a struct; it gives a `thiscall` function the address of a struct in the register that belongs to `this`; and it takes the wrong number of bytes off the stack after a `stdcall` function with an argument that's aligned to 16. npkcee goes around the first two, and refuses the third.

**`memset(p + PTRDIFF_MAX, 0, 16)` stops `opt`.** It says of the argument where the function writes, from PTRDIFF_MAX to a sum that has gone over, and then refuses what it wrote itself: "Attribute 'initializes' does not support unordered ranges". Clang 20 stops as well. No program that works does this.

**`opt` reads the `asm` outside of functions when it writes bitcode**, to find the names in it, and it can't be told of folders or symbols. So `asm(".incbin \"font.bin\"")` with `-I fonts` stops it, and so does `.if N == 1`, where `N` comes from `--defsym`. Clang 20 has the same with `-emit-llvm -c`, and so does npkcee. When npkcee makes an object file of such a program, it has `opt` write text, which `llc` or the assembler then reads with everything they've been told.

**A small atomic number without its sign.** [findings/narrow_atomic.c](findings/narrow_atomic.c). When `a` is an `_Atomic signed char` or `_Atomic short`, Clang 20.1.8 works out `a >>= 1`, `a /= 3` and `a %= 7` as if it had no sign, at every level: -9 becomes 123, and not -5. An `_Atomic int` that's divided by an `unsigned long long` is divided as an `unsigned int`. GCC has it right, and so has npkcee. It turned up in random programs that put such things inside each other.

**A read from an array that's gone.** [findings/given_back.ll](findings/given_back.ll). When the block of an array of variable length ends, its place on the stack is given back, and the next such array can get it. LLVM 20.1.8's code generator moves a read from the first array past that, if it saves a register, to where the second one has been written over it: its pass `machine-sink` only asks whether the two arrays are the same. npkcee puts an empty `asm` that touches memory in front of the place where the stack is given back, which holds the read there. Clang doesn't. In 7,000 random programs it wasn't seen to go wrong with Clang.

**Twelve lines that Clang never gets done with.** [findings/no_end.c](findings/no_end.c). A function has an array, a `goto *` in its first part, and beyond that a pointer that can be a place in the array. From `-O1` on, LLVM 20.1.8's code generator goes round for ever, since two steps of its pass `CodeGenPrepare` undo each other's work: one writes `a + 2` as `p - 2` to need fewer registers across the jump, and the other one writes the sum from the start of the array again. npkcee has `llc` put sums together in another way for files with `goto *` (`-addr-sink-using-gep=0`), and then it ends. In Lua, Janet and Python that changes no instruction.

**Hundreds of `goto *` with hundreds of labels.** LLVM's work for these grows with the product of the two, or faster: when each `goto *` in Python 3.12's `ceval.c` is a jump of its own and `assert` is on, `Loop Strength Reduction` alone needs a minute and a half. Clang has one jump for all of a function's, and LLVM's code generator makes many of it again. npkcee does so as well where the product is over 8,000.

## About GCC

**Numbers in the other storage order that GCC can't read back.** [findings/storage_order.c](findings/storage_order.c). In a struct with `scalar_storage_order("big-endian")`, GCC 15.2 writes some things before the program starts in one order and reads them in the other: a string of `wchar_t`, a `_Float16`, a `_BitInt` of more than 128 bits, and a pointer that's made of a number. `__builtin_clear_padding` clears bits of its bit-fields that are in use and leaves the others. Of the random programs that `tests/storage.py` makes, one in ten stops GCC with an "internal compiler error". Where GCC goes both ways npkcee does what the attribute says, and otherwise the same as GCC.

**What nested threads do to a copy is lost.** [findings/shared_task.c](findings/shared_task.c). When a task has shared a variable, and a later `parallel` has a `firstprivate` copy of it, GCC 15.2 gives the threads in there a copy of that again, though it's shared: what they add to it is gone. Without the task before it all is well. `tests/openmp.py` asks Clang where npkcee and GCC differ.

**A `simd` reduction of an array of variable length does nothing.** [findings/simd_length.c](findings/simd_length.c). GCC 15.2 leaves such an array as it was, with no word about it. In a `for`, and with a length that's constant, it's right.

**Two `goto *` in one expression stop GCC.** [findings/two_jumps.c](findings/two_jumps.c). Each is in a `({ })` with labels of its own, and a function that's put in place is called between them. From `-O1` on, GCC 15.2 ends with "internal compiler error: Bus error" in its pass `ealias`. Clang refuses such a program, and npkcee didn't build it either until it was looked for.

**And they lose a number.** [findings/two_ways.c](findings/two_ways.c). With two such expressions one after the other, GCC 15.2 forgets at `-O2` what was worked out before the second: `n * 100 + ({ ... })` gives 3 for 103. At `-O0` and `-O1` it's right. In [findings/lost_real_part.c](findings/lost_real_part.c) the two are the parts of one complex number: at `-O2` the real one is lost, and at `-O0` and `-O1` GCC stops with an internal error.

**A thread's own variable, and a function that doesn't know it.** [findings/own_copy.c](findings/own_copy.c). In a region with `private(k)` or `firstprivate(k)` stands one of GNU's functions inside others, which reads `k`. The region's `k` is what's meant there, but GCC 15.2's program reads the one outside, at every level. In a `parallel for simd` the loop's own variable is lost to such a function in the same way.

**And one that's there for all of them.** [findings/one_for_all.c](findings/one_for_all.c). A variable that's declared within the region is each thread's own. When a function inside another one uses it, GCC 15.2 puts it where the outer function has what's shared, so the threads write over each other's. The number that the program prints is another one each time, up to `-O1`; at `-O2` the function is gone before it does harm here, but not in larger programs.

**A condition that's masked, and counts all the same.** [findings/masked_condition.c](findings/masked_condition.c). With `-fcondition-coverage`, GCC 15.2 tells which conditions of a decision have shown that they matter. In `(a || f(b)) && c` with `c` false, `a` doesn't. GCC says that it does, though it gets `(a || (b & 1)) && c` right: a call splits the piece of code that it looks at. npkcee has the same numbers as GCC for decisions without a call.

## About programs

npkcee's warnings on the programs that it's tested with were compared with GCC's and Clang's. These two are only npkcee's, and right:

- **Tcl 9.2a0**, `Tcl_NotifyChannel` in `generic/tclIO.c`: when the channel belongs to another thread, `goto done` goes past the place where `nh` gets its values, and at `done` it says `tsdPtr->nestedHandlerPtr = nh.nestedHandlerPtr;`. What's in there then is whatever was on the stack.
- **zlib**, `gzip_normalize` in `examples/gznorm.c`: `memb` is declared in the loop without a value, and `memb += got;` can come before `memb = 0;`.
