#!/usr/bin/env python3
"""Lengths and constants that have declarations in them, in all places where C has one.

    tests/declaring.py [COUNT] [SEED] [--with COMPILER]

COUNT random programs. Each writes a small number as the size of something that's declared inside an expression, such as `sizeof(({ char a[3]; a; }))`,
whose own lengths are written that way too, up to four deep: what belongs to the inner declaration mustn't get into the outer one. The program
adds them up, and the right sum is known beforehand.
"""
import os, random, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

NPKCEE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "build", "npkcee")


class Writer:
    def __init__(self, seed): self.r, self.names = random.Random(seed), 0

    def name(self, start):
        self.names += 1
        return f"{start}{self.names}"

    def number(self, n, depth):
        """An expression that's the constant `n`, from 1 to 40."""
        r, k = self.r, lambda m: self.number(m, depth - 1)
        if depth <= 0 or r.random() < .15: return str(n)
        a, b, x, t, m = self.name("v"), self.name("w"), self.name("x"), self.name("t"), r.randint(1, 9)
        way = r.randrange(20)
        if way == 0: return f"(int)sizeof(({{ char {a}[{k(n)}]; struct {{ char c[{k(n)}]; }} {b}; (void){a}; {b}; }}))"
        if way == 1: return f"(int)sizeof(({{ struct {t} {{ char c[{k(n)}]; }} *{a}[{k(m)}]; *{a}[{k(m)} - {k(m)}]; }}))"
        if way == 2: return f"(int)sizeof(char[{k(n)}])"
        if way == 3: return f"(int)sizeof(({{ enum {{ {a} = {k(m)}, {b} }}; char (*{x})[{b} - {a}][{k(n)}] = 0; &(*{x})[0]; }})[0])"
        if way == 4: return f"(int)sizeof(({{ typedef char {t}[{k(n)}]; {t} *({x}[{k(m)}]); {x}[0]; }})[0])"
        if way == 5: return f"_Generic(({{ int *{a}[{k(m)}]; {a}[0]; }}), int *: {k(n)}, default: 99)"
        if way == 6: return f"((int)__alignof__(({{ struct {{ char c; }} __attribute__((aligned({k(8)}))) {a}; {a}; }})) + {k(n)} - 8)"
        if way == 7: return f"(int)__builtin_offsetof(struct {{ char a[{k(n)}]; char b[{k(m)}]; }}, b)"
        if way == 8: return f"(int)sizeof(({{ union {{ char a[{k(n)}]; struct {{ char q[{k(1)}]; }} s; }} {a}; {a}; }}))"
        if way == 9: return f"(int)sizeof((struct {{ char a[{k(n)}]; }}){{ {{ [{k(1)} - 1] = ({{ int {b}[] = {{ 1, [{k(m)}] = 2 }}; (int)sizeof {b}; }}) }} }})"
        if way == 10: return f"(int)sizeof(({{ int ({x})(int *, char [{k(m)}]); char (*(*{a})(int ({x})(void), ...))[{k(n)}] = 0; {a}(0); }})[0])"
        if way == 11: return f"(int)sizeof((char [{k(n)}]){{ 0 }})"
        if way == 12: return f"(__builtin_types_compatible_p(__typeof__(({{ long *{a}[{k(m)}][2]; {a}[0]; }})), long **) ? {k(n)} : 98)"
        if way == 13: return f"(int)sizeof(({{ struct {{ int a : {k(m)}; char b[{k(n)}]; }} *{a} = 0; &{a}->b; }})[0])"
        if way == 14: return f"(int)sizeof(({{ char *{a} = \"aa\" \"b\"; char {b}[] = \"{'c' * (n - 1)}\"; (void){a}; &{b}; }})[0])"
        if way == 15: return f"__builtin_choose_expr({k(m)} == {m}, {k(n)}, (({{ char *{a}[{k(m)}]; {a}[0]; }})))"
        if way == 16: return f"(int)sizeof(({{ char {a}[{k(m)}]; __typeof__({a}[0]) (*{b})[{k(n)}] = 0; for (int i = 0, *j = &i; i < 1; i++) {{ int {x}[{k(m)}]; (void){x}; (void)j; }} {b}; }})[0])"
        if way == 17: return (f"(int)sizeof(({{ __label__ l; switch ({k(m)}) {{ case {k(1)}: case {k(1)} + 70: {{ char *{a}[{k(m)}]; (void){a}; break; }} default: goto l; }} l:; "
                              f"char (*{b})[{k(n)}] = 0; {b}; }})[0])")
        if way == 18: return f"(int)sizeof(({{ _Static_assert({k(m)} == {m}, \"no\"); struct {{ _Static_assert({k(m)} == {m}, \"n\"); char a[{k(n)}]; }} {a}; {a}; }}))"
        return f"({k(m)} + {k(n)} - {m})"

    def program(self):
        """A program, and the number that it prints."""
        r, total, lines = self.r, 0, []
        for i in range(8):
            n, m = r.randint(1, 40), r.randint(1, 5)
            e, other = self.number(n, r.randint(1, 4)), self.number(m, 2)
            lines.append(r.choice([
                f"{{ char a[{e}]; s = s * 7 + (int)sizeof a; }}",
                f"{{ static int a[{n + 3}] = {{ [{e}] = 5, 6 }}; s = s * 7 + a[{n}] - 5 + {n}; }}",
                f"{{ struct {{ int *a; char b[{e}]; int *c[{other}]; }} v; s = s * 7 + (int)sizeof v.b; }}",
                f"switch ({n}) {{ case {e}: s = s * 7 + {n}; break; default: s++; }}",
                f"{{ enum {{ A{i} = {e}, B{i} }}; s = s * 7 + B{i} - 1; }}",
                f"{{ int *a[{other}][{e}], b = 1; s = s * 7 + (int)(sizeof a[0] / sizeof a[0][0]) * b; }}",
                f"{{ int (*a)[{other} + q][{e}] = 0; s = s * 7 + (int)(sizeof a[0][0] / sizeof(int)); }}",
                f"{{ int a = {e}, *b = &a; s = s * 7 + *b; }}",
                f"s = s * 7 + (int)sizeof(char (*(*)[{other}])[{e}]) * 0 + {e};"]))
            total = total * 7 + n
        text = "#include <stdio.h>\nint f(int q) {\n    unsigned s = 0;\n    " + "\n    ".join(lines) + "\n    return (int)s;\n}\nint main(void) { printf(\"%d\\n\", f(0)); return 0; }\n"
        return text, (total + 2 ** 31) % 2 ** 32 - 2 ** 31


def main():
    compiler = sys.argv[sys.argv.index("--with") + 1] if "--with" in sys.argv else NPKCEE
    numbers = [int(a) for a in sys.argv[1:] if a.isdigit()]
    count, seed = (numbers + [200, 1][len(numbers):])[:2]
    wrong = 0
    with tempfile.TemporaryDirectory(prefix="npkcee-declaring-") as folder, ThreadPoolExecutor(os.cpu_count()) as pool:
        def one(k):
            text, wanted = Writer(f"{seed} {k}").program()
            exe = f"{folder}/{k}"
            p = subprocess.run([compiler, "-w", "-std=gnu17", "-O1" if k % 4 == 0 else "-O0", "-x", "c", "-", "-o", exe], input=text, capture_output=True, text=True)
            if p.returncode: return text, f"is refused: {p.stderr[:600]}"
            q = subprocess.run([exe], capture_output=True, text=True)
            os.remove(exe)
            return text, None if q.stdout == f"{wanted}\n" and not q.returncode else f"prints {q.stdout!r} and not {wanted}"
        for k, (text, what) in enumerate(pool.map(one, range(count))):
            if what:
                wrong += 1
                if wrong <= 5: print(f"program {k} of seed {seed} {what}\n{text}")
    print(f"{count} programs with lengths that have declarations in them, {wrong} wrong")
    sys.exit(wrong > 0)


main()
