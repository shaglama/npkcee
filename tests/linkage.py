#!/usr/bin/env python3
"""Which names an object file has, for others or for itself: Clang and GCC say what's right.

    tests/linkage.py [COUNT] [FIRST_SEED] [-j N]

First every mix of declaration, definition and another declaration of a function with C99's `inline` and GNU's
(1,092 of them): is the function in the file, or left for another one? Then COUNT groups of random declarations of
one name, with `static`, `extern`, `_Thread_local` and attributes: how it's bound, who sees it, its size, and the
section that it's in. As many are about two names, and have #pragma weak, #pragma redefine_extname, __asm__ names and
aliases before, between and after the declarations and what uses them. npkcee has to say what one of the two says,
where they differ.
Last, the way that code goes to names from elsewhere, with -fPIC, -fPIE and neither: by an address that's known, by a
table, or by the thread's own place.
"""
import argparse, concurrent.futures, os, random, re, subprocess, sys, tempfile

NPKCEE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "build", "npkcee")
GNU = "__attribute__((gnu_inline)) "


def inlines():
    declared = ["int f(void);", "extern int f(void);", "inline int f(void);", "extern inline int f(void);"]
    declared += [GNU + x for x in declared[2:]]
    bodies = ["int f(void)", "inline int f(void)", "extern inline int f(void)", "extern int f(void)"]
    bodies += [GNU + x for x in bodies[1:3]]
    for standard in "-std=gnu89", "-std=gnu11":
        for first in [""] + declared:
            for body in bodies:
                for last in [""] + declared + [b + " { return 2; }" for b in bodies]:
                    yield [standard], f"{first}\n{body} {{ return 1; }}\n{last}\nint g(void) {{ return f(); }}\n"


def group(seed):
    r = random.Random(seed)
    function, what = r.random() < .33, r.choice(["", "const "])
    thread = "" if function else r.choice(["", "", "", "_Thread_local "])
    say = ["weak", "used", 'visibility("hidden")', 'visibility("protected")', f'section("{".mytext" if function else ".mydata"}")', "aligned(32)"]
    lines = []
    for k in range(r.randint(1, 4)):
        # What's said about a name after its definition is taken by one compiler and not by the other.
        about = f"__attribute__(({r.choice(say + ([] if function else ['common', 'nocommon']))})) " if k == 0 and r.random() < .5 else ""
        storage = r.choice(["", "", "extern ", "extern ", "static "])
        if function:
            lines.append(f"{about}{storage}{r.choice(['', '', 'inline '])}int f(void){r.choice([';', ';', ' { return 1; }'])}")
        else:
            lines.append(f"{about}{storage}{thread}{what}int f{r.choice(['', '', ' = 0', ' = 1']) if storage != 'extern ' else ''};")
    if r.random() < .6:
        lines.append("const void *u(void) { return (const void *)&f; }")
    return [r.choice(["-fcommon", "-fno-common", "-fPIC"])], "\n".join(lines) + "\n"


def told(seed):
    """What's said to the linker of f and g, which are both functions or both variables."""
    r = random.Random(seed)
    function, lines, known, defined, count = r.random() < .5, [], set(), set(), 0
    old = r.random() < .3           # in C89 a call declares the function
    # A name is renamed or it's weak: of both together GCC and Clang make something else each. And both refuse some orders of an alias
    # and something else about it, without which it's as clear what's meant.
    part = {n: r.choice(["renamed", "renamed", "weak", "weak", "alias", "alias by pragma"]) for n in "fg"}
    for k in range(r.randint(2, 8)):
        n = r.choice("fg")
        other, what = "g" if n == "f" else "f", r.random()
        uses = f"int u{len(lines)}(void) {{ return {n}{'()' if function else ''}; }}"
        if what < .3:
            name = f' __asm__("{n}_asm")' if part[n] == "renamed" and n not in defined and r.random() < .3 else ""
            about = f' __attribute__((alias("{other}")))' if part[n] == "alias" and n not in known else r.choice(["", "", " __attribute__((weak))"]) if part[n] == "weak" else ""
            lines.append(f"extern int {n}{'(void)' if function else ''}{name}{about};")
            known.add(n)
        elif what < .5 and n not in defined and "alias" not in part[n] and (n in known or part[n] == "weak"):     # GCC doesn't rename what's defined at once
            static = n not in known and r.random() < .15
            lines.append(f"{'static ' * static}int {n}(void) {{ return 1; }}" if function else f"{'static ' * static}int {n}{r.choice(['', ' = 5'])};")
            if static:
                lines.append(uses)
            known.add(n)
            defined.add(n)
        elif what < .65 and (n in known or function and old):
            lines.append(uses if n not in known or r.random() < .5 else f"void *u{len(lines)} = (void *)&{n};")
            known.add(n)
        elif part[n] == "renamed":
            if n not in defined:                    # and after that GCC renames it or doesn't, by what else there is
                lines.append(f"#pragma redefine_extname {n} {n}_{r.choice(['new', 'new', 'newer'])}")
        elif part[n] != "alias":
            alias = part[n] == "alias by pragma" and f"#pragma weak {n} = {other}" not in lines and r.random() < .7
            lines.append(f"#pragma weak {n}{' = ' + other if alias else ''}")
    return [r.choice(["-fcommon", "-fno-common", "-fPIC"]), *["-std=gnu89"] * old], "\n".join(lines) + "\n"


def names(compiler, options, text):
    with tempfile.TemporaryDirectory() as d:
        if subprocess.run([compiler, "-w", "-O0", *options, "-x", "c", "-", "-c", "-o", d + "/o"], input=text, capture_output=True, text=True, timeout=60).returncode:
            return "refuses it"
        listed = subprocess.run(["readelf", "-sSW", d + "/o"], capture_output=True, text=True).stdout
    sections = {m[1]: m[2] for m in re.finditer(r"^\s*\[\s*(\d+)\] (\S+)", listed, re.M)}
    found = []
    for line in listed.splitlines():
        p = line.split()
        if len(p) >= 8 and re.fullmatch(r"[fg](_\w+)?|u\d*", p[7]):
            number, value, size, kind, bound, seen, section = p[:7]
            at = "common, " + value.lstrip("0") if section == "COM" else re.sub(r"^\.t(data|bss)$", ".tdata", re.sub(r"\.data\.rel(\.local)?$", ".data", sections.get(section, section)))
            found.append((p[7], kind, bound, seen, size if kind != "FUNC" else "", at))
    return sorted(found)


REACHES = """int a; extern int b; static int c; _Thread_local int d; extern _Thread_local int e; const int k = 3;
__attribute__((visibility("hidden"))) extern int h; __attribute__((weak)) extern int w; __attribute__((weak)) int wd;
int f(void) { return a + b + c + d + e + k + h + (&w ? w : 0) + wd; }
extern int g(void); __attribute__((noinline)) static int s(void) { return 1; } __attribute__((weak)) int gw(void);
__attribute__((weak)) int fw(void) { return 2; } __attribute__((visibility("protected"), noinline)) int fp(void) { return a; }
__attribute__((visibility("hidden"))) int fh(void); extern __attribute__((visibility("hidden"))) _Thread_local int dh;
int m(void) { return g() + s() + (gw ? gw() : 0) + fw() + fp() + f() + fh() + dh; }
int (*table[])(void) = { f, g, s, fw }; int u(void) { return table[0](); }
"""


def reaches(compiler, options):
    r = subprocess.run([compiler, "-w", "-O2", *options, "-S", "-x", "c", "-", "-o", "-"], input=REACHES, capture_output=True, text=True, timeout=60)
    return sorted(set(re.findall(r"\b\w+@[A-Z]+\b", r.stdout))) if not r.returncode else "refuses it"


def main():
    p = argparse.ArgumentParser()
    p.add_argument("count", nargs="?", type=int, default=500)
    p.add_argument("first", nargs="?", type=int, default=1)
    p.add_argument("-j", type=int, default=os.cpu_count())
    a = p.parse_args()
    asked = list(inlines()) + [mix(s) for mix in (group, told) for s in range(a.first, a.first + a.count)]
    bad = 0
    with concurrent.futures.ThreadPoolExecutor(a.j) as pool:
        for (options, text), (mine, clang, gcc) in zip(asked, pool.map(lambda q: [names(c, *q) for c in (NPKCEE, "clang-20", "gcc")], asked)):
            if mine != clang and mine != gcc:
                bad += 1
                print(f"{options[0]}\n{text}    npkcee: {mine}\n    Clang:  {clang}\n    GCC:    {gcc}")
    ways = [["-fno-pic"], ["-fPIE"], ["-fPIC"], ["-fPIC", "-fvisibility=hidden"], []]
    for options in ways:
        # For a program that can be anywhere, GCC reaches another file's variables directly and Clang by a table, unless it's told.
        mine, theirs = reaches(NPKCEE, options), reaches("clang-20", options + ["-fdirect-access-external-data"] * (options in (["-fPIE"], [])))
        if options == ["-fno-pic"]:         # npkcee has what may not be there in a table all the same
            mine = [x for x in mine if x.split("@")[0] not in ("w", "gw")]
        if mine != theirs:
            bad += 1
            print(f"{' '.join(options)}: npkcee {mine}\n    Clang {theirs}")
    print(f"{len(asked)} mixes of declarations, {bad} with other names in the file than Clang's and GCC's; {len(ways)} ways to reach names")
    return bad > 0


sys.exit(main())
