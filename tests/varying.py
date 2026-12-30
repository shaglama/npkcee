#!/usr/bin/env python3
"""Random structs and unions with a member whose size varies, `int a[n]`, against GCC: Clang doesn't have them.

    tests/varying.py [HOW MANY] [SEED]

Bit-fields before and after it, `packed`, `aligned` and the other storage order: how large each is, how it's aligned, and which bits each member has.
"""
import os, random, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TYPES = {"char": 8, "unsigned char": 8, "short": 16, "int": 32, "unsigned": 32, "long": 64, "_Bool": 1}
EACH = 10                       # structs in a program


def struct(r, k):
    members, count = [], r.randint(2, 7)
    varies = r.randrange(count)
    for i in range(count):
        asked = r.choice([""] * 6 + [" __attribute__((packed))", f" __attribute__((aligned({r.choice([1, 2, 4, 8, 16])})))"])
        t = r.choice(list(TYPES))
        if i == varies: members.append((f"{r.choice(['char', 'short', 'int', 'long'])} m{i}[n]{asked};", f"m{i}[0]"))
        elif r.random() < 0.6:
            width = 0 if r.random() < 0.1 else r.randint(1, TYPES[t])
            members.append((f"{t} m{i} : {width}{asked};", f"m{i}") if width and r.random() < 0.9 else (f"{t} : {width};", None))
        else: members.append((f"{t} m{i}{asked};", f"m{i}"))
    whole = r.choice([""] * 5 + ["__attribute__((packed)) "]) + r.choice(["", "", '__attribute__((scalar_storage_order("big-endian"))) '])
    out = [f"static void f{k}(int n) {{ {'union' if r.random() < 0.1 else 'struct'} {whole}S {{ {' '.join(m for m, _ in members)} }} x; printf(\"{k}: %d %d\\n\", (int)sizeof x, (int)_Alignof(x));"]
    return "\n".join(out + [f"memset(&x, 0, sizeof x); x.{name} = -1; say(\"{k} {name}\", &x, sizeof x);" for _, name in members if name] + ["}"])


def one(seed):
    r = random.Random(seed)
    text = '#include <stdio.h>\n#include <string.h>\nstatic void say(const char *n, const void *p, int size) { const unsigned char *c = p; printf("%s ", n); for (int i = 0; i < size; i++) printf("%02x", c[i]); puts(""); }\n'
    text += "\n".join(struct(r, k) for k in range(EACH)) + "\nint main(void) { for (int n = 1; n < 5; n++) {" + "".join(f" f{k}(n);" for k in range(EACH)) + " } }\n"
    said = []
    with tempfile.TemporaryDirectory() as folder:
        open(folder + "/a.c", "w").write(text)
        for way in (["gcc"], [ROOT + "/build/npkcee"], [ROOT + "/build/npkcee", "-O2"]):
            p = subprocess.run([*way, "-w", folder + "/a.c", "-o", folder + "/a"], capture_output=True, text=True)
            if p.returncode: return f"seed {seed}: {' '.join(way)} doesn't take it: {p.stderr[:400]}"
            said.append(subprocess.run([folder + "/a"], capture_output=True, text=True).stdout.split("\n"))
    for a, *others in zip(*said):
        if others != [a, a]:
            k = a.split(":")[0].split(" ")[0]
            return f"seed {seed}: GCC {a}\n    and npkcee {others[0]}{'' if others[0] == others[1] else ', or with -O2 ' + others[1]}\n    " + next(line for line in text.split("\n") if f" f{k}(int n)" in line)


count, start = int((sys.argv + ["1000"])[1]) // EACH, int(sys.argv[2]) if len(sys.argv) > 2 else 1
with ThreadPoolExecutor(os.cpu_count()) as pool: wrong = [w for w in pool.map(one, range(start, start + count)) if w]
print("\n".join(wrong[:8]))
print(f"{count * EACH} structs with a member whose size varies, {len(wrong)} programs wrong")
sys.exit(wrong != [])
