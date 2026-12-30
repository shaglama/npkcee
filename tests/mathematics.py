#!/usr/bin/env python3
"""What the functions of <math.h> give in a constant, against GCC: `static const double x = sin(1.5);` has the same bytes, or neither compiler takes it.

    tests/mathematics.py [COUNT [SEED]]        so many calls, each with random numbers
"""
import concurrent.futures, os, random, re, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NPKCEE = ROOT + "/build/npkcee"
ONE = """sin cos tan asin acos atan sinh cosh tanh asinh acosh atanh exp exp2 exp10 expm1 log log2 log10 log1p sqrt cbrt erf erfc tgamma floor ceil trunc round roundeven
logb significand""".split()
TWO = "pow atan2 hypot fmod remainder drem fdim fmax fmin nextafter".split()
TYPES = {"": ("double", "", 53, 1000), "f": ("float", "f", 24, 120), "l": ("long double", "L", 64, 16000), "f128": ("_Float128", "f128", 113, 16000), "f16": ("_Float16", "f16", 11, 14)}
NO_F16 = {"drem", "significand", "exp10"}


def number(r, end):
    kind, suffix, bits, most = TYPES[end]
    way = r.random()
    if way < 0.25:
        text = r.choice(["0.0", "1.0", "2.0", "3.0", "0.5", "1.5", "2.5", "0.25", "10.0", "100.0", "4.0", "8.0", "27.0", "7.0", "0.1", "1e-3", "1e2", "0.75", "16.0"])
    elif way < 0.6:
        text = repr(round(r.uniform(-20, 20), r.randint(0, 9)))
    elif way < 0.9:
        # Any bits, not far from 1.
        text = f"0x1.{r.getrandbits(bits - 1) << (4 - (bits - 1) % 4) % 4:0{(bits + 2) // 4}x}p{r.randint(-12, 12)}"
    else:
        text = f"0x1.{r.getrandbits(bits - 1) << (4 - (bits - 1) % 4) % 4:0{(bits + 2) // 4}x}p{r.randint(-most, most) // (1 if most < 9999 or r.random() < 0.1 else 50)}"
    if r.random() < 0.3 and not text.startswith("-"):
        text = "-" + text
    if "." not in text and "e" not in text:
        text += ".0"
    return text + suffix


def call(r):
    end = r.choice(["", "", "", "f", "l", "l", "f128", "f16"])
    way = r.random()
    kind = TYPES[end][0]
    if way < 0.08:
        name, args, kind = r.choice(["ldexp", "scalbn"]), [number(r, end), str(r.randint(-60, 60))], kind
        if end == "f16" or end == "f128" and name == "ldexp" and r.random() < 0.0:
            end, args[0], kind = "", number(r, ""), "double"
    elif way < 0.16:
        name, args, kind = r.choice(["lround", "llround", "ilogb"]), [number(r, end)], "long"
    elif way < 0.2:
        name, args = "fma", [number(r, end) for _ in range(3)]
    elif way < 0.45:
        name = r.choice([n for n in TWO if end != "f16" or n not in NO_F16])
        args = [number(r, end), number(r, end)]
    else:
        name, args = r.choice([n for n in ONE if end != "f16" or n not in NO_F16]), [number(r, end)]
    if name == "exp10" and end == "f128":
        name = "exp2"
    if name in ("drem", "significand") and end not in ("", "f", "l"):
        name = "sqrt" if name == "significand" else "fmod"
    return kind, f"__builtin_{name}{end}({', '.join(args)})"


def compiled(cc, calls, folder, name):
    """The lines that aren't taken, and the bytes of each variable."""
    left = list(range(len(calls)))
    refused = set()
    for _ in range(4):
        with open(f"{folder}/{name}.c", "w") as f:
            f.write("\n".join(f"extern const {calls[i][0]} v{i}; const {calls[i][0]} v{i} = {calls[i][1]};" if i not in refused else "" for i in left) + "\n")
        p = subprocess.run([cc, "-w", "-std=gnu17", "-O0", "-fmax-errors=0" if cc == "gcc" else "-fmax-errors=100000", "-c", f"{name}.c", "-o", f"{name}.o"], capture_output=True, text=True, cwd=folder, env={**os.environ, "LC_ALL": "C"})
        if p.returncode == 0:
            break
        lines = {int(n) - 1 for n in re.findall(rf"^{name}\.c:(\d+):\d+: error", p.stderr, re.M)}
        if not lines:
            return None, p.stderr[:500]
        refused |= lines
    out = subprocess.run(["readelf", "-sW", f"{name}.o"], capture_output=True, text=True, cwd=folder).stdout
    subprocess.run(["objcopy", "-O", "binary", "-j", ".rodata", f"{name}.o", f"{name}.bin"], cwd=folder)
    data = open(f"{folder}/{name}.bin", "rb").read()
    values = {}
    for at, size, var in re.findall(r"^\s*\d+: ([0-9a-f]+)\s+(\d+) OBJECT\s+\S+\s+\S+\s+\d+ v(\d+)$", out, re.M):
        values[int(var)] = data[int(at, 16):int(at, 16) + (10 if calls[int(var)][0] == "long double" else int(size))]
    return refused, values


def some(seed):
    r = random.Random(seed)
    calls = [call(r) for _ in range(200)]
    with tempfile.TemporaryDirectory(prefix="npkcee-math-") as folder:
        theirs, a = compiled("gcc", calls, folder, "g")
        mine, b = compiled(NPKCEE, calls, folder, "n")
        if theirs is None or mine is None:
            return 0, 0, [f"seed {seed}: {a if theirs is None else b}"]
        wrong = []
        for i, (kind, text) in enumerate(calls):
            if i in mine and i not in theirs and "_pow" in text and not a.get(i, b"\1").strip(b"\0\x80\x7f\xf0\x7c\xfc\xff"):
                continue                                        # GCC lets a whole power be infinite or 0, and says nothing in errno
            if (i in theirs) != (i in mine):
                wrong.append(f"{kind} {text}: only {'npkcee' if i in theirs else 'GCC'} takes it")
            elif i not in theirs and a.get(i) != b.get(i):
                wrong.append(f"{kind} {text}: {b.get(i, b'')[::-1].hex()}, and GCC has {a.get(i, b'')[::-1].hex()}")
        return len(calls), len(calls) - len(theirs), wrong


def main():
    count = int(sys.argv[1]) if len(sys.argv) > 1 else 4000
    seed = int(sys.argv[2]) if len(sys.argv) > 2 else 1
    with concurrent.futures.ThreadPoolExecutor(max(2, (os.cpu_count() or 4) // 2)) as pool:
        all_of_them = list(pool.map(some, range(seed, seed + max(1, count // 200))))
    wrong = [w for _, _, ws in all_of_them for w in ws]
    print("\n".join(wrong[:20 if len(sys.argv) < 4 else 1000]))
    print(f"{sum(n for n, _, _ in all_of_them)} calls in constants, {sum(k for _, k, _ in all_of_them)} of which GCC works out, {len(wrong)} wrong")
    sys.exit(len(wrong) > 0)


main()
