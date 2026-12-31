#!/usr/bin/env python3
"""Random large tables, against GCC and Clang.

    tests/tables.py [COUNT [SEED]]

Each program has six arrays of some hundred elements with their values in order, backwards, in a random
order, with ranges, or with some of them given twice, so what npkcee does to be fast with these (it
sorts, looks near the end first, and makes one text of a row of bytes) has to give the same bytes. The
elements are numbers, pointers into other variables, strings, structs with bit-fields, and unions. Each
array is there twice, for the whole program and on the stack.
"""
import concurrent.futures, os, random, shutil, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NPKCEE = ROOT + "/build/npkcee"

START = """#include <stdio.h>
#include <string.h>
int base[100];
union u { char c; short s[3]; int i; double d; char t[6]; };
struct b { unsigned a : 3; int b : 11; unsigned long long c : 40; signed char d; };
struct n { char name[7]; short v; char *text; int *to; };
static void bytes(const char *name, const void *p, unsigned long n) {
    const unsigned char *c = p;
    unsigned long h = 5381;
    for (unsigned long i = 0; i < n; i++) h = h * 33 + c[i];
    printf("%s %lu %lx\\n", name, n, h);
    for (unsigned long i = 0; i < n && i < 48; i++) printf("%02x", c[i]);
    printf("\\n");
}
"""


def program(seed):
    r = random.Random(seed)

    def byte():
        k = r.random()
        if k < .6: return str(r.randint(0, 127))
        if k < .75: return hex(r.randint(0, 127))
        if k < .85: return r.choice(["'a'", "'\\n'", "'\\0'", "'\\''", "'\\\\'", "'\"'", "'\\177'"])
        if k < .9: return str(-r.randint(1, 128))
        if k < .95: return f"{r.randint(1, 9)} + {r.randint(1, 9)}"
        return r.choice(["0", "0", "1u", "2L", "(char) 200", "sizeof(int)", "3.7", "1 ? 5 : 6"])

    def plain():
        return str(r.randint(0, 255))

    def text():
        return '"' + "".join(r.choice("abcxyz019 %{}") for _ in range(r.randint(0, 6))) + '"'

    def value(kind):
        if kind == "byte": return byte()
        if kind == "plain": return plain()
        if kind == "int": return str(r.randint(-2 ** 31 + 1, 2 ** 31 - 1))
        if kind == "double": return r.choice(["0", "-0.0", "1e300", "0x1p-1074", "1.5f", str(r.random()), "3"])
        if kind == "text": return r.choice([text(), text() + f" + {0}", "0", "(char *) base + 3"])
        if kind == "row": return r.choice([text(), "{" + text() + "}", "{" + ", ".join(byte() for _ in range(r.randint(1, 6))) + "}",
                                           "{" + ", ".join(plain() for _ in range(20)) + "}"])
        if kind == "union":
            return r.choice([f"{{{r.randint(0, 99)}}}", f"{{.s = {{1, {r.randint(0, 99)}}}}}", f"{{.i = {r.randint(0, 10 ** 9)}}}",
                             "{.d = 2.5}", "{.s[1] = 7}", "{.t = \"ab\"}", "{.t[4] = 'x'}"])
        if kind == "bits":
            return r.choice([f"{{{r.randint(0, 7)}, {r.randint(-1024, 1023)}, {r.randint(0, 2 ** 40 - 1)}, {r.randint(-128, 127)}}}",
                             f"{{.c = {r.randint(0, 2 ** 40 - 1)}}}", f"{{.d = 5, .a = {r.randint(0, 7)}}}", f"{{.b = -{r.randint(1, 9)}, .b = 3}}"])
        return r.choice([f"{{{text()}, {r.randint(0, 99)}, {text()}, &base[{r.randint(0, 99)}]}}", f"{{.to = base + {r.randint(0, 99)}}}",
                         f"{{.name = {text()}, .name[1] = 'Q'}}", f"{{.v = 4, .text = {text()}}}"])

    def part(kind, i, n):
        """A value for only a part of element I, which has or gets others too."""
        if kind == "row": return f"[{i}][{r.randint(0, 19)}] = {byte()}"
        if kind == "union": return f"[{i}].s[{r.randint(0, 2)}] = {r.randint(0, 99)}"
        if kind == "bits": return r.choice([f"[{i}].a = {r.randint(0, 7)}", f"[{i}].b = {r.randint(-9, 9)}", f"[{i}].c = {r.randint(0, 9 ** 9)}"])
        if kind == "names": return r.choice([f"[{i}].v = 8", f"[{i}].name[{r.randint(0, 6)}] = 'z'", f"[{i}].to = 0", f"[{i}].text = {text()}"])
        return f"[{i}] = {value(kind)}"

    kinds = {"byte": "{} char {}", "plain": "unsigned char {}", "int": "{} int {}", "double": "double {}", "text": "char *{}",
             "row": "{} char {}[20]", "union": "union u {}", "bits": "struct b {}", "names": "struct n {}"}
    whole, inside, shown = [], [], []
    for a in range(6):
        kind = r.choice(list(kinds))
        n = r.choice([20, 70, 150, 400, 700])
        way = r.choice(["order", "back", "random", "ranges", "twice", "parts", "gaps"])
        if way == "order": items = [value(kind) for _ in range(n)]
        elif way == "back": items = [f"[{i}] = {value(kind)}" for i in reversed(range(n))]
        elif way == "gaps":
            items = [(f"[{i}] = " if i % 50 == 0 or r.random() < .1 else "") + value(kind) for i in range(n)]
        else:
            order = list(range(n))
            r.shuffle(order)
            items = [f"[{i}] = {value(kind)}" for i in order]
            if way == "ranges":
                for _ in range(n // 8):
                    lo = r.randrange(n)
                    items.insert(r.randrange(len(items)), f"[{lo} ... {min(n - 1, lo + r.randint(0, 90))}] = {value(kind)}")
            if way == "twice":
                items += [f"[{r.randrange(n)}] = {value(kind)}" for _ in range(n // 2)]
                if kind in ("byte", "plain"):                       # and rows that go over what's there
                    items += [f"[{r.randrange(n // 2)}] = " + ", ".join(plain() for _ in range(n // 3))]
            if way == "parts":
                items = [part(kind, r.randrange(n), n) if r.random() < .6 else i for i in items] + [part(kind, r.randrange(n), n) for _ in range(n // 3)]
        sign = r.choice(["", "signed", "unsigned"])
        type = kinds[kind]
        size = r.choice([f"[{n}]", f"[{n + r.randint(0, 40)}]", "[]"])
        named = lambda name: type.format(*([sign] if type.count("{}") == 2 else []), name + size)
        body = " = {" + ", ".join(items) + "};"
        whole.append(named(f"g{a}") + body)
        inside.append("    " + named(f"l{a}") + body)
        for v in f"g{a}", f"l{a}":
            if kind in ("text", "names"):
                p = f"{v}[i].text" if kind == "names" else f"{v}[i]"
                more = f'printf("%.7s %d %ld ", {v}[i].name, {v}[i].v, {v}[i].to ? (long) ({v}[i].to - base) : -1L); ' if kind == "names" else ""
                shown.append(f'    for (unsigned i = 0; i < sizeof {v} / sizeof *{v}; i++) {{ {more}puts(!{p} ? "none" : {p} == (char *) base + 3 ? "base" : {p}); }}')
            elif kind in ("bits", "union") and v[0] == "l":        # what's in the padding of a variable on the stack is nobody's promise
                member = "s[1]" if kind == "union" else None
                shown.append(f'    for (unsigned i = 0; i < sizeof {v} / sizeof *{v}; i++) ' +
                             (f'printf("%d ", {v}[i].c);' if member else f'printf("%d %d %llu %d ", {v}[i].a, {v}[i].b, (unsigned long long) {v}[i].c, {v}[i].d);') + ' puts("");')
            else:
                shown.append(f'    bytes("{v}", {v}, sizeof {v});')
    return START + "\n".join(whole) + "\nint main(void) {\n" + "\n".join(inside) + "\n" + "\n".join(shown) + "\n    return 0;\n}\n"


def one(seed, room):
    path = f"{room}/{seed}"
    open(path + ".c", "w").write(program(seed))
    said = {}
    for name, command in (("npkcee", [NPKCEE, "-O0"]), ("npkcee -O2", [NPKCEE, "-O2"]), ("gcc", ["gcc", "-O0"]), ("clang", ["clang-20", "-O0"])):
        if name == "clang" and said["npkcee"] == said["gcc"] == said["npkcee -O2"]: break
        made = subprocess.run(command + ["-w", path + ".c", "-o", path], capture_output=True, text=True, timeout=120)
        said[name] = made.stderr[:300] if made.returncode else subprocess.run([path], capture_output=True, timeout=60).stdout
    for end in "", ".c":
        if os.path.exists(path + end) and (end == "" or "clang" not in said): os.remove(path + end)
    if "clang" not in said: return seed, None
    if said["gcc"] != said["clang"]: return seed, "they differ" if said["npkcee"] in (said["gcc"], said["clang"]) else "all differ"
    return seed, "npkcee differs"


def main():
    count = int(sys.argv[1]) if len(sys.argv) > 1 else 100
    first = int(sys.argv[2]) if len(sys.argv) > 2 else 1
    room = tempfile.mkdtemp(prefix="npkcee-tables-")
    with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
        got = list(pool.map(lambda s: one(s, room), range(first, first + count)))
    wrong = [s for s, w in got if w in ("npkcee differs", "all differ")]
    between = sum(w == "they differ" for _, w in got)
    print(f"{count} programs with large tables: {len(wrong)} are wrong, in {between} GCC and Clang differ")
    if wrong:
        print(f"wrong: {wrong[:10]}, in {room}")
        return 1
    shutil.rmtree(room)
    return 0


sys.exit(main())
