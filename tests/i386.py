#!/usr/bin/env python3
"""Programs for the i386, with -m32: npkcee's own ones, those of tests/run beside GCC's, and the torture tests of GCC, which have to return 0.

    tests/i386.py [-j N] [PART]      PART k/n: only every n-th torture test, from the k-th

What isn't expected to work is in tests/torture_known.txt, and in tests/i386_known.txt what's only so for the i386. Structs and calls beside GCC's are in
tests/layouts.py and tests/abi.py. A machine without the C library for 32 bits has nothing to test with: see tests/tools/low.py.
"""
import argparse, concurrent.futures, glob, os, shutil, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path[:0] = [ROOT + "/tests", ROOT + "/tests/tools"]
import low, programs

TORTURE = ROOT + "/build/suites/gcc-tests/gcc/testsuite/gcc.c-torture/execute"
# The others of tests/run count on 64 bits, on an __int128, or on a library that isn't there for 32 bits everywhere.
FROM_RUN = """blocks c23_more c23_storage c2y c89 c90_comments c99_inline complex composite embed fortified gcc_only gnu89_inline implicit_alloca in_front inferred
    initializers inline_beside letters linker_names narrow_arguments narrow_shifts nested_functions overrides own_intrinsics param_scope pointers pragma_pack preprocessor
    pure_structs raw_strings records round_four scopes small_things stack statement_values tgmath too_large unlikely variable_types varying_structs
    weakref wide_cases""".split()


def beside_gcc(path, options):
    """One of tests/run, whose .expected is for x86-64."""
    options = options + programs.options_in(path)
    if not any(o.startswith("-std=") for o in options): options.append("-std=gnu23")
    folder = tempfile.mkdtemp(prefix="npkcee-test-")
    try:
        for level in ("-O0", "-O2"):
            theirs, ours = (programs.built_and_run([who, "-w", level, *options], path, f"{folder}/{i}", folder) for i, who in enumerate(("gcc", programs.NPKCEE)))
            if theirs != ours: return path, "wrong", f"at {level}: {ours[0]} {ours[1].decode(errors='replace')[:300]}\n  and with GCC {theirs[0]} {theirs[1].decode(errors='replace')[:300]}"
        return path, "right", ""
    finally:
        shutil.rmtree(folder)


def known(name):
    return {line.strip() for line in open(f"{ROOT}/tests/{name}") if line.strip() and not line.startswith("#")}


def main():
    p = argparse.ArgumentParser()
    p.add_argument("-j", type=int, default=os.cpu_count())
    p.add_argument("part", nargs="?", default="1/1")
    a = p.parse_args()
    why = low.missing()
    if why: print(f"nothing is tested: {why}"); return 0
    k, n = map(int, a.part.split("/"))
    more = low.words() + ["-msse2", "-mfpmath=sse"]
    own = sorted(glob.glob(ROOT + "/tests/i386/*.c"))
    others = [f"{ROOT}/tests/run/{name}.c" for name in FROM_RUN]
    tests = [f for f in sorted(glob.glob(TORTURE + "/*.c") + glob.glob(TORTURE + "/ieee/*.c"))][k - 1::n]
    here = known("i386_known.txt")
    fails = {f for f in known("torture_known.txt") | here if f[0] != "-" and "- " + f not in here}
    bad = known_ones = 0
    with concurrent.futures.ThreadPoolExecutor(a.j) as pool:
        for path, verdict, text in [*pool.map(lambda f: programs.one(f, more, False, False), own), *pool.map(lambda f: beside_gcc(f, more), others)]:
            if verdict != "right": bad += 1; print(f"{os.path.relpath(path, ROOT)}: {verdict}\n    {text.strip()[:600]}")
        for path, verdict, text in pool.map(lambda f: programs.one(f, ["-std=gnu17", "-fpermissive", "-ferror-limit=3", *more], False, True), tests):
            name = os.path.relpath(path, TORTURE)
            if name in fails: known_ones += 1
            if (verdict == "right") == (name in fails):
                bad += 1
                print(f"{name}: " + ("passes, though it's in the list" if verdict == "right" else f"{verdict}\n    {text.strip()[:400]}"))
    print(f"{len(own) + len(others)} programs and {len(tests)} of the torture tests with -m32: {known_ones} are known not to go, {bad} are a surprise")
    return bad > 0


if __name__ == "__main__":
    sys.exit(main())
