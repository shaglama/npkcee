#!/usr/bin/env python3
"""Random structs whose numbers have their highest byte first, scalar_storage_order("big-endian"), against GCC.

    tests/storage.py [HOW MANY] [SEED]

Members of every type, arrays, bit-fields, `packed` and other structs inside: which bytes there are after a first value, before the
program starts and later, after an assignment and after a += or ++, and what's read back. Clang doesn't have the attribute.
GCC can't compile some of these programs itself ("internal compiler error"), and it says how many those are.
"""
import os, random, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WHOLE = {"char": 8, "signed char": 8, "unsigned char": 8, "short": 16, "unsigned short": 16, "int": 32, "unsigned": 32, "long": 64, "unsigned long long": 64, "_Bool": 1, "enum few": 32, "__int128": 128, "_BitInt(23)": 23,
         "unsigned _BitInt(50)": 50}
FLOATS = ["float", "double", "__float128", "_Decimal32", "_Decimal64", "_Decimal128"]
OTHERS = ["_Complex float", "_Complex double", "_Complex int", "void *", "struct plain", "struct turned"]
OPS = ["+=", "-=", "*=", "|=", "^=", "&=", "<<=", ">>="]
START = """#include <stdio.h>
#include <string.h>
#define BIG __attribute__((scalar_storage_order("big-endian")))
enum few { ONE, TWO = 70000 };
struct plain { int a; short b[2]; };
struct BIG turned { int a; short b[2]; unsigned c : 7, d : 12; };
static void say(const char *n, const void *p, int size) { const unsigned char *c = p; printf("%s ", n); for (int i = 0; i < size; i++) printf("%02x", c[i]); puts(""); }
static void whole(const char *n, __int128 v) { printf("%s %llx %llx\\n", n, (unsigned long long)(v >> 64), (unsigned long long)v); }
static void part(const char *n, double v) { printf("%s %a\\n", n, v); }
"""


def value(r, t, early=False):
    # Before the program starts GCC puts a pointer that's a number there the other way round, and reads it as it is.
    if t == "void *": return "0" if early else f"(void *){r.randrange(1 << 40)}"
    if t == "struct plain": return f"{{ {r.randrange(1 << 31)}, {{ {r.randrange(1 << 15)}, {r.randrange(1 << 15)} }} }}"
    if t == "struct turned": return f"{{ {r.randrange(1 << 31)}, {{ {r.randrange(1 << 15)}, {r.randrange(1 << 15)} }}, {r.randrange(1 << 7)}, {r.randrange(1 << 12)} }}"
    if t.startswith("_Complex"): return f"{r.randrange(1000)} + {r.randrange(1000)}i"
    if t in FLOATS: return f"{r.randrange(-9999, 9999)}.{r.choice([0, 5, 25, 125])}{'DF' if t.endswith('32') else 'DD' if t.startswith('_D') else ''}"
    if t == "_Bool": return str(r.randrange(2))
    if t == "enum few": return r.choice(["ONE", "TWO"])
    n = r.choice([WHOLE[t] - 1, 8, 16, 32, 40])
    return f"{r.choice(['', '', '-'])}{r.randrange(1 << min(n, WHOLE[t] - 1, 62))}{'L' if WHOLE[t] > 32 else ''}"


def show(name, t, path):
    if t in ("void *", "struct plain", "struct turned"): return f"say({name}, &{path}, sizeof {path});" if t != "struct plain" else f"whole({name}, {path}.a + {path}.b[1]);"
    if t.startswith("_Complex"): return f"part({name}, __real__ {path}); part({name}, __imag__ {path});"
    return f"part({name}, {path});" if t in FLOATS else f"whole({name}, {path});"


def program(r):
    members = []                # name, type, width, how many
    for k in range(r.randint(1, 9)):
        x = r.random()
        if x < 0.45:
            t = r.choice([t for t in WHOLE if t != "char"])
            members.append((f"m{k}", t, r.randint(1, WHOLE[t]), 0))
        else: members.append((f"m{k}", r.choice(list(WHOLE) + FLOATS + OTHERS), 0, r.choice([0, 0, 0, 1, 2, 3])))
    union = r.random() < 0.1
    tight = r.choice(["", "", "", "__attribute__((packed)) "])
    how = r.choice(["attribute", "attribute", "attribute", "pragma", "typedef"])
    if any(n for *_, n in members) and how == "typedef": how = "pragma"             # GCC leaves out the arrays there
    lines = [f"{t} {n}{f' : {w}' if w else f'[{many}]' if many else ''};" for n, t, w, many in members]
    kind = "union" if union else "struct"
    out = [START]
    if how == "pragma": out.append("#pragma scalar_storage_order big-endian")
    out.append(f"{kind} {tight}{'BIG ' if how == 'attribute' else ''}S {{ {' '.join(lines)} }};")
    if how == "pragma": out.append("#pragma scalar_storage_order default")
    out.append(f"typedef {kind} S T{' BIG' if how == 'typedef' else ''};")
    first = [value(r, t, True) if not many else "{ " + ", ".join(value(r, t, True) for _ in range(many)) + " }" for n, t, w, many in members]
    first = "{ " + ", ".join(first[:1] if union else first) + " }"
    out += [f"T before = {first};", f"static const T fixed = {first};", "volatile int zero, one = 1;"]
    out.append("static __attribute__((noinline)) T through(T x) { return x; }")
    body = ["say(\"before\", &before, sizeof before);", f"T x; memset(&x, 0, sizeof x); x = (T){first}; T y = through(x);"]
    paths = [(n + (f"[{i}]" if many else ""), t, w) for n, t, w, many in members for i in range(many or 1)]
    if union: paths = paths[:1]
    for p, t, w in paths: body += [show(f'"{p}"', t, f"{v}.{p}") for v in ("fixed", "x", "y")]
    body += ["memset(&x, 0, sizeof x); memset(&y, 255, sizeof y);"]
    for p, t, w in paths:
        if t.startswith("struct"): body += [f"x.{p} = ({t}){value(r, t)}; y.{p} = x.{p}; x.{p}.a++; x.{p}.b[one] -= 3;"]
        else: body += [f"x.{p} = {value(r, t)}; y.{p} = x.{p};"]
        if t in WHOLE and t != "enum few" and t != "_Bool":
            body.append(f"whole(\"{p}\", x.{p} {r.choice(OPS)} {r.randrange(1, 7)}); whole(\"{p}\", {r.choice(['x.%s++', '--x.%s', 'x.%s--']) % p});")
        if t in FLOATS or t.startswith("_Complex f"): body.append(f"x.{p} {r.choice(['+=', '-=', '*='])} 2;")
        body.append(f"say(\"{p}\", &x, sizeof x); say(\"{p}\", &y, sizeof y);")
        body += [show(f'"{p}"', t, f"x.{p}")]
    # What isn't used is no one's business, and isn't the same with GCC at every -O.
    text = "\n".join(out) + "\nint main(void) {\n" + "\n".join(body) + "\nreturn 0; }\n"
    return text


def one(seed):
    text = program(random.Random(seed))
    with tempfile.TemporaryDirectory() as tmp:
        f = f"{tmp}/{seed}"
        open(f + ".c", "w").write(text)
        said = []
        for i, way in enumerate((["gcc"], ["gcc", "-O1"], [ROOT + "/build/npkcee"], [ROOT + "/build/npkcee", "-O2"])):
            p = subprocess.run([*way, "-w", "-std=gnu23", "-fwrapv", "-ftrivial-auto-var-init=zero", f + ".c", "-o", f"{f}.{i}"], capture_output=True, text=True)
            if p.returncode:
                if i < 2: said.append("GCC can't"); continue
                return seed, f"{' '.join(way[1:])} doesn't take it: {p.stderr[:600]}", text
            said.append(subprocess.run([f"{f}.{i}"], capture_output=True, text=True).stdout)
            # What GCC reads can be whatever was on the stack.
            if i < 2 and subprocess.run([f"{f}.{i}"], capture_output=True, text=True).stdout != said[-1]: return seed, "", text
    if "GCC can't" in said[:2] and said[0] == said[1] or said[0] != said[1] and "GCC can't" not in said[:2]: return seed, "", text
    want = said[1] if said[0] == "GCC can't" else said[0]
    for k in (2, 3):
        if said[k] != want:
            first = [f"{a}   and GCC {b}" for a, b in zip(said[k].split("\n"), want.split("\n")) if a != b]
            return seed, "npkcee" + (" -O2" if k == 3 else "") + ": " + "\n    ".join(first[:4]), text
    return seed, None, text


count, start = int((sys.argv + ["200"])[1]), int((sys.argv + ["", "1"])[2]) if len(sys.argv) > 2 else 1
with ThreadPoolExecutor(os.cpu_count()) as pool: results = list(pool.map(one, range(start, start + count)))
wrong = [(seed, why, text) for seed, why, text in results if why]
for seed, why, text in wrong[:8]: print(f"program {seed}: {why}")
if wrong and os.environ.get("KEEP"): open(os.environ["KEEP"], "w").write(wrong[0][2])
print(f"{count} programs with structs whose highest bytes come first: {len(wrong)} wrong, and {sum(why == '' for _, why, _ in results)} that GCC can't do, or not the same way twice")
sys.exit(wrong != [])
