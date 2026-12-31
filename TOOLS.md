# The programs that npkcee runs

`npkcee` is only the command. Others do the work, and this is what each of them is given, for whoever writes one to take its place, and for whoever has to know what a build depends on.

```sh
npkcee -print-programs            # which ones, with the options beside it, and where they are
npkcee -### file.c -o program     # every command, in quotes for a shell, without running any
npkcee -v file.c -o program       # every command while it's run
```

`-print-programs` writes a line for each, always these five and in this order. (With `-gsplit-dwarf` and another assembler there's a sixth, `objcopy`.) Without one of them it writes the others, says on standard error which is missing, and gives 1.

```
npkcee_core: /path/to/build/npkcee_core
opt: /usr/bin/opt-20
llc: /usr/bin/llc-20
assembler: /usr/bin/llvm-mc-20
linker: /usr/bin/ld.lld-20
```

These are the names that npkcee starts, which can be links to the files themselves. `-print-prog-name=NAME` gives one of them, for `npkcee_core`, `opt`, `llc`, `as` and `ld`.

`npkcee_core` also knows which options there are. Where nothing is C, or there's more than one file, it's asked about them first, with `--only-options` and no file. It's no step on the way to a program, so `-v` and `-###` don't show it.

A program is made in these steps, and stops at the first that doesn't give 0:

| | From | To |
|---|---|---|
| `npkcee_core` | C | LLVM IR |
| `opt` | LLVM IR | better LLVM IR. At `-O0` it's left out, unless a function has `always_inline` or a check like `-fsanitize=` goes in |
| `llc` | that | an object file, or assembly |
| the assembler | `.s`, and `.S` after `npkcee_core -E`. What `llc` writes too, with `-fno-integrated-as` or when `-Wa,` or `-gz` asks for what only an assembler can do | an object file |
| the linker | object files and libraries | a program or a library |

`-save-temps` also leaves each file as `npkcee_core -E` has it and as assembly. Those take one more run of `npkcee_core` and of `llc`, so that what's made is the same with it and without. A `.s` that goes to the assembler anyway is the one that's left.

`-gsplit-dwarf` puts most of what only a debugger needs in a `.dwo` file beside what's made. `llc` writes both files, and so does LLVM's assembler. Another assembler makes one object file with all of it, as with GCC, and then LLVM's `llvm-objcopy --split-dwo=OUT.dwo` makes two of that.

## Which ones

| Option | What it does |
|---|---|
| `--ld-path=PROGRAM` | the linker: a path, or a name to look for on `$PATH`. It counts more than the next two |
| `-fuse-ld=NAME` | `ld.NAME`, or else `NAME`, in `-B`'s folders and then on `$PATH`. `-fuse-ld=lld` is LLVM 20's |
| `-B DIR` | `ld` and `as` from DIR, if they're there. The C library's and GCC's files that a program starts and ends with too, and DIR is looked in for libraries before the system's folders. More than one can be given, and as with GCC, DIR can also be what the names start with |
| `--as-path=PROGRAM` | the assembler: a path, or a name to look for on `$PATH`. GCC and Clang don't have this one |
| `-fno-integrated-as` | C goes by way of the assembler too, where `llc` would write the object file itself. If nothing else is said that's GNU's `as` then, where there is one |
| `$COMPILER_PATH` | more folders for `ld` and `as`, with a `:` between them, after those of `-B` |
| `$NPKCEE_LLVM` | the folder that `opt`, `llc`, `llvm-mc` and `ld.lld` are in |
| `$NPKCEE_HOME` | the folder that `npkcee_core` is in |
| `$TMPDIR` | the folder for what goes from one to the next. Where nothing can be made in it, it's `$TMP`, `$TEMP`, `/tmp` or `/var/tmp`, as with GCC |

A program that's asked for and isn't there is an error when it's needed, and not before.

Three more variables name folders for what's in a program, and mean what they do with GCC:

| | |
|---|---|
| `$CPATH` | folders for headers, as if there were a `-I` for each after the ones that are given |
| `$C_INCLUDE_PATH` | the same as `-isystem`, after the ones that are given and before the system's |
| `$LIBRARY_PATH` | folders for `-l`, after the system's own |

In these, nothing before or after a `:` is the current folder.

Two others say what `__DATE__`, `__TIME__` and `__TIMESTAMP__` are: `$TZ` is where the clock is, and `$SOURCE_DATE_EPOCH` a number of seconds since 1970 that counts for all three, in UTC.

And two ask for a rule for make, where no option such as `-MD` does. `$DEPENDENCIES_OUTPUT` is `FILE` or `FILE TARGET`, and the rule goes in FILE, after what's there already. It's the one that `-MM` makes. `$SUNPRO_DEPENDENCIES` is the same with the system's headers, and without the `.c` file itself.

## What an assembler is given

```
AS --64 [what npkcee's own options ask for] [what -Wa, and -Xassembler say] -o OUT.o IN.s
```

That's as GCC has it for GNU's `as`. These are the options of npkcee's own that ask for something. For what comes of C, `-g` only does with a version before 5, and the last one doesn't:

| npkcee's option | What the assembler gets |
|---|---|
| `-w` | `-W` |
| `-I DIR` | `-I DIR`, for `.include` and `.incbin` |
| `-gz`, `-gz=KIND` | `--compress-debug-sections=zlib`, `=KIND` |
| `-g`, `-gdwarf-N` | `--gdwarf-5`, `--gdwarf-N` |
| `-ffile-prefix-map=OLD=NEW`, `-fdebug-prefix-map=OLD=NEW` | `--debug-prefix-map OLD=NEW` |

With more than one `=` in `OLD=NEW`, the last one is between the two names for npkcee, as for GCC. GNU's assembler and LLVM's take the first. So OLD can't have one in it for assembly.

An assembler whose name starts with `llvm-mc` is LLVM's, which has other words for the same things:

```
llvm-mc -filetype=obj -triple=x86_64-linux-gnu [all of that in LLVM's words] [--split-dwarf-file=OUT.dwo] IN.s -o OUT.o
```

| GNU's word | LLVM's | For C |
|---|---|---|
| `-I DIR` | `-I DIR` | `llc` gets it |
| `-W`, `--no-warn` | `--no-warn` | `llc` gets it |
| `--fatal-warnings` | `--fatal-warnings` | `llc` gets it |
| `-L`, `--keep-locals` | `--save-temp-labels` | `llc` gets it |
| `-mrelax-relocations=yes`, `=no` | `--x86-relax-relocations=true`, `=false` | `llc` gets it |
| `-mbranches-within-32B-boundaries` | `--x86-branches-within-32B-boundaries` | `llc` gets it |
| `--defsym NAME=VALUE` | `--defsym=NAME=VALUE` | it goes by way of the assembler |
| `-msse2avx` | `--x86-sse2avx` | it goes by way of the assembler |
| `--compress-debug-sections`, `=zlib`, `=zstd` | `--compress-debug-sections=zlib`, `=zstd` | it goes by way of the assembler |
| `--version` | `--version` | it goes by way of the assembler |
| `--noexecstack` | `--no-exec-stack` | nothing: what comes of C always says so |
| `-g`, `--gen-debug`, `--gdwarf-N` | `-g --dwarf-version=N` | `--dwarf-version=N` when it goes by way of the assembler: C has its own lines |
| `--debug-prefix-map OLD=NEW` | `--fdebug-prefix-map=OLD=NEW` | nothing: the same |

Of `--warn`, `--no-warn` and `--fatal-warnings` the last one counts, and of two `--defsym` for one name the first, as with GNU's. Some 50 other words make no difference to LLVM's assembler, such as `--64` and `-O2`, and are left out: they're in [assembling.npk](src/driver/assembling.npk). Any other word is an error, which is said before anything is made. LLVM's assembler also gets `--fdebug-compilation-dir=DIR` when npkcee does. GNU's has nothing like it.

`opt` hands LLVM's bitcode to `llc`, or text when there's `asm` outside of functions. It reads that `asm` when it writes bitcode, and it can't be told of folders and symbols.

With `-fsyntax-only` it's only the mistakes that are wanted, and OUT.o is thrown away.

IN.s is one file in AT&T's syntax, without macros of C's. What's left of a `.S` file has lines such as `# 12 "start.S" 1` in it, as with GCC. They say that the next line is line 12 of `start.S`, and what comes after the name doesn't matter here. What's typed has `# 1 "<stdin>"` before it. GNU's `as` and LLVM's report mistakes there, and with `-g` a debugger is told the same. To an assembler that does neither, they're comments. When someone wrote IN.s by hand, anything that GNU's `as` knows can be in it. When it's from C, it's what `llc --no-integrated-as` writes. In the 1,132 files that come of `tests/run` and c-testsuite, there's nothing in that but:

- `.text` `.data` `.bss` `.section` `.pushsection` `.type` `.size` `.globl` `.local` `.weak` `.comm` `.set` `.file` `.ident` `.p2align`
- `.byte` `.short` `.long` `.quad` `.zero` `.ascii` `.asciz`
- `.cfi_…`: `startproc`, `endproc`, `def_cfa`, `def_cfa_offset`, `def_cfa_register`, `offset`, `adjust_cfa_offset`, `restore`
- with `-g`: `.loc`, `.uleb128`, `.file` with a number, and the sections `.debug_abbrev`, `_info`, `_str`, `_str_offsets`, `_addr`, `_line`, `_loclists` and `_rnglists`, all of DWARF 5. With `-gdwarf-4` or an older one there's no `.file 0`, and `_loc` and `_ranges` take the place of the last two
- `@PLT`, `@GOTPCREL`, `@TPOFF`, `@TLSLD` and `@DTPOFF` after names
- sections with `"a"`, `"aw"`, `"awT"`, and `"aM"` and `"aMS"` with a size, and of the types `@progbits`, `@nobits`, `@init_array` and `@fini_array`
- with `-mcmodel=medium` or `large`: `@GOT` and `@GOTOFF`, and an `l` in the letters of sections for what's large, such as `"awl"`. With `-g` and no tables otherwise, `.cfi_sections .debug_frame`

And whatever the program itself has in its `asm`. Larger programs can have more, such as `@TLSGD` for a thread's variables in a library.

## What a linker is given

```
LD [--no-mmap-output-file --undefined-version] --hash-style=gnu --eh-frame-hdr -m elf_x86_64 KIND [-z relro -z now] [--compress-debug-sections=…] [--sysroot=DIR] -o OUT
   START  WHAT WAS GIVEN  -L…  LIBRARIES  END
```

The `-L…` are the folders of `-B`, GCC's, the system's and those of `$LIBRARY_PATH`.

The first two are only for a linker whose name starts with `ld.lld`. Without `--no-mmap-output-file` a full disk kills it before it can say what's wrong. `--undefined-version` is for version scripts that name what the program doesn't have. To GNU's linker that's no mistake, and it shouldn't be to another one.

KIND, with the files that a program starts and ends with (from the C library's folder, and `crtbegin` and `crtend` from GCC's):

| | KIND | START | END |
|---|---|---|---|
| a program that can be anywhere, as usual | `-pie -dynamic-linker /lib64/ld-linux-x86-64.so.2` | `Scrt1.o crti.o crtbeginS.o` | `crtendS.o crtn.o` |
| `-no-pie` | `-dynamic-linker /lib64/ld-linux-x86-64.so.2` | `crt1.o crti.o crtbegin.o` | `crtend.o crtn.o` |
| `-static` | `-static` | `crt1.o crti.o crtbeginT.o` | `crtend.o crtn.o` |
| `-static-pie` | `-static -pie --no-dynamic-linker -z text` | `rcrt1.o crti.o crtbeginS.o` | `crtendS.o crtn.o` |
| `-shared` | `-shared` | `crti.o crtbeginS.o` | `crtendS.o crtn.o` |

With `-pg` a program starts with the C library's `gcrt1.o` in place of `Scrt1.o` or `crt1.o`, and with `grcrt1.o` in place of `rcrt1.o`. They write `gmon.out` at its end.

`-z relro -z now` are for `-fhardened`: what the linker fills in at the start of a program can't be written to afterwards. `--compress-debug-sections=` is for `-gz`, and has `zlib`, `zstd` or `none` after it.

With `--sysroot=DIR` the C library's folder is the first of these in DIR that has a `crti.o`, and each one that's there has a `-L`: `usr/lib/x86_64-linux-gnu`, `lib/x86_64-linux-gnu`, `usr/lib64`, `lib64`, `usr/lib` and `lib`. For musl the first two end in `x86_64-linux-musl`. GCC's folder is DIR's `usr/lib/gcc/x86_64-linux-gnu/N` if that's there, and otherwise this machine's. The linker gets `--sysroot=DIR` as well: the paths in DIR's `libc.so` are in DIR, and so is a `-L=/…`. `-L$SYSROOT/…` means the same, and LLVM's linker gets it with a `=`.

`-r` is another matter: `LD [--no-mmap-output-file] -m elf_x86_64 -r [--compress-debug-sections=…] [--sysroot=DIR] -o OUT FILES -L…`, and nothing else.

WHAT WAS GIVEN is in the order it was given in: object files, `.a`, `.so` and linker scripts by name, `-lNAME`, `-LDIR`, the words of `-Wl,` and `-Xlinker` as they are, `-u NAME`, `-z WORD`, `-T FILE`, `--export-dynamic` for `-rdynamic` and `--strip-all` for `-s`. A `-L` counts for every `-l`, whichever comes first.

LIBRARIES is `-lgcc --as-needed -lgcc_s --no-as-needed -lc -lgcc`, and for a static program, for musl and with `-static-libgcc` it's `--start-group -lgcc -lgcc_eh -lc --end-group`. `-nostdlib`, `-nodefaultlibs` and `-nostartfiles` leave out what they say. The C library's `libc.so` is itself a script, with `OUTPUT_FORMAT`, `GROUP` and `AS_NEEDED` in it.

The object files that npkcee makes of the same programs have these relocations: `R_X86_64_64`, `_32`, `_PC32`, `_PLT32`, `_GOTPCREL`, `_REX_GOTPCRELX`, `_TPOFF32`, `_TLSLD`, `_DTPOFF32` and `_DTPOFF64`. With `-fno-pie` there's `_32S` as well, and with `-mcmodel=medium` or `large` `_PC64`, `_GOT64`, `_GOTOFF64`, `_GOTPC32` and `_GOTPC64`. The C library's own files have more.

With those two, sections that have the flag `l` (`SHF_X86_64_LARGE`), such as `.lbss`, are for what can be further away than 2 GB. They have to come before or after all the others, so that these stay near each other.

With `-fexceptions`, a function that has something to clean up has `.cfi_personality` and `.cfi_lsda`, and a table in the section `.gcc_except_table` that's written with `.uleb128` and differences of labels. In code that can be anywhere, `DW.ref.__gcc_personality_v0` is a hidden, weak name in a group (`comdat`), and each file that needs it has one. `__gcc_personality_v0` and `_Unwind_Resume` are in `-lgcc_s`, or in `-lgcc_eh` for a static program.

## Libraries for checks, counts and profiles

What a program is linked with for these isn't npkcee's. Without the options none of it is needed.

| Option | Library |
|---|---|
| `-fsanitize=address`, `thread`, `leak`, `undefined` | LLVM 20's `libclang_rt.asan`, `tsan`, `lsan` or `ubsan_standalone`, which Ubuntu has in `libclang-rt-20-dev`. Where that isn't there, GCC's `libasan`, `libtsan`, `liblsan` and `libubsan` |
| `-fsanitize=memory`, `-fsanitize-minimal-runtime`, `-fsanitize-coverage=` | only LLVM's have what these need |
| `-fsanitize-trap=` | none: the program ends with an instruction that doesn't exist |
| `--coverage` | GCC's `libgcov`, of version 12 to 15 |
| `-fprofile-generate` | LLVM's `libclang_rt.profile`. With `-fprofile-use` `llvm-profdata` puts together what the program wrote |

`npkcee` looks for LLVM's in `$NPKCEE_LLVM/../lib/clang/20/lib`, `/usr/lib/llvm-20/lib/clang/20/lib`, `/usr/lib/clang/20/lib` and the same under `/usr/lib64` and `/usr/local/lib`. A program with checks says lines of the source only if there's an `llvm-symbolizer` or `addr2line` on `$PATH`, and it was compiled with `-g`.

## What each of them is expected to do

- It gives 0 when all went well, and anything else when it didn't. Then npkcee goes no further, takes away what's been written after `-o`, and gives 1.
- When it can't write that, it says why, since npkcee doesn't know.
- What it writes on standard output and standard error comes out of npkcee's, when it's done. It has no standard input.
- It writes to the name after `-o`, and nowhere else but in `$TMPDIR`.
- With `-c`, npkcee takes an old object file away before the program starts, so that a copy that shares it (`cp -al`) keeps what was in it. What's still there then is to be written to: an empty file, `/dev/null`, or a file in a folder that can't be changed. A linker has to make a new file itself, since npkcee leaves the old program where it is.
- When npkcee is sent INT, TERM, HUP or PIPE, it sends TERM to the program that's running. That has two seconds to end, and after them it's killed. Half a file under the name after `-o` is removed by npkcee if the program hasn't done so.
- When npkcee itself is killed, Linux kills the program too.
