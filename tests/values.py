#!/usr/bin/env python3
"""What the built-in functions give for numbers and strings from the ends of what there is, as constants and as variables, against GCC and Clang.

    tests/values.py [ROUNDS] [SEED] [--keep DIR]

A function with constants can be worked out by npkcee, by LLVM or by the library, and has to give the same each time. Each function that GCC has built in and
that only looks at its arguments is called ROUNDS times, with constants and with volatile variables that have the same values, at -O0 and -O2. What comes out
has to be what one of GCC's four answers is, or Clang's. For the functions of <math.h> the last two bits can be others: libraries differ there.
"""
import concurrent.futures, os, random, re, subprocess, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import effects

ROOT = effects.ROOT
# What allocates, writes, reads files, ends the program, or says something else each time.
NOT_THESE = re.compile(r"alloc|free|print|scanf|put|write|exit|abort|trap|unreach|_chk$|strfmon|strftime|gettext|dup|cpy|cat$|memset|memmove|bzero|bcopy|swab|clear_cache|address|return|prefetch|"
                       r"setjmp|fork|exec|fe[a-z]*except|fe[gsu]et|fe[a-z]*env|feround|fegetround|fetestexcept|feholdexcept|fesetround|sync|atomic|random|stack|thread|"
                       r"gamma(_r|f_r|l_r)$|sincos|frexp|modf|remquo|overflow|addc|subc|carry|posix|cpu_|__sync|assume|clear_padding|speculation|error|"
                       r"rtx|classify_type|object_size|constant_p|expect|eh_|frame|FILE|LINE|extend_pointer|_fp$|nans|cexpi|issignaling|f16b$|pow10|bcmp|^__builtin_j|^__builtin_y|significand|"
                       r"gamma|drem$|memcmp_eq|strn?cmp_eq")
TO_INTEGER = re.compile(r"^__builtin_(i|l|ll)(ceil|floor|rint|round)")         # what's too large for the integer isn't said in C
INTS = {"int": 32, "unsigned int": 32, "long int": 64, "long unsigned int": 64, "long long int": 64, "long long unsigned int": 64, "short unsigned int": 16, "unsigned char": 8, "short int": 16,
        "__int128 unsigned": 128, "__int128": 128, "char": 8}
FLOATS = {"float": "f", "double": "", "long double": "l", "_Float16": "f16", "_Float32": "f32", "_Float64": "f64", "_Float128": "f128", "__float128": "f128", "_Float32x": "f32x", "_Float64x": "f64x"}
LARGEST = {"float": "__FLT_MAX__", "double": "__DBL_MAX__", "long double": "__LDBL_MAX__", "_Float16": "__FLT16_MAX__", "_Float32": "__FLT32_MAX__", "_Float64": "__FLT64_MAX__",
           "_Float128": "__FLT128_MAX__", "__float128": "__FLT128_MAX__", "_Float32x": "__FLT32X_MAX__", "_Float64x": "__FLT64X_MAX__"}
PART = 300             # calls in a file
STRINGS = ['""', '"a"', '"abc"', '"abd"', '"ab"', '"abcabc"', '"\\xff"', '"\\x7f"', '"b"', '"c"', '"ABC"', '"a\\0b"', '"a\\0c"', '"cba"', '"0x12"', '"12"', '"zz"']
BEFORE = """#define NOT_IN __attribute__((noinline))
#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <stdlib.h>
static void bytes(int k, const void *p, int n) { printf("%d", k); for (int i = n; i--;) printf("%s%02x", i == n - 1 ? " " : "", ((const unsigned char *) p)[i]); puts(""); }
"""


def number(r, t, name):
    bits = INTS[t]
    if re.search("is[a-z]*$|to(upper|lower|ascii)$", name) and "isn" not in name and "isi" not in name: return str(r.choice([0, 9, 10, 32, 48, 57, 65, 90, 95, 97, 122, 127, 128, 200, 255, -1]))
    v = r.choice([0, 1, 2, 3, 5, 7, 31, 32, 63, 64, 97, 98, 255, 256, 65535, 1 << (bits - 1), (1 << (bits - 1)) - 1, (1 << bits) - 1, r.getrandbits(bits), r.getrandbits(bits // 2), 1 << r.randrange(bits)])
    if v == 0 and re.search("c[lt]z", name): v = 1                              # C doesn't say
    if "unsigned" not in t and v >= 1 << (bits - 1): v -= 1 << bits
    if bits == 128: return f"(({t}) {v >> 64 & (1 << 64) - 1}ull << 64 | {v & (1 << 64) - 1}ull)"
    end = {"unsigned int": "u", "long int": "l", "long unsigned int": "ul", "long long int": "ll", "long long unsigned int": "ull"}.get(t, "")
    return f"(-{-v - 1}{end} - 1)" if v < 0 else f"{v}{end}"


def real(r, t, name=""):
    end = FLOATS[t]
    if TO_INTEGER.search(name): return r.choice(["0.0", "-0.0", "0.5", "-0.5", "1.5", "2.5", "-2.5", "3.5", "0.49", "-7.75", "1000.0", "-1.0", f"{r.uniform(-9000, 9000)!r}", f"{r.randrange(-40, 40)}.5"]) + end
    return r.choice(["0.0" + end, "-0.0" + end, "1.0" + end, "-1.0" + end, "0.5" + end, "2.0" + end, "-2.5" + end, "2.5" + end, "3.5" + end, "0.1" + end, "1e3" + end, "-7.75" + end, "10.0" + end,
                     f"({t}) __builtin_inf()", f"({t}) -__builtin_inf()", f'({t}) __builtin_nan("")', LARGEST[t], "-" + LARGEST[t], LARGEST[t].replace("MAX", "MIN"), LARGEST[t].replace("MAX", "DENORM_MIN"),
                     LARGEST[t].replace("MAX", "EPSILON"), f"{r.uniform(-20, 20)!r}{end}", f"{r.uniform(-1, 1)!r}{end}", f"{r.randrange(-40, 40)}.0{end}"])


def calls(r, rounds):
    seen = {}
    for call in effects.functions():
        name, rest = call.split("(", 1)
        if not NOT_THESE.search(name): seen.setdefault(name, 0)
    names = list(seen)
    text = "struct Z;\n" + "".join(f"enum {{ e{i} = _Generic((typeof({n}) *)0, struct Z *: 1) }};\n" for i, n in enumerate(names))
    said = effects.run(["gcc", "-w", "-fmax-errors=0", "-fno-diagnostics-color", "-x", "c", "-", "-fsyntax-only"], input=text).stderr
    for m in re.finditer(r"<stdin>:(\d+):\d+: error: '_Generic' selector of type '(.*?)' is not", said):
        whole = re.fullmatch(r"(.*?) ?\(\*\)\((.*)\)", m[2])
        name, gives = names[int(m[1]) - 2], re.sub(r" ?\{aka.*?\}", "", whole[1]).strip()
        takes = [re.sub(r" ?\{aka.*?\}", "", t).strip() for t in effects.split(whole[2])]
        if gives == "void" or "..." in takes: continue
        for _ in range(rounds):
            values = []
            for i, t in enumerate(takes):
                if t in ("const char *", "const void *"): values.append(("const char *", r.choice(STRINGS)))
                elif t in INTS:
                    v = number(r, t, name)
                    # How many bytes to look at: no more than each of the strings has.
                    if "unsigned" in t and any(p[0] == "const char *" for p in values): v = str(r.choice([0, 1, 1, 1] if "mem" in name else [0, 1, 2, 3, 4, 100]))
                    values.append((t, v))
                elif t in FLOATS: values.append((t, real(r, t, name)))
                elif t.startswith("complex ") and t[8:] in FLOATS: values.append(("_Complex " + t[8:], f"__builtin_complex(({t[8:]}) {real(r, t[8:])}, ({t[8:]}) {real(r, t[8:])})"))
                else: break
            else: yield name, gives, values


def program(some, left_out):
    lines, body = [], []
    for k, (name, gives, values) in enumerate(some):
        for way in 0, 1:
            t = 2 * k + way
            if t in left_out: lines.append(""); continue
            given = [f"v{i}" if way else v for i, (_, v) in enumerate(values)]
            held = "".join(f"{'const char *volatile' if t == 'const char *' else 'volatile ' + t} v{i} = {v}; " for i, (t, v) in enumerate(values)) if way else ""
            call = f"{name}({', '.join(given)})"
            # How much of the string is left, and not where that is. And a long double has 6 bytes that don't count.
            if gives.endswith("*"):
                show = f"const char *q = (const char *) {call}; long w = q ? (long) strlen(q) : -1; bytes({t}, &w, 8);"
            elif "complex" in gives and "long double" in gives or gives == "complex _Float64x": show = f"__auto_type q = {call}; long double p = __real__ q; bytes({t}, &p, 10);"
            else: show = f"__auto_type q = {call}; bytes({t}, &q, {10 if gives in ('long double', '_Float64x') else 'sizeof q'});"
            lines.append(f"NOT_IN static void t{t}(void) {{ {held}{show} }}")
            body.append(f"t{t}();")
    first = BEFORE.count("\n") + 1
    return BEFORE + "\n".join(lines) + "\nint main(void) {\n" + "\n".join(body) + "\nreturn 0; }\n", first


def answers(cc, options, some, folder, tag):
    left_out = set()
    base = f"{folder}/{tag}"
    for _ in range(12):
        text, first = program(some, left_out)
        open(base + ".c", "w").write(text)
        r = effects.run([*cc, *options, "-std=gnu23", "-w", "-ferror-limit=0" if "clang" in cc[0] else "-fmax-errors=0", "-o", base, base + ".c", "-lm"])
        if r.returncode == 0: break
        wrong = {int(m[1]) - first for m in re.finditer(r"\.c:(\d+):\d+: (?:fatal |internal compiler )?error: ", r.stderr)}
        lost = set(re.findall(r"undefined (?:reference to|symbol:) [`'\"]?(\w+)", r.stderr))
        if lost: wrong |= {2 * k + w for k, c in enumerate(some) for w in (0, 1) if c[0].removeprefix("__builtin_") in lost} | {int(t) for t in re.findall(r"(?:in function `|:\()t(\d+)", r.stderr)}
        wrong -= left_out
        if not wrong: sys.exit(f"{cc[0]} stops at {base}.c:\n{r.stderr[:1500]}")
        left_out |= wrong
    said = effects.run([base], timeout=100)
    if said.returncode: print(f"{base} ends with {said.returncode}")
    return {int(line.split()[0]): line.split()[1] for line in said.stdout.splitlines()}


def as_number(t, b):
    v = int(b, 16)
    return -(v & ((1 << (4 * len(b) - 1)) - 1)) if v >> (4 * len(b) - 1) else v


def is_nan(t, b):
    v = int(b, 16)
    bits, digits = 4 * len(b), {4: 10, 8: 23, 16: 52, 20: 63, 32: 112}.get(len(b), 0)
    if not digits: return False
    v &= (1 << (bits - 1)) - 1
    return v > (0x7fff << 63 | 1 << 63 if bits == 80 else ((1 << (bits - 1 - digits)) - 1) << digits)


def agree(t, ours, theirs):
    if ours == theirs: return True
    if t not in FLOATS and "complex" not in t or len(ours) != len(theirs): return False
    if "complex" in t and len(ours) in (8, 16, 32, 64) and "long double" not in t and t != "complex _Float64x":
        half = len(ours) // 2
        part = t[8:]
        return agree(part, ours[:half], theirs[:half]) and agree(part, ours[half:], theirs[half:])
    if is_nan(t, ours) and is_nan(t, theirs): return True
    # A few units in the last place
    return abs(as_number(t, ours) - as_number(t, theirs)) <= 4 and not (as_number(t, ours) == 0) ^ (as_number(t, theirs) == 0)


def main():
    words = sys.argv[1:]
    keep = None
    if "--keep" in words: at = words.index("--keep"); keep = words[at + 1]; del words[at:at + 2]
    rounds, seed = int(words[0]) if words else 4, int(words[1]) if len(words) > 1 else 1
    some = list(calls(random.Random(seed), rounds))
    ways = [("npkcee-O0", [ROOT + "/build/npkcee"], ["-O0"]), ("npkcee-O2", [ROOT + "/build/npkcee"], ["-O2"]), ("gcc-O0", ["gcc"], ["-O0"]), ("gcc-O2", ["gcc"], ["-O2"]),
            ("clang-O0", [effects.CLANG], ["-O0"]), ("clang-O2", [effects.CLANG], ["-O2"])]
    bad = 0
    got = {w[0]: {} for w in ways}
    with tempfile.TemporaryDirectory() as folder, concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
        if keep: os.makedirs(keep, exist_ok=True); folder = keep
        jobs = {(w[0], at): pool.submit(answers, w[1], w[2], some[at:at + PART], folder, f"{w[0]}-{at // PART}") for at in range(0, len(some), PART) for w in ways}
        for (way, at), job in jobs.items(): got[way].update({t + 2 * at: v for t, v in job.result().items()})
    for k, (name, gives, values) in enumerate(some):
        theirs = [got[w][2 * k + v] for w in got if "npkcee" not in w for v in (0, 1) if 2 * k + v in got[w]]
        for w in "npkcee-O0", "npkcee-O2":
            for v in 0, 1:
                ours = got[w].get(2 * k + v)
                if ours is None or not theirs or any(agree(gives, ours, x) for x in theirs): continue
                print(f"{w}, {'variables' if v else 'constants'}: {name}({', '.join(x for _, x in values)}) is {ours}, and not {' or '.join(sorted(set(theirs)))}")
                bad += 1
    print(f"{len(some)} calls of {len({c[0] for c in some})} functions, as constants and as variables: " + (f"{bad} are wrong" if bad else "each gives what it should"))
    return bad > 0


if __name__ == "__main__": sys.exit(main())
