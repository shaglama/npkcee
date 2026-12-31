#!/usr/bin/env python3
"""How often each part of a program runs: --coverage against GCC, by what gcov says, and -finstrument-functions and -fprofile-generate.

    tests/coverage.py [FILE.c...]

The programs of tests/coverage have to give the same numbers as GCC's, line for line, but for what's in DIFFERENT. Of those in tests/run most lines
have to: GCC puts some things together that are one line of a program, and a function that's always inlined counts where it's called.
"""
import concurrent.futures, glob, os, random, re, shutil, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NPKCEE = ROOT + "/build/npkcee"
MOST = 0.93
# npkcee's numbers for lines where GCC's are others.
DIFFERENT = {"ways.c": {18: "1", 19: "2", 50: "6"}}


def run(words, folder, **more):
    return subprocess.run(words, cwd=folder, capture_output=True, timeout=60, stdin=subprocess.DEVNULL, **more)


# What gcov has for each line of the file, or why there's nothing.
def counts(compiler, path, folder, *options):
    os.mkdir(folder)
    name = os.path.basename(path)
    # On some machines, GitHub's among them, it's a GCC that makes code for x86-64-v3 without being asked.
    r = run([compiler, "-w", "--coverage", "-std=gnu17", "-march=x86-64", *options, path, "-o", "p", "-lm"], folder)
    if r.returncode:
        return "doesn't compile"
    try:
        run(["./p"], folder)
    except subprocess.TimeoutExpired:
        return "takes too long"
    r = run(["gcov", "p-" + name[:-2] + ".gcno"], folder)
    try:
        with open(f"{folder}/{name}.gcov", errors="replace") as f:
            text = f.read()
    except OSError:
        return "gcov says: " + r.stderr.decode(errors="replace")
    return {int(m[2]): m[1].strip().rstrip("*") for m in re.finditer(r"^ *([^:\n]*): *(\d+):", text, re.M) if int(m[2])}


def lines_of(top, path):
    both = [counts(c, path, f"{top}/{os.path.basename(path)}.{os.path.basename(c)}", *(["-pthread", "-fprofile-update=atomic"] if "threads" in path else [])) for c in (NPKCEE, "gcc")]
    if isinstance(both[1], str):
        return None                     # it isn't for GCC
    if isinstance(both[0], str):
        return both[0]
    return [(n, both[0].get(n, "-"), both[1].get(n, "-")) for n in sorted({*both[0], *both[1]}) if {both[0].get(n, "-"), both[1].get(n, "-")} != {"-"}]


def traced(top):
    path = top + "/traced.c"
    with open(path, "w") as f:
        f.write("""#include <stdio.h>
#define N __attribute__((no_instrument_function))
static int deep; N static const char *name(void *f);
N void __cyg_profile_func_enter(void *f, void *from) { printf("%*s> %s\\n", deep++, "", name(f)); }
N void __cyg_profile_func_exit(void *f, void *from) { printf("%*s< %s\\n", --deep, "", name(f)); }
static inline int in(int x) { return x + 1; }
int leaf(int x) { return x > 2 ? 1 : in(x); }
int skip_me(void) { return leaf(9); }
int main(void) { return leaf(1) + skip_me() - 3; }
N static const char *name(void *f) { return f == in ? "in" : f == leaf ? "leaf" : f == main ? "main" : f == skip_me ? "skip_me" : "?"; }
""")
    for options in (["-O0"], ["-O2"], ["-O2", "-finstrument-functions-exclude-function-list=skip,xx"], ["-O0", "-finstrument-functions-exclude-file-list=trac"]):
        said = []
        for compiler in (NPKCEE, "gcc"):
            r = run([compiler, "-finstrument-functions", *options, path, "-o", top + "/traced"], top)
            said.append(run([top + "/traced"], top).stdout if r.returncode == 0 else r.stderr)
        if said[0] != said[1]:
            return f"-finstrument-functions {' '.join(options)}: npkcee's program says\n{said[0].decode()}and GCC's\n{said[1].decode()}"


# A program is made, run from another folder, and made anew by what it did.
def profiled(top):
    folder = top + "/profile"
    os.makedirs(folder + "/elsewhere")
    with open(folder + "/hot.c", "w") as f:
        f.write("""#include <stdio.h>
__attribute__((noinline)) static int work(int x) { if (x % 1000 == 0) { puts("rare"); return x / 7; } return x * 3 + 1; }
int main(void) { unsigned s = 0; for (int i = 1; i < 3000; i++) s += work(i); printf("%u\\n", s); return 0; }
""")
    for level in ("-O0", "-O2"):
        steps = [run([NPKCEE, level, "-fprofile-generate", "hot.c", "-o", "hot"], folder), run([folder + "/hot"], folder + "/elsewhere"),
                 run([NPKCEE, level, "-fprofile-use", "-S", "-emit-llvm", "hot.c", "-o", "hot.ll"], folder), run([NPKCEE, level, "-fprofile-use", "hot.c", "-o", "hot2"], folder), run([folder + "/hot2"], folder)]
        for s in steps:
            if s.returncode or s.stderr:
                return f"-fprofile-generate {level}: {s.args} says {s.stderr.decode()}"
        if steps[1].stdout != steps[4].stdout:
            return f"-fprofile-use {level} changes what the program does"
        with open(folder + "/hot.ll") as f:
            if level == "-O2" and '"function_entry_count", i64 2999}' not in f.read():
                return "-fprofile-use doesn't know how often a function ran"
        for name in glob.glob(folder + "/*.profraw"):
            os.unlink(name)
    r = run([NPKCEE, "-fprofile-use", "hot.c", "-o", "hot"], folder)
    if r.returncode or b"there's nothing for -fprofile-use" not in r.stderr:
        return "-fprofile-use says nothing where there's nothing to use"


# LLVM's own kind, which fuzzers use: the program has a function that's called at each edge.
def watched(top):
    path = top + "/watched.c"
    with open(path, "w") as f:
        f.write("""#include <stdio.h>
#include <stdint.h>
__attribute__((no_sanitize("coverage"))) void __sanitizer_cov_trace_pc_guard_init(uint32_t *from, uint32_t *to) { static uint32_t n; for (; from < to; from++) *from = ++n; }
static int edges;
__attribute__((no_sanitize("coverage"))) void __sanitizer_cov_trace_pc_guard(uint32_t *at) { if (*at) { *at = 0; edges++; } }
int f(int x) { if (x > 3) return 1; return 2; }
int main(int argc, char **argv) { int a = f(1); int before = edges; f(1); int same = edges == before; f(9); printf("%d %d\\n", same, edges > before); return 0; }
""")
    r = run([NPKCEE, "-fsanitize-coverage=trace-pc-guard", path, "-o", top + "/watched"], top)
    out = run([top + "/watched"], top).stdout if r.returncode == 0 else r.stderr
    return None if out == b"1 1\n" else f"-fsanitize-coverage: {out.decode()}"


# -fcondition-coverage: random decisions, and for each condition whether it has shown that it matters. One decision to a line, since gcov only gives lines.
def judged(top, seeds=range(6)):
    if int(subprocess.run(["gcc", "-dumpversion"], capture_output=True, text=True).stdout.split(".")[0]) < 14:
        return None
    for seed in seeds:
        rnd = random.Random(seed)

        # No condition is there twice: GCC makes one of such. And none has a call: GCC 15 then loses sight of what masks what (findings/masked_condition.c).
        def leaf():
            v = f"v[{free.pop()}]" if free else "1 > 0"
            return rnd.choice([v, v, f"!{v}", f"{v} > {rnd.randrange(3)}", f"{v} == 1", f"({v} & 1)", f"{v} != 0", f"{v}++ > 1", f"!({v} > 1)"])

        def tree(depth):
            if depth == 0 or rnd.random() < 0.2:
                return leaf()
            if rnd.random() < 0.15:
                return f"!({tree(depth - 1)})"
            return f"({tree(depth - 1)} {rnd.choice(['&&', '||'])} {tree(depth - 1)})"

        text = "#include <stdio.h>\nint v[40], r;\n"
        for i in range(12):
            text += f"void f{i}(int b) {{\n    int n = 0;\n"
            for _ in range(5):
                free = rnd.sample(range(40), 40)
                t = tree(rnd.randrange(1, 5))
                text += rnd.choice([f"    if ({t}) r++;\n", f"    if ({t}) r++;\n    else r += 2;\n", f"    while (n++ < 3 && {t}) r++;\n", f"    r = {tree(2)} ? 1 : 2;\n", f"    r += ({t} && b);\n",
                    f"    for (n = 0; n < 4 || {t}; n++)\n        if (n > 6)\n            break;\n", f"    do r++;\n    while ({t} && n++ < 5);\n", f"    if (n > 3) return;\n"])
            text += "}\n"
        text += "int main(void) {\n" + "".join(f"    for (int i = 0; i < 40; i++) v[i] = i * {rnd.randrange(1, 99)} % 7 % 3; f{rnd.randrange(12)}({rnd.randrange(2)});\n" for _ in range(60)) + '    printf("%d\\n", r);\n    return 0;\n}\n'
        said = []
        for compiler in (NPKCEE, "gcc"):
            folder = f"{top}/judged-{seed}-{os.path.basename(compiler)}"
            os.mkdir(folder)
            with open(folder + "/j.c", "w") as f:
                f.write(text)
            r = run([compiler, "-w", "--coverage", "-fcondition-coverage", *(["-fprofile-update=atomic"] if seed % 2 else []), "j.c", "-o", "p"], folder)
            out = run(["./p"], folder).stdout if r.returncode == 0 else r.stderr
            out += b"".join(run(["gcov", "--conditions", "p-j.gcno"], folder).stdout.splitlines(True)[2:3])
            with open(folder + "/j.c.gcov") as f:
                said.append((out, "\n".join(re.findall(r"^(?:condition.*|.*: *\d+:(?=.*(?:if|while|for|r \+?=)).*)", re.sub(r"^ *[^:\n]*:", "", f.read().split("Runs:")[1], flags=re.M), re.M))))
        if said[0] != said[1]:
            a, b = (x[1].split("\n") for x in said)
            return f"-fcondition-coverage, program {seed}: " + "; ".join(f"npkcee has {x!r}, and GCC {y!r}" for x, y in list(zip(a, b)) if x != y)[:600] + (str((said[0][0], said[1][0])) if said[0][0] != said[1][0] else "")


def main():
    own = sorted(glob.glob(ROOT + "/tests/coverage/*.c"))
    paths = [os.path.abspath(p) for p in sys.argv[1:]] or own + sorted(glob.glob(ROOT + "/tests/run/*.c"))
    top = tempfile.mkdtemp(prefix="npkcee-coverage-")
    wrong = lines = same = 0
    with concurrent.futures.ThreadPoolExecutor(max(4, (os.cpu_count() or 4) // 2)) as pool:
        others = [pool.submit(f, top) for f in (traced, profiled, watched, judged)]
        for path, r in zip(paths, pool.map(lambda p: lines_of(top, p), paths)):
            name = os.path.basename(path)
            if r is None:
                continue
            if isinstance(r, str):
                wrong += 1
                print(f"{name}: {r}")
                continue
            if path in own:
                for n, a, b in r:
                    if a != DIFFERENT.get(name, {}).get(n, b):
                        wrong += 1
                        print(f"{name}:{n}: npkcee has {a}, and GCC {b}")
                continue
            lines += len(r)
            same += sum(a == b for _, a, b in r)
        for f in others:
            if f.result():
                wrong += 1
                print(f.result())
    shutil.rmtree(top)
    if lines and same < MOST * lines:
        wrong += 1
        print(f"only {same} of {lines} lines of tests/run have GCC's number")
    print(f"{len(own)} programs with GCC's counts, and {same} of {lines} lines of others; {wrong} wrong")
    sys.exit(wrong > 0)


if __name__ == "__main__":
    main()
