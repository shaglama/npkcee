#!/usr/bin/env python3
"""-Wconversion and its like: does npkcee tell of the same conversions as GCC?

    tests/conversions.py [COUNT] [SEED]

First each of 18 kinds of variable and bit-field is given what comes of every operator with every kind of number, as
`c += n`, `c = c + n` and `c = n + c`: there each line has to have the same of -Wconversion, -Wsign-conversion,
-Wfloat-conversion and -Warith-conversion. The same with const variables, whose numbers count when it's optimized. Then
COUNT random expressions, up to three deep. Of those a few may differ, since GCC works some out before it looks: `-~c` is
`c + 1`.
"""
import collections, concurrent.futures, os, random, re, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ASKED = ["-std=gnu17", "-Wconversion", "-Warith-conversion"]
NAMES = {"conversion", "sign-conversion", "float-conversion", "arith-conversion"}
TYPES = ["signed char", "unsigned char", "short", "unsigned short", "int", "unsigned", "_Bool", "long", "unsigned long", "float", "double", "enum e"]
FIELDS = ["p->u3", "p->s4", "p->uc5", "p->ss7", "p->u20", "p->s20"]
KNOWN = ["0", "1", "3", "(-1)", "200", "1u", "2L"]
GIVEN = ["k5", "k300", "km1", "kl7", "ku9", "kf2"]
OPERATORS = ["+", "-", "*", "/", "%", "<<", ">>", "&", "|", "^"]
WHOLE = {"%", "<<", ">>", "&", "|", "^", "~"}
HEAD = ("enum e { E1, E2 = 7 };\nstruct b { unsigned u3 : 3; int s4 : 4; unsigned char uc5 : 5; short ss7 : 7; unsigned u20 : 20; int s20 : 20; } *p;\n"
        + "".join(f"{t} a{i}, b{i}, f{i}(void);\n" for i, t in enumerate(TYPES))
        + "static const int k5 = 5, k300 = 300, km1 = -1;\nstatic const long kl7 = 7;\nstatic const unsigned char ku9 = 9;\nstatic const double kf2 = 2;\n")


def is_real(x):
    return bool(re.search(r"\b([abf](9|10)|kf2)\b", x))


def every(known=None):
    """Each kind of number with each, or with those that are `known`."""
    for i, left in enumerate([f"a{i}" for i in range(len(TYPES))] + FIELDS):
        other = known or [f"b{k}" for k in range(len(TYPES))] + [f for f in FIELDS if f != left] + KNOWN
        yield from (f"{left}++;", f"++{left};", f"{left}--;", f"--{left};")
        for n in other:
            yield from (f"{left} = {n};", f"{left} = a0 ? {n} : 0;", f"{left} = a0 ? a1 + 1 : {n};")
            if n != "kf2": yield f"{left} = -{n};"            # GCC has nothing on -2.0 for an unsigned one
            if not is_real(n): yield f"{left} = ~{n};"
            for o in OPERATORS:
                if o in WHOLE and (is_real(left) or is_real(n)) or o in ("<<", ">>") and n in ("200", "(-1)", "k300", "km1"): continue
                yield from (f"{left} {o}= {n};", f"{left} = {left} {o} {n};", f"{left} = {n} {o} {left};")


def made(r, deep):
    k = r.random()
    if deep == 0 or k < .12:
        return r.choice([f"a{r.randrange(12)}", f"b{r.randrange(12)}", r.choice(FIELDS), f"f{r.randrange(12)}()", r.choice(KNOWN + ["7", "15u", "70000", "1000"])])
    a = made(r, deep - 1)
    if k < .22: return f"({r.choice(TYPES[:9])})({a})"
    if k < .3: return f"{r.choice('-!' if is_real(a) else '-~')}({a})"
    b = made(r, deep - 1)
    if k < .38: return f"({r.choice(['a4', 'b0', 'a1 > 3'])} ? {a} : {b})"
    o = r.choice(OPERATORS + ["+", "&"])
    if o in ("<<", ">>"): b = r.choice(["1", "3", "a4", "2"])
    if o in WHOLE and (is_real(a) or is_real(b)): o = r.choice("+-*")
    return f"({a} {o} {b})"


def told(cc, options, lines):
    with tempfile.TemporaryDirectory() as folder:
        open(folder + "/x.c", "w").write(HEAD + "".join(f"void g{i}(void) {{ {x} }}\n" for i, x in enumerate(lines)))
        p = subprocess.run([cc, *ASKED, *options, "-c", "x.c", "-o", "x.o"], cwd=folder, capture_output=True, text=True, errors="replace")
    found, first = collections.defaultdict(set), HEAD.count("\n") + 1
    for m in re.finditer(r"^x\.c:(\d+):\d+: (warning|error): (.*)$", p.stderr, re.M):
        name = re.search(r"\[-W([\w-]+)", m[3])
        found[int(m[1]) - first].add(name[1] if name and m[2] == "warning" else "error")
    return found


def compared(lines, options):
    a, b = told("gcc", options, lines), told(ROOT + "/build/npkcee", options, lines)
    wrong = [(x, sorted(a[i] & NAMES), sorted(b[i] & NAMES)) for i, x in enumerate(lines)
             if any((n in a[i]) != (n in b[i]) for n in ("error", *(["overflow"] if options else []))) or not a[i] & {"error", "overflow", "div-by-zero"} and a[i] & NAMES != b[i] & NAMES]
    return len(lines), wrong


def all_of(lines, *options):
    parts = [lines[i:i + 1000] for i in range(0, len(lines), 1000)]
    with concurrent.futures.ThreadPoolExecutor(min(8, os.cpu_count() or 1)) as pool: got = list(pool.map(lambda part: compared(part, options), parts))
    return sum(n for n, _ in got), [x for _, w in got for x in w]


def main():
    count = int(sys.argv[1]) if len(sys.argv) > 1 else 4000
    r = random.Random(int(sys.argv[2]) if len(sys.argv) > 2 else 1)
    bad = 0
    for what, known, options in (("one operator", None, ()), ("a const variable", GIVEN, ("-O2",)), ("a const variable, not optimized", GIVEN, ("-O0",))):
        n, wrong = all_of(list(every(known)), *options)
        bad += len(wrong)
        for x, a, b in wrong[:60]: print(f"{x}\n    GCC: {', '.join(a) or 'nothing'}; npkcee: {', '.join(b) or 'nothing'}")
        print(f"{n} lines with {what}: {len(wrong)} are told of in another way than by GCC")
    places = [f"a{i}" for i in range(11)] + FIELDS
    m, other = all_of([f"{r.choice(places)} = {made(r, 1 + i % 3)};" for i in range(count)])
    most = m * 6 // 100
    if len(other) > most:
        for x, a, b in sorted(other, key=lambda w: len(w[0]))[:20]: print(f"{x}\n    GCC: {', '.join(a) or 'nothing'}; npkcee: {', '.join(b) or 'nothing'}")
    print(f"{m} random ones, up to three deep: {len(other)}, and {most} may be")
    sys.exit(bad > 0 or len(other) > most)


main()
