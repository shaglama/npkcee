#!/usr/bin/env python3
"""Whole numbers of any width, _BitInt(2) to _BitInt(65535): does npkcee's code get the same results as GCC's?

    tests/wide.py [PROGRAMS] [SEED]

Each program has statements with random operators on random widths, beside numbers whose bits matter: 0, 1, -1, the largest ones and the smallest.
What C leaves open is kept out: a sum with a sign is made of parts that leave room for it, nothing is divided by 0, and nothing is shifted too far.
The same expressions are there once as constants and once with values from memory. Built with -O0 and -O2.
"""
import os, random, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.set_int_max_str_digits(0)
WIDTHS = [2, 3, 7, 8, 9, 16, 24, 31, 32, 33, 47, 63, 64, 65, 66, 96, 127, 128, 129, 130, 160, 191, 192, 193, 255, 256, 257, 320, 511, 512, 575, 700, 1024, 1025]
LONG = [4096, 4097, 5000, 8191, 10001, 16384, 20000]           # in every fourth program, since LLVM and GCC take their time over them
START = """#include <stdio.h>
#include <string.h>
static void show(const char *what, const void *p, int bits)
{
    const unsigned char *c = p;
    int n = (bits + 7) / 8, first = 1;
    printf("%s ", what);
    for (int i = n - 1; i >= 0; i--) {
        int v = c[i];
        if (i == n - 1 && bits % 8) v &= (1 << bits % 8) - 1;
        if (first && v == 0 && i > 0) continue;
        printf(first ? "%x" : "%02x", v);
        first = 0;
    }
    printf("\\n");
}
#define SHOW(what, T, bits, e) do { T v_; memset(&v_, 0, sizeof v_); v_ = (e); show(what, &v_, bits); } while (0)
"""


def name(bits, uns): return "%s_BitInt(%d)" % ("unsigned " if uns else "", bits)


def constant(v, bits, uns):
    if uns: return "(%s)%duwb" % (name(bits, True), v) if v < 2 else "%duwb" % v
    if v < 0: return "(-%dwb - 1)" % (-v - 1)
    return "%dwb" % v


class Values:
    def __init__(self, r): self.r = r; self.lines = []; self.n = 0

    # a number with so many bits of value
    def number(self, bits, uns):
        r = self.r
        top = (1 << bits) - 1 if uns else (1 << (bits - 1)) - 1
        low = 0 if uns else -top - 1
        k = r.random()
        if k < 0.3: v = r.choice([0, 1, top, low, top - 1, low + 1, top >> 1, 2, -1])
        elif k < 0.5: v = (1 << r.randrange(bits)) + r.choice([-1, 0, 1])
        else: v = r.getrandbits(r.randint(1, bits)) * r.choice([1, 1, -1])
        return max(low, min(top, v))

    # an operand, as text: a constant, or a variable that has it
    def operand(self, bits, uns, fixed, v=None):
        if v is None: v = self.number(bits, uns)
        t = "(%s)%s" % (name(bits, uns), constant(v, bits, uns))
        if fixed: return "(%s)" % t, v
        self.n += 1
        self.lines.append("static %s x%d = %s;" % (name(bits, uns), self.n, t))
        return "x%d" % self.n, v


def expression(g, fixed):
    """(text, bits, uns)"""
    r = g.r
    bits, uns = r.choice(g.widths), r.random() < 0.5
    k = r.random()
    T = name(bits, uns)
    if k < 0.45:
        op = r.choice("+-*&|^")
        if uns or op in "&|^":
            a, b = g.operand(bits, uns, fixed)[0], g.operand(bits, uns, fixed)[0]
            return "%s %s %s" % (a, op, b), bits, uns
        # with room for the sum, or the product
        small = max(2, bits // 2 if op == "*" else bits - 1)
        a, b = g.operand(small, False, fixed)[0], g.operand(small, False, fixed)[0]
        return "(%s)%s %s (%s)%s" % (T, a, op, T, b), bits, uns
    if k < 0.62:
        a, va = g.operand(bits, uns, fixed)
        vb = g.number(bits, uns) if r.random() < 0.5 else g.number(max(2, bits // r.randint(1, 8)), uns)
        if vb == 0 or vb == -1: vb = 1
        return "%s %s %s" % (a, r.choice("/%"), g.operand(bits, uns, fixed, vb)[0]), bits, uns
    if k < 0.76:
        by = r.choice([0, 1, bits - 1, bits // 2, r.randrange(bits)])
        op = r.choice(["<<", ">>"])
        if op == "<<" and not uns:
            bits, uns, T = bits, True, name(bits, True)
        by = "%d" % by if fixed or r.random() < 0.3 else g.operand(16, True, False, by)[0]
        return "%s %s %s" % (g.operand(bits, uns, fixed)[0], op, by), bits, uns
    if k < 0.86:
        # from one width to another
        b2, u2 = r.choice(g.widths), r.random() < 0.5
        return "(%s)%s" % (name(b2, u2), g.operand(bits, uns, fixed)[0]), b2, u2
    if k < 0.93:
        a, b = g.operand(bits, uns, fixed)[0], g.operand(bits, uns, fixed)[0]
        return "%s %s %s" % (a, r.choice(["<", "<=", ">", ">=", "==", "!="]), b), 32, False
    a = g.operand(bits, True, fixed)[0]
    return r.choice(["~%s", "-%s", "+%s", "!%s"]) % a, bits, True


def program(seed):
    r = random.Random(seed)
    g = Values(r)
    g.widths = WIDTHS + (LONG if seed % 4 == 0 else [])
    body = []
    for i in range(60):
        k = r.random()
        if k < 0.72:
            t, bits, uns = expression(g, r.random() < 0.4)
            T = "int" if bits == 32 and not uns and any(c in t for c in ("<", ">", "=")) and "<<" not in t and ">>" not in t else name(bits, uns)
            body.append('SHOW("%d", %s, %d, %s);' % (i, T, bits, t))
        elif k < 0.80:
            # to a floating number, whose last bit is a matter of how it's rounded
            bits, uns = r.choice(g.widths), r.random() < 0.5
            f = r.choice(["double", "long double"] + (["float"] if bits <= 128 else []))
            body.append('printf("%d %%La\\n", (long double)(%s)%s);' % (i, f, g.operand(bits, uns, r.random() < 0.4)[0]))
        elif k < 0.86:
            bits, uns = r.choice([b for b in g.widths if b > 8]), r.random() < 0.5
            top = min(bits - 1, 120)
            v = r.choice(["0.75", "%d.5" % r.getrandbits(min(top, 40)), "0x1.8p%d" % r.randint(0, top - 1)])
            g.n += 1
            f = r.choice(["float", "double", "long double"])
            g.lines.append("static %s x%d = %s%s;" % (f, g.n, "" if uns else r.choice(["-", ""]), v))
            body.append('SHOW("%d", %s, %d, (%s)x%d);' % (i, name(bits, uns), bits, name(bits, uns), g.n))
        elif k < 0.93:
            # does it fit?
            w = [r.choice(WIDTHS) for _ in range(3)]
            u = [r.random() < 0.5 for _ in range(3)]
            a, b = g.operand(w[0], u[0], False)[0], g.operand(w[1], u[1], False)[0]
            body.append('{ %s r_; memset(&r_, 0, sizeof r_); int o_ = __builtin_%s_overflow(%s, %s, &r_); printf("%d %%d\\n", o_); show("", &r_, %d); }'
                        % (name(w[2], u[2]), r.choice(["add", "sub", "mul"]), a, b, i, w[2]))
        else:
            # members with some of the bits, beside others
            bits, uns = r.choice(WIDTHS), r.random() < 0.5
            w = r.randint(1 if uns else 2, bits)
            g.lines.append("static struct { unsigned a : %d; %s b : %d; unsigned c : 5; } s%d = { 1, %s, 9 };" % (r.randint(1, 32), name(bits, uns), w, i, constant(g.number(w, uns), w, uns)))
            v = g.operand(bits, uns, False)[0]
            op = r.choice(["=", "^=", "|=", "&="])
            body.append('printf("%%zu ", sizeof s%d); show("all", &s%d, 8 * sizeof s%d);' % (i, i, i))
            body.append('SHOW("%d", %s, %d, s%d.b); s%d.b %s %s; SHOW("then", %s, %d, s%d.b); printf("%%d %%d\\n", s%d.a, s%d.c);'
                        % (i, name(bits, uns), bits, i, i, op, v, name(bits, uns), bits, i, i, i))
    # half of them are read from memory each time, so that nobody knows them
    lines = [l.replace("static ", "static volatile ", 1) if l.startswith("static") and "struct" not in l and r.random() < 0.5 else l for l in g.lines]
    return START + "\n".join(lines) + "\nint main(void)\n{\n    " + "\n    ".join(body) + "\n    return 0;\n}\n"


def run(a, t=300):
    r = subprocess.run(a, capture_output=True, text=True, timeout=t)
    return r.returncode, r.stdout + r.stderr


def check(seed):
    with tempfile.TemporaryDirectory() as d:
        c = d + "/w.c"
        open(c, "w").write(program(seed))
        code, out = run(["gcc", "-std=c23", "-w", c, "-o", d + "/g"])
        if code: return "GCC can't compile it: " + out[:300]
        want = run([d + "/g"])
        for o in ("-O0", "-O2"):
            code, out = run([ROOT + "/build/npkcee", "-std=c23", "-w", o, c, "-o", d + "/n"])
            if code: return "npkcee can't compile it: " + out[:300]
            got = run([d + "/n"])
            if got != want:
                a, b = want[1].split("\n"), got[1].split("\n")
                i = next((i for i in range(max(len(a), len(b))) if a[i:i + 1] != b[i:i + 1]), 0)
                return "%s: %r should be %r" % (o, " ".join(b[i:i + 1])[:200], " ".join(a[i:i + 1])[:200])
    return None


def main():
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 40
    seed = int(sys.argv[2]) if len(sys.argv) > 2 else 1
    probe = subprocess.run(["gcc", "-std=c23", "-xc", "-fsyntax-only", "-"], input="_BitInt(700) x = 1wb;", capture_output=True, text=True)
    if probe.returncode:
        print("this machine's GCC has no _BitInt")
        return 0
    wrong = 0
    with ThreadPoolExecutor(min(8, os.cpu_count() or 1)) as ex:
        for k, why in zip(range(seed, seed + n), ex.map(check, range(seed, seed + n))):
            if why: wrong += 1; print("seed %d: %s" % (k, why))
    print("%d programs with numbers of every width, %d differ from GCC's" % (n, wrong))
    return 1 if wrong else 0


sys.exit(main())
