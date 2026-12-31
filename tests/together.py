#!/usr/bin/env python3
"""Random programs that put the rarer parts of C inside each other, against GCC and Clang.

    tests/together.py [COUNT [SEED]] [low] [nested] [openmp]

Values of `({ })`, atomics, `_BitInt`, arrays of variable length and pointers to them, compound
literals, `_Generic`, `typeof`, vectors, complex numbers, bit-fields, `goto *`, `switch` with ranges,
and what checks for overflow: each has parts that are any of the others. What changes a variable has
one of its own, so no result depends on an order that C leaves open. Built by GCC at -O0 and -O2, by
Clang at -O1, and by npkcee at -O0, -O1 and -O2 -g. With `low` it's all for -m32, without `__int128`.
With `nested` there are GNU's functions inside others too, and with `openmp` what threads do together: GCC alone says what's right then.
"""
import concurrent.futures, os, random, shutil, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + "/tests/tools")
import low

LOW = "low" in sys.argv
NESTED = "nested" in sys.argv         # functions inside others, which Clang doesn't have
OPENMP = "openmp" in sys.argv
NPKCEE = os.environ.get("NPKCEE", ROOT + "/build/npkcee")

HEAD = """#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <alloca.h>
typedef unsigned long long U;
typedef int v4 __attribute__((vector_size(16)));
typedef unsigned short v8 __attribute__((vector_size(16)));
typedef double d2 __attribute__((vector_size(16)));
typedef unsigned char v16 __attribute__((vector_size(16)));
struct s { int a; short b[3]; char c; };
struct f { unsigned a : 5; int b : 13; U c : 37; _Bool d : 1; signed char e : 4; };
struct big { U v[5]; double d; };
struct mixed { float x; int y; double z; };
union w { U u; int i[2]; short h[4]; float f; unsigned char c[8]; };
enum small : unsigned char { A = 3, B = 200 };
static U sum = 5381;
static void mix(U v) { sum = (sum ^ v) * 1099511628211ULL; sum ^= sum >> 29; }
static struct s make(U n) { struct s s = { (int) n, { (short) n, (short) (n >> 7), 3 }, (char) (n >> 3) }; return s; }
static struct big large(U n) { struct big b = { { n, n * 3, ~n }, (double) (n & 65535) }; return b; }
static struct mixed three(U n) { return (struct mixed) { (float) (n & 4095), (int) (n >> 5), (double) (n & 1048575) / 4 }; }
static U total(int n, ...) { va_list l; va_start(l, n); U t = 0; while (n--) { t = t * 31 + va_arg(l, U); t += (U) va_arg(l, struct s).a; t ^= (U) (long) va_arg(l, double); } va_end(l); return t; }
static inline U twice(U n) { static const U kept = 7; return n + (n & kept); }
static void bump(U **p) { **p = **p * 3 + 1; }
static void count(int *p) { sum += (U) *p & 1; }
static U less(U n) { return n - 7; }
static U more(U n) { return n * 5 + 7; }
static struct f fields(U n) { return (struct f) { .a = (unsigned) n, .b = (int) (n >> 9) % 4000, .c = n * 3, .d = n & 2, .e = 3 }; }
static struct s by_place(struct s *p, struct s q) { p->a ^= q.a; q.b[0] += 1; p->c = 1; return q; }
static U rows(int n, int m, short a[n][m], int at) { return (U) a[at % n][at % m] + sizeof a[0] + (U) (&a[1] - &a[0]); }
"""

INTS = ["char", "signed char", "unsigned char", "short", "unsigned short", "int", "unsigned", "long", "unsigned long", "U", "long long",
        "_Bool", "__int128", "unsigned __int128", "enum small", "unsigned _BitInt(7)", "_BitInt(23)", "unsigned _BitInt(65)", "_BitInt(100)", "unsigned _BitInt(33)"]

if LOW: INTS = [t for t in INTS if "128" not in t]

SIGNED = ["int", "long", "long long", "__int128", "_BitInt(23)", "_BitInt(100)"]       # with these ++ can overflow

class Maker:
    def __init__(self, seed):
        self.r = random.Random(seed)
        self.n = 0
        self.names = []             # each is an expression that can be read here
        self.copies = []            # those that a region of OpenMP has copies of

    def new(self, letter="x"):
        self.n += 1
        return f"{letter}{self.n}"

    def leaf(self):
        r = self.r
        if self.names and r.random() < .7: return f"(U) {r.choice(self.names)}"
        return r.choice([f"{r.randint(0, 9)}ULL", f"{r.getrandbits(r.choice([8, 16, 31, 63]))}ULL", "~0ULL", "(U) -1", "(U) 'a'", '(U) "word"[2]', "(U) B", "(U) sizeof(struct f)", "(U) 0x1p3", "(U) L'x'"])

    def inside(self, make):
        """What `make` answers, whose names end with it."""
        kept = self.names[:]
        out = make()
        self.names = kept
        return out

    def small(self, d, most):       # an index
        return f"({self.e(d)}) % {most}"

    def e(self, d):                 # a U
        r = self.r
        if d <= 0: return self.leaf()
        kinds = [self.plain] * 5 + [self.compare, self.choice, self.block, self.block, self.atomic, self.atomic, self.odd, self.vla, self.vla, self.literal,
                 self.generic, self.vector, self.vector, self.complex, self.bits, self.checked, self.call, self.punned, self.floating, self.pointer, self.jumps, self.switched, self.loop,
                 self.cleaned, self.left, self.left, self.records, self.records, self.functions, self.memory, self.local, self.local, self.whole_complex, self.asm, self.converted, self.places]
        if NESTED: kinds += [self.nested] * 8
        if OPENMP: kinds += [self.shared] * 8
        way = r.choice(kinds)
        if way == (self.jumps if self.varies else self.vla): way = self.block           # "goto *" in a function doesn't go with arrays of variable length
        return self.inside(lambda: way(d - 1))

    def plain(self, d):
        r = self.r
        op = r.choice(["+", "-", "*", "&", "|", "^", "<<", ">>", "/", "%", ","])
        a, b = self.e(d), self.e(d - 1)
        if op in ("<<", ">>"): return f"(({a}) {op} (({b}) & 63))"
        if op in ("/", "%"): return f"(({a}) {op} (({b}) | 1))"
        if op == ",": return f"((void) ({a}), {b})"
        return r.choice(["(({}) {} ({}))", "(U) (({}) {} ({}))"]).format(a, op, b)

    def compare(self, d):
        r = self.r
        s, t = r.choice(INTS), r.choice(INTS)
        return f"(U) (({s}) ({self.e(d)}) {r.choice(['<', '>', '<=', '>=', '==', '!='])} ({t}) ({self.e(d - 1)}))"

    def choice(self, d):
        r = self.r
        k = r.random()
        if k < .3: return f"(({self.e(d)}) ?: ({self.e(d - 1)}))"
        if k < .6: return f"(({self.e(d)}) & 1 ? ({self.e(d - 1)}) : ({self.e(d - 1)}))"
        if k < .8: return f"(U) (({self.e(d)}) & 4 {r.choice(['&&', '||'])} !({self.e(d - 1)}))"
        return f"(U) (({self.e(d)}) & 1 ? ({r.choice(INTS)}) ({self.e(d - 1)}) : ({r.choice(INTS)}) ({self.e(d - 1)}))"

    def change(self, x, type, d):
        """A statement that changes X, for which every value goes."""
        r = self.r
        k = r.random()
        if k < .2 and type in SIGNED and not x.startswith("at"): k = .3
        if type == "_Bool": return r.choice([f"{x} = ({self.e(d)}) & 2;", f"{x} ^= ({self.e(d)}) & 1;", f"{x}++;", f"{x} |= {x};", f"{x} = !{x};"])
        if k < .2: return r.choice([f"{x}++;", f"{x}--;", f"++{x};", f"--{x};"]) if type != "enum small" else f"{x} = (enum small) ({x} + 1);"
        if k < .5: return f"{x} {r.choice(['^=', '&=', '|='])} {self.e(d)};"
        if k < .8: return f"{x} {r.choice(['+=', '-=', '*='])} ({self.e(d)}) & 15;" if "int" not in type.split() and "long" not in type and "BitInt" not in type and "128" not in type else f"{x} = ({type}) ((U) {x} {r.choice('+-*')} ({self.e(d)}));"
        if x.startswith("at"): return f"{x} ^= 5;"                       # Clang forgets the sign here: findings/narrow_atomic.c
        if k < .9: return f"{x} {r.choice(['/=', '%='])} (({self.e(d)}) & 7) + 1;"
        return f"{x} >>= ({self.e(d)}) & 3;"

    def block(self, d):
        r = self.r
        x, t = self.new(), r.choice(INTS)
        start = f"({t}) ({self.e(d)})"
        head = r.choice([f"{t} {x} = {start};", f"__auto_type {x} = {start};", f"__typeof__({start}) {x} = {start};"])
        self.names.append(x)
        body = " ".join(self.change(x, t, d - 1) for _ in range(r.randint(1, 3)))
        return f"({{ {head} {body} {r.choice(['', 'mix((U) ' + x + ');'][:1])} (U) {x}; }})"

    def atomic(self, d):
        r = self.r
        x = self.new("at")
        if r.random() < .2:
            t = r.choice(["float", "double"])
            return f"({{ _Atomic {t} {x} = ({t}) (({self.e(d)}) & 1023); {x} += 2; {x} *= 3; {x}++; {x} -= (({self.e(d - 1)}) & 255); (U) (long) {x}; }})"
        if r.random() < .15:
            return f"({{ static int {x}a[9]; int *_Atomic {x} = {x}a; {x}++; if (({self.e(d)}) & 3) ++{x}; else {x}--; (U) ({x} - {x}a); }})"
        t = r.choice(INTS[:12] + ["enum small"])
        start = self.e(d)
        self.names.append(x)
        body = " ".join(self.change(x, t, d - 1) for _ in range(r.randint(1, 3)))
        y = self.new()
        last = r.choice([f"(U) {x}", f"(U) __atomic_fetch_add(&{x}, 1, __ATOMIC_SEQ_CST) + (U) {x}" if t not in ("_Bool", "enum small") else f"(U) {x}",
                         f"({{ {t} {y} = 3; (U) __atomic_compare_exchange_n(&{x}, &{y}, 7, 0, 5, 5) + (U) {y}; }})" if t not in ("_Bool", "enum small") else f"(U) {x}"])
        if "__atomic" in last: return f"({{ {t} {x} = ({t}) ({start}); {body} {last}; }})"
        return f"({{ _Atomic({t}) {x} = ({t}) ({start}); {body} {last}; }})"

    def odd(self, d):
        r = self.r
        x, w = self.new("b"), r.randint(2, 128)
        t = f"unsigned _BitInt({w})"
        start = self.e(d)
        self.names.append(x)
        body = " ".join(f"{x} {r.choice(['+=', '-=', '*=', '^=', '|=', '&='])} ({t}) ({self.e(d - 1)});" for _ in range(r.randint(1, 3)))
        end = r.choice([f"(U) {x}", f"(U) ({x} >> {r.randrange(w)})", f"(U) ({x} << {r.randrange(w)})", f"(U) (_BitInt({w})) {x}", f"(U) ({x} / (({t}) ({self.e(d - 1)}) | 1))", f"(U) (-{x} > {x})"])
        return f"({{ {t} {x} = ({t}) ({start}); {body} {end}; }})"

    def vla(self, d):
        r = self.r
        n, a, i, p = self.new("n"), self.new("a"), self.new("i"), self.new("p")
        t = r.choice(["short", "int", "U", "char", "struct s"])
        m = r.randint(1, 4)
        head = f"int {n} = 2 + (int) ({self.small(d, 5)});"
        put = (lambda v: f"make({v})") if t == "struct s" else (lambda v: f"({t}) ({v})")
        get = ".b[1]" if t == "struct s" else ""
        k = r.random()
        if k < .4:
            self.names += [n]
            fill = f"for (int {i} = 0; {i} < {n}; {i}++) {a}[{i}] = {put(f'(U) {i} * 7 + ({self.e(d - 1)})')};"
            self.names.append(f"{a}[{n} - 1]{get}")
            return f"({{ {head} {t} {a}[{n}]; {fill} (U) {a}[{self.small(d - 1, n)}]{get} + sizeof {a} + ({self.e(d - 1)}); }})"
        if k < .75:
            j = self.new("j")
            self.names += [n]
            fill = f"for (int {i} = 0; {i} < {n}; {i}++) for (int {j} = 0; {j} < {n} + {m}; {j}++) {a}[{i}][{j}] = {put(f'(U) {i} * 7 + (U) {j} + ({self.leaf()})')};"
            use = r.choice([f"{t} (*{p})[{n} + {m}] = {a}; {p}++; (U) (*{p})[{self.small(d - 1, n)}]{get} + (U) ({p} - {a}) + sizeof *{p};",
                            f"__typeof__({a}[0]) *{p} = &{a}[1]; (U) {p}[-1][{n}]{get} + sizeof(__typeof__(*{p}));",
                            f"(U) {a}[{n} - 1][{self.small(d - 1, n)}]{get} + (U) ((char *) &{a}[1] - (char *) {a});",
                            f"typedef {t} {p}t[{n}++]; U {p} = sizeof({t}[{n}++]); (U) {n} + sizeof({p}t) + {p} + (U) 0 * (U) {a}[0][0]{get};"])
            return f"({{ {head} {t} {a}[{n}][{n} + {m}]; {fill} {use} }})"
        if k < .9: return f"({{ {head} short {a}[{n}][{m}]; memset({a}, {r.randint(0, 99)}, sizeof {a}); rows({n}, {m}, {a}, (int) ({self.small(d, 50)})); }})"
        return f"({{ {head} {t} *{a} = alloca(sizeof *{a} * (unsigned) {n}); {a}[{n} - 1] = {put(self.e(d - 1))}; (U) {a}[{n} - 1]{get}; }})"

    def literal(self, d):
        r = self.r
        return r.choice([lambda: f"(U) ((struct s) {{ (int) ({self.e(d)}), {{ [1] = (short) ({self.e(d - 1)}) }}, .c = 4 }}).{r.choice(['a', 'b[1]', 'b[0]', 'c'])}",
                         lambda: f"(U) (int[]) {{ (int) ({self.e(d)}), {r.randint(0, 9)}, (int) ({self.e(d - 1)}) }}[{self.small(d - 1, 3)}]",
                         lambda: f"(U) *&(short) {{ (short) ({self.e(d)}) }}",
                         lambda: f"(U) (&(struct s) {{ .b = {{ 1, (short) ({self.e(d)}) }} }})->b[{self.small(d - 1, 3)}]",
                         lambda: f"(U) \"some text\"[{self.small(d, 10)}]",
                         lambda: f"(U) (struct f) {{ .c = {self.e(d)}, .b = (int) ({self.small(d - 1, 4000)}) }}.{r.choice('abcde')}"])()

    def generic(self, d):
        r = self.r
        t = r.choice(["char", "short", "int", "unsigned", "long", "float", "_Bool", "unsigned char"])
        v = f"({t}) ({self.e(d - 1)})" if t != "float" else "1.0f"
        arms = [f"{x}: {self.e(d - 1)}" for x in r.sample(["char", "short", "int", "unsigned", "long", "float", "_Bool", "unsigned char"], 3)]
        arms.insert(r.randint(0, 3), f"default: {self.e(d)}")
        control = r.choice([v, f"+{v}", f"({v}) + 1L"])
        return f"_Generic({control}, {', '.join(arms)})"

    def vector(self, d):
        r = self.r
        k = r.random()
        x = self.new("vec")
        four = lambda q: f"(v4) {{ (int) ({self.e(q)}), {r.randint(-9, 9)}, (int) ({self.e(q - 1)}), {r.randint(0, 2 ** 30)} }}"
        if k < .4:
            op = r.choice(["^", "&", "|"])
            return f"({{ v4 {x} = {four(d)}; {x} {op}= {four(d - 1)}; {x}[{r.randrange(4)}] ^= {r.randint(0, 99)}; (U) ({x} {r.choice(['>', '==', '<=', '^', '&'])} {four(d - 1)})[{self.small(d - 1, 4)}]; }})"
        if k < .6: return f"(U) ((v8) {{ (unsigned short) ({self.e(d)}), 2, 3, (unsigned short) ({self.e(d - 1)}) }} {r.choice(['*', '+', '-', '/'])} {r.choice(['(v8) { 1, 2, 3, 4, 5, 6, 7, 8 }', '(unsigned short) 5'])})[{self.small(d - 1, 8)}]"
        if k < .75: return f"(U) (long) ((d2) {{ (double) (({self.e(d)}) & 1023), 2.5 }} {r.choice('+-*')} 4.0)[{self.small(d - 1, 2)}]"
        if k < .9: return f"(U) __builtin_shufflevector({four(d)}, {four(d - 1)}, {', '.join(str(r.randrange(8)) for _ in range(4))})[{self.small(d - 1, 4)}]"
        return f"({{ v16 {x} = (v16) {four(d)}; {x} += {x}; ((__typeof__((U) 1) *) &(d2) {{ 1 }})[0] * 0 + (U) {x}[{self.small(d - 1, 16)}]; }})"

    def complex(self, d):
        r = self.r
        x = self.new("z")
        num = lambda q: f"(({self.e(q)}) & 255)"
        op = r.choice("+-*")
        end = r.choice([f"(U) (long) __real__ {x}", f"(U) (long) __imag__ {x}", f"(U) (long) __imag__ ~{x}", f"(U) ({x} == {num(d - 1)})"])
        return f"({{ _Complex {r.choice(['double', 'float'])} {x} = (double) {num(d)} + (double) {num(d - 1)} * 1.0i; {x} {op}= (double) {num(d - 1)} + 2.0i; __imag__ {x} += 1; {end}; }})"

    def bits(self, d):
        r = self.r
        x = self.new("f")
        t = []
        for _ in range(r.randint(1, 4)):
            m = r.choice("abcde")
            if m == "d": t.append(f"{x}.d {r.choice(['=', '^=', '|='])} ({self.e(d - 1)}) & 1;")
            elif m in "be": t.append(f"{x}.{m} {r.choice(['^=', '&=', '|='])} (int) ({self.e(d - 1)}) & 7;")
            else: t.append(r.choice([f"{x}.{m} {r.choice(['=', '+=', '*=', '^='])} {self.e(d - 1)};", f"{x}.{m}++;", f"--{x}.{m};"]))
        return f"({{ struct f {x} = {{ .c = {self.e(d)} }}; {' '.join(t)} (U) ({x}.{r.choice('abcde')} {r.choice(['=', '='])} {r.randint(0, 1)}) + (U) {x}.a * 3 + (U) {x}.b * 5 + (U) {x}.c * 7 + {x}.d + (U) {x}.e; }})"

    def checked(self, d):
        r = self.r
        x = self.new("o")
        t = r.choice(INTS[:11] + ([] if LOW else ["__int128", "unsigned __int128"]))
        s, u = r.choice(INTS[:11]), r.choice(INTS[:11])
        return f"({{ {t} {x}; (U) __builtin_{r.choice(['add', 'sub', 'mul'])}_overflow(({s}) ({self.e(d)}), ({u}) ({self.e(d - 1)}), &{x}) + (U) {x} * 2; }})"

    def call(self, d):
        r = self.r
        return r.choice([lambda: f"(U) make({self.e(d)}).b[{self.small(d - 1, 3)}]", lambda: f"large({self.e(d)}).v[{self.small(d - 1, 5)}]", lambda: f"(U) (long) three({self.e(d)}).{r.choice('xyz')}",
                         lambda: f"total(2, {self.e(d)}, make({self.e(d - 1)}), 2.5, {self.e(d - 1)}, (struct s) {{ 5 }}, (double) (({self.e(d - 1)}) & 63))", lambda: f"twice({self.e(d)})",
                         lambda: f"(U) __builtin_popcountll({self.e(d)})", lambda: f"(U) __builtin_bswap32((unsigned) ({self.e(d)}))", lambda: f"(U) strlen(&\"abcdefgh\"[{self.small(d, 9)}])"])()

    def punned(self, d):
        r = self.r
        x = self.new("w")
        return f"({{ union w {x} = {{ {self.e(d)} }}; {x}.{r.choice(['i[1]', 'h[2]', 'c[5]', 'h[0]'])} ^= ({self.e(d - 1)}) & 99; {r.choice([f'(U) {x}.i[0] + (U) {x}.h[3]', f'{x}.u', f'(U) {x}.c[({self.e(d - 1)}) % 8]'])}; }})"

    def floating(self, d):
        r = self.r
        t = r.choice(["float", "double", "long double", "__float128"])
        return f"(U) (long) (({t}) (({self.e(d)}) & 2047) {r.choice(['+', '-', '*', '<', '=='])} ({r.choice(['float', 'double', 'int', 'long double'])}) (({self.e(d - 1)}) & 15))"

    def pointer(self, d):
        r = self.r
        a, p = self.new("a"), self.new("p")
        return f"({{ int {a}[4][5] = {{ [1] = {{ 1, 2, (int) ({self.e(d)}) }}, [3][2] = 8 }}; int (*{p})[5] = {a} + ({self.small(d - 1, 3)}); {p}{r.choice(['++', '+= 1'])}; int *{p}q = *{p} + 2; (U) {p}q[0] + (U) ({p}q - {a}[0]) + (U) ({p} > {a}); }})"

    def jumps(self, d):
        r = self.r
        t, l, x = self.new("t"), self.new("l"), self.new("k")
        n = r.randint(2, 4)
        labels = ", ".join(f"&&{l}_{i}" for i in range(n))
        order = list(range(n))
        r.shuffle(order)
        self.names.append(x)
        table, go = (f"static void *const {t}[] = {{ {labels} }};", f"goto *{t}[({self.e(d)}) % {n}];") if r.random() < .6 else \
                    (f"static const int {t}[] = {{ {', '.join(f'&&{l}_{i} - &&{l}_0' for i in range(n))} }};", f"goto *(&&{l}_0 + {t}[({self.e(d)}) % {n}]);")
        body = " ".join(f"{l}_{i}: {x} += {self.e(d - 1)}; {r.choice(['', f'goto {l}_e;'])}" for i in order)
        return f"({{ __label__ {', '.join(f'{l}_{i}' for i in range(n))}, {l}_e; U {x} = {r.randint(0, 9)}; {table} {go} {body} {l}_e: {x}; }})"

    def switched(self, d):
        r = self.r
        x = self.new("k")
        t = r.choice(["int", "unsigned char", "U", "short", "enum small", "long"])
        self.names.append(x)
        out = [f"case {lo} ... {lo + r.randint(0, 30)}:" if r.random() < .5 else f"case {lo}:" for lo in range(0, 200, 40)]
        r.shuffle(out)
        out.insert(r.randint(0, 5), "default:")
        out = " ".join(f"{c} {x} {r.choice(['+=', '^=', '*='])} {self.e(d - 1)}; {r.choice(['break;', 'break;', ''])}" for c in out[:r.randint(2, 6)])
        return f"({{ U {x} = {r.randint(0, 9)}; switch (({t}) (({self.e(d)}) & 255)) {{ {out} }} {x}; }})"

    def loop(self, d):
        r = self.r
        x, i = self.new("k"), self.new("i")
        self.names += [x, i]
        way = r.choice([f"for (U {i} = 0; {i} < {r.randint(1, 4)}; {i}++)", f"for (unsigned _BitInt(9) {i} = 510; {i}; {i}++)", f"for (unsigned char {i} = 253; {i} != 1; {i}++)"])
        body = f"{x} = {x} * 3 + ({self.e(d - 1)}); " + r.choice(["", f"if ({x} & 1) continue; {x}++;", f"if ({x} % 5 == 0) break;"])
        return f"({{ U {x} = {self.leaf()}; {way} {{ {body} }} {x}; }})".replace(f"U {x} = (U) {x};", f"U {x} = 1;").replace(f"U {x} = (U) {i};", f"U {x} = 2;")

    def cleaned(self, d):
        r = self.r
        k, p, c = self.new("k"), self.new("p"), self.new("c")
        self.names.append(k)
        body = r.choice([f"if (({self.e(d - 1)}) & 1) {k} += 3;", f"{k} ^= {self.e(d - 1)};", f"{{ __attribute__((cleanup(bump))) U *{p}i = &{k}; {k} += {self.e(d - 1)}; }}"])
        return r.choice([f"({{ U {k} = {self.leaf() if r.random() < .3 else '4'}; {{ __attribute__((cleanup(bump))) U *{p} = &{k}; {body} }} {k}; }})".replace(f"(U) {k};", "7;", 1),
                         f"({{ U {k} = 5; for (int {c} = 0; {c} < 4; {c}++) {{ __attribute__((cleanup(bump))) U *{p} = &{k}; if (({k} ^ ({self.e(d - 1)})) & 1) continue; if ({k} % 7 == 3) break; {body} }} {k}; }})",
                         f"({{ U {k} = 6; U {p}r = ({{ __attribute__((cleanup(bump))) U *{p} = &{k}; {body} {k}; }}); {k} * 2 + {p}r; }})"])

    def left(self, d):              # out of a value before it's done
        r = self.r
        k, i, l = self.new("k"), self.new("i"), self.new("out")
        self.names += [k, i]
        cond = lambda: f"(({self.e(d - 1)}) ^ {k}) % {r.randint(2, 5)} == 1"
        way = r.choice(["break", "continue", f"goto {l}"])
        inner = f"{k} += ({self.leaf()}) * ({{ if ({cond()}) {way}; {self.e(d - 1)}; }}) + {i};"
        loop = r.choice([f"for (U {i} = 0; {i} < 4; {i}++) {{ {inner} }}", f"for (U {i} = 0; ({{ {k} ^= {i}; {i} < 5; }}); {i}++) {{ {inner} }}",
                         f"U {i} = 0; do {{ {i}++; {inner} }} while (({{ if ({k} == 9) goto {l}; {i} < 4; }}));", f"U {i} = 3; while ({i}-- && {k} != 5) {{ {inner} }}"])
        return f"({{ __label__ {l}; U {k} = {r.randint(1, 9)}; {{ {loop} }} {k}++; {l}: ; {k}; }})"

    def records(self, d):
        r = self.r
        s = self.new("s")
        one = lambda: r.choice([f"make({self.e(d - 1)})", f"(struct s) {{ .a = (int) ({self.e(d - 1)}), .b = {{ 4, 5 }} }}", f"{s}"])
        part = r.choice(["a", "b[1]", f"b[{self.small(d - 1, 3)}]", "c"])
        return f"({{ struct s {s} = make({self.e(d)}), {s}b = {{ 1, {{ 2, 3 }}, 4 }}; " + r.choice([
            f"(U) (({self.e(d - 1)}) & 1 ? {one()} : {one()}).{part};", f"(U) ({s}b = {one()}).{part} + (U) {s}b.a;", f"(U) (({self.leaf()}), {one()}).{part};",
            f"(U) by_place(&{s}b, {one()}).{part} + (U) {s}b.a + (U) {s}b.c;", f"struct s *{s}p = ({self.e(d - 1)}) & 2 ? &{s} : &{s}b; {s}p->b[{self.small(d - 1, 3)}] ^= 5; *{s}p = *{s}p; (U) {s}.{part} + (U) {s}b.{part} + (U) {s}p->{part};",
            f"struct s {s}r[3] = {{ {s}, [2] = {one()} }}; {s}r[1] = {s}r[2]; {s}r[0].b[2]++; (U) {s}r[{self.small(d - 1, 3)}].{part} + (U) {s}r[1].a;"]) + " })"

    def functions(self, d):
        r = self.r
        f = self.new("fn")
        return r.choice([lambda: f"(({self.e(d)}) & 1 ? less : more)({self.e(d - 1)})", lambda: f"({{ U (*{f}[])(U) = {{ less, &more, *twice }}; {f}[{self.small(d, 3)}]({self.e(d - 1)}); }})",
                         lambda: f"(U) fields({self.e(d)}).{r.choice('abcde')}", lambda: f"(**more)({self.e(d)})",
                         lambda: f"({{ __typeof__(less) *{f} = less; if (({self.e(d)}) % 3) {f} = more; {f} == more ? {f}({self.e(d - 1)}) : {f}(1); }})"])()

    def memory(self, d):
        r = self.r
        a, b, n = self.new("m"), self.new("m"), self.new("n")
        return f"({{ unsigned char {a}[24], {b}[24]; U {n} = {self.e(d)}; memset({a}, (int) ({self.e(d - 1)}) & 255, sizeof {a}); memcpy({b}, {a}, 24); memcpy({b} + ({self.small(d - 1, 16)}), &{n}, sizeof {n}); " + r.choice([
            f"memmove({b} + 1, {b}, ({self.small(d - 1, 23)})); (U) {b}[{self.small(d - 1, 24)}] + (U) {b}[2] * 256;", f"(U) (memcmp({a}, {b}, 24) > 0) + (U) {b}[{self.small(d - 1, 24)}];",
            f"unsigned {n}u; memcpy(&{n}u, {b} + ({self.small(d - 1, 20)}), 4); (U) {n}u;", f"(U) __builtin_bcmp({b}, {b} + 8, 8) * 0 + *(U *) __builtin_memcpy(&{n}, {b} + 8, 8);"]) + " })"

    def local(self, d):             # types and constants of a block's own
        r = self.r
        t, x = self.new("t"), self.new("x")
        return r.choice([
            lambda: f"({{ enum {{ {t}a = {r.randint(0, 9)}, {t}b = {t}a + {r.randint(1, 9)} }}; (({self.e(d)}) & 1 ? {t}a : {t}b) + ({self.e(d - 1)}); }})",
            lambda: f"({{ struct {t} {{ _BitInt({r.randint(9, 60)}) a; unsigned _BitInt({r.randint(9, 60)}) b : {r.randint(1, 9)}; struct {{ short in; }}; }} {x} = {{ .in = (short) ({self.e(d)}) }}; {x}.b = (unsigned) ({self.e(d - 1)}) & 1; {x}.a = {x}.in; (U) {x}.a + (U) {x}.b; }})",
            lambda: f"({{ constexpr long {t} = {r.randint(1, 99)}; static const int {x}[{t} % 5 + 1] = {{ 3 }}; (U) {x}[({self.e(d)}) % ({t} % 5 + 1)] + (U) {t} + sizeof {x}; }})",
            lambda: f"({{ static U {t} = {r.randint(1, 99)}ULL << 3; volatile U {x} = {self.e(d)}; {t} * 0 + {x} + {x}; }})",
            lambda: f"({{ typedef __typeof__(({r.choice(INTS)}) 1) {t}; {t} {x}[] = {{ ({t}) ({self.e(d)}), ({t}) 1 }}; sizeof {x} + (U) {x}[{self.small(d - 1, 2)}] + (U) _Alignof({t}); }})",
            lambda: f"({{ struct {t} {{ char a; {r.choice(['short', 'int', 'long', 'double'])} b[{r.randint(1, 3)}]; }} __attribute__(({r.choice(['packed', 'aligned(16)', 'packed, aligned(2)'])})); struct {t} {x} = {{ (char) ({self.e(d)}) }}; __builtin_offsetof(struct {t}, b) + sizeof {x} + (U) {x}.a + (U) {x}.b[0]; }})"])()

    def whole_complex(self, d):
        r = self.r
        x = self.new("z")
        t = r.choice(["int", "long", "short", "unsigned"])
        num = lambda q: f"(({self.e(q)}) & 127)"
        return f"({{ _Complex {t} {x} = ({t}) {num(d)} + ({t}) {num(d - 1)} * 1i; {x} {r.choice(['+=', '-=', '*='])} ({t}) {num(d - 1)} + 3i; (U) __real__ {x} * 5 + (U) __imag__ {x} + (U) ({x} != 7); }})"

    def asm(self, d):
        r = self.r
        x = self.new("x")
        t = r.choice(["U", "int", "short", "unsigned char"])
        return f"({{ {t} {x} = ({t}) ({self.e(d)}); __asm__ {r.choice(['', 'volatile '])}(\"\" : \"+{r.choice(['r', 'm', 'rm'])}\"({x}){r.choice(['', ' : : ' + chr(34) + 'memory' + chr(34)])}); (U) {x}; }})"

    def converted(self, d):
        r = self.r
        x = self.new("vec")
        k = r.random()
        if k < .4: return f"(U) __builtin_convertvector((v4) {{ (int) (({self.e(d)}) & 0xffff), 2, (int) (({self.e(d - 1)}) & 0xffff) }}, {r.choice(['__typeof__(float __attribute__((vector_size(16))))', '__typeof__(short __attribute__((vector_size(8))))', '__typeof__(U __attribute__((vector_size(32))))'])})[{self.small(d - 1, 4)}]"
        if k < .7: return f"({{ v8 {x} = {{ (unsigned short) ({self.e(d)}), 9, 8 }}; {x} = {x} {r.choice(['<<', '>>'])} ({self.small(d - 1, 16)}); {x} = -{x}; {x} += 1; (U) {x}[{self.small(d - 1, 8)}] + (U) (~{x})[1]; }})"
        return f"({{ union {{ v4 v; U u[2]; struct s s; }} {x} = {{ .u = {{ {self.e(d)}, {self.e(d - 1)} }} }}; {x}.v += 3; {x}.v = {x}.v > 7 ? {x}.v : (v4) {{ 1, 2, 3, 4 }}; {x}.u[{self.small(d - 1, 2)}]; }})".replace(f"{x}.v = {x}.v > 7 ? {x}.v : (v4) {{ 1, 2, 3, 4 }};", f"{x}.v = ({x}.v > 7) & {x}.v;")

    def nested(self, d):            # a function inside this one, that uses what's around it
        r = self.r
        f, a, k = self.new("in"), self.new("a"), self.new("k")
        start = self.e(d - 1)
        given = self.e(d - 1)
        self.names = [n for n in self.names if n not in self.copies] + [k]              # GCC takes the one outside: findings/own_copy.c
        out = self.names[:]
        t = r.choice(INTS[:11])
        self.names.append(a)
        body = r.choice([lambda: f"return {self.e(d)};", lambda: f"{k} += {self.e(d - 1)}; return {self.e(d - 1)};", lambda: f"if ({a} > 9) return {f}({a} / 5) + {k}; {k}++; return {self.e(d - 1)};"])()
        self.names = out
        return f"({{ U {k} = {start}; U {f}({t} {a}) {{ {body} }} " + r.choice([
            f"U {f}r = {f}(({t}) ({given})); {f}r + {k};", f"U (*{f}p)({t}) = {f}; U {f}r = {f}p(({t}) ({given})); {f}r * 3 + {k};",
            f"U {f}r = 0; for (int {f}i = 0; {f}i < 2; {f}i++) {f}r = {f}r * 7 + {f}(({t}) {f}i); {f}r ^ {k};"]) + " })"

    def shared(self, d):            # what threads do together
        r = self.r
        k, i, p = self.new("k"), self.new("i"), self.new("p")
        start = self.e(d - 1)
        t = r.choice(INTS)
        kept = self.names[:]
        inside = r.choice(["parallel num_threads(2)", "parallel num_threads(1)", "parallel num_threads(2) if (0)"])
        way = r.random()
        if way < .3:
            self.names.append(i)
            self.copies.append(i)
            of = r.choice(["parallel for", "parallel for simd", "simd", "parallel for schedule(dynamic)", "parallel for num_threads(3) schedule(static, 1)", "parallel for collapse(1) if (0)"])
            work = f'_Pragma("omp {of} reduction(+ : {k})") for (int {i} = 0; {i} < {r.randint(1, 5)}; {i}++) {k} += {self.e(d - 1)};'
        elif way < .5:
            self.names.append(k)
            work = f'_Pragma("omp {inside}") {{ _Pragma("omp {r.choice(["single", "master", "masked"])}") {{ {k} ^= {self.e(d - 1)}; }} }}'
        elif way < .65:
            self.names.append(k)
            work = f'_Pragma("omp {inside}") {{ _Pragma("omp single") {{ U {p} = {self.e(d - 1)}; _Pragma("omp {r.choice(["task", "task firstprivate(" + p + ")", "task if (0)", "taskgroup"])} {"shared(" + k + ")"}") {{ {k} = {k} * 3 + {p} + ({self.e(d - 1)}); }} }} }}'.replace(f'taskgroup shared({k})', 'taskgroup')
        elif way < .8:
            work = f'_Pragma("omp {inside}") {{ U {p} = {self.e(d - 1)}; _Pragma("omp {r.choice(["critical", "atomic"])}") {k} += {p}; }}' if "(1)" in inside or "if" in inside else f'_Pragma("omp {inside} reduction(^ : {k})") {{ {k} ^= {self.e(d - 1)}; }}'
        elif way < .9:
            work = f'U {p}[2]; _Pragma("omp parallel sections num_threads(2)") {{ _Pragma("omp section") {p}[0] = {self.e(d - 1)}; _Pragma("omp section") {p}[1] = {self.e(d - 1)}; }} {k} += {p}[0] * 5 + {p}[1];'
        else:
            self.names.append(k)
            self.copies.append(k)
            work = f'{t} {p} = ({t}) ({self.e(d - 1)}); _Pragma("omp parallel num_threads(1) firstprivate({p}, {k}) shared({k}s)") {{ {p} ^= ({t}) 1; {k} += (U) {p}; {k}s = {self.e(d - 1)}; }} {k} += {k}s + (U) {p};'
            work = f"U {k}s = 0; " + work
        self.names = kept
        return f"({{ U {k} = {start}; {work} {k}; }})"

    def places(self, d):            # what's changed is itself worked out
        r = self.r
        a, i, p = self.new("a"), self.new("i"), self.new("p")
        t = r.choice(["int", "short", "U", "unsigned char", "_Bool", "float"])
        k = r.random()
        value = f"({self.e(d - 1)}) & 63"
        if k < .3: use = f"{a}[{i}++] {r.choice(['=', '+=', '^=' if t != 'float' else '-='])} {value}; {a}[{i}--] = {value}; ++{i}; {a}[{i}] = ({t}) {i};"
        elif k < .6: use = f"{t} *{p} = {a} + {i}; *{p}++ = {value}; *++{p} {r.choice(['+=', '-='])} {value}; (*{p})++; {p}[-1] = {value}; {i} = (int) ({p} - {a});"
        else: use = f"*(({self.e(d - 1)}) & 1 ? &{a}[1] : &{a}[2]) = {value}; ({{ &{a}[{i}]; }})[0] = {value}; *(&{a}[0] + ({self.small(d - 1, 6)})) *= 2; {a}[{a}[1] > 5 ? 3 : 4] = 1;"
        return f"({{ {t} {a}[8] = {{ 1, 2, 3, 4 }}; int {i} = (int) ({self.small(d, 5)}); {use} (U) (long) {a}[{self.small(d - 1, 8)}] + (U) {i} + (U) (long) {a}[2] * 7; }})"


def program(seed):
    m = Maker(seed)
    r = m.r
    out = [HEAD]
    for f in range(3):
        types = [r.choice(INTS + ["float", "double"]) for _ in range(r.randint(1, 5))]
        names = [f"q{f}_{i}" for i in range(len(types))]
        m.varies = r.random() < .5
        m.names = [n for n, t in zip(names, types) if t not in ("float", "double")]
        body = "".join(f"    mix({m.e(3)});\n" for _ in range(3))
        out.append(f"static __attribute__((noinline, noclone)) U f{f}({', '.join(f'{t} {n}' for t, n in zip(types, names))}) {{\n{body}    return {m.e(2)};\n}}\n")
        m.names = []
        given = lambda t: f"({t}) {r.randint(0, 2 ** 20)}" if t in ("float", "double") else f"({t}) {r.getrandbits(r.choice([4, 9, 40]))}"
        out.append(f"static void g{f}(void) {{\n" + "".join(f"    mix(f{f}({', '.join(given(t) for t in types)}));\n" for _ in range(2)) + "}\n")
    return "\n".join(out) + "\nint main(void) {\n" + "".join(f'    g{f}(); printf("%llx\\n", sum);\n' for f in range(3)) + "    return 0;\n}\n"


WAYS = [("gcc -O0", ["gcc", "-O0"]), ("gcc -O2", ["gcc", "-O2"]), ("clang", ["clang-20", "-O1"]), ("npkcee -O0", [NPKCEE, "-O0"]), ("npkcee -O1", [NPKCEE, "-O1"]), ("npkcee -O2 -g", [NPKCEE, "-O2", "-g"])]
if NESTED or OPENMP: WAYS = [w for w in WAYS if w[0] != "clang"]           # it doesn't have the one, and for the other a library of its own
MORE = [*low.words(), "-msse2", "-mfpmath=sse"] if LOW else []
if OPENMP: MORE.append("-fopenmp")


def one(seed, room):
    path = f"{room}/{seed}"
    text = program(seed)
    open(path + ".c", "w").write(text)
    said = {}
    for name, command in WAYS:
        try:
            made = subprocess.run(command + MORE + ["-w", "-std=gnu23", "-fno-strict-aliasing", path + ".c", "-o", path] + (["-latomic"] if name[0] == "g" else []), capture_output=True, text=True, timeout=120)
            said[name] = "refused: " + made.stderr[:400] if made.returncode else subprocess.run([path], capture_output=True, text=True, timeout=20).stdout
        except subprocess.TimeoutExpired:
            said[name] = "takes too long"
        if os.path.exists(path): os.remove(path)
    theirs = {said[n] for n in list(said)[:2 if NESTED or OPENMP or LOW and "__float128" in text else 3] if not said[n].startswith("refused")}          # Clang's __float128 is wrong with -m32
    ours = {said[n] for n in list(said)[2 if NESTED or OPENMP else 3:]}
    if len(theirs) != 1 or said["gcc -O0"].startswith("refused") and said.get("clang", "refused").startswith("refused"): return seed, "between", said      # GCC's -O2 alone is no witness
    if ours != theirs: return seed, "wrong", said
    os.remove(path + ".c")
    return seed, "", said


def main():
    numbers = [int(a) for a in sys.argv[1:] if a.isdigit()]
    count, first = (numbers + [100, 1][len(numbers):])[:2]
    why = low.missing() if LOW else ""
    if why:
        print(f"nothing is tested: {why}")
        return 0
    room = tempfile.mkdtemp(prefix="npkcee-together-")
    with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
        got = list(pool.map(lambda s: one(s, room), range(first, first + count)))
    wrong = [(s, said) for s, w, said in got if w == "wrong"]
    between = [(s, said) for s, w, said in got if w == "between"]
    print(f"{count} programs with the rarer parts of C{' for -m32' if LOW else ''}{', functions inside others' if NESTED else ''}{', and OpenMP' if OPENMP else ''}: {len(wrong)} are wrong, in {len(between)} GCC and Clang differ")
    if "-v" in sys.argv:
        for s, said in wrong + between:
            print(s, {k: v.replace(room, "")[:230] for k, v in said.items()})
    if wrong:
        print(f"wrong: {[s for s, _ in wrong][:10]}, in {room}")
        return 1
    if "-v" not in sys.argv: shutil.rmtree(room)
    return 0


if __name__ == "__main__": sys.exit(main())
