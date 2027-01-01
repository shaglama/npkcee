#!/usr/bin/env python3
"""Programs whose stack grows in pieces, with -fsplit-stack, against GCC.

    tests/pieces.py [COUNT] [SEED]

Each has functions that call one another to a depth of hundreds, in a thread that begins with 32 KB. They take numbers and structs in registers and on the stack,
have arrays of any length, functions inside them and a "...", and give back whatever a function can. What npkcee's program says has to be what
GCC's does with a large stack. (With -fsplit-stack some of GCC's own programs end in a crash, or count wrong.)
"""
import concurrent.futures, os, random, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NPKCEE = ROOT + "/build/npkcee"
PIECES = ["-fsplit-stack", "-DROOM=32768"]
TOP = """#include <alloca.h>
#include <pthread.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
struct big { long a[9]; };
struct two { double d; int i; };
struct one { char c[5]; };
typedef long double wide;
static unsigned long sum;
static jmp_buf out;
static void add(unsigned long x) { sum = sum * 31 + x; }
"""
# A type, one of its values made from the whole number `x`, and the number that's in `v`
TYPES = {"int": ("(int)(x)", "v"), "long": ("(x) * 1000003L", "v"), "double": ("(x) / 4.0", "(long)(v * 8)"), "wide": ("(x) / 8.0L", "(long)(v * 16)"), "struct two": ("(struct two){ (x) / 2.0, (int)(x) }", "(long)(v.d * 2) + v.i"),
    "struct big": ("(struct big){ { (x), 1, (x) + 2, [8] = 5 } }", "v.a[0] + v.a[2] * 3 + v.a[8]"), "struct one": ("(struct one){ { (x) % 100, [4] = 7 } }", "v.c[0] + v.c[4]"), "char *": ('"abcdefgh" + (x) % 7', "v[0]")}


def made(t, x): return "(" + TYPES[t][0].replace("x", x) + ")" if t == "char *" else TYPES[t][0].replace("(x)", f"({x})")
def number(t, v): return f"({TYPES[t][1].replace('v', v)})"


def program(seed):
    r = random.Random(seed)
    count = r.randint(3, 7)
    functions = []
    for i in range(count):
        functions.append((r.choice([t for t in TYPES if t != "char *"]), [r.choice(list(TYPES)) for _ in range(r.randint(0, 9))], [r.choice(list(TYPES)) for _ in range(r.randint(1, 9))] if r.random() < .4 else None))

    def call(i, x):
        back, takes, more = functions[i]
        words = ["n - 1"] + [made(t, f"{x} + {k}") for k, t in enumerate(takes)] + [made(t, f"{x} + {k + 20}") for k, t in enumerate(more or [])]
        return f"f{i}({', '.join(words)})"

    def head(i):
        back, takes, more = functions[i]
        return f"{r.choice(['static ', ''])}{back} f{i}({', '.join(['int n'] + [f'{t} p{k}' for k, t in enumerate(takes)] + ['...'] * (more is not None))})"

    heads = [head(i) for i in range(count)]
    text = TOP + "".join(h + ";\n" for h in heads) + "__attribute__((no_split_stack, noinline)) int whole(int x) { return x ^ 5; }\n"
    for i, (back, takes, more) in enumerate(functions):
        text += heads[i] + " {\n"
        said = [number(t, f"p{k}") for k, t in enumerate(takes)]
        text += "".join(f"  add({w});\n" for w in said)
        if more is not None:
            text += "  va_list a; va_start(a, " + (f"p{len(takes) - 1}" if takes else "n") + ");\n" + "".join(f"  {{ {t} v = va_arg(a, {t}); add({number(t, 'v')}); }}\n" for t in more) + "  va_end(a);\n"
        size = r.choice([20, 300, 3000, 20000]) if r.random() < .5 else 0
        if size: text += f"  volatile char room[{size}]; room[n % {size}] = n; add(room[n % {size}]);\n"
        if r.random() < .3: text += f"  char *there = alloca(n * {r.randint(1, 9)} + 1); memset(there, n, n * 1 + 1); add(there[n]);\n"
        if r.random() < .3: text += f"  int any[n % 50 + 1]; for (int i = 0; i <= n % 50; i++) any[i] = i * n; add(any[n % 50]);\n"
        if r.random() < .3: text += '  char text[90]; snprintf(text, sizeof text, "%d %g", n, n / 3.0); add(text[strlen(text) - 1]);\n'
        if r.random() < .3: text += "  int inner(int x) { char some[200]; some[x % 200] = n; return some[x % 200] + n; }\n  int (*volatile way)(int) = inner; add(way(n)); add(inner(n + 1));\n"
        if r.random() < .3: text += "  add(whole(n));\n"
        text += f"  if (!n) {{ {'longjmp(out, 1);' if r.random() < .3 else ''} return {made(back, '3')}; }}\n"
        other = r.randrange(count)
        if r.random() < .3: text += f"  {{ {functions[other][0]} v = {call(other, 'n')}; int k = {number(functions[other][0], 'v')} % 1000; return {made(back, 'k')}; }}\n"
        else: text += f"  {{ {functions[other][0]} v = {call(other, 'n')}; add({number(functions[other][0], 'v')}); }}\n  return {made(back, 'n + 1')};\n"
        text += "}\n"
    first = r.randrange(count)
    text += f"static void *run(void *q) {{ int n = {r.randint(300, 900)}; if (!setjmp(out)) {call(first, '9')}; printf(\"%lx\\n\", sum); return q; }}\n"
    text += "int main(void) {\n  pthread_t t; pthread_attr_t a;\n  pthread_attr_init(&a); pthread_attr_setstacksize(&a, ROOM);\n"
    return text + "  for (int i = 0; i < 2; i++) { pthread_create(&t, &a, run, 0); pthread_join(t, 0); }\n  int n = 50; if (!setjmp(out)) " + call(first, "4") + "; printf(\"%lx\\n\", sum);\n}\n"


def one(seed):
    with tempfile.TemporaryDirectory(prefix="npkcee-pieces-") as folder:
        with open(folder + "/a.c", "w") as f: f.write(program(seed))
        said = []
        for who, *options in ("gcc", "-O1", "-DROOM=500000000"), (NPKCEE, "-O0", *PIECES), (NPKCEE, "-O2", *PIECES), (NPKCEE, "-O1", "-g", *PIECES):
            made_it = subprocess.run([who, "-w", *options, "a.c", "-o", "a"], cwd=folder, capture_output=True, text=True)
            if made_it.returncode: said.append(f"{who}: {made_it.stderr[:500]}"); continue
            ran = subprocess.run([folder + "/a"], capture_output=True, text=True)
            said.append((ran.returncode, ran.stdout))
        return seed, said


def main():
    count = int(sys.argv[1]) if len(sys.argv) > 1 else 60
    first = int(sys.argv[2]) if len(sys.argv) > 2 else 1
    wrong = 0
    with concurrent.futures.ThreadPoolExecutor(8) as pool:
        for seed, said in pool.map(one, range(first, first + count)):
            if said[0][0] != 0 or any(s != said[0] for s in said): wrong += 1; print(f"program {seed}: {said}")
    print(f"{count} programs with a stack in pieces, {wrong} wrong")
    return 1 if wrong else 0


if __name__ == "__main__": sys.exit(main())
