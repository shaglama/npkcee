#!/usr/bin/env python3
"""What npkcee tells LLVM about each access to memory: how wide it is, and what address it can count on.

    tests/accesses.py [COUNT] [FIRST_SEED] [-j N]

A promise about alignment that isn't kept is seldom seen: most instructions of this processor don't mind. And a
volatile access that's done twice, or in two halves, gives the same value in a test, but not with a device. So
random structs (packed, aligned, nested, in arrays, beside bit-fields) are made, their volatile members are read
and written through pointers, and the loads and stores in npkcee's code have to be Clang's.

With -fstrict-aliasing each of them also says what kind of thing it's about, and then LLVM takes it that it's nothing else.
That has to be what Clang says too, or nothing.
"""
import argparse, concurrent.futures, os, random, re, subprocess, sys

NPKCEE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "build", "npkcee")
NUMBERS = ["char", "short", "int", "long", "unsigned char", "unsigned", "float", "double", "long double", "char *", "_Bool", "__int128",
           "long long", "enum e", "any", "struct other **"]


class Program:
    def __init__(self, seed):
        self.r = random.Random(seed)
        self.lines = ["enum e { E0, E1 }; typedef int any __attribute__((may_alias));"]
        self.structs = []           # (name, [(member, type or struct's index, lengths of an array, bits)])

    def struct(self):
        r = self.r
        members, text = [], []
        for i in range(r.randint(1, 6)):
            what = r.randrange(10)
            name = f"m{i}"
            aligned = f" __attribute__((aligned({r.choice([1, 2, 4, 8, 16, 32])})))" if r.random() < .15 else ""
            packed = " __attribute__((packed))" if r.random() < .15 else ""
            if what < 2 and self.structs:
                kind = r.randrange(len(self.structs))
                of = self.structs[kind][0]
            else:
                kind = of = r.choice(NUMBERS)
            if isinstance(kind, str) and what == 2 and kind in ("int", "unsigned", "short", "long"):
                bits = r.randint(1, 15)
                text.append(f"{of} {name} : {bits};")
                members.append((name, kind, [], bits))
                continue
            lengths = [r.randint(1, 5) for _ in range(r.choice([0, 0, 0, 1, 1, 2]))]
            text.append(f"{of} {name}{''.join(f'[{n}]' for n in lengths)}{packed}{aligned};")
            members.append((name, kind, lengths, 0))
        words = r.choice(["", "", "", "packed", "packed", "aligned(16)", "packed, aligned(4)", "packed, aligned(2)", "may_alias"])
        name = f"{r.choice(['struct', 'struct', 'struct', 'union'])} s{len(self.structs)}"
        before, after = r.choice([("", "")] * 4 + [("#pragma pack(push, %d)\n" % r.choice([1, 2, 4]), "\n#pragma pack(pop)")])
        self.lines.append(f"{before}{name} {{ {' '.join(text)} }}{f' __attribute__(({words}))' if words else ''};{after}")
        self.structs.append((name, members))

    def path(self, at):
        """A number in the struct, and what it's called from there."""
        r = self.r
        name, kind, lengths, bits = r.choice(self.structs[at][1])
        text = "." + name + "".join(f"[{r.choice([str(r.randrange(n)), 'i', 'j'])}]" for n in lengths)
        if isinstance(kind, int):
            more, number, bits = self.path(kind)
            return text + more, number, bits
        return text, kind, bits

    def text(self):
        r = self.r
        for _ in range(r.randint(2, 5)):
            self.struct()
        for i, (name, _) in enumerate(self.structs):
            self.lines.append(f"extern volatile {name} g{i}, a{i}[4]; extern volatile {name} *p{i};")
        self.lines.append("int f(int i, long j) {\n    long double sum = 0;")
        for _ in range(12):
            at = r.randrange(len(self.structs))
            path, number, bits = self.path(at)
            start = r.choice([f"g{at}", f"a{at}[{r.randrange(4)}]", f"a{at}[i]", f"(*q)", f"q[j]", f"q[2]"])
            place = start + path
            t = f"volatile {self.structs[at][0]} *q"
            what = r.randrange(4)
            if bits:                    # how many bytes around a bit-field are read is the compiler's choice
                continue
            step = {0: f"(void)({place} + 0);" if "*" not in number else f"(void)!{place};",
                    1: f"{place} = 0;", 2: f"{place} = {place};", 3: f"__auto_type b = &{place}; *b = *b;"}[what]
            self.lines.append(f"    {{ {t} = p{at}; {step} }}")
        self.lines.append("    return 0;\n}")
        return "\n".join(self.lines) + "\n"


def accesses(compiler, text, options):
    r = subprocess.run([compiler, "-w", *options, "-S", "-emit-llvm", "-x", "c", "-", "-o", "-"], input=text, capture_output=True, text=True, timeout=60)
    if r.returncode:
        return [("doesn't compile", r.stderr[:300], 0, "")]
    # !9 = !{!5, !7, i64 8} is about a !7, and that's !7 = !{!"int", ...
    names = dict(re.findall(r'^!(\d+) = !\{!"([^"]*)", !', r.stdout, re.M))
    about = {n: names.get(kind, "?") for n, kind in re.findall(r"^!(\d+) = !\{!\d+, !(\d+), i64 \d+", r.stdout, re.M)}
    found = []
    for line in r.stdout.splitlines():
        m = re.search(r"\b(load|store) volatile (\w+).*align (\d+)", line)
        if m:
            kind = about.get((re.findall(r"!tbaa !(\d+)", line) or ["none"])[0], "")
            kind = "any pointer" if re.match(r"p\d+ ", kind) else kind                 # Clang tells an int * from a char *
            found.append((m[1], m[2], int(m[3]), "" if kind == "omnipotent char" else kind))
    return found


def one(seed):
    text = Program(seed).text()
    count = silent = 0
    for mine, theirs in ((["-O0"], ["-O0"]), (["-O1", "-fstrict-aliasing"], ["-O1"])):
        mine, theirs = accesses(NPKCEE, text, mine), accesses("clang-20", text, theirs)
        if len(mine) != len(theirs):
            return seed, len(theirs), 0, f"npkcee has {len(mine)} accesses, Clang {len(theirs)}"
        for i, (a, b) in enumerate(zip(mine, theirs)):
            if a[:2] != b[:2] or a[2] > b[2] or a[3] not in ("", b[3]):         # less than Clang knows is no mistake
                return seed, len(theirs), 0, f"access {i}: npkcee {a}, Clang {b}"
            silent += a[3] != b[3]
        count += len(theirs)
    return seed, count, silent, ""


def main():
    p = argparse.ArgumentParser()
    p.add_argument("count", nargs="?", type=int, default=300)
    p.add_argument("first", nargs="?", type=int, default=1)
    p.add_argument("-j", type=int, default=os.cpu_count())
    p.add_argument("--show", action="store_true", help="print the first program and stop")
    a = p.parse_args()
    if a.show:
        print(Program(a.first).text())
        return 0
    bad = total = less = 0
    with concurrent.futures.ThreadPoolExecutor(a.j) as pool:
        for seed, n, silent, wrong in pool.map(one, range(a.first, a.first + a.count)):
            total += n
            less += silent
            if wrong:
                bad += 1
                print(f"{seed}: {wrong}")
    print(f"{a.count} programs, {total} accesses, {bad} programs with others than Clang's. Of {less} only Clang says what they're about")
    return bad > 0


sys.exit(main())
