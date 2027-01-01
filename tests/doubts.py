#!/usr/bin/env python3
"""The warnings that -Wall, -Wextra and -Wconversion ask for, beside GCC's and Clang's.

    tests/doubts.py [COUNT] [FIRST_SEED] [-j N] [--show]

COUNT functions of one line of each kind: comparisons, first values, sums without brackets, conditions, statements whose value nobody uses, formats for
printf and scanf, variables that some ways leave without a value, and cases that go on into the next. A warning of npkcee's that neither GCC nor
Clang has about that line is a mistake, and so is one that both of them have under the same name and npkcee hasn't. The three don't look at things in
quite the same way, so of the first there may be 1 in 100, and 3 of the second. --show shows them.
"""
import argparse, collections, concurrent.futures, os, random, re, subprocess, sys, tempfile

NPKCEE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "build", "npkcee")
OPTIONS = ["-std=gnu17", "-Wall", "-Wextra", "-Wconversion", "-Wsign-conversion", "-Wno-unused-parameter", "-O2"]
TYPES = {"char": "c", "signed char": "sc", "unsigned char": "uc", "short": "s", "unsigned short": "us", "int": "i", "unsigned": "u", "long": "l", "unsigned long": "ul",
         "_Bool": "b", "enum E": "e", "long long": "ll", "unsigned long long": "ull"}
HEAD = """#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <wchar.h>
enum E { EA, EB, EC };
enum F { FA = -1, FB = 1 };
struct { unsigned f3 : 3; int g3 : 3; unsigned f32 : 32; _Bool fb : 1; } st;
extern enum F ff;
extern float f, *fp; extern double d, *dp; extern long double ld, *ldp;
extern void vf(void); extern void *vp; extern char *str; extern const char *cstr; extern wchar_t *ws; extern size_t z; extern ptrdiff_t pd; extern intmax_t im;
""" + "".join(f"extern {t} {v}, {v}2, {v}a[4], *{v}p; extern {t} {v}_f(void);\n" for t, v in TYPES.items())
CONSTANTS = """0 1 2 -1 3 127 128 -128 -129 255 256 -256 32767 32768 65535 65536 2147483647 2147483648 -2147483648 4294967295 4294967296 -2147483649 0u 1u 5 7 8 0xffffffffu
9223372036854775807 18446744073709551615u 'a' EA EC FA 1ul -1L sizeof(int) ~0 ~0u !0 0x80 -4 -5 300""".split()
# Some have one name with GCC and another with Clang.
SAME = {"sometimes-uninitialized": "maybe-uninitialized", "conditional-uninitialized": "maybe-uninitialized", "constant-conversion": "overflow", "integer-overflow": "overflow", "literal-conversion": "overflow",
        "implicit-int-conversion": "conversion", "shorten-64-to-32": "conversion", "implicit-const-int-float-conversion": "conversion", "implicit-int-float-conversion": "conversion",
        "bitwise-op-parentheses": "parentheses", "logical-op-parentheses": "parentheses", "shift-op-parentheses": "parentheses", "unsequenced": "sequence-point", "division-by-zero": "div-by-zero",
        "format-insufficient-args": "format", "format-invalid-specifier": "format", "format-extra-args": "format-extra-args", "format-signedness": "format", "uninitialized": "maybe-uninitialized"}


class Lines:
    def __init__(self, r):
        self.r = r

    def leaf(self):
        r = self.r
        if r.random() < .25:
            return r.choice(CONSTANTS)
        v = r.choice(list(TYPES.values()))
        return r.choice([v, v, v, v + "2", v + "a[i]", v + "a[1]", f"*{v}p", v + "_f()", "st.f3", "st.g3", "st.f32", "st.fb", "ff"])

    def expr(self, n):
        r = self.r
        if n <= 0 or r.random() < .3:
            return self.leaf()
        k = r.random()
        if k < .45:
            return f"({self.expr(n - 1)} {r.choice('+ - * / % & | ^ << >>'.split())} {self.expr(n - 1)})"
        if k < .6:
            return f"({self.expr(n - 1)} {r.choice('== != < > && ||'.split())} {self.expr(n - 1)})"
        if k < .75:
            return f"({r.choice(list(TYPES))}){self.expr(n - 1)}"
        if k < .88:
            return f"{r.choice('-~!+')}({self.expr(n - 1)})"
        return f"({self.expr(n - 1)} ? {self.expr(n - 1)} : {self.expr(n - 1)})" if k < .95 else f"(vf(), {self.expr(n - 1)})"

    def comparison(self):
        n = self.r.randint(0, 2)
        return f"return {self.expr(n)} {self.r.choice('== != < <= > >='.split())} {self.expr(n)};"

    def value(self):
        return f"{self.r.choice(list(TYPES) + ['float', 'double', 'long double'])} x = {self.expr(self.r.randint(0, 2))}; return x;"

    def bare(self):
        r = self.r
        first = r.choice(["!", "~", "-"]) if r.random() < .3 else ""
        rest = "".join(f" {r.choice('+ - * & | ^ << >> == != < <= > >= && ||'.split())} {'!' if r.random() < .15 else ''}{self.leaf()}" for _ in range(r.randint(1, 4)))
        return f"return {first}{self.leaf()}{rest};"

    def condition(self):
        r, n = self.r, self.r.randint(0, 2)
        return "return %s ? 1 : 2;" % r.choice([self.expr(n), f"({self.expr(n)}) && {self.expr(n)}", "!" + self.leaf(), f"(i = {self.leaf()})", f"i = {self.leaf()}", "&i", "ia", "i ? &i : ip"])

    def statement(self):
        r, n, v = self.r, self.r.randint(0, 2), lambda: self.r.choice(list(TYPES.values()))
        return r.choice([f"{self.expr(n)};", f"{self.leaf()}, {self.expr(n)};", f"{v()} = {self.expr(n)};", f"(void){self.leaf()};", f"vf(), {self.leaf()};", f"i++, {self.leaf()};", "*ip++;",
                         "i ? vf() : (void)0;", "i ? i++ : 0;", f"i || {self.leaf()};", f"{v()} += {self.leaf()};", f"{v()} -= {self.leaf()};", "i = i++;", "i = i + i++;", "ia[i] = i++;", "i = ia[i++];",
                         "vf(), i++;", f"i += {self.leaf()};", "i = (i2 = i) + i;", "ia[i++] = ia[i];", "i = i2++ + i2++;", "i = i++ && i++;", "ip = ip + (*ip)++;"]) + " return 0;"

    def format(self):
        r = self.r
        shows = r.random() < .6
        whole = {"": ["i", "i2"], "hh": ["c", "sc"], "h": ["s"], "l": ["l"], "ll": ["ll"], "z": ["z"], "t": ["pd"], "j": ["im"]}
        text, args = "", []
        for _ in range(r.randint(0, 4)):
            text += r.choice(["", " ", "x=", ", "])
            k = r.random()
            flags = r.choice(["", "", "", "-", "0", "+", " ", "#"]) if shows else ""
            width = r.choice(["", "", "5", "*" if shows else "", "10"])
            if flags == "0" and not width:
                flags = ""
            if width == "*":
                args.append(r.choice(["i", "i2", "3", "l", "u"]) if r.random() < .3 else "i")
            if k < .5:
                size = r.choice(list(whole))
                letter = r.choice("dixXuo")
                arg = r.choice(whole[size]) if r.random() < .7 else r.choice(["i", "l", "ll", "ul", "ull", "u", "d", "str", "vp", "z", "c", "s", "e", "b", "f"])
                text += "%" + (flags if flags in "-0" or flags in "+ " and letter in "di" or flags == "#" and letter in "xXo" else "") + width + size + letter
                args.append(arg if shows else r.choice(["&", "&", "&", ""]) + arg)
            elif k < .7:
                size = r.choice(["", "l", "L"])
                text += "%" + flags + width + size + r.choice("feg")
                arg = r.choice({"": ["f", "d"] if shows else ["f"], "l": ["d"], "L": ["ld"]}[size]) if r.random() < .7 else r.choice(["i", "l", "ld", "d", "f", "str"])
                args.append(arg if shows else "&" + arg)
            elif k < .85:
                text += "%" + (flags if flags == "-" else "") + (width if shows or width == "5" else "") + "s"
                if width == "10" and not shows:
                    text = text[:-1] + "10s"
                args.append(r.choice(["str", "str", "cstr" if shows else "str", "\"abc\"" if shows else "str", "i", "vp", "ws", "ucp"]))
            elif k < .9:
                text += "%p"
                args.append(r.choice(["vp", "str", "ip", "i", "l"]) if shows else r.choice(["&vp", "vp"]))
            else:
                text += r.choice(["%%", "%c" if shows else "", "%y", "%" if r.random() < .3 else ""])
                if text.endswith("%c"):
                    args.append(r.choice(["i", "c", "l", "str"]))
        if r.random() < .15 and args:
            args.pop()
        if r.random() < .15:
            args.append("i")
        return ("printf" if shows else "scanf") + f"({', '.join([chr(34) + text + chr(34)] + args)}); return 0;"

    def flow(self):
        r = self.r
        given = lambda: r.choice(["x = 1;", "x = 1;", ";", "vf();", "return 1;", "{ x = 2; }", "x++;", "ip = &x;"])
        body = r.choice(["if (i) %s", "if (i) %s else %s", "while (i--) %s", "for (int k = 0; k < i; k++) %s", "do %s while (i--);", "switch (i) { case 1: %s break; case 2: %s break; }",
                         "switch (i) { case 1: %s break; default: %s }", "if (i && i2) %s", "%s", "if (i) %s if (i2) %s", "if (i) { if (i2) %s else %s }", "if (i || u) %s else %s", "for (;;) { %s if (i) break; %s }"])
        body = re.sub("%s", lambda _: given(), body)
        return f"int x; {body} return {r.choice(['x', 'x + 1', 'x', 'i', '(void)x, 0', 'i ? x : 0'])};"

    def cases(self):
        r = self.r
        one = lambda: r.choice(["i++;", "i++; break;", "return 1;", "", "if (i) return 1;", "if (i) return 1; else return 2;", "if (i) i++; else return 2;", "{ i++; }", "vf(); break;", "for (;;) ;", "while (i) i--;",
                                "i++; __attribute__((fallthrough));", "i++; /* fall through */", "i++; /* here too */", "vf(); /* FALLTHRU */", "do i++; while (i < 3);", "switch (u) { default: return 1; }"])
        return "switch (i) { " + " ".join(f"case {k}: {one()}" for k in range(r.randint(2, 4))) + r.choice([" default: ;", " default: break;", ""]) + " } out: return i;"


    def signs(self):
        r = self.r
        places = [(r.choice(["", "", "h", "hh", "l", "ll", "z"]) + r.choice("dixXuo"), r.choice([*TYPES, "z", "e", "ff", "st.f3", "st.g3", "5", "-5", "5u", "7l", "EA", "FA", "i & 15", "uc + 1", "(int)uc", "(unsigned)i"])) for _ in range(r.randint(1, 3))]
        return f"""printf("{' '.join('%' + f for f, _ in places)}", {', '.join(v for _, v in places)}); return 0;"""


KINDS = ["comparison", "value", "bare", "condition", "statement", "format", "signs", "flow", "cases"]


def said(words):
    r = subprocess.run(words, capture_output=True, text=True, errors="replace")
    found = collections.defaultdict(dict)
    for m in re.finditer(r"^[^:\n]*x\.c:(\d+):\d+: (warning|error): (.*)$", r.stderr, re.M):
        names = re.findall(r"\[-W(?:error=)?([\w+-]+)=?\d*\]", m[3])
        name = names[-1] if names else "-"
        found[int(m[1])]["error" if m[2] == "error" else SAME.get(name, name)] = m[3]
    return found


def one(kind, count, seed):
    r = random.Random(f"{kind} {seed}")
    lines = Lines(r)
    # What the functions return is of a type that anything goes into, but for what's asked about.
    made = [f"{'int' if kind in ('flow', 'cases', 'format', 'signs', 'statement') else 'long double'} q{i}(void) {{ {getattr(lines, kind)()} }}" for i in range(count)]
    text = HEAD + "\n".join(made) + "\n"
    first = HEAD.count("\n") + 1
    with tempfile.TemporaryDirectory(prefix="npkcee-doubts-") as folder:
        path = folder + "/x.c"
        open(path, "w").write(text)
        more = ["-Wformat-signedness"] if kind == "signs" else []
        n = said([NPKCEE, *OPTIONS, *more, "-ferror-limit=0", "-fsyntax-only", path])
        g = said(["gcc", *OPTIONS, *more, "-c", path, "-o", "/dev/null"])
        c = said(["clang-20", *OPTIONS, *more, "-Wno-unknown-warning-option", "-ferror-limit=0", "-fsyntax-only", path])
    alone, missing, all_of_ours, all_of_both = [], [], 0, 0
    for i in range(count):
        at = first + i
        for name, message in n[at].items():
            all_of_ours += 1
            if not g[at] and not c[at]:
                alone.append((made[i], message))
        for name in set(g[at]) & set(c[at]):
            all_of_both += 1
            if name not in n[at] and not (name == "maybe-uninitialized" and set(n[at]) & {"uninitialized"}):
                missing.append((made[i], g[at][name]))
        if ("error" in n[at]) != ("error" in g[at]):
            alone.append((made[i], "GCC and npkcee don't take the same"))
    return kind, alone, missing, all_of_ours, all_of_both


def main():
    p = argparse.ArgumentParser()
    p.add_argument("count", nargs="?", type=int, default=1000)
    p.add_argument("seed", nargs="?", type=int, default=1)
    p.add_argument("-j", type=int, default=os.cpu_count())
    p.add_argument("--show", action="store_true")
    a = p.parse_args()
    jobs = [(kind, min(500, a.count - at), a.seed + at) for kind in KINDS for at in range(0, a.count, 500)]
    total = {kind: [[], [], 0, 0] for kind in KINDS}
    with concurrent.futures.ThreadPoolExecutor(a.j) as pool:
        for kind, alone, missing, ours, both in pool.map(lambda j: one(*j), jobs):
            total[kind][0] += alone
            total[kind][1] += missing
            total[kind][2] += ours
            total[kind][3] += both
    bad = False
    for kind, (alone, missing, ours, both) in total.items():
        wrong = len(alone) * 100 > ours or len(missing) * 100 > 3 * both
        bad = bad or wrong
        print(f"{kind:12} {ours:6} warnings, {len(alone):4} that neither GCC nor Clang has; {both:6} that both have, {len(missing):4} of them npkcee hasn't{'   FAILS' if wrong else ''}")
        if a.show or wrong:
            for line, message in alone[:20]:
                print("    only npkcee:", line[line.index("{ ") + 2:-2], "|", message[:110])
            for line, message in missing[:20]:
                print("    not npkcee: ", line[line.index("{ ") + 2:-2], "|", message[:110])
    sys.exit(bad)


main()
