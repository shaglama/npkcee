#!/usr/bin/env python3
"""GNU's functions inside others: does a program with them do the same with npkcee as with GCC?

    tests/nested.py [PROGRAMS] [SEED]

Each program has functions with others inside them, up to four deep. They use each other's variables, call each other and themselves, are passed on as
pointers, and jump to labels of the ones around them. `fuel` sees to it that all of it ends. Only one thing happens in a statement, since C leaves
the order open in which a sum's parts are worked out. Built with -O0 and one of the other levels.
"""
import os, random, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
START = """#include <stdio.h>
#include <string.h>
struct two { int a; double b; };
struct five { long a[5]; };
struct tiny { unsigned char a, b, c; };
static int fuel;
static unsigned long sum;
static void note(long v) { sum = sum * 31 + (unsigned long)v; }
__attribute__((noinline)) static int apply(int (*f)(int), int x) { return f(x); }
__attribute__((noinline)) static long twice(long (*f)(long, int), long x) { long r = f(x, 1); return f(r & 1023, 2); }
"""
KINDS = [("int", "%s"), ("long", "%s"), ("unsigned char", "%s"), ("short", "%s"), ("double", "(long)%s"), ("unsigned", "%s")]
RECORDS = [("struct two", "(%s.a + (long)%s.b)"), ("struct five", "(%s.a[1] + %s.a[4])"), ("struct tiny", "(%s.a + %s.c)")]


class Fun:
    def __init__(self, name, up, form): self.name, self.up, self.form = name, up, form; self.labels = []


class Maker:
    def __init__(self, r): self.r = r; self.n = 0; self.out = []; self.deep = 0

    def new(self, p): self.n += 1; return "%s%d" % (p, self.n)
    def line(self, t): self.out.append("    " * (self.deep + 1) + t)

    # a value made of what's in scope: small enough that nothing overflows
    def value(self, seen):
        r = self.r
        k = r.random()
        numbers = [v for v in seen if v[1] == "number"]
        if k < 0.25 or not seen: return str(r.randint(-50, 100))
        if k < 0.75 and numbers: v = r.choice(numbers); return "(int)(%s %% 1000)" % (v[2] % v[0]) if v[2] == "%s" else "(int)(%s %% 1000)" % (v[2] % v[0])
        v = r.choice(seen)
        if v[1] == "number": return "(int)(%s %% 1000)" % (v[2] % v[0])
        if v[1] == "record": return "(int)(%s %% 1000)" % (v[2] % (v[0], v[0]))
        return "(int)(%s[%d] %% 1000)" % (v[0], r.randrange(v[3]))

    def whole(self, seen):
        r = self.r
        a = self.value(seen)
        return a if r.random() < 0.4 else "%s %s %s" % (a, r.choice("+-*^&|"), self.value(seen))

    def set(self, v, seen):
        r = self.r
        if v[1] == "number": self.line("%s = %s;" % (v[0], self.whole(seen)))
        elif v[1] == "record":
            self.line({"(%s.a + (long)%s.b)": "%s.a = %s; %s.b = 0.5 * (%s);", "(%s.a[1] + %s.a[4])": "%s.a[1] = %s; %s.a[4] = %s;", "(%s.a + %s.c)": "%s.a = %s; %s.c = %s;"}[v[2]]
                      % (v[0], self.whole(seen), v[0], self.whole(seen)))
        else: self.line("%s[%d] = %s;" % (v[0], r.randrange(v[3]), self.whole(seen)))

    def variable(self, seen):
        r = self.r
        k = r.random()
        n = self.new("v")
        if k < 0.6:
            t, how = r.choice(KINDS)
            self.line("%s%s %s = %s;" % ("" if r.random() < 0.9 else "volatile ", t, n, self.whole(seen)))
            v = (n, "number", how)
        elif k < 0.8:
            t, how = r.choice(RECORDS)
            self.line("%s %s; memset(&%s, 0, sizeof %s);" % (t, n, n, n))
            v = (n, "record", how)
        else:
            size = r.randint(2, 9)
            if r.random() < 0.5: self.line("int %s[%d]; memset(%s, 0, sizeof %s);" % (n, size, n, n))
            else:
                m = self.new("m")
                self.line("int %s = %d; int %s[%s]; memset(%s, 0, sizeof %s);" % (m, size, n, m, n, n))
            v = (n, "row", "", size)
        return v

    # a call as a statement: `known` are the functions that can be called here
    def call(self, seen, known):
        r = self.r
        f = r.choice(known)
        t = self.new("t")
        if f.form == "int":
            how = r.random()
            if how < 0.5: self.line("int %s = %s(%s);" % (t, f.name, self.value(seen)))
            elif how < 0.8: self.line("int %s = apply(%s, %s);" % (t, f.name, self.value(seen)))
            else: self.line("int (*p%s)(int) = %s; int %s = p%s(%s);" % (t, f.name, t, t, self.value(seen)))
        elif f.form == "long":
            if r.random() < 0.6: self.line("long %s = %s(%s, %s);" % (t, f.name, self.value(seen), self.value(seen)))
            else: self.line("long %s = twice(%s, %s);" % (t, f.name, self.value(seen)))
        elif f.form == "record": self.line("struct five r%s = { { 1, 2, 3, 4, 5 } }; r%s = %s(r%s, %s); long %s = r%s.a[2];" % (t, t, f.name, t, self.value(seen), t, t))
        else: self.line("struct two r%s = %s(%s, 1.5, (struct tiny){ 1, 2, 3 }); long %s = r%s.a;" % (t, f.name, self.value(seen), t, t))
        self.line("note(%s);" % t)
        writable = [v for v in seen if v[1] == "number"]
        if writable and r.random() < 0.6: self.line("%s = %s %% 1000;" % (r.choice(writable)[0], t))

    def body(self, f, seen, known, above):
        r = self.r
        self.line("if (--fuel < 0) return %s;" % f.back)
        seen = list(seen); known = list(known)
        for _ in range(r.randint(1, 4)): seen.append(self.variable(seen))
        inner = r.randint(0, 3) if self.deep < 3 else 0
        if f.up is None: inner = max(1, inner)
        later = None
        for i in range(inner):
            g = Fun(self.new("f"), f, r.choice(["int", "int", "long", "record", "mixed"]))
            if i + 1 < inner and later is None and r.random() < 0.3:
                later = Fun(self.new("f"), f, "int")
                self.line("auto int %s(int);" % later.name)
                known.append(later)
            self.function(g, seen, known, above + f.labels)
            known.append(g)
            if r.random() < 0.4: self.set(r.choice(seen), seen)
        if later: self.function(later, seen, known, above + f.labels)
        if known: known = [k for k in known if k.up is not f.up or r.random() < 0.8 or k.up is f] or known
        for _ in range(r.randint(1, 5)):
            k = r.random()
            if k < 0.4: self.set(r.choice(seen), seen)
            elif k < 0.8 and known: self.call(seen, known)
            elif k < 0.9 and known:
                i = self.new("i")
                self.line("for (int %s = 0; %s < %d; %s++) {" % (i, i, r.randint(1, 3), i))
                self.deep += 1
                self.call(seen + [(i, "number", "%s")] if False else seen, known)
                self.set(r.choice(seen), seen)
                self.deep -= 1
                self.line("}")
            elif above: self.line("if ((%s) %% 5 == 0) goto %s;" % (self.whole(seen), r.choice(above)))
        return seen

    def function(self, f, seen, known, above):
        r = self.r
        head, args = {"int": ("int %s(int %s)", 1), "long": ("long %s(long %s, int %s)", 2), "record": ("struct five %s(struct five %s, int %s)", 2),
                      "mixed": ("struct two %s(int %s, double %s, struct tiny %s)", 3)}[f.form]
        names = [self.new("a") for _ in range(args)]
        f.back = {"int": names[0], "long": names[0], "record": names[0], "mixed": "(struct two){ %s, %s }" % tuple(names[:2]) if args == 3 else ""}[f.form]
        ways = {"int": ["%s"], "long": ["%s", "%s"], "record": ["(%s.a[1] + %s.a[4])", "%s"], "mixed": ["%s", "(long)%s", "(%s.a + %s.c)"]}[f.form]
        own = [(n, "record" if w.count("%s") == 2 else "number", w) for n, w in zip(names, ways)]
        self.line(head % ((f.name,) + tuple(names)) + " {")
        self.deep += 1
        if r.random() < 0.35:
            f.labels = [self.new("L") for _ in range(r.randint(1, 2))]
            self.line("__label__ %s;" % ", ".join(f.labels))
        # a function can call itself as well
        all_seen = self.body(f, seen + own, known + [f], above)
        for l in f.labels:
            self.line("%s:;" % l)
            self.line("note(%s);" % self.whole(all_seen))
        if f.form == "int" or f.form == "long": self.line("return %s;" % self.whole(all_seen))
        elif f.form == "record": self.line("%s.a[2] = %s;" % (names[0], self.whole(all_seen))); self.line("return %s;" % names[0])
        else: self.line("return (struct two){ %s, 2.5 };" % self.whole(all_seen))
        self.deep -= 1
        self.line("}")


def program(seed):
    r = random.Random(seed)
    m = Maker(r)
    m.deep = -1
    tops = []
    for _ in range(r.randint(1, 3)):
        f = Fun(m.new("top"), None, "int")
        m.function(f, [], [], [])
        tops.append(f)
    calls = "".join("    for (int i = 0; i < 6; i++) { fuel = 200; note(%s(i * 7)); printf(\"%%lx\\n\", sum); }\n" % f.name for f in tops)
    return START + "\n".join(m.out) + "\nint main(void)\n{\n%s    return 0;\n}\n" % calls


def run(cmd, seconds=60):
    try: p = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=seconds, errors="replace")
    except subprocess.TimeoutExpired: return 124, "", "it doesn't end"
    return p.returncode, p.stdout, p.stderr


def check(args):
    seed, folder = args
    c = os.path.join(folder, "%d.c" % seed)
    open(c, "w").write(program(seed))
    level = random.Random(seed).choice(["-O1", "-O2", "-O3", "-Os"])
    want = None
    for cc, options in [("gcc", ["-O0"]), ("gcc", ["-O2"]), (os.path.join(ROOT, "build/npkcee"), ["-O0"]), (os.path.join(ROOT, "build/npkcee"), [level])]:
        exe = "%s.%s" % (c, os.path.basename(cc) + options[0])
        code, _, err = run([cc, "-std=gnu17", "-w", *options, c, "-o", exe])
        if code: return seed, "%s %s: %s" % (os.path.basename(cc), options[0], err[:400])
        code, got, err = run([exe])
        if want is None: want = (code, got)
        elif want != (code, got):
            if cc == "gcc": return seed, None               # GCC isn't of one mind
            return seed, "%s: %r and not %r" % (options[0], (code, got[-60:]), (want[0], want[1][-60:]))
        os.unlink(exe)
    os.unlink(c)
    return seed, ""


def main():
    count = int(sys.argv[1]) if len(sys.argv) > 1 else 100
    first = int(sys.argv[2]) if len(sys.argv) > 2 else 1
    bad = unsure = 0
    folder = tempfile.mkdtemp(prefix="npkcee-nested-")
    with ThreadPoolExecutor(max_workers=max(1, (os.cpu_count() or 4) // 2)) as pool:
        for seed, what in pool.map(check, [(s, folder) for s in range(first, first + count)]):
            if what is None: unsure += 1
            elif what: bad += 1; print("program %d: %s" % (seed, what))
    print("%d programs with functions inside others, %d on which GCC has two answers, %d differ from GCC" % (count, unsure, bad))
    if not bad: subprocess.run(["rm", "-rf", folder])
    else: print("They're in " + folder)
    sys.exit(1 if bad else 0)


main()
