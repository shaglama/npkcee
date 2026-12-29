#!/usr/bin/env python3
"""The options that make a program safer: does it do what they say?

    tests/safer.py [COUNT] [SEED] [--keep DIR]

-ftrapv: COUNT times 40 random sums. This file works out itself which of them don't fit, and those have to end the
program, while the others have their value. Clang is asked too, to see that this file is right.

-ftrivial-auto-var-init: COUNT random functions, in which no variable is given a value and `goto` and `switch` go past
their declarations. Each byte has to be the one that was asked for, wherever they're looked at. And COUNT variables
that are given a value, some of it: with zeros they have the bytes of a `static` one, down to those between members.

-fzero-call-used-regs: what's left in the registers when a function is done, with all of them full before it.
"""
import os, random, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + "/tests")
from data import Maker
NPKCEE = ROOT + "/build/npkcee"

# --- sums that don't fit ---------------------------------------------------------------------------------------------

# A type is its bits, whether it's signed, and how it counts beside others: C has an order for them.
TYPES = {"signed char": (8, True, 1), "short": (16, True, 2), "unsigned short": (16, False, 2), "int": (32, True, 3), "unsigned": (32, False, 3), "long": (64, True, 4), "unsigned long": (64, False, 4),
         "long long": (64, True, 5), "__int128": (128, True, 6), "_BitInt(31)": (31, True, 2.5), "_BitInt(40)": (40, True, 3.5)}
UNSIGNED = {"int": "unsigned", "long": "unsigned long", "long long": "unsigned long long", "__int128": "unsigned __int128", "_BitInt(40)": "unsigned _BitInt(40)", "_BitInt(31)": "unsigned _BitInt(31)"}
TYPES |= {u: (TYPES[t][0], False, TYPES[t][2]) for t, u in UNSIGNED.items()}


class Trap(Exception): pass
class Unknown(Exception): pass          # C says nothing of it, and nor does -ftrapv


def fitted(v, ty):
    """As C makes a number of another type."""
    bits, signed, _ = TYPES[ty]
    v &= (1 << bits) - 1
    return v - (1 << bits) if signed and v >> (bits - 1) else v


def promoted(ty): return ty if "BitInt" in ty or TYPES[ty][0] >= 32 else "int"


def common(a, b):
    a, b = promoted(a), promoted(b)
    if TYPES[a][1] == TYPES[b][1]: return max(a, b, key=lambda t: TYPES[t][2])
    s, u = (a, b) if TYPES[a][1] else (b, a)
    if TYPES[u][2] >= TYPES[s][2]: return u
    return s if TYPES[s][0] > TYPES[u][0] else UNSIGNED[s]


def sure(v, ty):
    if not TYPES[ty][1]: return fitted(v, ty)
    if fitted(v, ty) != v: raise Trap()
    return v


class Sum:
    """One of them: its text, and what comes of it."""
    def __init__(self, r):
        self.r, self.has = r, []
        self.text, self.type, self.work, self.fixed = self.expression(r.randint(1, 4))

    def variable(self, signed=False):
        r = self.r
        ty = r.choice([t for t in TYPES if not t.startswith("unsigned _") and t != "unsigned long long" and (not signed or TYPES[t][1])])
        bits, sign, _ = TYPES[ty]
        top, low = (1 << (bits - sign)) - 1, -(1 << (bits - 1)) if sign else 0
        v = r.choice([0, 1, 2, 3, 7, top, top, top - 1, low, low, low + 1, top // 2, top // 2 + 1, low // 2, low // 2 - 1, r.randint(low, top), r.randint(low, top), -1, -1, -2])
        name = f"v{len(self.has)}"
        self.has.append(f"volatile {ty} {name} = {number(fitted(v, ty), ty)};")
        return name, ty, fitted(v, ty)

    def leaf(self):
        if self.r.random() < .25:
            v = self.r.randint(0, 100)
            return str(v), "int", lambda: v, True
        name, ty, v = self.variable()
        return name, ty, lambda: v, False

    def expression(self, deep):
        """Text, type, what works it out, and whether it's only a number that stands there."""
        r = self.r
        if deep == 0: return self.leaf()
        k = r.random()
        if k < .28:
            a, at, av, fixed = self.expression(deep - 1)
            ty = promoted(at)
            op = r.choice(["-", "-", "-", "~", "!", "cast", "abs"])
            if op == "-": return f"(-{a})", ty, lambda: sure(-av(), ty), fixed
            if op == "~": return f"(~{a})", ty, lambda: fitted(~av(), ty), fixed
            if op == "!": return f"(!{a})", "int", lambda: int(av() == 0), fixed
            if op == "cast":
                to = r.choice(list(TYPES))
                return f"(({to}){a})", to, lambda: fitted(av(), to), fixed
            name, to = r.choice([("abs", "int"), ("labs", "long"), ("llabs", "long long"), ("imaxabs", "long"), ("__builtin_abs", "int")])
            return f"{name}({a})", to, lambda: sure(abs(fitted(av(), to)), to), False
        if k < .42:         # a variable that changes, each of them once
            name, ty, v = self.variable(True)
            if r.random() < .5:
                op, first = r.choice([("++", True), ("++", False), ("--", True), ("--", False)])
                def step():
                    new = fitted(sure(v + (1 if op == "++" else -1), promoted(ty)), ty)
                    return new if first else v
                return f"({op}{name})" if first else f"({name}{op})", ty, step, False
            b, bt, bv, _ = self.expression(deep - 1)
            op = r.choice("+-*")
            both = common(ty, bt)
            return f"({name} {op}= {b})", ty, lambda: fitted(worked(op, fitted(v, both), fitted(bv(), both), both), ty), False
        a, at, av, af = self.expression(deep - 1)
        b, bt, bv, bf = self.expression(deep - 1)
        if af and bf: a, at, av, af = self.leaf_of_a_variable()
        both = common(at, bt)
        if k < .80:
            op = r.choice("+-*")
            return f"({a} {op} {b})", both, lambda: worked(op, fitted(av(), both), fitted(bv(), both), both), False
        if k < .88:
            op = r.choice("/%&|^")
            def whole():
                x, y = fitted(av(), both), fitted(bv(), both)
                if op in "/%":
                    if y == 0 or y == -1: raise Unknown()
                    q = abs(x) // abs(y) * (1 if (x < 0) == (y < 0) else -1)
                    return q if op == "/" else x - q * y
                return fitted({"&": x & y, "|": x | y, "^": x ^ y}[op], both)
            return f"({a} {op} {b})", both, whole, False
        if k < .92:
            op = r.choice(["<", ">", "==", "&&", "||"])
            def truth():
                if op == "&&": return int(av() != 0 and bv() != 0)
                if op == "||": return int(av() != 0 or bv() != 0)
                x, y = fitted(av(), both), fitted(bv(), both)
                return int({"<": x < y, ">": x > y, "==": x == y}[op])
            return f"({a} {op} {b})", "int", truth, False
        if k < .96:
            def after():
                av()
                return bv()
            return f"({a}, {b})", bt, after, False
        c, _, cv, _ = self.expression(deep - 1)
        return f"({c} ? {a} : {b})", both, lambda: fitted(av() if cv() != 0 else bv(), both), False

    def leaf_of_a_variable(self):
        name, ty, v = self.variable()
        return name, ty, lambda: v, False

    def comes_to(self):
        try: return f"{fitted(self.work(), '__int128') & (1 << 128) - 1:x}"
        except Trap: return "it ends"


def worked(op, x, y, ty): return sure({"+": x + y, "-": x - y, "*": x * y}[op], ty)


def number(v, ty):
    if TYPES[ty][0] == 128: return f"(__int128)(((unsigned __int128){(v >> 64) & 2**64 - 1:#x}u << 64) | {v & 2**64 - 1:#x}u)"
    return f"({ty}){v & 2**64 - 1:#x}u" if v < 0 else f"{v:#x}u" if v >= 2**31 else str(v)


def sums(r, count):
    cases = []
    while len(cases) < count:
        s = Sum(r)
        try: s.wanted = s.comes_to()
        except Unknown: continue
        cases.append(s)
    text = """#include <inttypes.h>
#include <setjmp.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static sigjmp_buf back;
static void ended(int n) { siglongjmp(back, 1); }
"""
    text += "".join(f"static __int128 f{i}(void) {{ {' '.join(s.has)} return {s.text}; }}\n" for i, s in enumerate(cases))
    text += "static __int128 (*const all[])(void) = { " + ", ".join(f"f{i}" for i in range(count)) + """ };
int main(void) {
    signal(SIGABRT, ended); signal(SIGILL, ended);
    for (int i = 0; i < sizeof all / sizeof *all; i++) {
        if (sigsetjmp(back, 1)) { puts("it ends"); continue; }
        __int128 v = all[i]();
        if (v >> 64) printf("%llx%016llx\\n", (unsigned long long)(v >> 64), (unsigned long long)v); else printf("%llx\\n", (unsigned long long)v);
    }
}
"""
    return text, [s.wanted for s in cases], [" ".join(s.has) + " " + s.text for s in cases]


# --- variables without a value -----------------------------------------------------------------------------------------

LOOK = """#include <stdio.h>
#include <string.h>
int other; char bytes[64]; int call(int x) { return x; } typedef int FN(int);
static int fuel, looks, bad;
static int ask(int n) { return --fuel > 0 ? (fuel * 7 + n) % 3 : -1; }
static __attribute__((noinline)) void dirty(void) { volatile char a[20000]; for (int i = 0; i < 20000; i++) a[i] = 0x11; }
static __attribute__((noinline)) void look(int line, const volatile void *p, unsigned long n, int is_truth) {
    const volatile unsigned char *b = p; int want = is_truth ? 0 : FILL;
    looks++;
    for (unsigned long i = 0; i < n; i++) if (b[i] != want) { if (bad++ < 5) printf("line %d: byte %lu of %lu is %02x\\n", line, i, n, b[i]); return; }
}
#define LOOK(v, truth) look(__LINE__, &(v), sizeof(v), truth)
"""


class Jumps:
    def __init__(self, r, k, maker):
        self.r, self.k, self.maker, self.n, self.labels = r, k, maker, 0, []

    def new(self):
        self.n += 1
        return self.n

    def variable(self, seen):
        r, n = self.r, self.new()
        t = self.maker.type(2)
        while "'FN'" in str(t): t = self.maker.type(2)
        first = r.choice(["", "", "", "volatile ", "_Alignas(64) "])
        if r.random() < .1: return f"{first}{self.maker.declare(t, f'x{n}')} __attribute__((uninitialized));"
        seen.append(f"LOOK(x{n}, {int(t == ('int', '_Bool'))});")
        return f"{first}{self.maker.declare(t, f'x{n}')};"

    def block(self, deep, seen, jumps, ind):
        """What's between braces. `seen` is what can be looked at there, and `jumps` whether a goto can come from anywhere."""
        r, pad, seen, out = self.r, "    " * ind, list(seen), []
        for _ in range(r.randint(1, 5)):
            k = r.random()
            if k < .35: out.append(pad + self.variable(seen))
            elif k < .60 and seen: out.append(pad + r.choice(seen))
            elif k < .70 and jumps:
                self.labels.append(f"l{self.new()}")
                out.append(f"{pad}{self.labels[-1]}:;")
            elif k < .80: out.append(f"{pad}if (ask({self.new()}) == {r.randrange(3)}) GO;")
            else: out += self.statement(deep, seen, jumps, ind)
        return out + [pad + s for s in r.sample(seen, min(len(seen), 2))]

    def statement(self, deep, seen, jumps, ind):
        r, pad, n = self.r, "    " * ind, self.new()
        k, q = r.random(), f"ask({n})"
        if k < .15:         # its length is only known when the program runs, so nothing goes into it but from above
            t = self.maker.type(1)
            while "'FN'" in str(t): t = self.maker.type(1)
            return [f"{pad}for (int i{n} = 1; i{n} < 4; i{n}++) {{ {self.maker.declare(t, f'x{n}[i{n} * 2 + (fuel & 1)]')}; look(__LINE__, x{n}, sizeof x{n}, 0); memset(x{n}, 5, sizeof x{n}); }}"]
        if k < .25: return [f"{pad}{{ int s{n} = {q} + 9; look(__LINE__, __builtin_alloca(s{n}), s{n}, 0); }}"]
        if deep == 0: return [f"{pad}ask({n});"]
        if k < .45: return [pad + "{"] + self.block(deep - 1, seen, jumps, ind + 1) + [pad + "}"]
        if k < .60: return [f"{pad}while ({q} > 0) {{"] + self.block(deep - 1, seen, jumps, ind + 1) + [pad + "}"]
        if k < .85:
            inside = list(seen)
            out = [f"{pad}switch ({q}) {{"] + [f"{pad}    {self.variable(inside)}" for _ in range(r.randint(0, 2))]
            for case in ("case 0:", "case 1:", "default:"):
                out += [f"{pad}{case}"] + (self.block(deep - 1, inside, jumps, ind + 1) if r.random() < .3 else [f"{pad}    {{"] + self.block(deep - 1, inside, jumps, ind + 2) + [pad + "    }"]) + [pad + "    " + r.choice([";", "break;"])]
            return out + [pad + "}"]
        return [f"{pad}({{"] + self.block(deep - 1, seen, False, ind + 1) + [f"{pad}    0; }});"]

    def text(self):
        body = "\n".join(self.block(3, [], True, 1))
        while "GO;" in body: body = body.replace("GO;", f"goto {self.r.choice(self.labels)};" if self.labels else "ask(0);", 1)
        return f"static void f{self.k}(void) {{\n{body}\n}}\n"


def variables(r, count):
    maker = Maker(r.randrange(10**9))
    jumps = [Jumps(r, k, maker).text() for k in range(count)]
    given = []
    for k in range(count):
        t = maker.type(3)
        while "_Complex long double" in str(t): t = maker.type(3)         # six bytes of each half are anybody's, as with GCC and Clang
        v = maker.value(t)
        given.append(f"static void g{k}(void) {{ static {maker.declare(t, 'twin')} = {v}; {maker.declare(t, 'x')} = {v}; SAME(twin, x); }}\n")
    text = LOOK + """#define SAME(a, b) do { looks++; if (FILL == 0 && memcmp(&a, &b, sizeof b)) { if (bad++ < 5) printf("line %d: not the bytes of the static one\\n", __LINE__); } } while (0)
""" + "\n".join(maker.out) + "\n" + "".join(jumps) + "".join(given)
    text += "int main(void) {\n" + "".join(f"    for (int i = 1; i < 60; i += 7) {{ dirty(); fuel = i; f{k}(); }}\n    dirty(); g{k}();\n" for k in range(count)) + '    printf("%d looks, %d wrong\\n", looks, bad);\n}\n'
    return text


# --- registers ---------------------------------------------------------------------------------------------------------

REGISTERS = """#include <stdio.h>
#define Z __attribute__((zero_call_used_regs(KIND), noinline))
int g = 3; long double gl = 3; double gd = 2; struct two { long a, b; } gt = { 5, 6 };
static __attribute__((noinline)) int other(int x) { __asm__ volatile("" : : : "rcx", "rdx", "r8", "xmm1", "xmm9"); return x * 3; }
Z int number(int a, int b, int c, int d, int e, int f) { return a + b * c - d * e + f; } Z void none(void) { g++; } Z long double ld(long double x) { return x * 2; } Z _Complex long double cld(long double x) { return x + 1.0iL * x; }
Z double d(double x, double y) { return x * y; } Z struct two two(long a) { return (struct two){ a, a + 1 }; } Z int calls(int a) { return other(a) + 2; } Z long double callsl(int a) { return other(a) + gl; } Z __int128 wide(long a) { return (__int128)a << 65; }
Z long double loop(int n) { long double r = 1; for (int i = 1; i <= n; i++) r *= i; return r; } Z int whole(long double x) { return x; } Z float small(float x) { return x / 2; } struct big { long a[5]; }; Z struct big big(long a) { return (struct big){ { a, a, a, a, a } }; }
Z int several(int n, ...) { __builtin_va_list a; __builtin_va_start(a, n); double t = 0; while (n--) t += __builtin_va_arg(a, double); __builtin_va_end(a); return t; }
__asm__(".text\\n.globl probe\\nprobe: push %rbx\\n push %r12\\n mov %rsi, %rbx\\n mov %rdi, %r12\\n mov $0x5555555555555555, %rax\\n" MOVES " sub $8, %rsp\\n call *%r12\\n add $8, %rsp\\n" STORES " fxsave64 (%rbx)\\n fninit\\n pop %r12\\n pop %rbx\\n ret\\n");
extern void probe(void *f, void *out);
static void look(const char *name, void *f) {
    static _Alignas(16) unsigned char o[600]; static const char *const N[9] = { NAMES };
    probe(f, o); printf("%-7s", name);
    for (int i = 0; i < 9; i++) if (*(unsigned long *)(o + 512 + 8 * i)) printf(" %s", N[i]);
    for (int i = 0; i < 8; i++) { int any = 0; for (int k = 0; k < 10; k++) any |= o[32 + 16 * i + k]; if (any) printf(" st%d", i); }
    for (int i = 0; i < 16; i++) { int any = 0; for (int k = 0; k < 16; k++) any |= o[160 + 16 * i + k]; if (any) printf(" xmm%d", i); } puts("");
}
#define L(f) look(#f, f)
int main(void) {
    _Complex long double c = cld(2); struct two t = two(4); __int128 w = wide(3); struct big b = big(9); none();
    printf("%d %Lg %Lg %Lg %g %ld %ld %d %Lg %ld %ld %Lg %d %g %ld %d %d\\n", number(1, 2, 3, 4, 5, 6), ld(3), __real c, __imag c, d(3, 4), t.a, t.b, calls(5), callsl(5), (long)(w >> 64), (long)w, loop(10), whole(7.9L), small(3), b.a[4], several(3, 1.0, 2.0, 3.5), g);
    L(number); L(none); L(calls); L(d); L(two); L(ld); L(callsl);
}
"""
NAMES = ["rax", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "r11"]
KINDS = ["skip", "used", "used-gpr", "used-arg", "used-gpr-arg", "all", "all-gpr", "all-arg", "all-gpr-arg", "leafy", "leafy-gpr", "leafy-arg", "leafy-gpr-arg"]
SAYS = "-7 6 2 2 12 4 5 17 18 6 0 3.6288e+06 7 1.5 9 6 4"
# What can be left when nothing else is: the result. GCC's leaves the same.
RESULTS = {"number": ["rax"], "none": [], "calls": ["rax"], "d": ["xmm0"], "two": ["rax", "rdx"], "ld": ["st0"], "callsl": ["st0"]}


def registers():
    moves = "".join(f"mov %rax, %{n}\\n " for n in NAMES[1:]) + "movq %rax, %xmm0\\n punpcklqdq %xmm0, %xmm0\\n " + "".join(f"movaps %xmm0, %xmm{i}\\n " for i in range(1, 16)) + "fldpi\\n " * 8 + "fstp %st(0)\\n " * 8
    stores = "".join(f"mov %{n}, {512 + 8 * i}(%rbx)\\n " for i, n in enumerate(NAMES))
    return REGISTERS.replace("MOVES", f'"{moves}"').replace("STORES", f'"{stores}"').replace("NAMES", ", ".join(f'"{n}"' for n in NAMES))


def may_be_left(kind, name):
    """Of the registers of whole numbers: which ones the kind says nothing of."""
    if "all" in kind or "leafy" in kind: gone = NAMES[1:7] if "arg" in kind else NAMES
    elif kind == "skip": gone = []
    else: gone = {"number": NAMES[1:7], "two": ["rdi"]}.get(name, [])         # those that it has been given something in
    return [n for n in NAMES if n not in gone or n in RESULTS[name]]


# --- all of them ---------------------------------------------------------------------------------------------------------

def built(tmp, words, source, name):
    p = subprocess.run([*words, "-w", "-std=gnu23", f"{tmp}/{source}", "-o", f"{tmp}/{name}"], capture_output=True, text=True)
    if p.returncode: return None, f"{' '.join(words[:3])} on {source}: " + p.stderr[:900]
    try: p = subprocess.run([f"{tmp}/{name}"], capture_output=True, text=True, timeout=50)
    except subprocess.TimeoutExpired: return None, f"{name} doesn't end"
    return p.stdout.splitlines(), "" if p.returncode == 0 else f"{name} ends with {p.returncode}: {p.stdout[-300:]}"


def main():
    args = sys.argv[1:]
    keep = args.pop(args.index("--keep") + 1) if "--keep" in args else None
    if keep: args.remove("--keep")
    count, seed = int(args[0]) if args else 100, int(args[1]) if len(args) > 1 else 1
    wrong = []
    with tempfile.TemporaryDirectory() as made, ThreadPoolExecutor(4) as pool:
        tmp = keep or made
        os.makedirs(tmp, exist_ok=True)
        def put(name, text): open(f"{tmp}/{name}", "w").write(text)
        jobs, asked = [], {}
        parts = max(1, count // 50)
        for i in range(parts):
            r = random.Random(seed * 1000 + i)
            text, *asked[i] = sums(r, 40 * count // parts)
            put(f"sum{i}.c", text)
            for way, words in (("O0", [NPKCEE, "-O0"]), ("O2", [NPKCEE, "-O2"]), ("clang", ["clang-20", "-O0", "-Dimaxabs=labs"])):
                jobs.append((("sum", i, way), pool.submit(built, tmp, [*words, "-ftrapv"], f"sum{i}.c", f"sum{i}{way}")))
            put(f"var{i}.c", variables(r, count // parts))
            for fill, byte in (("zero", 0), ("pattern", 254)):
                for way in "-O0", "-O2":
                    jobs.append((("var", i, fill + way), pool.submit(built, tmp, [NPKCEE, way, f"-DFILL={byte}", f"-ftrivial-auto-var-init={fill}"], f"var{i}.c", f"var{i}{fill}{way}")))
        put("registers.c", registers())
        for kind in KINDS:
            for way in "-O0", "-O2":
                jobs.append((("register", kind, way), pool.submit(built, tmp, [NPKCEE, way, f'-DKIND="{kind}"'], "registers.c", f"r{kind}{way}")))
        ends = looks = known = 0
        for (what, i, way), job in jobs:
            said, bad = job.result()
            if bad:
                wrong.append(bad)
                continue
            if what == "sum":
                wanted, texts = asked[i]
                off = [k for k in range(len(wanted)) if k >= len(said) or said[k] != wanted[k]]
                ends += wanted.count("it ends") if way == "O0" else 0
                wrong += [f"{'this file or ' if way == 'clang' else 'npkcee '}{way}: {texts[k]}\n    {wanted[k]}, and not {said[k] if k < len(said) else 'nothing'}" for k in off]
            elif what == "var":
                m = re.fullmatch(r"(\d+) looks, 0 wrong", said[-1]) if said else None
                looks += int(m[1]) if m else 0
                if not m: wrong.append(f"var{i}.c with {way}: " + "; ".join(said[-6:]))
            else:
                if said[0] != SAYS: wrong.append(f"registers {i} {way}: {said[0]}")
                for line in said[1:]:
                    name, *left = line.split()
                    known += 1
                    whole = [n for n in left if n in NAMES]
                    others = [n for n in left if n not in NAMES]
                    if not set(whole) <= set(may_be_left(i, name)) or i in ("all", "leafy") and left != RESULTS[name]: wrong.append(f"registers {i} {way}: {name} leaves {' '.join(left)}")
                    if not set(RESULTS[name]) <= set(left): wrong.append(f"registers {i} {way}: {name} has no result")
    print(f"{40 * count} sums, of which {ends} end the program, {looks} looks at variables, {known} at the registers after a call, {len(wrong)} wrong")
    print("".join(f"  {w}\n" for w in wrong[:6]), end="")
    return bool(wrong)


if __name__ == "__main__":
    sys.exit(main())
