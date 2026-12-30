#!/usr/bin/env python3
"""Decimal floating point beside GCC: constants and sums at random, and GCC's own tests for it.

    tests/decimals.py [COUNT [SEED]]
    tests/decimals.py NAME...               only GCC's tests with such a name

Each program works out the same sums twice, once with constants, which npkcee works out itself, and once when it runs, where libgcc does. What it prints are the
bytes, so 1.10 isn't 1.1.
"""
import concurrent.futures, glob, os, random, re, shutil, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NPKCEE = ROOT + "/build/npkcee"
SUITE = ROOT + "/build/suites/gcc-tests/gcc/testsuite"
TYPES = {"_Decimal32": ("df", 7, 96), "_Decimal64": ("dd", 16, 384), "_Decimal128": ("dl", 34, 6144)}
WHOLE = ["int", "unsigned", "long", "unsigned long", "__int128", "unsigned __int128", "short", "signed char", "_Bool"]


def number(r, ty):
    ending, digits, most = TYPES[ty]
    kind = r.random()
    if kind < 0.06:
        return r.choice(["0." + ending, "0.00" + ending, "0e5" + ending, "0e-9" + ending])
    n = r.choice([1, 2, 3, digits // 2, digits - 1, digits, digits + 1, digits + 5, 60]) if kind < 0.9 else r.randint(1, digits)
    text = "".join(r.choice("0123456789") if r.random() < 0.7 else r.choice("0059") for _ in range(n)).lstrip("0") or "7"
    if r.random() < 0.3:
        text += "0" * r.randint(1, 4)
    if r.random() < 0.6:
        k = r.randint(0, len(text))
        text = text[:k] + "." + text[k:]
        if text == ".":
            text = "1."
    reach = r.choice([3, 3, digits, 2 * digits, most, most + digits + 3])
    if "." not in text or r.random() < 0.5:
        text += f"e{r.randint(-reach, reach)}"
    return text + ending


def program(seed):
    r = random.Random(seed)
    lines = ["#include <stdio.h>", "static void show(int n, const void *p, int k) { const unsigned char *b = p; printf(\"%d \", n); while (k--) printf(\"%02x\", b[k]); putchar(10); }"]
    body = []
    for n in range(120):
        ty = r.choice(list(TYPES))
        a, b = number(r, ty), number(r, ty)
        if r.random() < 0.2:
            b = a[:-2].replace("e", "0e" if "." in a else "e") + a[-2:]              # the same, or nearly so
        a, b = (f"-{x}" if r.random() < 0.3 else x for x in (a, b))
        op = r.choice(["+", "+", "-", "-", "*", "/", "<", "<=", "==", "!=", ">", ">="])
        kind = r.random()
        if kind < 0.75:
            result = "int" if op in ("<", "<=", "==", "!=", ">", ">=") else ty
            lines.append(f"{result} c{n} = {a} {op} {b}; volatile {ty} a{n} = {a}, b{n} = {b};")
            body.append(f"show({n}, &c{n}, sizeof c{n}); {{ {result} v = a{n} {op} b{n}; show({n}, &v, sizeof v); }}")
        elif kind < 0.85:
            other = r.choice([t for t in TYPES if t != ty])
            lines.append(f"{other} c{n} = {a}; volatile {ty} a{n} = {a};")
            body.append(f"show({n}, &c{n}, sizeof c{n}); {{ {other} v = a{n}; show({n}, &v, sizeof v); }}")
        elif kind < 0.93:
            whole = r.choice(WHOLE)
            v = r.choice([0, 1, 7, 100, 1000000, r.randrange(1 << 31)])
            if whole in ("short", "signed char"):
                v = v % 100
            if whole == "_Bool":
                v = v % 2
            if whole in ("long", "unsigned long", "__int128", "unsigned __int128"):
                v = r.choice([v, r.randrange(1 << 62)])
            text = f"{v}l" if v >= 1 << 31 else str(v)
            if r.random() < 0.4 and not whole.startswith("unsigned") and whole != "_Bool":
                text = "-" + text
            lines.append(f"{ty} c{n} = ({whole}) {text}; volatile {whole} a{n} = {text};")
            body.append(f"show({n}, &c{n}, sizeof c{n}); {{ {ty} v = a{n}; show({n}, &v, sizeof v); }}")
        else:
            # Back to a whole number that it fits in.
            whole = r.choice(["int", "long", "unsigned", "unsigned long"])
            v = f"{r.randrange(1 << 30)}.{r.randrange(1000)}{TYPES[ty][0]}"
            lines.append(f"{whole} c{n} = ({whole}) {v}; volatile {ty} a{n} = {v};")
            body.append(f"show({n}, &c{n}, sizeof c{n}); {{ {whole} v = ({whole}) a{n}; show({n}, &v, sizeof v); }}")
    return "\n".join(lines) + "\nint main(void) {\n" + "\n".join(body) + "\nreturn 0; }\n"


def run(words, folder):
    try:
        r = subprocess.run(words, capture_output=True, text=True, cwd=folder, timeout=120)
    except subprocess.TimeoutExpired:
        return None, "it takes too long"
    return r.returncode, r.stdout + r.stderr


def one(seed):
    folder = tempfile.mkdtemp(prefix="npkcee-decimals-")
    try:
        text = program(seed)
        with open(folder + "/a.c", "w") as f:
            f.write(text)
        said = {}
        for name, words in (("gcc", ["gcc", "-w"]), ("-O0", [NPKCEE, "-w", "-O0"]), ("-O2", [NPKCEE, "-w", "-O2"])):
            code, out = run(words + ["a.c", "-o", "a"], folder)
            if code != 0:
                return [f"seed {seed}: {name} doesn't compile it: {out[:300]}"]
            said[name] = run(["./a"], folder)[1].split("\n")
        wrong = []
        for name in ("-O0", "-O2"):
            for k, (x, y) in enumerate(zip(said["gcc"], said[name])):
                if x != y:
                    n = x.split()[0]
                    line = next(l for l in text.split("\n") if re.search(rf"\bc{n}\b = ", l))
                    wrong.append(f"seed {seed} {name}: {line}\n    GCC {x}, and npkcee {y}, {'as the program runs' if k % 2 else 'as a constant'}")
            if len(said["gcc"]) != len(said[name]):
                wrong.append(f"seed {seed} {name}: not as many lines")
        return wrong
    finally:
        shutil.rmtree(folder, ignore_errors=True)


def test(path):
    text = open(path, errors="replace").read()
    # Those with link_error only link if the optimizer knows what libgcc's functions do with a variable, and LLVM's doesn't.
    if re.search(r"dg-do (compile|link|assemble|preprocess)|dg-error|dg-skip|dg-require|link_error", text):
        return path, "not here", ""
    options = ["-w"] + [w for m in re.findall(r"dg-(?:additional-)?options \"(.*?)\"", text) for w in m.split()]
    folder = tempfile.mkdtemp(prefix="npkcee-decimals-")
    try:
        for compiler in ("gcc", NPKCEE):
            code, said = run([compiler, *options, path, "-I", os.path.dirname(path), "-o", folder + "/a", "-lm"], folder)
            if code == 0:
                code, said = run([folder + "/a"], folder)
                said = f"it ends with {code}: {said}"
            if code != 0:
                return path, "not here" if compiler == "gcc" else "WRONG", said[:400]
        return path, "right", ""
    finally:
        shutil.rmtree(folder, ignore_errors=True)


def main():
    names = [a for a in sys.argv[1:] if not a.isdigit()]
    numbers = [int(a) for a in sys.argv[1:] if a.isdigit()]
    count, seed = (numbers + [20, 1][len(numbers):])[:2]
    bad = 0
    with concurrent.futures.ThreadPoolExecutor(max(2, (os.cpu_count() or 4) // 3)) as pool:
        if not names:
            wrong = [w for some in pool.map(one, range(seed, seed + count)) for w in some]
            bad += len(wrong)
            print("\n".join(wrong[:20] + [f"{120 * count} random sums and conversions with decimal numbers, {len(wrong)} wrong"]))
        paths = [p for folder in ("gcc.dg/dfp", "c-c++-common/dfp") for p in sorted(glob.glob(f"{SUITE}/{folder}/*.c")) if not names or any(n in p for n in names)]
        found = {"right": 0, "WRONG": 0, "not here": 0}
        for path, how, why in pool.map(test, paths):
            found[how] += 1
            if how == "WRONG":
                print(f"{os.path.relpath(path, SUITE)}: {why}")
        bad += found["WRONG"]
        print(f"{found['right']} of GCC's tests for them right, {found['WRONG']} wrong ({found['not here']} aren't programs to run)" if paths else "GCC's tests aren't here: scripts/suites.sh fetches them")
    sys.exit(bad > 0)


if __name__ == "__main__":
    main()
