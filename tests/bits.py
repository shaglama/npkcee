#!/usr/bin/env python3
"""The built-in functions about the bits of whole numbers, against GCC: __builtin_stdc_leading_zeros and its 15 siblings, clzg, ctzg, popcountg, parityg,
ffsg and clrsbg, on numbers from 1 to 575 bits.

    tests/bits.py [PROGRAMS] [SEED]

Each call is there with a constant, which npkcee answers itself, or with a value from memory.
"""
import os, random, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TYPES = [("unsigned char", 8), ("unsigned short", 16), ("unsigned", 32), ("unsigned long", 64), ("unsigned long long", 64), ("unsigned __int128", 128)]
TYPES += [("unsigned _BitInt(%d)" % b, b) for b in (1, 3, 7, 13, 33, 64, 65, 100, 128, 129, 192, 300, 512, 575)]
COUNTS = ["leading_zeros", "leading_ones", "trailing_zeros", "trailing_ones", "first_leading_zero", "first_leading_one", "first_trailing_zero",
          "first_trailing_one", "count_zeros", "count_ones", "has_single_bit", "bit_width"]
START = """#include <stdio.h>
static int show(unsigned _BitInt(600) v)
{
    int seen = 0;
    for (int i = 576; i >= 0; i -= 32) {
        unsigned w = (unsigned)(v >> i);
        if (seen || w || !i) { printf(seen ? "%08x" : "%x", w); seen = 1; }
    }
    return 0;
}
"""


def program(seed):
    r = random.Random(seed)
    lines, body = [], []

    def number(bits):
        k = r.random()
        if k < 0.15: return 0
        if k < 0.25: return (1 << bits) - 1
        if k < 0.4: return 1 << r.randrange(bits)
        return r.getrandbits(r.randint(1, bits))

    def held(ty, text):
        lines.append("%s%s v%d = %s;" % (r.choice(["", "volatile "]), ty, len(lines), text))
        return "v%d" % (len(lines) - 1)

    for i in range(120):
        ty, bits = r.choice(TYPES)
        v = number(bits)
        x = "(%s)%duwb" % (ty, v)
        if r.random() < 0.6: x = held(ty, x)
        k = r.random()
        if k < 0.35: e = "(int)__builtin_stdc_%s(%s)" % (r.choice(COUNTS), x)
        elif k < 0.45:
            up = r.random() < 0.5
            if up and v > 1 << (bits - 1): continue                 # there's no room for the answer
            e = "show(__builtin_stdc_bit_%s(%s))" % ("ceil" if up else "floor", x)
        elif k < 0.65:
            by = r.choice([0, 1, bits - 1, bits, bits + 1, -1, -bits, 5, 1000, -1000, r.randint(-3 * bits, 3 * bits)])
            y = str(by)
            if r.random() < 0.5: y = held(r.choice(["int", "long", "short", "_BitInt(77)"] + (["unsigned", "unsigned char"] if 0 <= by < 256 else [])), y)
            e = "show(__builtin_stdc_rotate_%s(%s, %s))" % (r.choice(["left", "right"]), x, y)
        elif k < 0.8: e = "__builtin_%s(%s, %d)" % (r.choice(["clzg", "ctzg"]), x, r.choice([-1, 0, 77]))
        elif k < 0.9: e = "__builtin_%s(%s)" % (r.choice(["popcountg", "parityg"]), x)
        elif bits == 1: continue
        else:
            w = v - (1 << bits) if v >> (bits - 1) else v
            ty = "signed " + ty.replace("unsigned", "").strip()
            x = "(%s)%s" % (ty, "%dwb" % w if w >= 0 else "(-%dwb - 1)" % (-w - 1))
            e = "__builtin_%s(%s)" % (r.choice(["ffsg", "clrsbg"]), held(ty, x) if r.random() < 0.6 else x)
        body.append('    printf(" %%d %d\\n", %s);' % (i, e))
    return START + "\n".join(lines) + "\n\nint main(void)\n{\n" + "\n".join(body) + "\n    return 0;\n}\n"


def run(a):
    r = subprocess.run(a, capture_output=True, text=True, timeout=100)
    return r.returncode, r.stdout + r.stderr


def check(seed):
    with tempfile.TemporaryDirectory() as d:
        c = d + "/b.c"
        open(c, "w").write(program(seed))
        code, out = run(["gcc", "-std=gnu23", "-w", c, "-o", d + "/g"])
        if code: return "GCC can't compile it: " + out[:300]
        want = run([d + "/g"])[1].split("\n")
        for o in ("-O0", "-O2"):
            code, out = run([ROOT + "/build/npkcee", "-std=gnu23", "-w", o, c, "-o", d + "/n"])
            if code: return "npkcee can't compile it: " + out[:300]
            got = run([d + "/n"])[1].split("\n")
            for i in range(max(len(want), len(got))):
                a, b = want[i:i + 1], got[i:i + 1]
                if a == b: continue
                n = (a or b)[0].split()[-1:] or ["?"]
                line = [l.strip() for l in open(c) if re.match(r'    printf\(" %%d %s\\n"' % n[0], l)]
                return "%s: %s gives %s and not %s" % (o, line, b, a)
    return None


def main():
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 20
    seed = int(sys.argv[2]) if len(sys.argv) > 2 else 1
    probe = subprocess.run(["gcc", "-std=gnu23", "-xc", "-fsyntax-only", "-"], input="unsigned x = __builtin_stdc_rotate_left(5u, 1);", capture_output=True, text=True)
    if probe.returncode:
        print("this machine's GCC doesn't have all of these")
        return 0
    wrong = 0
    with ThreadPoolExecutor(min(8, os.cpu_count() or 1)) as ex:
        for k, why in zip(range(seed, seed + n), ex.map(check, range(seed, seed + n))):
            if why: wrong += 1; print("seed %d: %s" % (k, why))
    print("%d programs with questions about bits, %d differ from GCC's" % (n, wrong))
    return 1 if wrong else 0


sys.exit(main())
