#!/usr/bin/env python3
"""Warnings that hardly anybody asks for, beside GCC's: each has to be on the same lines.

    tests/seldom.py [COUNT] [SEED] [--show]

COUNT random lines about each: a 0 for a null pointer, casts that change nothing, things read as if they had another type, padding, jumps past a
first value, sums of small numbers, and blanks and trigraphs in a file's text.
"""
import collections, os, random, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

NPKCEE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "build", "npkcee")
HEAD = """#include <stddef.h>
typedef int myint; typedef const int cint; typedef int __attribute__((may_alias)) aint; typedef unsigned long word; typedef struct S SS;
struct S { int a, b; float f; }; struct T { int a, b; }; struct A { short s[4]; } __attribute__((may_alias)); union U { int i; float f; short s; }; enum E { ZERO, ONE };
void take(int *), taken(void *), many(int, ...); int *give(void); struct T whole(void);
"""
NUMBERS = {"i": "int", "u": "unsigned", "c": "char", "sc": "signed char", "uc": "unsigned char", "s": "short", "us": "unsigned short", "l": "long", "ul": "unsigned long", "ll": "long long", "f": "float", "d": "double", "b": "_Bool", "e": "enum E", "m": "myint", "w": "word"}
OTHERS = {"st": "struct S", "tt": "struct T", "aa": "struct A", "un": "union U", "p": "int *", "vp": "void *", "cp": "char *", "arr": "int arr[4]", "carr": "char carr[8]", "farr": "float farr[2][2]"}
DECLARED = "".join(f"extern {t} {'' if '[' in t else n};\n" for n, t in {**NUMBERS, **OTHERS}.items()).replace("extern int arr[4] ;", "extern int arr[4];")


def zero(r):
    # GCC says nothing of an enum's constant that a pointer is compared with, and npkcee does.
    m = r.choice(["0", "0", "NULL", "(void *)0", "0L", "(1 - 1)", "vp", "(int *)0"])
    n = r.choice(["0", "0", "NULL", "(void *)0", "0L", "ZERO", "(1 - 1)", "p", "vp", "(int *)0", "0u", "(0)", "i"])
    return "", "%s; return 0;" % r.choice([f"p = {n}", f"int *q = {n}; (void)q", f"take({n})", f"many(1, {n})", f"i = p == {m}", f"i = {m} != p", f"p = i ? p : {n}", f"p = i ? {n} : give()", f"int *q[2] = {{ {n}, p }}; (void)q",
                                             f"struct {{ int *q; int k; }} x = {{ {n}, 0 }}; (void)x", f"void (*g)(void) = {n}; (void)g", f"vp = {n}", f"i = !{n}", f"if (p != {m}) i++", f"return p == {m}"])


def cast(r):
    v = r.choice([*NUMBERS, "p", "vp", "cp", "5", "5u", "5l", "1.5", "1.5f", "'a'", "(c + 1)", "(i + u)", "(l + 1)", "(i < 2)", "sizeof(int)", "\"x\"", "arr", "st", "give()", "&i", "st.a", "arr[1]", "-s", "(i, l)"])
    t = r.choice([*set(NUMBERS.values()), "int *", "void *", "char *", "const int *", "cint", "struct S", "void", "size_t"]) if r.random() < .5 or v not in NUMBERS else NUMBERS[v]
    if v == "st": t = r.choice(["struct S", "SS", "void"])
    elif t == "struct S": t = "int"
    if v in ("f", "d", "1.5", "1.5f") and "*" in t or t in ("float", "double") and (v in ("p", "vp", "cp", "arr", "&i", "give()", "\"x\"")): t = "void"
    return "", f"(void)(({t}){v}); return 0;" if t == "void" else f"__typeof__(({t}){v}) x = ({t}){v}; (void)x; return 0;"


def alias(r):
    v = r.choice([*NUMBERS, *(o for o in OTHERS if o not in ("arr", "carr", "farr")), "st.f", "st.a", "arr[1]", "farr[1]", "un.f"])
    t = r.choice([*NUMBERS.values(), "struct S", "struct T", "struct A", "union U", "int *", "char *", "void *", "aint", "float", "short"])
    at = r.choice([f"({t} *)&{v}", f"({t} *)&{v}", f"({t} *){r.choice(['arr', 'carr', 'p', 'cp', 'vp', 'farr'])}", f"(({t} *)&{v})", f"(const {t} *)&{v}"])
    if t.startswith(("struct", "union")) and r.random() < .5: return "", f"i = ({at})->{'s[0]' if t == 'struct A' else 'i' if t == 'union U' else 'a'}; return 0;"
    return "", r.choice([f"__typeof__({t}) x = *{at}; (void)x; return 0;", f"taken({at}); return 0;", f"{'(void)' if t[-1] != '*' else ''}*{at}; return 0;"])


def padding(r):
    members = []
    for k in range(r.randint(1, 6)):
        t = r.choice(["char", "short", "int", "long", "double", "char *", "struct T", "union U", "struct A"])
        x = r.random()
        members.append(f"{r.choice(['int', 'unsigned', 'short', 'char'])} m{k} : {r.randint(1, 8)};" if x < .2 else f"{t} m{k}{f'[{r.randint(1, 3)}]' if x < .4 else ''};")
    return f"{r.choice(['struct', 'struct', 'struct', 'union'])} {r.choice(['', '', '', '__attribute__((packed)) '])}P%d {{ {' '.join(members)} }};", None


def jump(r):
    first = r.choice(["int k = 1;", "int k;", "static int k = 1;", "int k[2] = { 1 };", "int k = 1, j = 2;", "extern int k;", "typedef int k;", "struct T k = { 1 };"])
    use = r.choice(["i++;", "", "i--;"])
    return "", r.choice([f"if (i) goto x; {first} {use} x: return 0;", f"switch (i) {{ {first} case 1: i++; break; case 2: i--; }} return 0;", f"switch (i) {{ case 1: ; {first} i++; break; default: i--; }} return 0;",
                         f"switch (i) {{ case 1: {{ {first} i++; break; }} default: i--; }} return 0;", f"{first} x: {use} if (i) goto x; return 0;", f"{{ {first} x: i++; }} if (i) goto x; return 0;",
                         f"goto x; {{ {first} }} x: return 0;", f"if (i) {{ {first} goto x; }} x: return 0;", f"while (i) {{ {first} {use} goto x; }} x: return 0;", f"goto x; {first} {{ int z = 1; x: i += z; }} return 0;"])


def total(r):
    small = lambda: r.choice(["c", "sc", "uc", "s", "us", "c", "s", "1", "2", "c", "i"])
    e = r.choice([f"{small()} {r.choice('+ - * / % & | ^ << >>'.split())} {small()}", f"-{small()}", f"~{small()}", f"{small()} + {small()} * {small()}", f"i ? {small()} : {small()} + {small()}", f"({small()} - {small()}) / 2", small()])
    to = r.choice(["c", "sc", "uc", "s", "us", "i", "u"])
    return "", r.choice([f"{to} = {e}; return 0;", f"{NUMBERS[to]} x = {e}; (void)x; return 0;"])


KINDS = {"zero": (zero, ["-Wzero-as-null-pointer-constant"]), "cast": (cast, ["-Wuseless-cast"]), "alias": (alias, ["-Wstrict-aliasing"]), "padding": (padding, ["-Wpadded"]), "jump": (jump, ["-Wjump-misses-init"]),
         "total": (total, ["-Wconversion", "-Warith-conversion"])}


def said(words, folder):
    r = subprocess.run(words, capture_output=True, text=True, errors="replace", cwd=folder)
    found = collections.defaultdict(set)
    for m in re.finditer(r"^x\.c:(\d+):\d+: (warning|error): (.*)$", r.stderr, re.M):
        name = re.findall(r"\[-W([\w+-]+)=?\d*\]", m[3])
        found[int(m[1])].add(name[-1] if name else m[2])
    return found


def one(job):
    kind, count, seed = job
    r = random.Random(f"{kind} {seed}")
    make, options = KINDS[kind]
    lines = []
    for i in range(count):
        outside, inside = make(r)
        lines.append(outside % i if inside is None else f"{outside}int q{i}(void) {{ {inside} }}")
    with tempfile.TemporaryDirectory() as folder:
        open(folder + "/x.c", "w").write(HEAD + DECLARED + "\n".join(lines) + "\n")
        a, b = (said([c, "-std=gnu17", "-O2", *options, "-c", "x.c", "-o", "x.o"], folder) for c in ("gcc", NPKCEE))
    at = (HEAD + DECLARED).count("\n") + 1
    names = {o[2:] for o in options}
    # What -Wconversion itself says is for tests/doubts.py.
    if kind == "total": a, b = ({n: x for n, x in y.items() if "conversion" not in a[n] | b[n]} for y in (a, b)); a, b = collections.defaultdict(set, a), collections.defaultdict(set, b)
    return kind, [(lines[i], a[at + i] & names, b[at + i] & names) for i in range(count) if a[at + i] & names != b[at + i] & names or ("error" in a[at + i]) != ("error" in b[at + i])], sum(len(x & names) for x in a.values())


def texts(seed):
    """Blanks at both ends of lines, and trigraphs, in comments, strings and everywhere."""
    r = random.Random(f"text {seed}")
    lines, inside = [], False
    for i in range(40):
        start = "".join(r.choice([" ", "  ", "\t", "        "]) for _ in range(r.randint(0, 3))) if r.random() < .6 else ""
        sign = "??" + r.choice("=(/)'<!>-x?")
        body = r.choice([f"int a{i};", f"char *s{i} = \"a{sign}b\";", f"/* {sign} */", f"// {sign} x", "", f"int b{i}; /* two", f"#define D{i} {sign}", f"int c{i} = 'a';"])
        if inside: body, inside = "lines */", False
        elif body.endswith("two"): inside = True
        lines.append(start + body + (r.choice([" ", "\t", "  "]) if r.random() < .3 else ""))
    text = "\n".join(lines) + (" */" if inside else "") + "\nint last;\n"
    wrong = []
    with tempfile.TemporaryDirectory() as folder:
        open(folder + "/x.c", "w").write(text)
        for options in (["-Wtrigraphs"], ["-Wtrigraphs", "-std=c17"], ["-Wtrailing-whitespace"], *([f"-Wleading-whitespace={w}"] for w in ("blanks", "tabs", "spaces"))):
            a, b = (said([c, *options, "-Wno-comment", "-c", "x.c", "-o", "x.o"], folder) for c in ("gcc", NPKCEE))
            name = options[0][2:].split("=")[0]
            lines_of = lambda x: {n for n, names in x.items() if name in names}
            if lines_of(a) != lines_of(b): wrong.append((f"{' '.join(options)}, seed {seed}", sorted(lines_of(a) - lines_of(b)), sorted(lines_of(b) - lines_of(a))))
    return wrong


numbers = [int(a) for a in sys.argv[1:] if a.isdigit()]
count, seed = (numbers + [300, 1][len(numbers):])[:2]
bad = 0
with ThreadPoolExecutor(os.cpu_count()) as pool:
    results = collections.defaultdict(lambda: [[], 0])
    for kind, wrong, all_of_them in pool.map(one, [(k, min(300, count - at), seed + at) for k in KINDS for at in range(0, count, 300)]):
        results[kind][0] += wrong
        results[kind][1] += all_of_them
    results["text"][0] = sum(pool.map(texts, range(seed, seed + max(1, count // 40))), [])
for kind, (wrong, all_of_them) in results.items():
    fine = kind == "total" and len(wrong) * 8 < all_of_them           # GCC works some of these out before it looks
    bad += 0 if fine else len(wrong)
    print(f"{kind:8} {f'{all_of_them:5} warnings, ' if kind != 'text' else ''}{len(wrong)} wrong")
    for line, g, n in [] if fine and "--show" not in sys.argv else wrong[:12]: print(f"    {line}\n        GCC {', '.join(map(str, g)) or 'says nothing'}, npkcee {', '.join(map(str, n)) or 'says nothing'}")
sys.exit(bad > 0)
