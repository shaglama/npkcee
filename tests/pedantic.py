#!/usr/bin/env python3
"""What came with a newer C, and what only GNU's has: does npkcee say so where GCC does?

    tests/pedantic.py [NUMBER...]

Each line of PROGRAMS has one such thing. It's compiled as every version of C with -pedantic, and with all of -Wc90-c99-compat and its like. Where one of
the two compilers has a warning, or an error, the other has to have one too, but for what's in DIFFERENT.

Each line of tests/pedantic_lines.txt, where \\n starts a new one, is right or wrong C. With -pedantic-errors both have to take it or refuse it, but for those in TAKEN.
"""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

NPKCEE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "build", "npkcee")
COMPAT = "-Wc90-c99-compat -Wc99-c11-compat -Wc11-c23-compat -Wc23-c2y-compat"
MODES = [(m, "-pedantic") for m in ("c90", "c99", "c11", "c17", "c23", "c2y")] + [(m, COMPAT) for m in ("c99", "c17", "c2y")]
# How it begins, and why it's different.
DIFFERENT = {
    "int a[3] = { [1] 5 };": "GCC forgets that a designator is C99's when there's no `=` after it",
    "int a = 0x1p3;": "and that such a number is, for -Wc90-c99-compat", "float a = 0x1.8p1f;": "",
    "void *f(void) { a: return &&a; }": "it tells of an address that's returned, which isn't this test's",
    "int f(int x) { struct s { int a; } y = { x };": "C90 wants constants between braces", "int f(int x) { int a[2] = { x, 1 };": "",
    "#assert x(y)": "which npkcee doesn't have",
}
PROGRAMS = r'''_Complex int a;
_Complex long f(_Complex short x) { return x; }
double _Complex z = 1.0i;
_Complex double y = 2.0 + 3i;
float v = 1.0fi;
_Complex x;
enum e { A = 3000000000u };
enum e { A = -3000000000 };
enum e { A = 1, B };
enum e { A = 2147483647, B };
int g(int n) { enum e { A = 1 ? 2 : n }; return A; }
int s = 1 ? 2 : 3 / 0;
int i; int j = 0 * sizeof(i = 3);
struct f { int n; char c[]; }; struct g { struct f x; int y; };
struct f { int n; char c[]; }; struct f a[3];
struct f { int n; char c[]; } x = { 1, "ab" };
struct f { int n; char c[]; } x = { 1, { 2, 3 } };
union u { int n; char c[]; };
struct f { char c[]; };
struct f { };
struct f { int : 3; };
union u { };
typedef int row[3]; const row *p; int (*q)[3]; void h(void) { p = q; }
void h(const int (*p)[3]); void k(int (*q)[3]) { h(q); }
int (*q)[3]; const int (*p)[3]; void h(int c) { (void)(c ? p : q); }
[[deprecated]] int a;
[[gnu::unused]] static int a;
int f [[noreturn]] (void);
void f(void) { _Complex double z = 1; z++; }
void f(void) { _Complex double z = 1; --z; }

int f(void) { extern int a[]; int (*p)[] = &a; int (*q)[3] = 0; return p == q; }
void (*f)(void); void *p; void g(void) { p = f; }
void (*f)(void); void *p; void g(void) { f = p; }
void (*f)(void); void *p; int g(void) { return f == p; }
void (*f)(void); void *p; void *g(void) { return (void *)f; }
void f(void); void *p = (void *)f;
void (*f)(void); void *p; void *g(int c) { return c ? p : f; }
void (*f)(void); void h(void *); void g(void) { h(f); }
void (*f)(void); void *g(void) { return f; }
void g(void) { void (*f)(void) = (void *)0; void *p = 0; void (*q)(void) = p; }
int f(int x) { switch (x) { case 1 ... 5: return 1; } return 0; }
int a = 0b101;
int a = 0B11, b = 0o17;
char s[] = ("abc");
char s[4] = { ("abc") };
_Alignas(8) int a;
int a = _Alignof(int);
_Static_assert(1, "x");
_Static_assert(1);
static_assert(1, "x");
_Noreturn void f(void);
_Thread_local int a;
_Atomic int a;
_Atomic(int) a;
int f(int x) { return _Generic(x, int: 1, default: 2); }
int f(void) { return _Generic(int, int: 1, default: 2); }
int f(void) { return _Generic(1, int[]: 1, default: 2); }
int f(void) { return _Generic(1, int(void): 1, default: 2); }
struct s { int a; struct { int b; }; };
struct s { int a; union { int b; char c; }; } x;
typedef int t; typedef int t;
int f(int *p) { return p > 0; }
int f(int *p) { return p == 0; }
int f(int *p) { return 0 >= p; }
int f(int x) { return ({ x + 1; }); }
int f(int x) { return x ?: 3; }
double d = 1.0d;
double d = 1.0w;
_BitInt(5) a;
long a = 3wb;
unsigned _BitInt(9) a = 4uwb;
int f(int c) { return c ? 1 : ({ 2; }); }
int g(int); int f(void) { for (int i = 0; ; ) { } }
int f(void) { for (extern int i; ; ) { } }
int f(void) { for (struct s { int a; } x; ; ) { } }
int f(void) { for (enum { A } x; ; ) { } }
int f(void) { for (typedef int t; ; ) { } }
int f(void) { for (static int i; ; ) { } }
const const int a;
typedef const int ci; const ci a;
int * const const p;
enum e *p;
enum e; enum e { A };
enum e : int { A };
enum e : int;
float f = 1.0f16;
_Float32 f = 1.0f32;
double f = 1.0f32x;
struct s { int a; } f(void) { return (struct s){ 1 }; }
int *p = (int[]){ 1, 2 };
int f(void) { return (static int){ 3 }; }
int f(void) { return (constexpr int){ 3 }; }
_Bool b;
struct s { int a[2]; } f(void); int g(void) { return f().a[1]; }
int f(int a[static 3]) { return a[0]; }
int f(int a[const]) { return a[0]; }
int f(int a[restrict 3]) { return a[0]; }
int f(int a[*]);
int f(int n) { int a[n]; return sizeof a; }
struct s { int a; }; void f(void) { return (void)0; }
void g(void); void f(void) { return g(); }
int a[] = { [2] = 1 };
int a[] = { [1 ... 3] = 1 };
struct s { int a; } x = { .a = 1 };
struct s { int a; } x = { a: 1 };
int a[3] = { [1] 5 };
int n; int f(int i) { int a[3] = { [1 ? 1 : n] = 2 }; return a[i]; }
struct s { char c : 3; };
struct s { long c : 3; };
struct s { _Bool c : 1; };
struct s { enum { A } c : 3; };
const const int a;
int f(void) { int a; a = 1; int b; b = a; return b; }
int f(int x) { switch (x) { case (int)1.5: return 1; case 1 ? 2 : 3 / 0: return 2; } return 0; }
_Static_assert(1 ? 1 : 1 / 0, "");
_Static_assert((int)1.5 + (int)(1.0 + 1), "");
struct s { int a : 1 + (int)1.5; };
int a = {};
int a[3] = {};
struct s { int a; } x = {};
int f(void) { int a = {}; return a; }
struct s { int a;; };
struct s { int a; ; int b; };
;
int f(void) { return 1; };
long long a;
unsigned long long a = 1ull;
long a = 5000000000;
long a = 1ll;
inline int f(void) { return 1; }
int f(int * restrict p) { return *p; }
int f(void) { // x
return 1; }
enum e { A, };
int a = 0x1p3;
float a = 0x1.8p1f;
#define F(...) 1
#define F(a, ...) a
#define F(x...) x
#define F(a) 1
int f(void) { return F(); }
int a = 1'000;
int f(int, int x) { return x; }
int f(int) { return 1; }
int f(int x) { a: }
int f(int x) { a: int y = 1; return y; }
int f(int x) { switch (x) { case 1: } return 1; }
void f(void) { lab: ; int x; goto lab; }
char c = u8'a';
int c = L'a';
int c = u'a';
char *c = u8"a";
_Pragma("x") int a;
typeof(int) a;
__typeof__(int) a;
typeof_unqual(int) a;
constexpr int a = 1;
auto a = 1;
nullptr_t a;
void *p = nullptr;
bool b = true;
_Bool b = __extension__ 1;
int a = __extension__ (0b11);
int f(void) { return __extension__ ({ 1; }); }
thread_local int a;
alignas(8) int a;
int f(...);
int f(...) { return 1; }
int f(void) { if (int i = 3) return i; return 0; }
int f(void) { while (1) { } a: while (1) { break a; } return 0; }
void *p; int f(void) { return *(char *)p + sizeof(void); }
void *f(void *p) { return p + 1; }
int f(void) { goto *(void *)0; }
void *f(void) { a: return &&a; }
int a __attribute__((unused));
__int128 a;
int f(int x, x);
main() { return 0; }
f(x) int x; { return x; }
int f(x) { return x; }
int f(a, b) int a; { return a + b; }
int f(void) { return ; }
void f(void) { return 1; }
char a[2] = "abc";
unsigned char a[] = u8"abc";
int f(int a, int b[a]) { return b[0]; }
int a = sizeof(struct s { int x; });
int f(int x) { struct s { int a; } y = { x }; return y.a; }
int f(int x) { int a[2] = { x, 1 }; return a[0]; }
int f(int); int g(void) { return f((int){ 1 }); }
#include <stddef.h>
#if 1 == 1L && 0x7fffffffffffffff
#endif
#elifdef
#warning x
#embed "/dev/null"
#ident "x"
#if 0
#elifdef X
#endif
#if __has_include(<x.h>)
#endif
#assert x(y)
#include_next <stddef.h>
char *s = "\\e";
char *s = "a" "b";
int a$b;
'''
# Lines that belong together, by how the first begins, and how many come after it.
TOGETHER = {"#define F(a) 1":1,"#if 1 == 1L && 0x7fffffffffffffff":1,"#if 0":2,"#if __has_include(<x.h>)":1,"int f(void) { // x":1}


# Lines that only one of the two takes with -pedantic-errors.
TAKEN = {
    "int é;": "GCC knows no such letters in C89's names. npkcee takes them there, as Clang does",
    "#pragma STDC FP_CONTRACT ON": "a file with nothing in it but this: to GCC it's empty",
    "void v;": "GCC takes a variable that nothing can be in, and Clang doesn't either",
    "int a[1 << 33 ? 1 : 2];": "npkcee and Clang tell of the shift",
    "int a = (int) 1e20;": "it's too large for an int, and whoever writes a cast knows that",
    "enum { A = 1 ? 2 : (3, 4) };": "C89 has no comma in a constant, not even where nobody works it out",
    'int a = *"abc";': 'GCC takes `"abc"[1]` for a constant, and not this',
    'int a = "a" == "b";': "nobody knows whether two strings are one, and GCC says no",
}


def lines_taken():
    with open(os.path.dirname(os.path.abspath(__file__)) + "/pedantic_lines.txt") as f: lines = f.read().splitlines()
    tries = [(l, m) for l in lines for m in ("c89", "c99", "c11", "c17", "c23")]
    def takes(compiler, line, mode): return subprocess.run([compiler, "-std=" + mode, "-pedantic-errors", "-fsyntax-only", "-xc", "-"], input=line.replace("\\n", "\n") + "\n", capture_output=True, text=True).returncode == 0
    def differ(t): return takes("gcc", *t) != takes(NPKCEE, *t)
    with ThreadPoolExecutor(os.cpu_count()) as pool: wrong = [f"{l}  with -std={m}" for (l, m), d in zip(tries, pool.map(differ, tries)) if d and l not in TAKEN]
    print("%d lines with -pedantic-errors in 5 ways: %d differ from GCC" % (len(lines), len(wrong)))
    print("".join(f"    {w}\n" for w in wrong[:12]), end="")
    return len(wrong)


def programs():
    lines, out, i = PROGRAMS.split("\n"), [], 0
    while i < len(lines):
        n = TOGETHER.get(lines[i], 0)
        out.append("\n".join(lines[i:i + n + 1]))
        i += n + 1
    return [p for p in out if p.strip()]


def said(compiler, mode, options, text):
    r = subprocess.run([compiler, "-std=" + mode, *options.split(), "-fsyntax-only", "-xc", "-"], input=text + "\n", capture_output=True, text=True, errors="replace")
    return "an error" if "error:" in r.stderr else "; ".join(re.sub(r"\s*\[.*", "", w) for w in re.findall(r"warning: (.*)", r.stderr))


def compare(text):
    wrong = []
    for mode, options in MODES:
        theirs, ours = said("gcc", mode, options, text), said(NPKCEE, mode, options, text)
        if bool(theirs) != bool(ours) or (theirs == "an error") != (ours == "an error"):
            wrong.append("%s %s: GCC has %s, and npkcee %s" % (mode, options.split()[0], theirs[:90] or "nothing", ours[:90] or "nothing"))
    return wrong


def main():
    all_of_them = programs()
    chosen = [all_of_them[int(n)] for n in sys.argv[1:]] or all_of_them
    bad = 0
    with ThreadPoolExecutor(os.cpu_count()) as pool:
        for text, wrong in zip(chosen, pool.map(compare, chosen)):
            if not wrong or any(text.startswith(d) for d in DIFFERENT):
                continue
            bad += 1
            print(text.replace("\n", " | ")[:110] + "\n    " + "\n    ".join(wrong[:4]))
    print("%d small programs in %d ways: %d differ from GCC" % (len(chosen), len(MODES), bad))
    if not sys.argv[1:]: bad += lines_taken()
    sys.exit(1 if bad else 0)


main()
