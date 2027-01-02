#!/usr/bin/env python3
"""npkcee's limits: a program that goes up to one compiles, and one step more is refused.

What can be in itself compiles 240 deep, and 30,000 deep it's refused or compiles, and npkcee never ends any other way.

Each of these makes a C program for a number, and the number's the limit that the source
has, with the few steps taken off that are always there. With one more, there has to be one message, the right one, and nothing else.
"""
import concurrent.futures, os, re, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def included(folder, n):
    for i in range(1, n + 1):
        with open(f"{folder}/{i}.h", "w") as f:
            f.write(f'#include "{i + 1}.h"\n' if i < n else "int x;\n")
    return '#include "1.h"\n'


# what it is, the most that's fine, the message's number after that, the program for `n`, options
LIMITS = [
    ("files in files", 200, "PP-004", included, []),
    ("brackets in a condition", 999, "PP-044", lambda d, n: f"#if {'(' * n}1{')' * n}\nint x;\n#endif\n", []),
    ("! in a condition", 999, "PP-044", lambda d, n: f"#if {'! ' * n}1\n#endif\nint x;\n", []),
    ("macros in the arguments of macros", 1000, "PP-014", lambda d, n: f"#define F(x) x\nint x = {'F(' * n}1{')' * n};\n", []),
    ("expansions", 1000, "PP-015", lambda d, n: f"#define ONE 1\nint x[] = {{ {'ONE, ' * n}}};\n", ["--max-expansions=1000"]),
    ("operators on operators", 3997, "SYN-090", lambda d, n: f"int f(int x) {{ return x{' + 1' * n}; }}\n", []),
    ("brackets in brackets", 999, "SYN-091", lambda d, n: f"int f(int x) {{ return {'(' * n}x{')' * n}; }}\n", []),
    ("blocks in blocks", 500, "SYN-091", lambda d, n: f"int f(int x) {{ {'{' * n}{'}' * n} return x; }}\n", []),
    ("structs in structs", 333, "SYN-091", lambda d, n: f"{'struct { int a; ' * n}{'} b; ' * n}\n", []),
    ("functions in functions", 201, "SYN-091", lambda d, n: "void f(void) { " + "".join(f"void f{i}(void) {{ " for i in range(1, n)) + "}" * n + "\n", []),
    ("pointers to pointers", 1000, "SYN-091", lambda d, n: f"int {'*' * n}x;\n", []),
    ("copies that copies call", 64, "TYP-193", lambda d, n: f"static inline int f(int x, ...) {{ return __builtin_va_arg_pack_len() < {n - 1} ? f(x, 1, __builtin_va_arg_pack()) : x; }}\nint g(void) {{ return f(2); }}\n", []),
]


def around(before, inner, after, head="int f(int a) { return ", tail="; }"):
    """What's in itself: the program for `n` of them."""
    return lambda n: head + before * n + inner + after * n + tail


DEEP = {
    "brackets": around("(", "a", ")"), "signs": around("- ", "a", ""), "casts": around("(char)(int)", "a", ""), "sums to the right": around("a + (", "a", ")"), "sums to the left": around("", "a", " + a"),
    "calls": around("g(", "a", ")", "int g(int); int f(int a) { return "), "built-in functions": around("__builtin_abs(", "a", ")"), "`? :` at the end": around("a ? 1 : ", "a", ""), "`? :` in the middle": around("a ? ", "a", " : 1"),
    "blocks": around("{", "a++;", "}", "int f(int a) { ", " return a; }"), "ifs": around("if (a) {", "a++;", "}", "int f(int a) { ", " return a; }"), "elses": around("if (a) a--; else ", "a++;", "", "int f(int a) { ", " return a; }"),
    "loops": around("while (a) for (;a < 5;) do ", "a++;", " while (a);", "int f(int a) { ", " return a; }"), "switches": around("switch (a) { case 1: ", "a++;", "}", "int f(int a) { ", " return a; }"),
    "pointers": around("*", "p", "", "int ", ";"), "pointers in brackets": around("(*", "p", ")", "int ", ";"), "arrays": around("", "a", "[1]", "extern int ", ";"), "pointers to functions": around("(*", "p", ")(void)", "int ", ";"),
    "structs": around("struct { int a; ", "int z;", "} b;", "struct { ", "} v;"), "braces": around("{", "1", "}", "int a = ", ";"), "statements in expressions": around("({ ", "a;", " });"), "_Generic": around("_Generic(a, int: ", "a", ")"),
    "sizeof": around("sizeof(", "a", ")"), "typeof": around("__typeof__(", "a", ")", "int f(int a) { ", " b = a; return b; }"), "elements": around("p[", "0", "]", "int f(int *p) { return "), "assignments": around("b = ", "a", "", "int f(int a) { int b; return "),
    "values of structs": around("&(struct s){ ", "0", " }", "struct s { struct s *p; }; struct s *p = ", ";"), "labels": lambda n: "int f(int a) { " + "".join(f"l{i}: " for i in range(n)) + "return a; }",
    "functions": lambda n: "int f0(int a) { " + "".join(f"int f{i}(int b{i}) {{ " for i in range(1, n)) + "return a; }" + "".join(f" return f{i}(a); }}" for i in range(n - 1, 0, -1)),
    "conditions": around("#if 1\n", "int a;\n", "#endif\n", "", ""), "brackets in a condition": around("(", "1", ")", "#if ", "\nint a;\n#endif\n"), "macros": around("F(", "a", ")", "#define F(x) (x + 1)\nint f(int a) { return "),
    "asserts": around("_Static_assert(sizeof(struct { ", "int a;", "}) > 0, \"\"); int b;", "struct s { ", "};"), "a struct in a typeof in a statement": around("({ __typeof__(struct { int a[", "1", "]; }) b; sizeof b; })"),
}
FEWER = {"a struct in a typeof in a statement": 60, "functions": 200}            # each of them is several levels


def ends_well(what):
    """What's wrong when `what` is in itself 240 and 30,000 times."""
    wrong = []
    with tempfile.TemporaryDirectory(prefix="npkcee-limits-") as folder:
        for n, options in ((240, ["-O0"]), (240, ["-O2", "-g", "-Wall"]), (30000, ["-O0"]), (30000, ["-O2", "-g", "-Wall"])):
            if n == 240: n = FEWER.get(what, n)
            # Of the many, LLVM has nothing to see: it takes half a minute for 30,000 `else if`.
            status, codes, text = said(folder, DEEP[what](n) + "\n", options, *([("npkcee_core", "-nostdinc")] if n == 30000 else []))
            if status not in (0, 1) or status == 1 and (n < 30000 or not codes) or "mistake in npkcee" in text:
                wrong.append(f"{n} {what}, {' '.join(options)}: status {status}: {text[:300]}")
    return wrong


def said(folder, program, options, compiler=("npkcee", "-ferror-limit=0", "-c")):
    with open(folder + "/a.c", "w") as f:
        f.write(program)
    r = subprocess.run([f"{ROOT}/build/{compiler[0]}", *options, *compiler[1:], "-o", "/dev/null", "a.c"], cwd=folder, capture_output=True, text=True, errors="replace", timeout=60)
    return r.returncode, re.findall(r"\[NPKCEE-(\w+-\d+)\]", r.stderr), r.stderr


def main():
    bad = 0
    for what, most, code, program, options in LIMITS:
        with tempfile.TemporaryDirectory(prefix="npkcee-limits-") as folder:
            status, codes, text = said(folder, program(folder, most), options)
            if status or codes:
                bad += 1
                print(f"{what}, {most}: status {status}, {codes[:3]}: {text[:300]}")
            status, codes, text = said(folder, program(folder, most + 1), options)
            if status != 1 or codes != [code]:
                bad += 1
                print(f"{what}, {most + 1}: status {status}, {codes[:3]} and not {code}: {text[:300]}")
    with concurrent.futures.ThreadPoolExecutor(4) as pool:
        for wrong in pool.map(ends_well, DEEP):
            bad += len(wrong)
            for line in wrong:
                print(line)
    print(f"{len(LIMITS)} limits, {len(DEEP)} things in themselves, {bad} wrong")
    return bad > 0


if __name__ == "__main__":
    sys.exit(main())
