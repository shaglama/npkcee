#!/usr/bin/env python3
"""Conditions that are settled without optimization, as GCC does.

    tests/conditions.py [COUNT] [FIRST_SEED] [-j N]

`if (x + 1 == x) f();` has no call of f with GCC at -O0 either, and programs count on that: the f they name is nowhere,
or has the attribute error("..."). Two things are looked at:

- Conditions of which nearly all are always false. The call behind them has to be gone wherever GCC drops it.
  (There are a few exceptions, in LEFT. Clang keeps most of them.)
- Random conditions about two variables. What the function gives for a handful of values is compared with what Python
  works out by C's rules. Values that lead to undefined behaviour aren't used.
"""
import argparse, concurrent.futures, os, random, re, shutil, subprocess, sys, tempfile

NPKCEE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "build", "npkcee")

# --- what's gone ----------------------------------------------------------------------------------------------------

HEAD = """struct l { struct l *next, **prev; int a[4]; struct { int x, y; } in; }; struct d { struct d *next, **prev; int a[4]; struct { int x, y; } in; int more; };
typedef struct l *L; extern struct d *g; extern struct d G; extern int arr[10]; extern volatile int vol; int call(void); extern const int cst;
__attribute__((error("bad"))) void bad(void);
void f(struct d *p, struct d *q, int x, unsigned u, int *ip, char *cp, double dd, int i, long lo, _Bool tr, unsigned char uc, struct d s, const int ci) { if (CONDITION) bad(); }
"""
ASKED = """&p->next != (struct d **)&((L)p)->next
(char *)&p->prev != (char *)&((L)p)->prev
(char *)&g->prev != (char *)&((L)g)->prev
&p->a[1] != &((L)p)->a[1]
&p->in.y != &((L)p)->in.y
&p->a[i] != &p->a[i]
&p->a[1] == &p->a[2]
&p->a[1] > &p->a[2]
&p->next == (void *)&p->prev
p != p
x != x
x < x
x > x
!(x == x)
!(x <= x)
x - x
x ^ x
x & 0
x * 0
0 * x
x && 0
0 && x
x % 1
x & ~x
!(x | 1)
!(x | ~x)
u < 0
!(u >= 0)
uc > 255
uc < 0
!(uc <= 255)
uc == 300
uc == -1
tr > 1
tr == 2
dd != dd
dd * 0
&G == 0
&G.a[1] == 0
&p->a == 0
&p->next == 0
&x == 0
&x == &i
arr == 0
&arr[1] == &arr[2]
&arr[i] != &arr[i]
(char *)&arr[1] - (char *)&arr[0] != 4
&arr[2] - &arr[1] != 1
&p->a[2] - &p->a[1] != 1
(char *)&p->prev - (char *)p != 8
ip + 1 == ip
ip + 1 != 1 + ip
ip + 1 < ip
cp + 2 - cp != 2
(x + 1) - x != 1
(x + 1) == x
x + 1 < x
x + 1 == x + 2
(u >> 31) > 1
(x & 1) > 1
(x & 1) == 2
(uc & 3) > 3
(x ? 1 : 2) == 3
(x ? 1 : 2) > 2
!(x ? 1 : 1)
(x, 0)
x / x != 1
x / 1 != x
x * 1 != x
-(-x) != x
~~x != x
!!x != !!x
!x == !!x
(x == 1) > 1
(unsigned char)x > 255
(short)x > 40000
(signed char)x == 200
(long)x != x
(int)(char)uc == 1000
(x & 0xff) == 0x100
(x | 2) == 0
(x << 1) & 1
(x * 2) & 1
(u / 2) > 0x7fffffffu
(u % 4) > 3
(u % 4) == 4
x == 1 && x == 2
x == 1 && x != 1
x < 1 && x > 1
x == 1 && 0
!(x == 1 || x != 1)
sizeof(x) != 4
ci != ci
p->a[0] != p->a[0]
g->a[0] != g->a[0]
s.a[0] != s.a[0]
call() * 0
(call(), 0)
vol != vol
call() != call()
&*p != p
&p[0] != p
&*ip != ip
(long)p != (long)p
(long)&p->prev - (long)p != 8
(unsigned long)&((L)0)->prev != 8
(void *)p != (void *)p
(char *)p != (char *)(L)p
p == 0 && p != 0
"a" == 0
"abc"[1] != 'b'
__builtin_strlen("abc") != 3
f == 0
(x & 7) >= 8
lo != (long)lo
(int)lo != lo && 0
(u & 0xf0) == 1
(u | 0xf0) == 1
__builtin_expect(0, 1)
__builtin_expect(x != x, 0)
!__builtin_expect(1, 1)
x != (x)
x != (int)x
u != (unsigned)u
(unsigned)x != (unsigned)x
-x != -x
x + i != i + x
x * i != i * x
(x & i) != (i & x)
x + 0 != x
x + i != x + i
(x < i) != (x < i)
(x < i) != (i > x)
(x < i) && (x >= i)
(x < i) == (x >= i)
(x ? i : i) != i
(i ? x : 0) * 0
0 ? x : 0
1 ? 0 : x
x >> 31 > 0
x >> 31 == 1
(x & 0x80000000) == 1
(x >= 0 || x < 0) == 0
uc >> 8
uc >> 7 > 1
(uc << 8) & 0xff
uc + 1 == 0
uc - 1 == 255
(u & 1) + (u & 1) > 2
(unsigned char)(uc & 1) > 1
p + 1 == p
p + i != p + i
p[i].more != p[i].more
&p[i].more != &p[i].more
&p[1].more == &p[2].more
&p[1] == &p[2]
&p[i] == &p[i] + 1
g == 0 && g
&g->next != (struct d **)g
(void *)&g->next != (void *)g
(void *)&p->next != p
&G.next != (void *)&G
(void *)&s != (void *)&s.next
&s.a[1] - s.a != 1
x == x + 1
(char)x != (char)x
(x + 3) % 1
x - 0 != x
0 - x != -x
x / -1 != -x
x % -1
x % x
x << 0 != x
0 << x
0 >> x
0 / x
0 % x
u >= 0 ? 0 : 1
(u > 0xffffffffu)
x > 0x7fffffff
x < -0x7fffffff - 1
x > 0x7fffffffffL
x == 0x7fffffffffL
uc * 0
!(uc < 256)
uc != (uc & 255)
uc & 0x100
uc & ~0xff
(x & 1) & 2
(x & 1) * 2 > 2
(x & 1) ^ 2 ? 0 : 1
(x | 1) & 1 ? 0 : 1
(x == i) != (i == x)
!(x != i) != (x == i)
!x != (x == 0)
!p != (p == 0)
(p == q) != (q == p)
p < p
p - p
p - q != p - q
(p == q) && (p != q)
ip[0] != *ip
ip[x] != *(ip + x)
&ip[x] != ip + x
&ip[1] != ip + 1
*&x != x
(&p->in)->x != p->in.x
&(&p->in)->x != &p->in.x
&p->in.x != (int *)&p->in
&p->a[0] != p->a
&p->a != (void *)p->a
p->a == 0
p->a == (void *)&p->a[0] ? 0 : 1
s.a == 0
"ab" == "ab"
&x != &x
&arr != (void *)arr
&arr[10] == arr
arr + 1 == arr
(void *)arr == (void *)&G
(unsigned long)arr == 0""".split("\n")
# GCC drops these, and npkcee doesn't.
LEFT = {"(x ? i : i) != i", "(x >= 0 || x < 0) == 0", "x / -1 != -x"}


def is_gone(compiler, condition):
    """Is the call behind this condition left out?"""
    command = [compiler, "-O0", "-w", "-std=gnu17", "-c", "-x", "c", "-", "-o", os.devnull]
    p = subprocess.run(command, input=HEAD.replace("CONDITION", condition), capture_output=True, text=True)
    if p.returncode and not re.search("TYP-192|declared with attribute|dontcall", p.stderr):
        sys.exit(f"{compiler} {condition}: {p.stderr[:500]}")
    return p.returncode == 0


# --- random ones ----------------------------------------------------------------------------------------------------

# Of each type how many bits it has, whether there's a sign, and what it's called.
TYPE = {"uc": (8, False, "unsigned char"), "sc": (8, True, "signed char"), "us": (16, False, "unsigned short"), "ss": (16, True, "short"),
        "i": (32, True, "int"), "u": (32, False, "unsigned"), "l": (64, True, "long"), "ul": (64, False, "unsigned long"), "b": (1, False, "_Bool")}
ENDING = {"i": "", "u": "u", "l": "l", "ul": "ul"}


class Undefined(Exception):
    pass


def name(t):
    return TYPE[t][2]


def converted(v, t):
    """The number `v` in the type `t`."""
    bits, signed, _ = TYPE[t]
    if t == "b": return int(v != 0)
    v &= (1 << bits) - 1
    return v - (1 << bits) if signed and v >> (bits - 1) else v


def result(v, t):
    """What an operator gives in the type `t`, which may not be too small for it if it has a sign."""
    if TYPE[t][1] and v != converted(v, t): raise Undefined
    return converted(v, t)


def promoted(t):
    return "i" if TYPE[t][0] < 32 else t


def common(a, b):
    """The type of `a + b`."""
    both = promoted(a), promoted(b)
    return next(t for t in ("ul", "l", "u", "i") if t in both)


def number(r):
    k = r.random()
    if k < .45: return r.choice([0, 1, 2, 3, 4, 7, 8, 15, 16, 31, 32])
    if k < .8: return r.choice([127, 128, 255, 256, 32767, 32768, 65535, 65536, 2147483647, -1, -2, -128, -129, -32768, -32769, -8])
    return r.randrange(-300, 300)


# An expression is a tuple: what it is, its parts, and its type at the end.
def expression(r, deep, variables):
    if deep == 0 or r.random() < .15:
        if r.random() < .68:
            v = r.choice(variables)
            return "variable", v, v[:-1]
        t = r.choice(["i", "i", "i", "u", "l", "ul"])
        return "number", converted(number(r), t), t
    part = lambda: expression(r, deep - 1, variables)
    k = r.random()
    if k < .12: return "cast", part(), r.choice(list(TYPE))
    if k < .2:
        a = part()
        return r.choice("-~"), a, promoted(a[-1])
    if k < .23: return "!", part(), "i"
    if k < .28:
        c, a, b = part(), part(), part()
        return "?", c, a, b, common(a[-1], b[-1])
    a = part()
    if k < .5: return r.choice(["==", "!=", "<", "<=", ">", ">="]), a, part() if r.random() < .6 else a, "i"
    op = r.choice(["+", "-", "*", "/", "%", "&", "|", "^", "<<", ">>", "&", "+", "-"])
    if op in ("<<", ">>"):
        t = promoted(a[-1])
        return op, a, ("number", r.randrange(TYPE[t][0]), "i") if r.random() < .85 else part(), t
    k = r.random()
    b = part() if k < .55 else ("number", converted(number(r), "i"), "i") if k < .88 else a
    return op, a, b, common(a[-1], b[-1])


def written(e):
    kind, t = e[0], e[-1]
    if kind == "variable": return e[1]
    if kind == "number":
        if e[1] == -(1 << (TYPE[t][0] - 1)) and TYPE[t][1]: return f"({e[1] + 1}{ENDING[t]} - 1)"
        return f"({e[1]}{ENDING[t]})"
    if kind == "cast": return f"(({name(t)})({written(e[1])}))"
    if len(e) == 3: return f"({kind}({written(e[1])}))"
    if kind == "?": return f"({written(e[1])} ? {written(e[2])} : {written(e[3])})"
    return f"({written(e[1])} {kind} {written(e[2])})"


def worth(e, given):
    """What the expression gives with these values of the variables."""
    kind, t = e[0], e[-1]
    if kind == "variable": return given[e[1]]
    if kind == "number": return e[1]
    if kind == "cast": return converted(worth(e[1], given), t)
    if kind == "-" and len(e) == 3: return result(-converted(worth(e[1], given), t), t)
    if kind == "~": return converted(~worth(e[1], given), t)
    if kind == "!": return int(not worth(e[1], given))
    if kind == "?": return converted(worth(e[2] if worth(e[1], given) else e[3], given), t)
    if kind in ("<<", ">>"):
        a, b = converted(worth(e[1], given), t), worth(e[2], given)
        if not 0 <= b < TYPE[t][0]: raise Undefined
        return a >> b if kind == ">>" else converted(a << b, t)     # GCC says what shifting a negative number gives
    both = common(e[1][-1], e[2][-1])
    a, b = converted(worth(e[1], given), both), converted(worth(e[2], given), both)
    if kind in ("/", "%"):
        if b == 0: raise Undefined
        times = result(abs(a) // abs(b) * (1 if (a < 0) == (b < 0) else -1), t)
        return times if kind == "/" else a - times * b
    pick = {"==": a == b, "!=": a != b, "<": a < b, "<=": a <= b, ">": a > b, ">=": a >= b}
    if kind in pick: return int(pick[kind])
    return result({"+": a + b, "-": a - b, "*": a * b, "&": a & b, "|": a | b, "^": a ^ b}[kind], t)


def value(r, t):
    bits, signed, _ = TYPE[t]
    low, high = (-(1 << (bits - 1)), (1 << (bits - 1)) - 1) if signed else (0, (1 << bits) - 1)
    k = r.random()
    v = r.choice([low, low + 1, high, high - 1]) if k < .3 else r.choice([0, 1, 2, 3, -1, -2, 5, 8, 127, 128, 255, 256, -128, 31, 32]) if k < .8 else r.randrange(low, high + 1)
    return max(low, min(high, v))


def program(seed):
    r = random.Random(seed)
    out, calls = ["#include <stdio.h>"], []
    every = [t + n for t in TYPE for n in "12"]
    for f in range(200):
        a, b = r.sample(every, 2)
        e = expression(r, r.choice([2, 3, 3, 4]), [a, b])
        out.append(f"static int f{f}({name(a[:-1])} {a}, {name(b[:-1])} {b}) {{ if ({written(e)}) return 1; return 0; }}")
        for _ in range(16):
            given = {v: value(r, v[:-1]) for v in (a, b)}
            try: wanted = int(worth(e, given) != 0)
            except Undefined: continue
            first, second = (f"({name(v[:-1])}){given[v]}ull" if given[v] >= 0 else f"({name(v[:-1])})({given[v] + 1}ll - 1)" for v in (a, b))
            calls.append(f'    if (f{f}({first}, {second}) != {wanted}) printf("f{f}({given[a]}, {given[b]}) isn\'t {wanted}\\n");')
    return "\n".join(out + ["int main(void) {"] + calls + ["}", ""])


def run(folder, seed):
    path = os.path.join(folder, f"c{seed}")
    with open(path + ".c", "w") as f: f.write(program(seed))
    p = subprocess.run([NPKCEE, "-O0", "-w", path + ".c", "-o", path], capture_output=True, text=True)
    if p.returncode: return seed, "refused: " + p.stderr[:500]
    p = subprocess.run([path], capture_output=True, text=True, timeout=60)
    os.remove(path)
    return seed, p.stdout[:500] or ("" if p.returncode == 0 else f"ends with {p.returncode}")


def main():
    a = argparse.ArgumentParser()
    a.add_argument("count", nargs="?", type=int, default=100)
    a.add_argument("first", nargs="?", type=int, default=1)
    a.add_argument("-j", type=int, default=os.cpu_count())
    a = a.parse_args()
    wrong = 0
    folder = tempfile.mkdtemp(prefix="npkcee-conditions-")
    with concurrent.futures.ThreadPoolExecutor(a.j) as pool:
        gone = zip(ASKED, pool.map(lambda c: (is_gone("gcc", c), is_gone(NPKCEE, c)), ASKED))
        for condition, (theirs, ours) in gone:
            if theirs and not ours and condition not in LEFT:
                wrong += 1
                print(f"if ({condition}): GCC drops the call, and npkcee doesn't")
        for seed, said in pool.map(lambda seed: run(folder, seed), range(a.first, a.first + a.count)):
            if said:
                wrong += 1
                print(f"seed {seed}: {said.strip()}")
    shutil.rmtree(folder)
    print(f"{len(ASKED)} conditions that GCC settles, and {a.count} programs with 200 random ones: {wrong} are wrong")
    sys.exit(wrong > 0)


main()
