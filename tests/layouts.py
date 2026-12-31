#!/usr/bin/env python3
"""Random structs and unions whose members are where someone wants them, against GCC, with Clang's answer beside it.

    tests/layouts.py [HOW MANY] [SEED] [ms] [low]

Bit-fields of every type with and without a name, `packed` and `aligned` on the whole and on a
member, and `#pragma pack`: how large each is, how it's aligned, and which bits each member has.
Where the two don't agree it's GCC's that counts, since that's what a system's libraries are compiled with, and it says how many those are.
With `ms` they have Windows' bit-fields, by the attribute `ms_struct`, and with `low` it's all for -m32.
"""
import concurrent.futures, os, random, subprocess, sys, tempfile

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "tools"))
import low

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WAYS = ([ROOT + "/build/npkcee"], [ROOT + "/build/npkcee", "-O2"], ["clang-20"], ["gcc"])
TYPES = [("char", 8), ("unsigned char", 8), ("short", 16), ("unsigned", 32), ("int", 32), ("long", 64), ("unsigned long long", 64), ("_Bool", 1), ("enum few", 32), ("__int128", 128)]
LOW = "low" in sys.argv
if LOW:
    WAYS = tuple([*way, *low.words()] + (["-msse2"] if way[0] != "gcc" else ["-march=x86-64"]) for way in WAYS)
    TYPES = TYPES[:-1] + [("long", 32), ("long long", 64)]
    TYPES.remove(("long", 64))
OTHERS = ["char", "short", "int", "long", "double", "void *", "long double", "char [3]", "short [3]", "struct odd", "float", "__int128"]


if LOW: OTHERS = [t for t in OTHERS if t != "__int128"] + ["long long", "_Complex double", "_Complex long long", "double [2]"]


def member(r, k, deep):
    before = r.choice(["", "", "", "", "__attribute__((packed)) ", f"_Alignas({r.choice([16, 32])}) " if r.random() < 0.3 else ""])
    after = r.choice(["", "", "", "", " __attribute__((packed))", f" __attribute__((aligned({r.choice([1, 2, 4, 8, 16])})))"])
    if r.random() < 0.55:
        t, most = r.choice(TYPES)
        if before.startswith("_Al"):
            before = ""
        x = r.random()
        if x < 0.08:
            return f"{t} : 0;", None
        width = r.randint(1, most)
        if x < 0.16:
            return f"{t} : {width};", None
        return f"{before}{t} m{k} : {width}{after};", f"m{k}"
    t = r.choice(OTHERS)
    t, _, dim = t.partition(" [")
    return f"{before}{t} m{k}{'[' + dim if dim else ''}{after};", (f"m{k}[1]" if dim else f"m{k}.c" if t == "struct odd" else f"m{k}!")


def program(r, count, ms):
    out = ["#include <stdio.h>", "#include <string.h>", "enum few { ONE, TWO };", "struct odd { short a; char b[3]; long c; };",
           "static void say(int n, const void *p, int size) { const unsigned char *c = p; printf(\"%d \", n); for (int i = 0; i < size; i++) printf(\"%02x\", c[i]); puts(\"\"); }"]
    body = []
    for n in range(count):
        pack = r.choice([0, 0, 0, 1, 2, 4, 8, 16])
        if pack:
            out.append(f"#pragma pack(push, {pack})")
        members = [member(r, k, 0) for k in range(r.randint(1, 7))]
        whole = r.choice(["", "", "", " __attribute__((packed))", " __attribute__((packed, aligned(4)))", f" __attribute__((aligned({r.choice([2, 8, 16])})))"])
        if ms: whole = " __attribute__((ms_struct))" + whole
        out.append(f"{r.choice(['struct', 'struct', 'struct', 'union'])}{whole} S{n} {{ " + " ".join(m for m, _ in members) + " };")
        out[-1] += f" typedef {out[-1].split(' ')[0].split('__')[0]} S{n} T{n};"
        if pack:
            out.append("#pragma pack(pop)")
        names = [name for _, name in members if name]
        out.append(f"struct in{n} {{ char before; T{n} it; char after; }};")
        out.append(f"static __attribute__((noinline)) void t{n}(void) {{ printf(\"{n}: %d %d %d\\n\", (int)sizeof(T{n}), (int)_Alignof(T{n}), (int)sizeof(struct in{n}));")
        for name in names:
            out.append(f"{{ T{n} x; memset(&x, 0, sizeof x); x.{name.strip('!')} = {f'(__typeof__(x.{name[:-1]}))' if name[-1] == '!' else ''}-1L; say({n}, &x, sizeof x); }}")
        out.append("}")
        body.append(f"t{n}();")
    return "\n".join(out) + "\nint main(void) {\n" + "\n".join(body) + "\nreturn 0; }\n"


def one(seed, count, folder, ms):
    text = program(random.Random(seed), count, ms)
    f = f"{folder}/{seed}"
    open(f + ".c", "w").write(text)
    said = []
    for i, way in enumerate(WAYS):
        p = subprocess.run([*way, "-w", f + ".c", "-o", f"{f}.{i}"], capture_output=True, text=True)
        if p.returncode:
            return seed, None, f"{way} refuses it: {p.stderr[:600]}"
        said.append(subprocess.run([f"{f}.{i}"], capture_output=True, text=True).stdout.split("\n"))
    wrong, unlike = [], 0
    for a, b, c, g in zip(*said):
        if c != g and c.split()[0] == g.split()[0]:
            unlike += 1
        if a != g or b != g:
            wrong.append((a, c, g))
    if wrong:
        n = wrong[0][0].split(":")[0].split(" ")[0]
        return seed, unlike, f"npkcee {wrong[0][0]}, Clang {wrong[0][1]}, GCC {wrong[0][2]}\n" + "\n".join(line for line in text.split("\n") if f" S{n} " in line)
    return seed, unlike, ""


def main():
    many = int(sys.argv[1]) if len(sys.argv) > 1 else 1000
    seed = int(sys.argv[2]) if len(sys.argv) > 2 else 1
    bad = unlike = 0
    why = low.missing() if LOW else ""
    if why: print(f"nothing is tested: {why}"); return False
    with tempfile.TemporaryDirectory() as folder, concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
        for s, u, said in pool.map(lambda s: one(s, 100, folder, "ms" in sys.argv), range(seed, seed + max(1, many // 100))):
            unlike += u or 0
            if said:
                bad += 1
                print(f"seed {s}: {said}")
    print(f"{many} structs and unions, {bad} programs of 100 wrong, and {unlike} answers on which Clang and GCC differ")
    return bool(bad)


if __name__ == "__main__":
    sys.exit(main())
