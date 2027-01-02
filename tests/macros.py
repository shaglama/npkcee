#!/usr/bin/env python3
"""Warnings whose place decides whether there is one, beside GCC's and Clang's.

    tests/macros.py [--show]

Each of 63 doubtful expressions as it stands, as an argument of the program's own macros and of `assert`, and 93 as what a macro stands for: some
warnings are silent there. Calls of
`printf` and its like, where a #pragma turns off some of the warnings about formats or all of them. And functions with an alias of another type.
A warning that neither GCC nor Clang has on that line is wrong, and so is none where both have it. About formats and aliases GCC alone decides.
"""
import os, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

NPKCEE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "build", "npkcee")
HEAD = """#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdio.h>
#define ASK(x) if (x) return 1
#define GIVE(x) (x)
#define TWO(x, y) ((x) + (y))
struct r { int n; char f[10]; }; extern char arr0[10], arr1[10], arr2[10], arr3[10], arr4[10], arr5[10], arr6[10]; enum e { E1 }; enum g { G1 };
#define B0 0
#define B1 0
#define B2 0
#define B3 0
#define B4 0
#define B5 0
#define B6 0
"""
ABOUT = "(int a, int b, unsigned u, unsigned char c, char *p, char *q, struct r *r, double d, enum e e1, enum g e2v)"
DOUBTFUL = ["a == a", "a != a", "a < a", "u >= 0", "c < 300", "c + 0 < 300", "p == '\\0'", "a ? b + 1 : b + 1", "2 ^ 16", "arr != 0", "arr", "r->f",
            "r->f != 0", "arr != NULL", "arr != (char *)0", "f != NULL", "f", "&a != NULL", "&a", "r->f != NULL", "!arr", "arr && b",
            "a == 5 || a == 5", "a != 5 || a != 6", "a || !a", "a && 5", "a < 5 && a > 7", "a < u", "!a == 5", "a < b < 3", "a = b", "a << 1",
            'p == "abc"', "(a == b) == 5", "a || b && c", "a << 1 + b", "a & 1 == b", "sizeof(p) / sizeof(p[0])", "memset(p, 10, 0)", "abs(u)",
            "d == 1.5", "a / 0", "a << 40", "2147483647 + 1", "a == b", "e1 == e2v", "~(a == b)", "a = a", "-u < 0", "(c & 15) == 16",
            "(a | 1) == 0"]
MORE = ["a ? 7 : 0", "a ? 4 : 5", "a ? 1 : 2", "a ? 1 : 0", "(a ? 7 : 0)", "a * 5", "a * b", "a << 2", "(a = b)", "(a << 2)", "a ? b ? 4 : 5 : 0", "(a && b || c)",
        "sizeof(a) > -1", '"abc" == p', "arr == arr", "(a, b)", "-1 << 3", "1 << 32", "u < 0", "a == 1 && a == 2", "a ? a : a", "a - a", "a || 7", "a & 0",
        "p + 1", "&r->n", "!a & b", "!a < b", "a == b == c", "(unsigned char)300"]
NEVER_NULL = ["q", "q && p", "!q", "q != 0 && b", "b && q != 0", "!(q != 0)", "q == NULL", "q != 0"]
USES = ["if (%s) return 1;", "ASK(%s);", "if (GIVE(%s)) return 1;", "int z = GIVE(%s); return z;", "return TWO(%s, 1);", "assert(%s);"]
INSIDE = ["if (B%d) return 1;", "return B%d;", "if (GIVE(B%d)) return 1;", "int z = B%d; return z;", "while (B%d) return 2;", "return !B%d;", "return b && B%d;"]
ASKED = ["-Wall", "-Wextra", "-Wlogical-op", "-Wduplicated-branches", "-Wfloat-equal", "-Wno-unused", "-Wno-unused-parameter", "-Wno-nonnull", "-Wno-int-conversion"]
GNU_ONLY = ("-Wlogical-op", "-Wduplicated-branches")

CALLS = ['printf("%ld", 1)', 'printf("%d", 1, 2)', 'printf("")', 'printf(s)', 'printf("%kq")', 'printf("%d %d", 1)', 'sprintf(b, "%s", "abcdefgh")',
         'snprintf(b, 4, "%s", "abcdefgh")', 'strftime(b, 4, "%y", 0)', 'printf("%d", 1u)', 'printf("%+s", s)', 'printf("a\\0b")']
OFF = '#pragma GCC diagnostic ignored "-Wformat%s"\n'
PRAGMAS = ["", OFF % "", OFF % "=", OFF % "=2", OFF % "-extra-args", OFF % "-extra-args" + OFF % "", "#pragma GCC diagnostic push\n" + OFF % "" + "#pragma GCC diagnostic pop\n",
           OFF % "" + '#pragma GCC diagnostic warning "-Wformat"\n', '#pragma GCC diagnostic error "-Wformat"\n']

GIVEN = ["void", "int", "unsigned", "long", "long long", "unsigned long", "char *", "void *", "double", "float", "short", "struct r *", "enum e"]


def macros():
    for never, table in ((False, DOUBTFUL), (True, NEVER_NULL)):
        mark = "__attribute__((nonnull)) " if never else ""
        for x in table:
            # GCC warns of each variable's address once, so each function has its own.
            own = [re.sub(r"\barr\b", f"arr{i}", re.sub(r"\bf\b(?! *\.)(?<!->f)", f"f{i}", x)) for i in range(len(USES))]
            yield x, HEAD + "".join(f"{mark}int f{i}{ABOUT} {{ {use % own[i]} return 0; }}\n" for i, use in enumerate(USES)), ASKED


def bodies():
    for x in DOUBTFUL + MORE:
        own = [re.sub(r"\barr\b", f"arr{i}", re.sub(r"\bf\b(?! *\.)(?<!->f)", f"f{i}", x)) for i in range(len(INSIDE))]
        head = re.sub(r"(#define B(\d)) 0", lambda m: f"{m[1]} {own[int(m[2])]}", HEAD)
        yield x, head + "".join(f"int f{i}{ABOUT} {{ {use % i} return 0; }}\n" for i, use in enumerate(INSIDE)), ASKED


def formats():
    for more in ([], ["-Wformat=2", "-Wformat-signedness"]):
        for p in PRAGMAS:
            lines = "".join(f"void f{i}(char *s) {{ char b[5]; {c}; }}\n" for i, c in enumerate(CALLS))
            yield f"{' '.join(more)} {p}".strip(), HEAD + p + lines, ["-Wall", "-Wno-unused", "-Wno-nonnull", *more]


def aliases():
    lines = []
    for i, a in enumerate(GIVEN):
        for j, b in enumerate(GIVEN):
            lines.append(f"{a} r{i}_{j}(void) {{ {'' if a == 'void' else 'return 0;'} }} extern {b} s{i}_{j}(void) __attribute__((alias(\"r{i}_{j}\")));")
            if a != "void" and b != "void": lines.append(f"void p{i}_{j}({a} x) {{ (void)x; }} extern void q{i}_{j}({b}) __attribute__((alias(\"p{i}_{j}\")));")
    # A #pragma counts where the alias is made, and not where the name is seen first.
    lines += ["int first(void) { return 0; } extern void second(void);", '#pragma GCC diagnostic ignored "-Wattribute-alias"',
              'extern void second(void) __attribute__((alias("first")));', "extern void third(void);", '#pragma GCC diagnostic warning "-Wattribute-alias"',
              'extern void third(void) __attribute__((alias("first")));']
    yield "aliases", HEAD + "\n".join(lines) + "\n", []


def said(compiler, text, options, folder):
    """The lines that have a warning or an error, and the names of these."""
    if compiler != "gcc" and compiler != NPKCEE: options = [o for o in options if o not in GNU_ONLY]
    p = subprocess.run([compiler, "-std=gnu17", *options, "-x", "c", "-", "-c", "-o", "/dev/null"], input=text, capture_output=True, text=True, cwd=folder)
    found, last, first = {}, None, HEAD.count("\n") + 1
    for line, kind, rest in re.findall(r"^(?:In file included from )?<stdin>:(\d+):\d+: (warning|error|fatal error|note): (.*)$", p.stderr, re.M):
        # A warning about what a macro has is on the macro's line with GCC, and a note says where that's used.
        if kind != "note": last = (re.findall(r"\[-W(?:error[=,])?(?:-W)?([^]]*)\]", rest) or [""])[-1]
        if int(line) >= first and last is not None:
            found.setdefault(int(line), set()).add(last)
            last = None
    return found


def main():
    show = "--show" in sys.argv
    tasks = [(what, text, options, kind) for kind, make in (("macros", macros), ("bodies", bodies), ("formats", formats), ("aliases", aliases)) for what, text, options in make()]
    lines = wrong = told = 0
    with tempfile.TemporaryDirectory(prefix="npkcee-macros-") as folder, ThreadPoolExecutor(os.cpu_count()) as pool:
        def one(t): return [said(c, t[1], t[2], folder) for c in (("gcc", "clang-20", NPKCEE) if t[3] in ("macros", "bodies") else ("gcc", "gcc", NPKCEE))]
        for (what, text, options, kind), (a, b, c) in zip(tasks, pool.map(one, tasks)):
            source = text.split("\n")
            first = HEAD.count("\n") + 1
            lines += len(source) - first
            told += len(c)
            for n in range(1, len(source) + 1):
                if n in c and n not in a and n not in b or n not in c and n in a and n in b:
                    wrong += 1
                    if wrong <= 20 or show: print(f"{kind}: {what}\n  {source[n - 1][:200]}\n  GCC {sorted(a.get(n, []))}, {'Clang ' + str(sorted(b.get(n, []))) + ', ' if kind in ('macros', 'bodies') else ''}npkcee {sorted(c.get(n, []))}")
    print(f"{lines} lines with a doubtful expression, call or alias: {told} warnings, {wrong} wrong")
    sys.exit(wrong > 0)


main()
