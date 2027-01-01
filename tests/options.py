#!/usr/bin/env python3
"""Options that say what a program is for, and how it's to be read: does npkcee do with them what GCC does?

    tests/options.py [COUNT] [SEED] [--keep DIR]

Processors: for each one that GCC knows after -march=, and COUNT mixes of that with -msse4.2, -mno-aes and their like, the same
macros tell a program what it can use, and the same names are refused, there and after -mtune=. The same with -m32, which has more of them.

Macros: each of the options in ABOUT_MACROS changes the same ones, as far as npkcee has them.

Numbers: how large things are and what they hold, with the options that change that, such as -fshort-enums.

Functions: which of them have a frame pointer, a canary, a call of mcount and a way for a debugger to get out of them.

Files: what -H shows, and which mixes of -MF, -MT and -MP make sense.

Programs: 16 bytes at once, 6 GB of arrays, and what gprof counts.

Options that hardly anybody asks for: what stays in the file with -fkeep-static-functions, how structs come back with -fpcc-struct-return, and their like.
"""
import os, random, re, shutil, struct, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NPKCEE = ROOT + "/build/npkcee"
# What Ubuntu's GCC does without being asked, and npkcee doesn't. On some machines, GitHub's among them, it's one that makes code for x86-64-v3.
LIKE_NPKCEE = ["-fno-stack-protector", "-fcf-protection=none", "-U_FORTIFY_SOURCE", "-fno-stack-clash-protection", "-march=x86-64"]
wrong = []


def run(cc, options, folder, **more):
    words = [cc, *(LIKE_NPKCEE if cc == "gcc" else []), *options]
    return subprocess.run(words, capture_output=True, text=True, errors="replace", cwd=folder, timeout=120, **more)


def beside(what, folder, options, ask):
    """What `ask` finds out about both compilers has to be the same."""
    gcc, npkcee = ask("gcc", options, folder), ask(NPKCEE, options, folder)
    if ask is with_m32 and "refused" not in (gcc, npkcee): gcc, npkcee = sorted(set(gcc) - set(npkcee)), sorted(set(npkcee) - set(gcc))
    if gcc != npkcee: wrong.append(f"{what} with {' '.join(options) or 'no option'}: GCC has {gcc}\n    and npkcee {npkcee}")


# --- macros ------------------------------------------------------------------------------------------------------------

SETS = """sse3 ssse3 sse4.1 sse4.2 popcnt crc32 lzcnt abm aes pclmul bmi bmi2 movbe rdrnd rdseed adx avx avx2 fma f16c xsave xsaveopt xsavec xsaves avx512f avx512cd avx512bw
    avx512dq avx512vl avx512vbmi avx512vbmi2 avx512ifma avx512vnni avx512bitalg avx512vpopcntdq avx512bf16 avx512fp16 avx512vp2intersect avxvnni avxifma avxvnniint8 avxvnniint16 avxneconvert
    gfni vaes vpclmulqdq sha fsgsbase clflushopt clwb rdpid rtm prfchw pku serialize waitpkg movdiri movdir64b""".split()
# Those that hardly anybody asks for.
RARER = """tbm lwp clzero mwaitx wbnoinvd pconfig prefetchi sgx uintr raoint cmpccxadd kl widekl movrs cldemote enqcmd hreset ptwrite tsxldtrk shstk sha512 sm3 sm4 amx-tile amx-int8 amx-bf16
    amx-fp16 amx-complex amx-avx512 amx-fp8 amx-movrs amx-tf32 sse4a fma4 xop""".split()
INSTRUCTIONS = {f"__{k.upper().replace('.', '_').replace('-', '_')}__" for k in SETS + RARER} | {"__GCC_HAVE_SYNC_COMPARE_AND_SWAP_16", "__LAHF_SAHF__", "__3dNOW__", "__3dNOW_A__", "__USER_MSR__",
    "__APX_F__", "__AVX10_1__", "__AVX10_2__", "__MMX__", "__FXSR__", "__FLT_EVAL_METHOD__"}
# Without xsave GCC still has vaes, and without avx512dq still avx512vp2intersect, which can't be without them. npkcee hasn't.
FLAGS = [s for s in SETS if s not in ("xsave", "vaes", "avx512dq", "avx512vp2intersect")] + RARER + "sse4 cx16 sahf mmx fxsr 3dnow 3dnowa usermsr apxf avx10.1".split()

ABOUT_MACROS = ["-undef", "-undef -std=c99", "-undef -std=c23", "-std=c99", "-ansi", "-std=gnu89", "-std=gnu99", "-std=c11", "-std=c23", "-std=gnu23", "-ffreestanding", "-fno-hosted", "-ffreestanding -fhosted", "-fno-freestanding -ffreestanding", "-nostdinc",
    "-frounding-math", "-fno-asynchronous-unwind-tables", "-fno-asynchronous-unwind-tables -fno-dwarf2-cfi-asm", "-fno-asynchronous-unwind-tables -g", "-fno-asynchronous-unwind-tables -funwind-tables", "-fno-dwarf2-cfi-asm", "-fcf-protection=branch", "-fcf-protection=full",
    "-O2", "-Os", "-fpic", "-fPIC", "-fpie", "-fPIE", "-fno-pie", "-fpie -fPIC", "-fstack-protector", "-fstack-protector-strong", "-fstack-protector-all", "-fstack-protector-explicit", "-fstack-protector-explicit -fstack-protector", "-fstack-protector-all -fno-stack-protector",
    "-mcmodel=small", "-mcmodel=medium", "-mcmodel=large", "-mcmodel=kernel -fno-pie", "-funsigned-char", "-fshort-enums", "-fshort-wchar", "-fsingle-precision-constant", "-fgnu89-inline", "-pthread", "-fwrapv", "-ftrapv", "-g3", "-pg", "-fpack-struct", "-malign-double", "-fsignaling-nans", "-fsignaling-nans -fno-signaling-nans", "-mgeneral-regs-only", "-mno-sse -mno-80387", "-mfma4", "-mxop", "-march=bdver1"]


def macros(cc, options, folder):
    p = run(cc, ["-dM", "-E", "-xc", "/dev/null", *options], folder)
    if p.returncode: return "refused"
    return dict((line.split(" ", 2) + [""])[1:3] for line in p.stdout.splitlines())


def instructions(cc, options, folder):
    m = macros(cc, options, folder)
    return m if m == "refused" else " ".join(sorted(INSTRUCTIONS & m.keys()))


def with_m32(cc, options, folder):
    """What says which processor it is, and what that can do, but not how it counts: npkcee takes SSE for that as soon as it's there."""
    m = macros(cc, ["-m32", "-std=gnu17", *options], folder)
    return m if m == "refused" else sorted(f"{k}={v}" for k, v in m.items() if k in INSTRUCTIONS - {"__FLT_EVAL_METHOD__"} or re.match(r"__[a-z0-9_]+$|__GCC_(ATOMIC|HAVE)_|_SOFT_FLOAT", k))


def here(options, folder):
    """-march=native. GCC asks the processor itself, and npkcee knows what Linux tells of it, which can be less."""
    gcc, npkcee = (set(instructions(cc, options, folder).split()) for cc in ("gcc", NPKCEE))
    told = re.search(r"^flags\s*:(.*)$", open("/proc/cpuinfo").read(), re.M)[1].replace("_", "")
    missing = {m for m in gcc - npkcee if m.replace("_", "").lower() in told}
    if missing or npkcee - gcc: wrong.append(f"instructions with {' '.join(options)}: npkcee doesn't have {missing}, and has {npkcee - gcc}, which GCC hasn't")


PLAIN = {}


def change(cc, options, folder):
    if cc not in PLAIN: PLAIN[cc] = macros(cc, ["-std=gnu17"], folder)
    was, now = PLAIN[cc], macros(cc, ["-std=gnu17", *options], folder)
    return now if now == "refused" else {k: now.get(k) for k in was.keys() | now.keys() if was.get(k) != now.get(k)}


def changed_macros(options, folder):
    gcc, npkcee = change("gcc", options, folder), change(NPKCEE, options, folder)
    if "refused" in (gcc, npkcee): off = gcc if gcc == npkcee else {"refused by": "npkcee" if npkcee == "refused" else "GCC"}
    else:
        # -undef takes away what there is, and that isn't the same. Nor do both write a floating-point number alike.
        known = PLAIN["gcc"].keys() & PLAIN[NPKCEE].keys()
        there = lambda d: {k: v for k, v in d.items() if (k in known or v is not None) and not re.match(r"__(DBL|LDBL|FLT)_", k)}
        gcc, npkcee = there(gcc), there(npkcee)
        off = {k: (gcc.get(k, "as before"), npkcee.get(k, "as before")) for k in gcc.keys() | npkcee.keys() if gcc.get(k, 0) != npkcee.get(k, 0)}
    if off and off != "refused": wrong.append(f"macros with {' '.join(options)}, GCC's and npkcee's: {off}")


# --- numbers -----------------------------------------------------------------------------------------------------------

SIZES = r"""
#include <float.h>
#include <stddef.h>
enum small { A, B = 200 }; enum neg { N = -1, M = 100 }; enum wide { W = 70000 }; enum small_one { S = 1 } __attribute__((packed)); enum large { L = 1L << 40 };
struct p { char c; int i; long l : 40; int b : 7; enum small e : 3; };
#pragma pack(4)
struct q { char c; double d; };
#pragma pack()
struct r { char c; double d; };
#pragma pack(push, 2)
struct r2 { char c; double d; };
#pragma pack(pop)
struct r3 { char c; double d; };
struct __attribute__((packed)) t { char c; double d; };
union u { char c[3]; short s; };
#define ONE(e) (long)(e)
__attribute__((section("numbers"))) long numbers[] = { sizeof(enum small), sizeof(enum neg), sizeof(enum wide), sizeof(enum small_one), sizeof(enum large), sizeof(A), sizeof(L), sizeof(struct p), sizeof(struct q), sizeof(struct r), sizeof(struct r2),
    sizeof(struct r3), sizeof(struct t), sizeof(union u), _Alignof(struct p), _Alignof(union u), offsetof(struct r, d), (enum small)-1 < 0, (enum neg)-1 < 0,
    sizeof(L'x'), sizeof L"ab", sizeof(wchar_t), (wchar_t)-1 < 0, L'\xffff' < 0, L'\u20ac', sizeof L"\U0001F600", __WCHAR_MAX__, __WCHAR_MIN__, _Generic(L'x', unsigned short: 1, int: 2, default: 3),
    sizeof(1.0), sizeof(1.0f), sizeof(1.0L), sizeof(1.0 * 1.0f), sizeof(0x1p3), ONE(16777217.0), ONE(16777217.0L), ONE(1e300 > 1e200), DBL_MAX > 1e30, sizeof(DBL_MAX), DBL_MIN < DBL_EPSILON, DBL_DENORM_MIN_THERE,
#if L'\xffff' < 0
    1,
#endif
    -7 };
__attribute__((section("text"))) wchar_t text[] = L"a\u00e9\U0001F600z\xffff";
"""
ABOUT_NUMBERS = ["", "-fshort-enums", "-fshort-enums -fno-short-enums", "-fshort-wchar", "-fsingle-precision-constant", "-fpack-struct", "-fpack-struct -fno-pack-struct", "-fpack-struct=1", "-fpack-struct=2", "-fpack-struct=4", "-fpack-struct=8", "-fpack-struct=16",
    "-fpack-struct=3", "-fpack-struct=0", "-fpack-struct=32", "-fpack-struct=", "-fshort-enums -fpack-struct=2 -fshort-wchar", "-malign-double", "-mno-align-double", "-mrtd", "-mregparm=3", "-mstackrealign", "-mlong-double-80", "-mcmodel=foo", "-mcmodel=kernel"]


def numbers(cc, options, folder):
    out = f"{folder}/sizes.{cc == 'gcc'}.{abs(hash(tuple(options)))}"
    p = run(cc, ["-w", "-O1", "-c", "-DDBL_DENORM_MIN_THERE=__DBL_DENORM_MIN__>0", *options, "sizes.c", "-o", out + ".o"], folder)
    if p.returncode: return "refused"
    for name in ("numbers", "text"): subprocess.run(["objcopy", "-O", "binary", "-j", name, out + ".o", f"{out}.{name}"], check=True)
    held = open(out + ".numbers", "rb").read()
    return [n for n, in struct.iter_unpack("<q", held)], open(out + ".text", "rb").read()


NAMES = ["int asm = 1;", "int typeof = 1;", "int inline = 1;", "int restrict = 1;", "asm(\"nop\");", "int x; typeof(x) y;", "inline int f(void) { return 1; }", "#define u 1\nint x[] = { u'a' };", "#define u8 \"a\"\nconst char *p = u8\"b\";\nint x[sizeof u8\"b\" == 3 ? 1 : -1];"]


def taken(cc, options, folder): return "taken" if run(cc, options, folder).returncode == 0 else "refused"


# --- functions ---------------------------------------------------------------------------------------------------------

FUNCTIONS = """
#if !__has_attribute(stack_protect) || !__has_attribute(__no_instrument_function__)
#error
#endif
int g(int);
void use(char *);
int leaf(int x) { return x + 1; }
int calls(int x) { return g(x) + 1; }
int array(int x) { char b[64]; use(b); return b[x]; }
__attribute__((no_instrument_function)) int unwatched(int x) { return g(x) + 2; }
__attribute__((stack_protect)) int guarded(int x) { return g(x) + 3; }
__attribute__((no_stack_protector)) int unguarded(int x) { char b[64]; use(b); return b[x + 1]; }
"""
ABOUT_FUNCTIONS = ["", "-O2", "-O2 -fno-omit-frame-pointer -momit-leaf-frame-pointer", "-fomit-frame-pointer", "-O2 -momit-leaf-frame-pointer", "-O2 -pg", "-O2 -p", "-pg", "-O2 -pg -mfentry", "-pg -mfentry", "-O2 -mfentry",
    "-fstack-protector-explicit", "-O2 -fstack-protector-explicit", "-O2 -fstack-protector", "-O2 -fstack-protector-strong", "-fstack-protector-all", "-O2 -fstack-protector-all -fstack-protector-explicit", "-fstack-protector-explicit -fno-stack-protector",
    "-O2 -mstackrealign", "-O2 -pg -fstack-protector-explicit"]


def functions(cc, options, folder):
    p = run(cc, ["-fcf-protection=none", "-S", "functions.c", "-o", "-", *options], folder)
    if p.returncode: return "refused"
    told, name = {}, ""
    for line in p.stdout.splitlines():
        if m := re.match(r"([a-z]\w*):", line): name = m[1]
        for word, looks in (("a frame", r"\tpushq\s+%rbp"), ("counted", r"\bmcount\b|__fentry__"), ("a canary", r"%fs:40"), ("a new stack", r"\tand[ql]\s+\$-16, *%[er]sp")):
            # A frame pointer is pushed as something else too, but then it's not the first thing.
            if re.search(looks, line): told.setdefault(name, set()).add(word)
    # LLVM gives every function a new stack then, and GCC those that need one.
    if "-mstackrealign" in options: return sorted(told["array"])
    # And with -pg one that isn't counted has a frame pointer that nobody needs.
    if {"-pg", "-p"} & {*options} and "counted" not in told.get("unwatched", ()): told.pop("unwatched", None)
    return {k: sorted(v) for k, v in sorted(told.items())}


ABOUT_TABLES = ["", "-fno-asynchronous-unwind-tables", "-fno-unwind-tables", "-fno-asynchronous-unwind-tables -fno-unwind-tables", "-fno-asynchronous-unwind-tables -funwind-tables", "-funwind-tables -fno-asynchronous-unwind-tables",
    "-fno-unwind-tables -fasynchronous-unwind-tables", "-fno-asynchronous-unwind-tables -fexceptions", "-fno-asynchronous-unwind-tables -fexceptions -fno-exceptions", "-fno-asynchronous-unwind-tables -fnon-call-exceptions",
    "-fno-asynchronous-unwind-tables -g", "-fno-asynchronous-unwind-tables -g1", "-fno-asynchronous-unwind-tables -g -g0", "-fno-asynchronous-unwind-tables -pg", "-g"]


def tables(cc, options, folder):
    out = f"{folder}/tables.{cc == 'gcc'}.{abs(hash(tuple(options)))}.o"
    p = run(cc, ["-c", "functions.c", "-o", out, *options], folder)
    if p.returncode: return "refused"
    return sorted(set(re.findall(r" \.((?:eh|debug)_frame) ", subprocess.run(["readelf", "-SW", out], capture_output=True, text=True).stdout)))


# --- files -------------------------------------------------------------------------------------------------------------

HEADERS = {"a.h": "#ifndef A_H\n#define A_H\n#include \"b.h\"\n#endif\n", "b.h": "extern int b_there;\n", "c.h": "#pragma once\nint c_there;\n", "sub/d.h": "#include \"e.h\"\n#define D 1\n", "sub/e.h": "// nothing\n", "sub/p.c": "#include \"e.h\"\n#include \"../b.h\"\n",
    "m.c": "#include \"a.h\"\n#include \"a.h\"\n#include \"b.h\"\n#include \"c.h\"\n#include \"c.h\"\n#include <stddef.h>\n#include \"sub/d.h\"\nint x;\n", "n.c": "#include \"a.h\"\n", "o.S": "#include \"a.h\"\n#include \"sub/d.h\"\n", "none.c": "int x;\n"}
ABOUT_FILES = ["-c m.c", "-E m.c", "-M m.c", "-MM m.c", "-c n.c", "-include c.h -c n.c", "-Isub -I. -c sub/p.c", "-iquote sub -c n.c", "-MMD -MF /dev/null -c m.c", "-fsyntax-only m.c", "-S m.c", "-E o.S", "-c none.c", "-imacros a.h -c none.c", "-c m.c n.c"]


def shown(cc, options, folder):
    out = [] if len(options) > 2 else ["-o", "/dev/null"]
    err = run(cc, ["-H", *options, *out], folder).stderr
    return re.sub(r"(?m)^\./", "", re.sub(r"/\S*/include/(\w+/)*", "OWN/", err)).splitlines()


ABOUT_RULES = ["-MF r", "-MT x", "-MQ x", "-MP", "-MF r -MT x -MP", "-MG", "-MD -MF r", "-MMD -MT x", "-MD -MP", "-M -MF r", "-MM -MT x -MQ y", "-Wp,-MD,r", "-Wp,-MMD,r,-MT,x", "-Wp,-MD,r,-MP", "-Wp,-MF,r", "-Wp,-MT,x", "-Wp,-MP", "-Wp,-MD,r -MF s", "-MD -Wp,-MF,s",
    "-MD -Wp,-MT,x,-MQ,y", "-MD -Wp,-MT,y -MT x", "-Wp,-MF,s -MD -MF r", "-Wp,-MD,s -Wp,-MF,r", "-Wp,-MMD,s -Wp,-MD,t"]


def rules(cc, options, folder):
    place = tempfile.mkdtemp(dir=folder)
    for name in ("a.h", "b.h", "n.c"): open(f"{place}/{name}", "w").write(HEADERS[name])
    ends = run(cc, [*options, "-c", "n.c"] if "-M" not in options and "-MM" not in options else [*options, "n.c"], place)
    made = {name: open(f"{place}/{name}").read().split() for name in sorted(os.listdir(place)) if name not in ("a.h", "b.h", "n.c", "n.o")}
    return ("done", made, ends.stdout.split()) if ends.returncode == 0 else "refused"


# --- programs ----------------------------------------------------------------------------------------------------------

AT_ONCE = """
#include <stdio.h>
typedef unsigned __int128 u128;
static u128 v = 5;
int main(void) {
    u128 old = __sync_val_compare_and_swap(&v, (u128)5, (u128)7 << 64 | 9);
    int good = __sync_bool_compare_and_swap(&v, (u128)7 << 64 | 9, (u128)11 << 70);
    u128 was = __sync_fetch_and_add(&v, 3);
    printf("%d %d %llx %llx %llx\\n", (int)old, good, (unsigned long long)(was >> 64), (unsigned long long)v, (unsigned long long)(v >> 64));
}
"""
# The last of them is 4 GB from the first, which 32 bits don't reach.
LARGE = """
#include <stdio.h>
char a[2100000000], b[2100000000];
int tail = 3;
static char c[2100000000];
int main(int argc, char **argv) { a[argc] = 1; b[argc] = 2; c[argc] = 4; char *p = &b[2099999999]; *p = 5; printf("%d %d %d %d %d\\n", a[1], b[1], c[1], *p, tail); }
"""
COUNTED = """
#include <stdio.h>
__attribute__((noinline)) int fib(int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }
__attribute__((noinline, no_instrument_function)) int not_me(int n) { return n * 3; }
__attribute__((noinline)) double work(int n) { double s = 0; for (int i = 1; i < n; i++) s += 1.0 / i; return s; }
int main(void) { printf("%d %d %.3f\\n", fib(20), not_me(5), work(100)); return 0; }
"""


# Assembly as Intel writes it, and `long double` of every size that there is.
INTEL = r'''#include <stdio.h>
__asm__(".text\n.globl twice\ntwice: lea eax, [rdi + rdi]\nret");
int twice(int); long more(long *, double, short, char, long double *);
struct s { int a, b; } g = { 5, 6 };
int main(void) {
    int a = 5, b, m[4] = { 1, 2, 3, 4 }; long l;
    __asm__("mov %0, %1\n\tadd %0, 3" : "=r"(b) : "r"(a)); printf("%d ", b);
    __asm__("mov %0, DWORD PTR [%1 + 4]" : "=r"(b) : "r"(m) : "memory"); printf("%d ", b);
    __asm__("add %0, 7" : "+m"(a)); printf("%d ", a);
    __asm__("mov %k0, %1" : "=r"(l) : "m"(g.b)); printf("%d ", (int)l);
    __asm__("{movl $1, %0|mov %0, 2}" : "=r"(b)); printf("%d ", b);
    __asm__("mov eax, %1\n imul eax, eax, 3\n mov %0, eax" : "=r"(b) : "i"(14) : "eax", "cc"); printf("%d ", b);
    __asm__("cpuid" : "=a"(a), "=b"(b) : "0"(0) : "ecx", "edx"); printf("%d ", a > 0);
    __asm__ goto("test %0, %0\n jne %l1" : : "r"(b) : "cc" : out); printf("no"); out:
    long p[3] = { 9 }; long double q = 1; printf("%d %ld\n", twice(21), more(p, 1, 2, 3, &q)); return 0;
}
typedef float v4 __attribute__((vector_size(16)));
long more(long *p, double d, short s, char c, long double *l) { long r; __asm__("lea %0, %1\n add %0, %2" : "=&r"(r) : "m"(p[2]), "m"(*p)); __asm__("fld %0\n fstp %0" : "+m"(*l)); __asm__("movsx eax, %0\n movsx ecx, %1" : : "m"(s), "m"(c) : "eax", "ecx"); __asm__("movsd xmm1, %0" : : "m"(d) : "xmm1"); v4 v = { 1 }; __asm__("movaps xmm2, %0\n addps %1, xmm2" : : "m"(v), "x"(v) : "xmm2"); return r - (long)(p + 2); }
'''
LONG_DOUBLES = r'''#include <stdio.h>
#include <stdarg.h>
#include <float.h>
#define K(x) _Generic(x, float: 1, double: 2, long double: 3, default: 6)
struct s { char c; long double l; }; union u { long double l; unsigned char b[16]; };
__attribute__((noinline)) long double f(long double a, double b, struct s s, ...) { va_list v; va_start(v, s); long double r = va_arg(v, long double) + a * b - s.l; va_end(v); return r; }
__attribute__((noinline)) _Complex long double g(_Complex long double a) { return a * a + 1.0L; }
long double tab[] = { 1.5L, 1e300L, 0x1p-1000L }; int cmp(long double a, double b) { return (a < b) + 2 * (a == b); }
int main(void) {
    printf("%zu %zu %zu %zu\n", sizeof(long double), _Alignof(long double), sizeof(struct s), sizeof(_Complex long double));
    struct s s = { 1, 2.25L }; double d = f(1.5L, 3, s, 10.0L), e = tab[1] / 1e298L; _Complex long double z = g(2 + 3i);
    printf("%g %g %g %g %d %d\n", d, e, (double)__real__ z, (double)__imag__ z, cmp(1, 2), cmp(2, 2));
    printf("%d %d %d %d %d %d\n", K(1.0L), K(1.0 + 1.0L), K(1.0L + 1.0f), K(1 + 1.0L), LDBL_MANT_DIG, (int)(LDBL_MAX > DBL_MAX));
    union u u = { .l = 1.1L }; for (int i = 0; i < 8; i++) printf("%02x", u.b[i]); printf(" %d %d\n", (int)(long double)7.9, (int)sizeof(__float80));
    unsigned long big = 1ul << 63; long double w = big; __int128 h = (__int128)1 << 100; w += h; printf("%g %d\n", (double)w, (int)(__float80)3.7);
    long double q = 3; q += 1.5; q++; q /= 2; printf("%g %d\n", (double)q, __builtin_isnan(q) || __builtin_isinf(q)); return 0;
}
'''


def ran(name):
    def it(cc, options, folder):
        place = tempfile.mkdtemp(dir=folder)
        p = run(cc, ["-w", *options, f"{folder}/{name}", "-o", "it"], place)
        if p.returncode: return "refused"
        r = subprocess.run([place + "/it"], capture_output=True, text=True, cwd=place, timeout=60)
        told = [r.returncode, r.stdout]
        if name == "counted.c":
            flat = subprocess.run(["gprof", "-bp", "it", "gmon.out"], capture_output=True, text=True, cwd=place).stdout
            # Another line has the time that the start file's own functions took, if any did.
            told.append(sorted((line.split()[-1], line.split()[3]) for line in flat.splitlines() if re.search(r" (fib|not_me|work)$", line)))
        shutil.rmtree(place)
        return told
    return it


# Programs for one option each, which print what it's about.
SIGNS = """#include <stdio.h>
typedef int T; typedef signed int U; enum e { A = -1, B };
struct s { int a : 3; signed b : 3; char c : 3; signed char d : 2; long e : 40; unsigned f : 2; T g : 3; U h : 3; enum e i : 3; short j : 5; };
int main(void) { struct s s; s.a = s.b = s.c = s.d = s.e = s.g = s.h = s.j = -1; s.f = 3; s.i = A;
    printf("%d %d %d %d %lld %d %d %d %d %d\\n", s.a, s.b, s.c, s.d, (long long)s.e, s.f, s.g, s.h, s.i, s.j); return 0; }
"""
LETTERS = b"""#include <stdio.h>
const char s[] = "\xe9\xb5", *w = "\\u00e9"; int c = (unsigned char)'\xe9'; const unsigned char u[] = u8"\xe9\\u00fc";
int main(void) { for (const char *p = s; *p; p++) printf("%02x ", (unsigned char)*p); for (; *w; w++) printf("%02x ", (unsigned char)*w); for (int i = 0; u[i]; i++) printf("%02x ", u[i]); printf("%x %s\\n", c, __GNUC_EXECUTION_CHARSET_NAME); return 0; }
"""
STACKS = """#include <alloca.h>
int g(void *);
static int f(int x)
{ int a[10]; return g(a) + x; }
int v(int n) { char b[n]; return g(b); }
int al(int n) { return g(alloca(n)); }
int main(void) { return f(1) + v(2); }
"""
NOTES = """a /* one */ b // two
/* three
 four */ c
#define F(x) [x] /* in */
F(1 /* arg */ + 2 // end
) G /* after */
#if 0
/* no */
#endif
/* q */ #define Z
  /* i */ Z x
/* tail */
"""
POWERS = """#include <stdio.h>
int main(void) { unsigned short cw; unsigned m; __asm__("fnstcw %0; stmxcsr %1" : "=m"(cw), "=m"(m)); printf("%x %x\\n", cw, m & ~63u); return 0; }
"""
APART = """int a = 1; int b; const int c = 3; static int d = 5; int f(void) { return d++; } static int g(void) { return b; } int (*h)(void) = g;
__attribute__((section("mine"))) int m(void) { return 1; } _Thread_local int t = 3; int k __attribute__((section("yours"))) = 3; int main(void) { return a; }
"""
PADDED = """int plain(int x) { return x; }
__attribute__((patchable_function_entry(9, 4))) int own(int x) { return x; }
__attribute__((patchable_function_entry(0))) int none(int x) { return x; }
"""


# Which functions a file says something of, and if what they take grows. How much it is, is each compiler's own affair.
def stacks(cc, options, folder):
    out = f"stacks.{'n' if cc == NPKCEE else 'g'}{abs(hash(tuple(options)))}"           # several of these run at once
    r = run(cc, [*options, "-fstack-usage", "-c", "stacks.c", "-o", out + ".o"], folder)
    if r.returncode: return r.stderr
    with open(f"{folder}/{out}.su") as f:
        return [re.sub(r"\t\d+\t", " ", l) for l in f]


# Which sections there are, with and without one for each function and variable.
def sections(cc, options, folder):
    out = f"apart.{'n' if cc == NPKCEE else 'g'}{abs(hash(tuple(options)))}.o"
    r = run(cc, [*options, "-c", "apart.c", "-o", out], folder)
    if r.returncode: return r.stderr
    names = re.findall(r"\] (\S+) ", subprocess.run(["readelf", "-SW", out], cwd=folder, capture_output=True, text=True).stdout)
    # GCC has a kind of its own for data with addresses in it.
    return sorted(n.replace(".local", "").replace(".data.rel.", ".data.").replace(".text.startup.", ".text.") for n in names if n.count(".") > 1 and n not in (".data.rel", ".data.rel.local") and not n.startswith((".rela", ".note", ".rodata.str")) or n in ("mine", "yours", ".text.f"))


# How far into its section each function begins, and how many places the file has a list of.
def padding(cc, options, folder):
    out = f"padded.{'n' if cc == NPKCEE else 'g'}{abs(hash(tuple(options)))}.o"
    r = run(cc, [*options, "-O2", "-ffunction-sections", "-c", "padded.c", "-o", out], folder)
    if r.returncode: return r.stderr
    symbols = subprocess.run(["nm", out], cwd=folder, capture_output=True, text=True).stdout
    lists = subprocess.run(["readelf", "-SW", out], cwd=folder, capture_output=True, text=True).stdout
    return sorted(l[8:] for l in symbols.splitlines() if " T " in l), sum(int(m[1], 16) for m in re.finditer(r" __patchable_function_entries\s+PROGBITS\s+\w+ \w+ (\w+)", lists))


# Only Clang leaves out the comments in a macro's call, and npkcee does it as well.
def notes(cc, options, folder):
    said = run("clang-20" if cc == "gcc" else cc, ["-E", *options, "notes.c"], folder).stdout.splitlines()
    return said[max([0] + [i for i, l in enumerate(said) if l.startswith("# 1 ")]) + 1:] if "-P" not in options else [l for l in said if l]


# What may be done to floating-point work: which macros say so, and what comes of it in the code.
FLOATING = ["-ffast-math", "-fno-fast-math", "-ffinite-math-only", "-fno-finite-math-only", "-fno-signed-zeros", "-fsigned-zeros", "-fno-trapping-math", "-ftrapping-math", "-fassociative-math",
            "-fno-associative-math", "-freciprocal-math", "-fno-reciprocal-math", "-fno-math-errno", "-fmath-errno", "-funsafe-math-optimizations", "-fno-unsafe-math-optimizations", "-Ofast", "-O2"]
FAST = """#include <math.h>
#include <complex.h>
float sum(const float *p, int n) { float s = 0; for (int i = 0; i < n; i++) s += p[i]; return s; }
double fused(double a, double b, double c) { return a * b + c; }
double root(double x) { return sqrt(x); }
double twice(double x) { return sin(x) + sin(x); }
double complex product(double complex a, double complex b) { return a * b; }
double complex quotient(double complex a, double complex b) { return a / b; }
"""


def floating_macros(cc, options, folder):
    return sorted(re.findall(r"#define (__FAST_MATH__|__FINITE_MATH_ONLY__ .*|__NO_MATH_ERRNO__|__NO_TRAPPING_MATH__|__RECIPROCAL_MATH__|__NO_SIGNED_ZEROS__|__ASSOCIATIVE_MATH__)",
                             run(cc, options + ["-dM", "-E", "-x", "c", "/dev/null"], folder).stdout))


def floating_code(cc, options, folder):
    said = {}
    for f, body in re.findall(r"^(\w+):(.*?)^\s*\.size", run(cc, options + ["-S", "-o", "-", "fast.c"], folder).stdout, re.M | re.S):
        said[f] = {"sum": lambda: bool(re.search(r"addps", body)), "fused": lambda: "vfm" in body, "root": lambda: bool(re.search(r"(callq?|jmp|j[ab]e?)\s+sqrt", body)),
                   "twice": lambda: len(re.findall(r"(?:callq?|jmp)\s+sin", body))}.get(f, lambda: "dc3" in body)()
    return sorted(said.items())


# What the optimizer is to leave alone.
KEPT = """extern int other(int);
static int small(int x) { return x + 1; }
int calls(int x) { return small(x) * 3; }
int tail(int x) { return other(x + 1); }
int choose(int x) { switch (x) { case 0: return other(9); case 1: return other(4); case 2: return other(7); case 3: return other(1); case 4: return other(8); case 5: return other(3); case 6: return x * 5; } return 0; }
int seen(int x) { return x + 7; }
int uses(int x) { return seen(x) * 5; }
"""


def left_alone(cc, options, folder):
    text = run(cc, options + ["-S", "-o", "-", "kept.c"], folder).stdout
    f = dict(re.findall(r"^(\w+):(.*?)^\s*\.size", text, re.M | re.S))
    return {"calls": bool(re.search(r"callq?\s+small", f["calls"])), "tail": "jumps" if re.search(r"jmp\s+other", f["tail"]) else "calls", "table": bool(re.search(r"jmpq?\s+\*", f["choose"])),
            "uses": bool(re.search(r"callq?\s+\*?seen", f["uses"])), "aligned": sorted(set(re.findall(r"\.p2align\s+(\d+)", text)))[-1:] if any("align" in o for o in options) else ""}


# --- options that hardly anybody asks for ------------------------------------------------------------------------------

# What a struct takes with -m32, where a double or a long long isn't aligned to its size.
EIGHT = """struct s1 { char c; double d; }; struct s2 { char c; long long l; }; struct s3 { char c; long double l; }; struct s4 { char c; int i; }; union u { char c; double d; }; struct s5 { int i; union u u; double a[2]; };
struct __attribute__((packed)) s6 { char c; double d; }; struct s7 { char c; _Complex double d; }; struct s8 { char c; int i : 3; long long l : 40; }; typedef double few __attribute__((aligned(4))); struct s9 { int i; few d; };
#define TWO(t) sizeof(struct t), _Alignof(struct t)
__attribute__((section("numbers"))) int all_of_them[] = { TWO(s1), TWO(s2), TWO(s3), TWO(s4), TWO(s5), TWO(s6), TWO(s7), TWO(s8), TWO(s9), __alignof__(double), __alignof__(long long), __alignof__(long double) };
"""
# Volatile bit-fields, which are read and written in as many bytes as their type has.
WHOLE = """struct a { volatile unsigned x : 8; volatile unsigned y : 8, z : 3; }; struct b { volatile short x : 3, y : 9; volatile long l : 40; int k : 5; }; struct c { char c; volatile int i : 7; };
int a1(struct a *p) { return p->y; } int a2(struct a *p) { return p->z; } void a3(struct a *p) { p->y = 3; } int b1(struct b *p) { return p->y; } long b2(struct b *p) { return p->l; }
void b3(struct b *p) { p->x = 1; } int b4(volatile struct b *p) { return p->k; } int c1(struct c *p) { return p->i; }
"""
UNUSED = """static int never = 3; static const int fixed = 4; static int zeros[4]; static int f(void) { static int inside = 5; return inside++; } static inline int g(void) { return 2; } inline int c99(void) { return 3; } extern int there; static int h(int);
int main(void) { static int in_main = 6; static const int fixed_too = 7; return 0; }
"""
GIVEN = """struct s { int a; }; struct s f(int a) { struct s r = { a }; return r; } union u { long l; }; union u g(int a) { union u r = { a }; return r; } _Complex float c(float a) { return a; } _Complex double cd(double a) { return a; }
struct d { double a, b; } i(void) { struct d x = { 1, 2 }; return x; } long double ld(void) { return 1; } __int128 q(void) { return 1; } typedef int v4 __attribute__((vector_size(16))); v4 v(void) { return (v4) { 1 }; }
struct s __attribute__((ms_abi)) m(int a) { struct s r = { a }; return r; } struct big { long a[4]; } b(void) { struct big r = { }; return r; }
struct e { } h(int a) { struct e x; return x; } struct e __attribute__((ms_abi)) mh(int a) { struct e x; return x; } struct a { int k[1]; } arr(int a) { return (struct a) { { a } }; } struct ee { struct e a, b; } two(int a) { struct ee x; return x; }
"""
MARKED = """void a(void) { } __attribute__((cf_check)) void b(void) { } void c(void (*p)(void)) { p(); a(); } static void d(void) { } void (*pd)(void) = d; __attribute__((nocf_check)) void e(void) { } static __attribute__((cf_check)) void f(void) { } void (*pf)(void) = f;
"""
SIGNED = """#define ONE "one"
#ident "mine"
#pragma ident "other"
#ident ONE
int a;
"""
FAR = """extern int there; int here = 4; extern _Thread_local int own; int get(void) { return there; } int *address(void) { return &there; } int near(void) { return here; } void put(int a) { there = a; } int owned(void) { return own; }
int first(int a) { return a; } int second(int a) { return a + 1; } int main(void) { return 0; }
"""
JUMPS = """int two(int (*p)(int), int k) { return p(k) + 1; } int at(int *p, int i) { return i < 4 ? p[p[i]] : 0; }
"""
# What calls `aligned` has the stack 8 bytes off.
CROOKED = r"""#include <stdio.h>
#include <string.h>
__attribute__((noinline)) int aligned(void) { _Alignas(16) char b[16]; void *volatile p = b; memset(p, 1, 16); return (long) p % 16 + b[3]; }
int crooked(void); __asm__(".text\ncrooked: subq $16, %rsp\n call aligned\n addq $16, %rsp\n ret\n");
int main(void) { printf("%d %d\n", aligned(), crooked()); }
"""
SELDOM = {"eight.c": EIGHT, "whole.c": WHOLE, "unused.c": UNUSED, "given.c": GIVEN, "marked.c": MARKED, "signed.c": SIGNED, "far.c": FAR, "jumps.c": JUMPS, "crooked.c": CROOKED}


def made(cc, options, name, folder, *how):
    """The object file, or with -S the assembly, of the program `name`."""
    out = f"{folder}/{name}.{'n' if cc == NPKCEE else 'g'}{abs(hash((*options, *how)))}"
    r = run(cc, ["-w", *options, *(how or ["-c"]), name, "-o", out], folder)
    return out if r.returncode == 0 else sys.exit(f"{cc} {options} {name}: {r.stderr}")


def bodies(cc, options, name, folder):
    with open(made(cc, options, name, folder, "-S")) as f: return re.findall(r"^(\w+):(.*?)^\s*\.size", f.read(), re.M | re.S)


def read(what, *options): return subprocess.run([what, *options], capture_output=True, text=True, errors="replace").stdout


def bounds(cc, options, folder):
    o = made(cc, ["-m32", *options], "eight.c", folder)
    subprocess.run(["objcopy", "-O", "binary", "-j", "numbers", o, o + ".n"], check=True)
    with open(o + ".n", "rb") as f: return [n for n, in struct.iter_unpack("<i", f.read())]


# Where each function reads and writes, and how many bytes.
def widths(cc, options, folder):
    size = lambda word: {"b": 1, "w": 2, "l": 4, "q": 8}[re.sub(r"^mov[sz]([bwl])[wlq]$", r"\1", word)[-1]]
    return {f: sorted({(int(at or 0), size(word)) for word, at in re.findall(r"^\s+(\w+)\s[^\n]*?(\d*)\(%rdi\)", body, re.M)}) for f, body in bodies(cc, options, "whole.c", folder)}


def names_left(cc, options, folder): return sorted(re.sub(r"\.\d+$", "", l[17:]) for l in read("nm", made(cc, options, "unused.c", folder)).splitlines())


# Which functions give back the address that they were told to write to.
def by_memory(cc, options, folder): return [f for f, body in bodies(cc, options, "given.c", folder) if re.search(r"movq\s+%r(di|cx), %rax", body)]


def marks(cc, options, folder): return sorted(f for f, body in bodies(cc, options, "marked.c", folder) if "endbr64" in body)


def signs(cc, options, folder):
    said = re.findall(r"\]  (.*)", read("readelf", "-p", ".comment", made(cc, options, "signed.c", folder)))
    return sorted(l for l in said if not re.match("GCC|npkcee", l)), len(said), [l for l in run(cc, ["-E", *options, "signed.c"], folder).stdout.splitlines() if "ident" in l]


def far(cc, options, folder):
    o = made(cc, options, "far.c", folder)
    return sorted(set(re.findall(r"GOTPC\S*\s+(there|here)", read("objdump", "-dr", o)))), re.findall(r"Properties:.*", read("readelf", "-n", o))


# If every function begins where the option says, and if the file says how it was made.
def begins(cc, options, folder):
    o = made(cc, options, "far.c", folder)
    return all(int(l[:16], 16) % 64 == 0 for l in read("nm", o).splitlines() if " T " in l), "-fmin-function-alignment=64" in read("readelf", "-p", ".GCC.command.line", o)


# The same as Clang's: what stands between a jump and where it goes, and between a read and what's made of it.
def fences(cc, options, folder):
    return [(f, sorted(re.findall(r"lfence|__\w+_r11|\borq\b", body))) for f, body in bodies("clang-20" if cc == "gcc" else cc, options, "jumps.c", folder)]


def kept_like_clang(cc, options, folder): return sorted(re.sub(r"^(. )?\w+\.(?=[a-z])", r"\1", re.sub(r"\.\d+$", "", l)) for l in names_left("clang-20" if cc == "gcc" else cc, options, folder))


ABOUT_SELDOM = [(bounds, ["", "-malign-double", "-malign-double -mno-align-double", "-m96bit-long-double"]), (widths, ["-O1 -fstrict-volatile-bitfields"]),
    (names_left, ["-O2", "-O2 -fkeep-static-functions", "-O2 -fkeep-inline-functions", "-O2 -fkeep-static-functions -fkeep-inline-functions"]),
    (by_memory, ["-O1", "-O1 -fpcc-struct-return", "-O1 -fno-reg-struct-return", "-O1 -fpcc-struct-return -freg-struct-return"]), (marks, ["-O1 -fcf-protection -mmanual-endbr", "-O1 -fcf-protection=branch -mmanual-endbr", "-O1 -mmanual-endbr"]),
    (signs, ["", "-fno-ident", "-fno-ident -fident"]), (far, ["-O1 -fno-pie", "-O1 -fno-pie -mno-direct-extern-access", "-O1 -fPIE -mno-direct-extern-access", "-O1 -fno-pie -mno-direct-extern-access -mdirect-extern-access"]),
    (begins, ["-Os -fmin-function-alignment=64", "-Os -fmin-function-alignment=64 -frecord-gcc-switches"]),
    (fences, ["-O2 -mretpoline", "-O2 -mretpoline -mretpoline-external-thunk", "-O2 -mretpoline -mno-retpoline", "-O2 -mlvi-cfi", "-O2 -mlvi-hardening", "-O2 -mlvi-hardening -mno-lvi-hardening", "-O2 -mseses", "-O2 -mspeculative-load-hardening"]),
    (kept_like_clang, ["-O0 -femit-all-decls", "-O2 -fkeep-persistent-storage-variables", "-O2 -fkeep-static-consts"])]


# What npkcee refuses of all that GCC's own list has: it's for another machine, or would change what a program does.
REFUSED = re.compile(r"""--(include-barrier|target-help|help)|-(J|fada-|fchecking|fcilkplus|fgimple
    |fgnu-tm|fhardcfr|fharden-control|fhelp|fleading-underscore|fpath-coverage|fno-preprocessed|fprofile-info|fprofile-report|fsanitize-sections|fsearch-include-path
    |fstack-limit|fstrub|ftarget-help|fversion|fvtv|gbtf|gctf|gprune-btf|gcoff|iplugindir|mx32|mandroid|mbionic|mforce-indirect-call|mmusl|mnop-mcount|mrecord-|mneeded
    |mstack-arg-probe|muclibc|remap|dletters|fcall-saved|fcall-used|ffixed|fhandle-|fno-handle-|mdump-tune|msse5|fcheck-pointer-bounds|mintel-syntax|mno-intel-syntax|masm=intel|mabi=ms)""", re.X)


def all_taken(folder):
    text = "".join(subprocess.run(["gcc", f"--help={h}"], capture_output=True, text=True).stdout for h in ("common", "target", "optimizers", "c", "joined", "separate", "undocumented"))
    options = set()
    for o in re.findall(r"^  (-[-\w+.=<>\[\]|,]+)", text, re.M):
        o = re.sub(r"<([^>]*)>", lambda m: "1" if m[1] in ("number", "byte-size", "n", "count") or "number" in m[1] else m[1].split("|")[0].strip("[]"), o)
        options.add(re.sub(r"\[([^\]]*)\]", lambda m: m[1].split("|")[0], o))
        if re.match(r"-[fmW]", o) and "=" not in o and not re.match(r"-[fmW]no-", o): options.add(o[:2] + "no-" + o[2:])
    def refuses(o): return not REFUSED.match(o) and run(NPKCEE, [o, "-c", "one.c", "-o", "/dev/null"], folder).returncode != 0 and run("gcc", [o, "-c", "one.c", "-o", "/dev/null"], folder).returncode == 0
    with ThreadPoolExecutor(6) as pool:
        for o, refused in zip(sorted(options), pool.map(refuses, sorted(options))):
            if refused: wrong.append(f"GCC takes {o}, and npkcee refuses it")
    return len(options)


def main():
    args = sys.argv[1:]
    keep = args[args.index("--keep") + 1] if "--keep" in args else None
    args = args[:args.index("--keep")] if keep else args
    count, seed = int(args[0]) if args else 400, int(args[1]) if len(args) > 1 else 1
    if keep: os.makedirs(keep, exist_ok=True)
    rnd = random.Random(seed)
    told = subprocess.run(["gcc", "-Q", "--help=target"], capture_output=True, text=True).stdout
    names, tuned = (re.search(f"Known valid arguments for -m{o}= option:\\s*(.*)", told)[1].split() + ["foo", "generic"] for o in ("arch", "tune"))
    mixes = [["-march=" + n] for n in names + [""]] + [["-mtune=" + n] for n in tuned + ["", "native", "x86-64-v2"]] + [[f"-m{no}{f}"] for f in FLAGS for no in ("", "no-")]
    for _ in range(count):
        m = [("-mno-" if rnd.random() < .4 else "-m") + rnd.choice(FLAGS) for _ in range(rnd.randint(1, 4))]
        if rnd.random() < .6: m.insert(rnd.randint(0, len(m)), "-march=" + rnd.choice(names))
        # Without one of AVX-512's sets, GCC keeps what avx10.1 has of it, and diamondrapids.
        if not (re.search("avx10|diamond", " ".join(m)) and "-mno-avx" in " ".join(m)): mixes.append(m)
    with tempfile.TemporaryDirectory(prefix="npkcee-options-") as folder:
        folder = keep or folder
        for name, text in {**HEADERS, "sizes.c": SIZES, "functions.c": FUNCTIONS, "at_once.c": AT_ONCE, "large.c": LARGE, "counted.c": COUNTED, "signs.c": SIGNS, "stacks.c": STACKS, "notes.c": NOTES, "intel.c": INTEL, "wide.c": LONG_DOUBLES, "powers.c": POWERS, "padded.c": PADDED, "apart.c": APART, "fast.c": FAST, "kept.c": KEPT, **SELDOM, "one.c": "int x;\n", **{f"name{i}.c": t + "\n" for i, t in enumerate(NAMES)}}.items():
            os.makedirs(os.path.dirname(f"{folder}/{name}"), exist_ok=True)
            open(f"{folder}/{name}", "w").write(text)
        jobs = [(here, m, folder) if "-march=native" in m else (beside, "instructions", folder, m, instructions) for m in mixes] + [(changed_macros, o.split(), folder) for o in ABOUT_MACROS]
        jobs += [(beside, "-m32", folder, [f"-m{o}={n}"], with_m32) for o, all_of_them in (("arch", names), ("tune", tuned)) for n in all_of_them if n != "native"]
        jobs += [(beside, "sizes.c", folder, o.split(), numbers) for o in ABOUT_NUMBERS]
        jobs += [(beside, NAMES[i], folder, [f"-std={s}", *o.split(), "-c", f"name{i}.c", "-o", "/dev/null"], taken) for i in range(len(NAMES)) for s in ("c89", "gnu89", "c99", "gnu99", "c17", "gnu17", "c23") for o in ("", "-fno-asm", "-fno-asm -fasm")]
        jobs += [(beside, "functions.c", folder, o.split(), functions) for o in ABOUT_FUNCTIONS] + [(beside, "functions.c", folder, o.split(), tables) for o in ABOUT_TABLES]
        jobs += [(beside, "-H", folder, o.split(), shown) for o in ABOUT_FILES] + [(beside, "n.c", folder, o.split(), rules) for o in ABOUT_RULES]
        jobs += [(beside, "at_once.c", folder, o.split(), ran("at_once.c")) for o in ("", "-mcx16", "-O2 -march=x86-64-v2", "-O2 -march=native", "-O2 -march=x86-64-v2 -mno-cx16")]
        jobs += [(beside, "large.c", folder, o.split(), ran("large.c")) for o in ("", "-mcmodel=medium", "-mcmodel=large -O2", "-mcmodel=medium -O2 -fno-pie -no-pie", "-mcmodel=medium -static")]
        jobs += [(beside, "counted.c", folder, o.split(), ran("counted.c")) for o in ("-pg", "-O2 -pg", "-O2 -pg -mfentry", "-O2 -p -static", "-O2 -pg -static-pie")]
        with open(folder + "/letters.c", "wb") as f: f.write(LETTERS)
        jobs += [(beside, "signs.c", folder, o.split(), ran("signs.c")) for o in ("", "-funsigned-bitfields", "-fno-signed-bitfields -funsigned-char", "-funsigned-bitfields -fsigned-bitfields", "-funsigned-char")]
        jobs += [(beside, "letters.c", folder, o.split(), ran("letters.c")) for o in ("-finput-charset=ISO-8859-1", "-finput-charset=latin1 -fexec-charset=ISO-8859-1", "-finput-charset=WINDOWS-1252 -fexec-charset=ISO-8859-15")]
        jobs += [(beside, "intel.c", folder, o.split(), ran("intel.c")) for o in ("-masm=intel", "-masm=intel -O2 -g", "-masm=att -masm=intel -Os")]
        jobs += [(beside, "wide.c", folder, o.split(), ran("wide.c")) for o in ("", "-mlong-double-64", "-mlong-double-64 -O2", "-mlong-double-128 -O2", "-mlong-double-128 -mlong-double-80")]
        jobs += [(beside, "powers.c", folder, o.split(), ran("powers.c")) for o in ("", "-mpc32", "-mpc64", "-mpc80", "-mdaz-ftz", "-ffast-math", "-ffast-math -mno-daz-ftz", "-Ofast -fno-fast-math")] + [(beside, "stacks.c", folder, o.split(), stacks) for o in ("-O0", "-g")]
        jobs += [(beside, "padded.c", folder, o.split(), padding) for o in ("", "-fpatchable-function-entry=5", "-fpatchable-function-entry=16,11", "-fpatchable-function-entry=3,0")]
        jobs += [(beside, "apart.c", folder, o.split(), sections) for o in ("", "-ffunction-sections", "-fdata-sections", "-ffunction-sections -fdata-sections -O2", "-ffunction-sections -fno-function-sections")]
        jobs += [(beside, "notes.c", folder, o.split(), notes) for o in ("-C", "-C -P")]
        jobs += [(beside, "fast.c", folder, [rnd.choice(FLOATING) for _ in range(rnd.randint(1, 4))], floating_macros) for _ in range(60)]
        jobs += [(beside, "fast.c", folder, o.split(), floating_code) for o in ("-O3", "-O3 -ffast-math", "-O3 -mfma", "-O3 -mfma -std=c17", "-O3 -mfma -std=c17 -ffp-contract=fast", "-O3 -mfma -ffp-contract=off",
                                                                             "-O2 -fno-math-errno", "-Ofast -mavx2 -mfma", "-O3 -fcx-limited-range")]
        jobs += [(beside, "kept.c", folder, o.split(), left_alone) for o in ("-O2", "-O2 -fno-inline", "-O2 -fno-jump-tables", "-O2 -fno-optimize-sibling-calls", "-O2 -falign-functions=64", "-O2 -falign-functions=32:20",
                                                                           "-O2 -fPIC -fsemantic-interposition", "-O2 -fPIC -fno-semantic-interposition")]
        jobs += [(beside, ask.__name__, folder, o.split(), ask) for ask, all_of_them in ABOUT_SELDOM for o in all_of_them] + [(beside, "crooked.c", folder, o.split(), ran("crooked.c")) for o in ("-O2 -mincoming-stack-boundary=3", "-O0 -mincoming-stack-boundary=3", "-O2 -g -fPIC -fsemantic-interposition", "-g -fpie -pie -gdwarf64 -fsemantic-interposition -frecord-gcc-switches -fcf-protection")]
        change("gcc", [], folder); change(NPKCEE, [], folder)
        with ThreadPoolExecutor(max(2, min(6, os.cpu_count() // 2))) as pool:
            for job in [pool.submit(*j) for j in jobs]: job.result()
        options = all_taken(folder)
    print(f"{len(jobs)} mixes of options beside GCC, and {options} that GCC lists, {len(wrong)} wrong")
    print("".join(f"  {w}\n" for w in wrong[:12]), end="")
    return bool(wrong)


if __name__ == "__main__":
    sys.exit(main())
