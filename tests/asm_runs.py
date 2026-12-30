#!/usr/bin/env python3
"""Random asm statements that run, beside GCC: what's in each result afterwards.

    tests/asm_runs.py [HOW MANY PROGRAMS] [SEED]

tests/asm_words.py looks at what npkcee asks LLVM for, and this at what comes of it: operands of every size, in registers and in memory, inputs that are
in the place of a result which is smaller or larger, conditions as results, names for operands, and registers for variables.
"""
import os, random, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SIZES = {"signed char": 1, "unsigned char": 1, "short": 2, "unsigned short": 2, "int": 4, "unsigned": 4, "long": 8, "unsigned long": 8, "char *": 8, "enum e": 4, "_Bool": 1}
WHOLE = [t for t in SIZES if t not in ("_Bool", "char *", "enum e")]
SUFFIX = {1: "b", 2: "w", 4: "l", 8: "q"}
LETTER = {1: "b", 2: "w", 4: "k", 8: "q"}
FIXED = ["a", "b", "c", "d", "S", "D"]
EACH = 12


def number(r, size): return r.choice([0, 1, -1, r.randrange(-(1 << (8 * size - 1)), 1 << (8 * size - 1)), r.randrange(100)])


def one_type(r, size): return r.choice([t for t in SIZES if SIZES[t] == size and t != "_Bool"])


def statement(r, k):
    """Each result comes of an input that's as large, or of one that's in its place."""
    decl, asm, outs, ins, used, shows = [], [], [], [], set(), []
    named = r.random() < 0.4
    def place(size, free="r"):
        left = [f for f in FIXED if f not in used and not (size == 1 and f in "SD")]
        if r.random() < 0.5 or not left: return "q" if size == 1 and r.random() < 0.5 else free
        c = r.choice(left); used.add(c); return c
    count = r.randint(1, 4)
    ways = []
    for n in range(count):
        size = r.choice([1, 2, 4, 8])
        t = one_type(r, size)
        way = r.choice(["both", "tied", "tied", "copy", "copy", "memory", "condition"])
        ways.append((way, size, t))
    said = lambda n, m="": f"%{m}[o{n}]" if named else f"%{m}{n}"
    tail = []
    for n, (way, size, t) in enumerate(ways):
        name = f"[o{n}] " if named else ""
        if way == "condition": size, t = 1, r.choice(["_Bool", "int", "unsigned char", "long"])
        decl.append(f"{t} o{n} = ({t}){number(r, SIZES[t]) if way == 'both' else 0}L;")
        if way == "both":
            c = place(size)
            outs.append(f'{name}"+&{c}"(o{n})')            # the & since what's done to it can come before others are read
            asm.append(f"{r.choice(['not', 'neg', 'inc', 'dec'])}{SUFFIX[size]} {said(n)}")
        elif way == "tied":
            u = one_type(r, r.choice([1, 2, 4, 8]))
            c = place(size)
            outs.append(f'{name}"=&{c}"(o{n})' if count > 1 or r.random() < 0.3 else f'{name}"={c}"(o{n})')
            where = f"[o{n}]" if named and r.random() < 0.7 else str(n)
            decl.append(f"{u} i{n} = ({u}){number(r, SIZES[u])}L;")
            ins.append((f'"{where}"(i{n})', None))
            least = min(size, SIZES[u])
            if SIZES[u] > size and r.random() < 0.6: asm.append(f"shr ${8 * size}, {said(n, LETTER[SIZES[u]])}")
            else: asm.append(f"add{SUFFIX[least]} $3, {said(n, LETTER[least])}")
            # What an input that's too small leaves in the rest is nobody's business.
            shows.append((n, least))
        elif way == "copy":
            u = one_type(r, size)
            outs.append(f'{name}"=&{place(size)}"(o{n})')
            decl.append(f"{u} i{n} = ({u}){number(r, size)}L;")
            ins.append((f'{{name}}"{r.choice([place(size), "r" if size > 1 else "q", "m", "rm" if size > 1 else "qm"])}"(i{n})', (n, size)))
        elif way == "memory":
            outs.append(f'{name}"{r.choice(["=m", "+m"])}"(o{n})')
            asm.append(f"mov{SUFFIX[size]} ${r.randrange(100)}, {said(n)}")
        else:
            outs.append(f'{name}"=@cc{r.choice(["z", "nz", "c", "l", "ge", "a", "s"])}"(o{n})')
            tail = ["cmpl $5, %k[last]" if named else "cmpl $5, %k{last}"]
    inputs = []
    for i, (text, copies) in enumerate(ins):
        n = count + i
        if copies:
            to, size = copies
            asm.append(f"mov{SUFFIX[size]} {f'%[i{to}]' if named else f'%{n}'}, {said(to)}")
            text = text.replace("{name}", f"[i{to}] " if named else "")
        inputs.append(text)
    r.shuffle(asm)
    if tail:
        inputs.append(f'{"[last] " if named else ""}"r"({r.randrange(10)})')
        asm += [t.replace("{last}", str(count + len(inputs) - 1)) for t in tail]
    limits = dict(shows)
    body = " ".join(decl) + f' __asm__ {r.choice(["", "volatile "])}("' + '\\n\\t'.join(asm) + f'" : {", ".join(outs)} : {", ".join(inputs)}{r.choice(["", " : " + chr(34) + "cc" + chr(34)])});'
    for n, (way, size, t) in enumerate(ways):
        own = SIZES[t]
        value = f"(unsigned long)o{n}" if limits.get(n, own) >= own else f"(unsigned long)o{n} & {(1 << (8 * limits[n])) - 1}UL"
        body += f' printf("{k}.{n} %lx\\n", {value} & {(1 << (8 * own)) - 1}UL);'
    return f"static __attribute__((noinline)) void f{k}(void) {{ {body} }}"


def one(seed):
    r = random.Random(seed)
    text = "#include <stdio.h>\nenum e { A, B = -1 };\n" + "\n".join(statement(r, k) for k in range(EACH)) + "\nint main(void) {" + "".join(f" f{k}();" for k in range(EACH)) + " }\n"
    said = []
    with tempfile.TemporaryDirectory() as folder:
        open(folder + "/a.c", "w").write(text)
        for way in (["gcc", "-O1"], [ROOT + "/build/npkcee"], [ROOT + "/build/npkcee", "-O2"]):
            p = subprocess.run([*way, "-w", folder + "/a.c", "-o", folder + "/a"], capture_output=True, text=True)
            if p.returncode: said.append(("can't", p.stderr)); continue
            q = subprocess.run([folder + "/a"], capture_output=True, text=True)
            said.append((q.returncode, q.stdout))
    if said[0][0] == "can't": return seed, None, text
    for name, mine in (("", said[1]), (" -O2", said[2])):
        if mine[0] == "can't": return seed, f"npkcee{name} doesn't take it: {mine[1][:500]}", text
        if mine != said[0]:
            a, b = next(((x, y) for x, y in zip(mine[1].split("\n"), said[0][1].split("\n")) if x != y), (mine[0], said[0][0]))
            k = str(b).split(".")[0]
            return seed, f"npkcee{name} {a}, GCC {b}\n    " + next((l for l in text.split("\n") if f" f{k}(void)" in l), "")[:700], text
    return seed, "", text


count, start = int((sys.argv + ["200"])[1]), int(sys.argv[2]) if len(sys.argv) > 2 else 1
with ThreadPoolExecutor(os.cpu_count()) as pool: results = list(pool.map(one, range(start, start + count)))
wrong = [(s, w) for s, w, _ in results if w]
for s, w in wrong[:6]: print(f"seed {s}: {w}")
print(f"{count} programs of {EACH} asm statements each: {len(wrong)} wrong, and {sum(w is None for _, w, _ in results)} that GCC refuses")
sys.exit(wrong != [])
