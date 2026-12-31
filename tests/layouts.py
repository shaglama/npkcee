#!/usr/bin/env python3
"""Random structs and unions whose members are where someone wants them, against GCC, with Clang's answer beside it.

    tests/layouts.py [HOW MANY] [SEED] [ms] [low] [inside]

Bit-fields of every type with and without a name, `packed` and `aligned` on the whole and on a
member, and `#pragma pack`: how large each is, how it's aligned, and which bits each member has.
Where the two don't agree it's GCC's that counts, since that's what a system's libraries are compiled with, and it says how many those are.
With `ms` they have Windows' bit-fields, by the attribute `ms_struct`, and with `low` it's all for -m32.
With `inside` each has some of the others as members, vectors, atomics and numbers that a typedef aligns, and only GCC is asked: how large each is, how it's aligned, and where
one is after a `char`. That depends on what GCC has the inner one in, with -m32.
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
if LOW and "ms" in sys.argv: OTHERS.remove("long double")          # Clang doesn't take one of 12 bytes there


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


BASE = """long long|double|_Complex double|_Complex float|_Complex long long|_Complex int|v8|v16|vs8|vl8|vf8|vf4|vs4|_Atomic long long|_Atomic double|ll4|ll8|ll16|d8|char|int|short|__float128|_Decimal64
long double|void *|_Atomic int|_BitInt(40)|char3|enum big|aligned|whole|_Atomic v8|_Atomic _BitInt(40)""".replace("\n", "|").split("|")
NAMED = """typedef int v8 __attribute__((vector_size(8))); typedef int v16 __attribute__((vector_size(16))); typedef short vs8 __attribute__((vector_size(8))); typedef long long vl8 __attribute__((vector_size(8)));
typedef float vf8 __attribute__((vector_size(8))); typedef float vf4 __attribute__((vector_size(4))); typedef short vs4 __attribute__((vector_size(4))); typedef char char3[3]; enum big { B = 1LL << 40 };
typedef long long ll4 __attribute__((aligned(4))); typedef long long ll8 __attribute__((aligned(8))); typedef long long ll16 __attribute__((aligned(16))); typedef double d8 __attribute__((aligned(8)));
typedef struct { long long x; } __attribute__((aligned(8))) aligned; typedef _Atomic struct { int a, b; } whole;"""


def inside(r, count, ms):
    types, out, body = list(BASE), [NAMED], []
    for n in range(count):
        members = []
        for k in range(r.choice([1, 1, 1, 2, 2, 3])):
            t = r.choice(BASE if r.random() < 0.5 else types[-60:])
            dim = "" if t == "ll16" else r.choice(["", "", "", "", "[1]", "[2]", "[3]"])
            most = {"long long": 64, "int": 32, "short": 16, "enum big": 40}.get(t)
            if most and r.random() < 0.3: dim = f" : {r.randint(1, most)}"
            members.append(f"{t} m{k}{dim}{r.choice([''] * 6 + [f' __attribute__(({a}))' for a in ('packed', 'aligned(4)', 'aligned(8)', 'aligned(1)', 'packed, aligned(4)')])};")
        open_end = r.random() < 0.05
        whole = r.choice([""] * 6 + [f" __attribute__(({a}))" for a in ("packed", "aligned(4)", "aligned(8)", "packed, aligned(8)")])
        if r.random() < (0.7 if ms else 0.15): whole = " __attribute__((ms_struct))" + whole
        out.append(f"typedef {r.choice(['struct', 'struct', 'union'])}{whole} {{ {' '.join(members)}{' int more[];' if open_end else ''} }} S{n} ;")
        if not open_end: types.append(f"S{n}")
        body.append(f'{{ struct o {{ char a; S{n} b; }}; printf("{n}: %d %d %d %d\\n", (int)sizeof(S{n}), (int)_Alignof(S{n}), (int)__alignof__(S{n}), (int)__builtin_offsetof(struct o, b)); }}')
    return "\n".join(out) + "\nint printf(const char *, ...);\nint main(void) {\n" + "\n".join(body) + "\n}\n"


def one(seed, count, folder, ms):
    others = "inside" in sys.argv
    text = (inside if others else program)(random.Random(seed), count, ms)
    f = f"{folder}/{seed}"
    open(f + ".c", "w").write(text)
    said = []
    for i, way in enumerate(WAYS):
        if others and way[0].startswith("clang"): way = WAYS[-1]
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
