#!/usr/bin/env python3
"""Random headers, the program's own and the system's: whose is each line, and where is it from?

    tests/random_headers.py [PROGRAMS] [SEED]

A program and nine headers that ask for each other, in three folders, one of them the system's. In between
are macros that are made, forgotten, pushed and popped, #line, #pragma GCC system_header, and the same with
_Pragma. Every line of text has a word of its own. What -E makes of the macros after it, which file and line
it says that this is, and whether it's the system's, has to be as with GCC. So do the headers in the rules
for make, and the places of the macros that are defined twice. Where Clang and GCC differ, either will do,
but for what a macro stands for.

What -E writes, npkcee's or GCC's, is then read again, and nothing may change: with -dD the macros are still
there, and they aren't to count once more.
"""
import concurrent.futures, os, random, re, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NPKCEE = ROOT + "/build/npkcee"
FOLDERS = ["-I", ".", "-I", "inc", "-isystem", "sys"]
# Each asks only for some that come after it, so there's an end to it.
FILES = ["m.c", "a.h", "sys/s.h", "b.h", "inc/c.h", "sys/t.h", "inc/d.h", "sys/u.h", "inc/e.h", "sys/v.h"]
MACROS = ["A", "B", "C"]


def program(r):
    files, words = {}, 0
    operators = r.random() < 0.7                # is there a _Pragma in it?

    def text():
        nonlocal words
        words += 1
        return f"q{words} " + " ".join(r.sample(MACROS + ["__LINE__", "__COUNTER__", "__INCLUDE_LEVEL__"], r.randint(1, 3))) + " ;"

    for i, name in enumerate(FILES):
        lines = []
        for _ in range(r.randint(1, 14)):
            k, macro = r.random(), r.choice(MACROS)
            if k < 0.24:
                lines.append(" " * r.choice([0, 0, 1, 4]) + text())
            elif k < 0.32:
                lines += [""] * r.choice([1, 1, 2, 7, 8, 9, 10, 12])
            elif k < 0.38:
                lines.append("#undef " + macro)
            elif k < 0.50:
                lines += ([] if r.random() < 0.2 else ["#undef " + macro]) + [f"#define {macro} {r.choice(['1', '2', '3', '', 'B', 'C', '(A)', 'A'])}"]
            elif k < 0.60:
                lines.append(f'#pragma {r.choice(["push_macro", "push_macro", "pop_macro"])}("{macro}")')
            elif k < 0.67 and operators:
                what = f'_Pragma("{r.choice(["push_macro", "pop_macro"])}(\\"{macro}\\")")'
                lines.append(r.choice([what, f"{what} {text()}", f"{text()} {what}", f"{text()} {what} {text()}", f"{what} {what} {text()}"]))
            elif k < 0.70:
                lines.append(r.choice([f"#line {r.randint(1, 60)}", f'#line {r.randint(1, 60)} "{r.choice(["x.y", "a.h", "z z.y"])}"']))
            elif k < 0.74 and i:
                lines.append(r.choice(["#pragma GCC system_header", "#pragma GCC system_header", "#pragma   GCC   system_header  ", "#pragma once"]))
            elif k < 0.76 and i and operators:
                lines.append(r.choice(['_Pragma("GCC system_header")', '_Pragma("once")', '_Pragma("GCC system_header") ' + text()]))
            elif k < 0.79:
                lines.append(r.choice(["#pragma pack(1)", "#pragma GCC diagnostic push", "#pragma nosuch A"]))
            elif k < 0.81 and operators:
                lines.append(r.choice(['_Pragma("pack(1)")', '_Pragma("pack()") ' + text(), text() + ' _Pragma("pack()") ' + text()]))
            elif k < 0.84:
                lines += ["/* on", " two */ " + text()]
            elif k < 0.87:
                lines += [f"#if defined {macro}", text(), "#else", text(), "#endif"]
            elif i + 1 < len(FILES):
                other = os.path.basename(r.choice(FILES[i + 1:]))
                lines.append(r.choice([f"#include <{other}>", f'#include "{other}"']))
        files[name] = "\n".join(lines) + "\n"
    return files


def words_of(text):
    """Each of the program's words: which it is, the file and the line, whether that's the system's, and what comes after it."""
    out, name, line, system = [], "?", 0, False
    for l in text.split("\n"):
        mark = re.match(r'# (\d+) "((?:\\.|[^"\\])*)"((?: \d)*)$', l)
        if mark:
            name, line, system = os.path.normpath(mark[2]), int(mark[1]), "3" in mark[3].split()
            continue
        if not l.startswith("#"):
            for w in re.findall(r"\w+|\S", l):
                if re.fullmatch(r"q\d+", w):
                    out.append((w, (name, line, system), []))
                elif out:
                    out[-1][2].append(w)
        line += 1
    return out


def rule(text):
    return {os.path.normpath(w) for w in text.replace("\\\n", " ").partition(":")[2].split()} - {"/usr/include/stdc-predef.h"}


def twice(err):
    """Where a macro is defined that was something else before."""
    return set(re.findall(r'^(?:\./)?([^\n:]+):(\d+):\d+: warning: .*(?:redefined|was defined as something else)', err, re.M))


def one(job):
    seed, i = job
    wrong = []

    def differs(what, *sides):
        wrong.append(f"program {i} of seed {seed}, {what}:" + "".join(f"\n  {side}" for side in sides))

    with tempfile.TemporaryDirectory(prefix="npkcee-headers-") as folder:
        def put(name, text):
            os.makedirs(os.path.dirname(f"{folder}/{name}"), exist_ok=True)
            with open(f"{folder}/{name}", "w") as f:
                f.write(text)

        def told(compiler, *options):
            p = subprocess.run([compiler, *options], cwd=folder, stdin=subprocess.DEVNULL, capture_output=True, text=True, timeout=60)
            return p.returncode, p.stdout, p.stderr

        def first(some, others):
            return next(([a, b] for a, b in zip(some + [None], others + [None]) if a != b), ["not as many"])

        for name, text in program(random.Random(seed * 1000003 + i)).items():
            put(name, text)
        texts, words, rules, places = [], [], [], []
        for compiler in NPKCEE, "gcc", "clang-20":
            code, out, err = told(compiler, "-E", *FOLDERS, "m.c")
            if code != 0:
                differs(f"{compiler} gives {code}", err[:600])
                return wrong, 0
            texts.append(out)
            words.append(words_of(out))
            places.append(twice(err))
            beside = told(compiler, "-E", "-MMD", "-MF", "m.d", "-o", "m.out", *FOLDERS, "m.c")[2]
            with open(folder + "/m.d") as f:
                rules.append([rule(f.read()), rule(told(compiler, "-MM", *FOLDERS, "m.c")[1]), rule(told(compiler, "-M", *FOLDERS, "m.c")[1]), twice(beside) == places[-1]])
            os.remove(folder + "/m.d")
        mine, gccs, clangs = words
        if [(w, after) for w, _, after in mine] != [(w, after) for w, _, after in gccs]:
            differs("what comes of the macros", *first(mine, gccs))
        else:
            for a, b, c in zip(mine, gccs, clangs if len(clangs) == len(gccs) else gccs):
                if a[1] not in (b[1], c[1]):
                    differs("where it's from", a, b, c)
                    break
        for what, a, b, c in zip(("-MMD", "-MM", "-M", "-MMD and the warnings"), *rules):
            if a not in (b, c):
                differs(what, a, b, c)
        if places[0] not in places[1:]:
            differs("what's defined twice", *map(sorted, places))
        for whose, text, before in (("npkcee", texts[0], mine), ("GCC", texts[1], gccs)):
            put("m.i", text)
            code, out, err = told(NPKCEE, "-E", "m.i")
            if code != 0 or err or words_of(out) != before:
                differs(f"what {whose} wrote, read again", code, err[:300], *first(words_of(out), before))
        code, out, err = told(NPKCEE, "-E", "-dD", "-w", *FOLDERS, "m.c")
        put("m.i", out)
        code, again, err = told(NPKCEE, "-E", "m.i")
        if words_of(out) != mine or code != 0 or twice(err) != places[0] or words_of(again) != mine:
            differs("with -dD, and read again", code, err[:300], *first(words_of(out), mine), *first(words_of(again), mine))
    return wrong, len(mine)


def main():
    count = int(sys.argv[1]) if len(sys.argv) > 1 else 200
    seed = int(sys.argv[2]) if len(sys.argv) > 2 else 1
    words = bad = 0
    with concurrent.futures.ThreadPoolExecutor(4) as pool:
        for wrong, n in pool.map(one, [(seed, i) for i in range(count)]):
            words += n
            bad += bool(wrong)
            if wrong and bad < 6:
                print("\n".join(wrong))
    print(f"{words} lines of {count} programs and their headers, {bad} programs wrong")
    return bad > 0


if __name__ == "__main__":
    if len(sys.argv) > 3:
        for name, text in program(random.Random(int(sys.argv[2]) * 1000003 + int(sys.argv[3]))).items():
            print(f"==> {name} <==\n{text}")
        sys.exit()
    sys.exit(main())
