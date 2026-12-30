#!/usr/bin/env python3
"""GCC's 8,000 tests for x86, which scripts/suites.sh fetches: what GCC takes npkcee takes too, and the programs end as GCC's do.

    tests/gcc_x86.py [-j N] [--some N] [PART OF A NAME...]          --some: only one in N of them

Most of them look at GCC's assembly after that, and that's left out here. tests/gcc_x86_known.txt names those that npkcee isn't expected to get right, with
the reason. Any other is a mistake, and so is one of those that goes well: the list has to be right. All of them take 15 minutes.
"""
import argparse, concurrent.futures, glob, os, re, shlex, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NPKCEE = ROOT + "/build/npkcee"
TESTS = ROOT + "/build/suites/gcc-tests/gcc/testsuite/gcc.target/i386/"
NOT_HERE = re.compile(r"target \{? ?ia32|target \{ i\?86-\*-\* \}|mingw|darwin|solaris")
OTHER_MACHINES = {"-m32", "-mx32", "-m16", "-miamcu"}


def run(words, folder, seconds=60):
    try: p = subprocess.run(words, capture_output=True, stdin=subprocess.DEVNULL, timeout=seconds, cwd=folder)
    except subprocess.TimeoutExpired: return 99, "it takes too long"
    return p.returncode, p.stderr.decode(errors="replace")


def options_of(text):
    options = []
    for told, about in re.findall(r"dg-(?:additional-)?options\s+\"(.*?)\"([^\n]*)", text):
        if re.search(r"target[^\n]*(?<!! )(?<!!)ia32", about) or "mingw" in about or "ilp32" in about: continue
        options += [w for w in shlex.split(told.replace('\\"', '"')) if not w.startswith(("-fdump", "-dA", "-dp"))]
    return options


def one(path):
    """None if it's nothing for here, "" if it's right, or what's wrong."""
    text = open(path, errors="replace").read()
    does = re.search(r"dg-do\s+(\w+)([^\n]*)", text)
    if does and NOT_HERE.search(does[2]): return None
    options = options_of(text)
    if OTHER_MACHINES & set(options): return None
    program = does and does[1] in ("run", "link")
    with tempfile.TemporaryDirectory(prefix="npkcee-x86-") as folder:
        what = [path, "-lm"] if program else [path, "-S"]
        if run(["gcc", "-w", *options, *what, "-o", folder + "/gcc"], TESTS)[0]: return None
        code, said = run([NPKCEE, "-w", *options, *what, "-o", folder + "/npkcee"], TESTS)
        if code:
            error = re.search(r"(?:error|fatal)[^\n]*", said)
            return "it's refused: " + (error[0] if error else said)[:200]
        if not program or run([folder + "/gcc"], folder, 30)[0]: return ""
        code, said = run([folder + "/npkcee"], folder, 30)
        return f"its program ends with {code}, and GCC's with 0" if code else ""


def main():
    p = argparse.ArgumentParser()
    p.add_argument("-j", type=int, default=os.cpu_count())
    p.add_argument("--some", type=int, default=1)
    p.add_argument("part", nargs="*")
    a = p.parse_args()
    known = {line.strip() for line in open(ROOT + "/tests/gcc_x86_known.txt") if line.strip() and not line.startswith("# ")}
    files = [f for f in sorted(glob.glob(TESTS + "*.c"))[::a.some] if not a.part or any(part in os.path.basename(f) for part in a.part)]
    if not files: sys.exit("there are none: scripts/suites.sh fetches them")
    here = right = bad = expected = 0
    with concurrent.futures.ThreadPoolExecutor(a.j) as pool:
        for path, wrong in zip(files, pool.map(one, files)):
            if wrong is None: continue
            name = os.path.basename(path)
            here += 1
            right += not wrong
            expected += bool(wrong) and name in known
            if bool(wrong) != (name in known):
                bad += 1
                print(f"{name}: {wrong or 'goes well, though it is in the list'}")
    print(f"{here} of GCC's tests for x86: {right} go well, {expected} are known not to, {bad} are a surprise")
    sys.exit(1 if bad else 0)


main()
