#!/usr/bin/env python3
"""GNU's assertions, `#assert machine(vax)`, `#unassert`, `#if #machine(vax)` and `-A machine=vax`, against GCC. Clang doesn't have them.

    tests/assertions.py [FILES] [SEED]

Random ones, among them those that are there from the start, mistakes, and answers that only differ in their blanks: the same conditions have to be true, and the same files refused.
"""
import concurrent.futures, os, random, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NAMES = ["machine", "cpu", "system", "color", "shape"]
ANSWERS = ["red", "blue", "x86_64", "linux", "unix", "posix", "i386", "a b", "a  b", "ab", "1+2", "1 + 2", '"s"', "  red  ", "M", "a,b", "a/*c*/b", "(", "#"]
MISTAKES = ["#assert", "#assert x", "#assert x()", "#assert 1(a)", "#assert x(a", "#unassert x()", "#if #\n#endif", "#if #1\n#endif", "#if #x(\nq\n#endif", "#if #x()\n#endif", "#assert x(a) b", "#if #cpu(x86_64) 1\n#endif"]
OPTIONS = [["-A", "color=red"], ["-Ashape=1 + 2"], ["-A-system=linux"], ["-A", "-machine"], ["-undef"], ["-Dcpu=q"], ["-m32"], ["-Acolor(red)"], ["-Acolor"]]


def condition(r, deep=0):
    if deep > 2 or r.random() < 0.6:
        return r.choice(["", "!"]) + "#" + r.choice(["", " "]) + r.choice(NAMES) + (f"{r.choice(['', ' '])}({r.choice(ANSWERS)})" if r.random() < 0.85 else "")
    return f"({condition(r, deep + 1)} {r.choice(['&&', '||', '==', '+'])} {condition(r, deep + 1)})"


def check(seed, folder):
    r = random.Random(seed)
    lines = ["#define M red", "#define color shape"] if r.random() < 0.3 else ["#define M blue"]
    for i in range(r.randint(4, 14)):
        x = r.random()
        if x < 0.35: lines.append(f"#assert {r.choice(NAMES)} ({r.choice(ANSWERS)})")
        elif x < 0.5: lines.append(f"#unassert {r.choice(NAMES)}" + (f"({r.choice(ANSWERS)})" if r.random() < 0.6 else ""))
        else: lines += [f"#if {condition(r)}", f"yes{i}", "#endif"]
    if r.random() < 0.1: lines.append(r.choice(MISTAKES))
    path = f"{folder}/{seed}.c"
    open(path, "w").write("\n".join(lines) + "\n")
    options, said = sum((r.choice(OPTIONS) for _ in range(r.randint(0, 3))), []), []
    for who in ("gcc", ROOT + "/build/npkcee"):
        p = subprocess.run([who, "-w", "-E", "-P", *options, path], capture_output=True, text=True)
        said.append("refused" if p.returncode else " ".join(p.stdout.split()))
    return "" if said[0] == said[1] else f"seed {seed} with {options}: GCC has {said[0]!r}, and npkcee {said[1]!r}\n" + "\n".join(lines)


def main():
    count, seed = (int(a) for a in (sys.argv[1:] + ["200", "1"][len(sys.argv) - 1:])[:2])
    with tempfile.TemporaryDirectory(prefix="npkcee-assertions-") as folder, concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
        wrong = [w for w in pool.map(lambda s: check(s, folder), range(seed, seed + count)) if w]
    print(*wrong[:5], f"{count} files with assertions, {len(wrong)} wrong", sep="\n")
    return bool(wrong)


if __name__ == "__main__":
    sys.exit(main())
