#!/usr/bin/env python3
"""Random programs with things to warn of, and #pragma GCC diagnostic and -W options that say how: as GCC and Clang have it?

    tests/diagnostics.py [PROGRAMS] [SEED]

A program and a header that it reads more than once. On their lines are mistakes that all three compilers find, each with a name of
GCC's and one of Clang's. In between are push, pop, ignored, warning and error, as directives, with _Pragma, and with _Pragma in a macro
that has the mistake in it as well. The command has -Wno-NAME, -Wno-error=NAME, -Werror=NAME, -WNAME, -Werror, -Wno-error, -w and -Wall
in any order. Each line has to have the same warnings and errors as with GCC where the names are GCC's, and as with Clang where they are
Clang's. Where those two differ by what isn't the name, either will do.

A pop without a push brings back what the command says. GCC's manual has it like that too, but when the command has both -Wno-NAME and
-Wno-error=NAME or -Werror=NAME, a #pragma that turns NAME on does so for good with GCC. That isn't in here.
"""
import concurrent.futures, os, random, re, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NPKCEE = ROOT + "/build/npkcee"
# GCC's name, Clang's, and a line that both warn of. N is another number each time.
MISTAKES = [
    ("shift-count-overflow", "shift-count-overflow", "int f{N}(void) {{ return 1 << 40; }}"),
    ("shift-count-negative", "shift-count-negative", "int f{N}(int x) {{ return x << -1; }}"),
    ("multichar", "multichar", "int v{N} = 'ab';"),
    ("div-by-zero", "division-by-zero", "int f{N}(void) {{ return 1 / 0; }}"),
    ("overflow", "integer-overflow", "int f{N}(void) {{ return 2147483647 + 1; }}"),
    ("discarded-qualifiers", "incompatible-pointer-types-discards-qualifiers", "void f{N}(const char *q) {{ char *p = q; (void)p; }}"),
    ("compare-distinct-pointer-types", "compare-distinct-pointer-types", "int f{N}(int *p, char *q) {{ return p == q; }}"),
    ("attributes", "unknown-attributes", "int v{N} __attribute__((nosuch));"),
    ("int-conversion", "int-conversion", "void f{N}(void) {{ int *p = 5; (void)p; }}"),
    ("implicit-function-declaration", "implicit-function-declaration", "void f{N}(void) {{ nosuch{N}(); }}"),
    ("return-mismatch", "return-mismatch", "void f{N}(void) {{ return 1; }}"),
    ("cpp", "#warnings", "#warning {N}"),
    ("endif-labels", "extra-tokens", "#if 1\n#endif {N}"),
]
# These can be there more than once.
AGAIN = [("cpp", "#warnings", "#warning again"), ("multichar", "multichar", "_Static_assert('ab', \"\");"), ("attributes", "unknown-attributes", "extern int again __attribute__((nosuch));"),
         ("multichar", "multichar", "extern int more[sizeof(int) + 0 * 'ab'];")]


def program(r):
    """The files with places for names, and the options."""
    number = 0
    names = r.sample(range(len(MISTAKES)), r.randint(1, 4))     # what this program is about
    name = lambda: "<%d>" % r.choice(names)
    options = []
    for _ in range(r.choice([0, 0, 1, 1, 2, 3, 4])):
        options.append(r.choice(["-Wno-%s", "-Wno-error=%s", "-Werror=%s", "-W%s"]) % name() if r.random() < 0.7 else r.choice(["-Werror", "-Werror", "-Wno-error", "-w", "-Wall"]))
    torn = [n for n in names if "-Wno-<%d>" % n in options and any("error=<%d>" % n in o for o in options)]

    def change():
        k = r.random()
        if k < 0.3:
            return "GCC diagnostic push"
        if k < 0.55:
            return "GCC diagnostic pop"
        which = r.choice(names)
        return 'GCC diagnostic %s "-W<%d>"' % ("ignored" if which in torn else r.choice(["ignored", "ignored", "warning", "error"]), which)

    def said(what):
        return "#pragma " + what if r.random() < 0.7 else '_Pragma("%s")' % what.replace('"', '\\"')

    def mistake():
        nonlocal number
        number += 1
        line = MISTAKES[r.choice(names)][2].format(N=number)
        if "#" in line or r.random() < 0.6:
            return line
        if r.random() < 0.4:
            return "SAME(%s)" % line if "," not in line else line
        # The mistake in the middle of a macro, with what's said of it before and after.
        around = [r.choice(['_Pragma("%s")' % change().replace('"', '\\"'), ""]) for _ in range(r.randint(1, 4))]
        cut = r.randint(0, len(around))
        return "#define M%d %s %s %s\nM%d" % (number, " ".join(around[:cut]), line, " ".join(around[cut:]), number)

    files = {}
    for file, most in ("again.h", 5), ("m.c", 16):
        lines = ["#define SAME(x) x"] if file == "m.c" else []
        for _ in range(r.randint(2, most)):
            k = r.random()
            if k < 0.45:
                lines.append(said(change()))
            elif file == "again.h":
                lines.append(r.choice([a for a in AGAIN])[2])
            elif k < 0.85:
                lines.append(mistake())
            else:
                lines.append('#include "again.h"')
        files[file] = "\n".join(lines) + "\n"
    return files, options


def named(text, which):
    return re.sub(r"<(\d+)>", lambda m: MISTAKES[int(m[1])][which], text)


def messages(cc, folder, options, text):
    r = subprocess.run([cc, "-std=gnu17", *options, "-fmax-errors=0" if cc == "gcc" else "-ferror-limit=0", "-fsyntax-only", "m.c"], cwd=folder, capture_output=True, text=True, timeout=60)
    lines = {}
    for m in re.finditer(r"^(?:\./)?([\w.]+):(\d+):\d+: (?:fatal )?(warning|error): (.*)$", r.stderr, re.M):
        # What isn't about one of the mistakes: what -Wall adds, or a remark on the #pragma itself.
        if not re.search(r"-W(unused|unknown-warning-option|implicit-fallthrough|main|missing|unknown-pragmas)", m[4]):
            line = int(m[2])
            # GCC shows where a macro was made, and the others where it's used, which is on the next line here.
            if m[1] == "m.c" and text[line - 1].startswith("#define M"):
                line += 1
            lines.setdefault((m[1], line), []).append(m[3])
    return r.returncode, lines


def attempt(seed):
    files, options = program(random.Random(seed))
    results = []
    with tempfile.TemporaryDirectory() as folder:
        for which, cc in enumerate(("gcc", "clang-20")):
            for name, text in files.items():
                open(os.path.join(folder, name), "w").write(named(text, which))
            own, text = [named(o, which) for o in options], files["m.c"].split("\n")
            results.append((messages(cc, folder, own, text), messages(NPKCEE, folder, own, text)))
    (gcc, one), (clang, two) = results
    if gcc == one and clang == two or gcc != clang and one in (gcc, clang) and two in (gcc, clang):
        return seed, None, gcc == clang
    return seed, "\n".join(["options: " + " ".join(options)] + ["--- %s\n%s" % f for f in files.items()] + ["GCC    %s\nnpkcee %s\nClang  %s\nnpkcee %s" % (gcc, one, clang, two)]), True


def main():
    count = int(sys.argv[1]) if len(sys.argv) > 1 else 300
    first = int(sys.argv[2]) if len(sys.argv) > 2 else 1
    bad = apart = 0
    with concurrent.futures.ThreadPoolExecutor(4) as pool:
        for seed, wrong, same in pool.map(attempt, range(first, first + count)):
            apart += not same
            if wrong:
                bad += 1
                if bad <= 5:
                    print("seed %d:\n%s\n" % (seed, wrong))
    print("%d programs, on %d of them GCC and Clang differ: %d go wrong" % (count, apart, bad))
    sys.exit(1 if bad else 0)


main()
