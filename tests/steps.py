#!/usr/bin/env python3
"""Pointers that move: by every type of index, up and down, in arrays, structs and arrays of arrays.

    tests/steps.py [COUNT] [FIRST_SEED] [-j N]

npkcee tells LLVM that a pointer stays in what it points into, as Clang does, unless -fwrapv-pointer says that it
may not. Two things are looked at:

- Random programs that keep to that rule give the same as with GCC, with optimization and without.
- Small functions such as `return p + n >= p;` are settled by the optimizer in the same way as Clang's, with each
  of the options about it. One that says too much would be settled where Clang's isn't.
  (There are two exceptions, where GCC works it out and so does npkcee. Clang says that the address of a member is
  inside the struct with -fwrapv-pointer too. And it settles `p + n < p` for a size_t `n`, with which programs find
  out that it's too large: mbtowc in glibc does with SIZE_MAX.)
"""
import argparse, concurrent.futures, itertools, os, random, re, shutil, subprocess, sys, tempfile

NPKCEE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "build", "npkcee")
INDEX = ["signed char", "unsigned char", "short", "unsigned short", "int", "unsigned", "long", "unsigned long", "_Bool", "enum e"]
ITEM = ["char", "short", "int", "long", "struct s", "int[3]", "double", "struct s[2]"]
HEAD = """#include <stdio.h>
#include <string.h>
enum e { E0, E9 = 9 };
struct s { char a; short b[3]; struct { int c, d; } in[2]; char e; };
static unsigned long sum;
static void add(unsigned long v) { sum = sum * 31 + v; }
"""


def item(t, name):
    return f"{t[:t.index('[')]} {name}{t[t.index('['):]}" if "[" in t else f"{t} {name}"


def program(seed):
    """A walk of a few pointers through an array of 64 items, which knows where each of them is."""
    r = random.Random(seed)
    out = [HEAD]
    for f in range(4):
        t = r.choice(ITEM)
        star = item(t, "(*{})") if "[" in t else f"{t} *{{}}"
        out.append(f"__attribute__((noinline)) static void f{f}({star.format('v')}, {', '.join(f'{k} i{n}' for n, k in enumerate(INDEX))}) {{")
        at = {}
        for p in "pqr":
            at[p] = r.randrange(65)
            out.append(f"  {star.format(p)} = {r.choice([f'v + {at[p]}', f'&v[{at[p]}]'])};")
        for _ in range(r.randint(5, 14)):
            p = r.choice("pqr")
            kind = r.randrange(9)
            if kind == 0 and at[p] < 64: out.append(f"  {r.choice([p + '++', '++' + p])};"); at[p] += 1
            elif kind == 1 and at[p] > 0: out.append(f"  {r.choice([p + '--', '--' + p])};"); at[p] -= 1
            elif kind in (2, 3, 4):
                n = r.randrange(len(INDEX))
                value = VALUES[n]
                up = r.random() < .5
                to = at[p] + value if up else at[p] - value
                if not 0 <= to <= 64: continue
                sign = "+" if up else "-"
                out.append(f"  {r.choice([f'{p} {sign}= i{n}', f'{p} = {p} {sign} i{n}'] + ([f'{p} = &{p}[i{n}]'] if up else []))};")
                at[p] = to
            elif kind == 5:
                q = r.choice("pqr")
                out.append(f"  add({p} {r.choice(['<', '<=', '>', '>=', '==', '!='])} {q}); add((unsigned long)({p} - {q}));")
            elif kind == 6:
                q = r.choice("pqr")
                n = r.randrange(len(INDEX))
                if 0 <= at[q] + VALUES[n] <= 64: out.append(f"  add({q} + i{n} {r.choice(['<', '>='])} {p});")
            elif kind == 7 and at[p] < 64: out.append(f"  add(((unsigned char *){p})[{r.choice(['0', f'sizeof *{p} - 1'])}]);")
            elif kind == 8 and at[p] < 63: out.append(f"  while ({p} < v + 63 && ((unsigned char *){p})[0] & 3) {{ {p}++; add(7); }} {p} = v + {at[p]};")
        out.append(f"  add((unsigned long)((char *)p - (char *)v)); add((unsigned long)((char *)q - (char *)r)); }}")
        out.append(f"static {item(t, f'v{f}[64]') if '[' not in t else t[:t.index('[')] + f' v{f}[64]' + t[t.index('['):]};")
    out.append("int main(void) {")
    for f in range(4):
        out.append(f"  for (unsigned i = 0; i < sizeof v{f}; i++) ((unsigned char *)v{f})[i] = (unsigned char)(i * {r.randrange(1, 200)} >> 2);")
        out.append(f"  f{f}(v{f}, {', '.join(str(v) for v in VALUES)});")
    out.append('  printf("%lx\\n", sum); return 0; }')
    return "\n".join(out) + "\n"


VALUES = [-3, 5, -7, 11, -13, 17, 19, 23, 1, 9]


def small():
    """Functions of one line, each with what its name says."""
    out = ["struct s { int a; int b[4]; char c; }; struct big { char x[1000]; int y; };"]
    n = 0
    for t, k in itertools.product(("char", "int", "struct s"), ("int", "unsigned", "long", "unsigned long", "unsigned char", "short")):
        for e in ("p + n >= p", "p - n <= p", "&p[n] < p", "p + n + 1 > p + n", "p + n == p", "(p + n) - p == n"):
            out.append(f"int f{n}({t} *p, {k} n) {{ return {e}; }}"); n += 1
    for e in ("&p->c > (char *)p", "p->b + n >= p->b", "&p->b[n] >= &p->a", "p + 1 > p", "p - 1 < p", "&p[3].c > &p[2].c", "&p->c - (char *)p == 20",
              "(p + 2) - 1 > p", "(p - 2) + 1 < p", "(char *)p + 4 > (char *)p", "(char *)p - 4 < (char *)p", "&p->b[1] != 0", "p + n != 0"):
        out.append(f"int f{n}(struct s *p, int n) {{ return {e}; }}"); n += 1
    for e in ("p++ < p", "++p > q", "p-- > p", "(p += 4) > q", "(p -= 4) < q"):
        out.append(f"int f{n}(int *p) {{ int *q = p; return {e.replace('p++ < p', 'p++ == q && p > q').replace('p-- > p', 'p-- == q && p < q')}; }}"); n += 1
    return "\n".join(out) + "\n"


MEMBER = "return &p->c > (char *)p;"


def settled(compiler, text, options):
    """What each function comes to: 0, 1, or something to work out."""
    p = subprocess.run([compiler, "-O2", *options, "-w", "-S", "-emit-llvm", "-x", "c", "-", "-o", "-"], input=text, capture_output=True, text=True)
    out = {}
    for m in re.finditer(r"^define [^@]*@(\w+)\(.*?\{\n(.*?)^\}", p.stdout, re.S | re.M):
        body = [l.split(";")[0].strip() for l in m[2].splitlines() if l.strip() and not re.match(r"\s*(\w+:|;)", l)]
        out[m[1]] = body[0].replace("ret i32 ", "") if len(body) == 1 else "worked out"
    return out


def run(folder, seed):
    text = program(seed)
    path = os.path.join(folder, f"{seed}.c")
    open(path, "w").write(text)
    said = []
    for cc, options in ((NPKCEE, ["-O0"]), (NPKCEE, ["-O2"]), (NPKCEE, ["-O2", "-fwrapv-pointer"]), ("gcc", ["-O1", "-w"])):
        exe = path[:-2]
        p = subprocess.run([cc, *options, path, "-o", exe], capture_output=True, text=True)
        said.append(subprocess.run([exe], capture_output=True, text=True).stdout if p.returncode == 0 else "refused: " + p.stderr[:300])
    os.remove(path)
    return seed, said, text


def main():
    a = argparse.ArgumentParser()
    a.add_argument("count", nargs="?", type=int, default=100)
    a.add_argument("first", nargs="?", type=int, default=1)
    a.add_argument("-j", type=int, default=os.cpu_count())
    a = a.parse_args()
    wrong = 0
    folder = tempfile.mkdtemp(prefix="npkcee-steps-")
    with concurrent.futures.ThreadPoolExecutor(a.j) as pool:
        for seed, said, text in pool.map(lambda seed: run(folder, seed), range(a.first, a.first + a.count)):
            if len(set(said)) > 1 or said[0].startswith("refused"):
                wrong += 1
                print(f"seed {seed}: -O0 {said[0].strip()}, -O2 {said[1].strip()}, -fwrapv-pointer {said[2].strip()}, gcc {said[3].strip()}")
    shutil.rmtree(folder)
    text = small()
    lines = {m[1]: m[0] for m in re.finditer(r"^int (\w+)\(.*$", text, re.M)}
    looked = 0
    for options in [], ["-fwrapv"], ["-fwrapv-pointer"], ["-fno-strict-overflow"], ["-fno-strict-overflow", "-fstrict-overflow"]:
        ours, clangs = settled(NPKCEE, text, options), settled("clang-20", text, options)
        for f, line in lines.items():
            if MEMBER in line and (ours.get(f), clangs.get(f)) == ("worked out", "1"): continue
            if "unsigned long n" in line and ours.get(f) == "worked out" and clangs.get(f) in "01" and re.search("p . n|p.n.", line): continue
            looked += 1
            if ours.get(f) != clangs.get(f):
                wrong += 1
                print(f"{' '.join(options)}: {line}\n    npkcee: {ours.get(f)}, Clang: {clangs.get(f)}")
    print(f"{a.count} programs whose pointers move, and {looked} comparisons of pointers: {wrong} are wrong")
    sys.exit(wrong > 0)


main()
