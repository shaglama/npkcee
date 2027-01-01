#!/usr/bin/env python3
"""npkcee's headers for AVX-512 against Clang's or GCC's: does everything in them give the same?

    tests/avx512.py [ROUNDS] [SEED] [--other gcc] [--some N] [--only REGEX] [--keep DIR]

As with tests/avx.py, what's tried is read from npkcee's own headers: each function and each macro, with random bits, masks and constants. --some N
takes one in N of them. It needs a processor that has it. Few have all of it, so of every function the instructions are compared too, or only
those with --code.
"""
import functools, glob, os, random, re, struct, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from sse import NUMBERS, ROOT, WIDTH, bits

HEADERS = "avx512fintrin avx512bwintrin avx512dqintrin avx512cdintrin avx512moreintrin avx512fp16intrin laterintrin".split()
LATER = "avx512vbmi avx512vbmi2 avx512vnni avx512ifma avx512bitalg avx512vpopcntdq avx512bf16 avx512vp2intersect avx512fp16 gfni vaes vpclmulqdq sha avxvnni avxifma avxvnniint8 avxvnniint16 avxneconvert".split()
SETS = "avx512f avx512bw avx512dq avx512cd avx512vl".split()
BLOCKS = 128            # of 16 bytes
APART = 160             # functions in one file
NOT_THESE = re.compile("undefined|stream_load")


def size_of(t):
    m = re.fullmatch(r"__m(\d+)\w*", t)
    return int(m[1]) // 8 if m else 0


class Function:
    """A name, what it gives, what it takes, and for a macro which numbers its constants can be."""
    def __init__(self, name, ret, args, constants=()): self.name, self.ret, self.args, self.constants = name, ret, args, constants


def constants_for(name, params, body):
    r = {}
    for p in params:
        if p == "__s": r[p] = range(3)
        elif "getmant" in name and p == "__m": r[p] = range(4)
        elif "gather" in name or "scatter" in name: r[p] = (1, 2, 4, 8)
        elif p == "__n" and re.search(r"%R\[n\]|%R[23]|__NPKCEE_X", body): r[p] = (4, 8, 9, 10, 11)
        elif p == "__n" and re.search(r"%r\[n\]|%r[23]", body): r[p] = (4, 8)
        elif "cvtps_ph" in name or "cvt_roundps_ph" in name: r[p] = range(8)
        elif "_cmp_" in name: r[p] = range(8) if "epi" in name or "epu" in name else range(32)
        elif "_comi_" in name: r[p] = range(32) if p == "__m" else (4, 8)
        elif m := re.search(r"(extract|insert)[fi](\d+)x(\d+)", name): r[p] = range(int(re.search(r"_mm(\d*)", name)[1]) // (int(m[2]) * int(m[3])))
        elif "range" in name: r[p] = range(16)
        elif "sha1rnds4" in name: r[p] = range(4)
        elif "clmul" in name: r[p] = (0, 1, 16, 17)
        elif m := re.search(r"alignr_epi(\d+)", name): r[p] = range(int(re.search(r"_mm(\d*)", name)[1] or 128) // int(m[1])) if m[1] != "8" else range(0, 40, 3)
        elif re.search(r"_s[lr][la]i_", name): r[p] = (0, 1, 7, 8, 15, 16, 31, 32, 63, 64, 100, 255)
        elif "bslli" in name or "bsrli" in name: r[p] = (0, 1, 5, 15, 16, 200)
        else: r[p] = range(256)
    return r


def found(headers=HEADERS):
    macros = {}
    for h in headers:
        text = open(f"{ROOT}/include/npkcee/{h}.h").read().replace("\\\n", "")
        for ret, name, args in re.findall(r"^__NPKCEE_\w+ (.*?) ?\b(_\w+)\((.*?)\) \{", text, re.M):
            if NOT_THESE.search(name): continue
            yield Function(name, ret.strip(), [] if args == "void" else [re.sub(r"__\w+$", "", a.strip()).strip() for a in args.split(",")])
        for name, params, body in re.findall(r"^#define (_mm\w+)\(([^)]*)\) (.*)$", text, re.M):
            params = params.split(", ")
            if m := re.match(r"(_mm\w+)\((.*)\)$", body):               # by way of another
                other = macros[m[1]]
                given = re.findall(r"\((__\w+)\)|(_MM\w+)", m[2])
                args = {p: other.args[i] for i, (p, how) in enumerate(given) if p and i < len(other.args)}
                f = Function(name, other.ret, [args[p] for p in params if p in args], [other.constants[-1]] if params[-1] == "__n" else [])
            elif m := re.search(r"\(int\)(_mm\w+)", body):
                other = macros[m[1]]
                f = Function(name, "int", other.args, other.constants)
            else:
                ret = re.search(r"__NPKCEE_\w+\((__m\w+)", body) or re.search(r"\(\{ (.*?) __r(?:;| =)", body)
                types = dict((p, t) for t, p in re.findall(r"\(((?:unsigned |long )*[\w]+)\)\((__\w+)\)", body) if p in params)
                if "SCATTER" in body or "GATHER" in body: types["__p"] = "void *" if "SCATTER" in body else "const void *"
                f = Function(name, "void" if "SCATTER" in body else ret[1], [types[p] for p in params if p in types],
                             list(constants_for(name, [p for p in params if p not in types], body).values()))
                f.args = [types[p] for p in params if p in types]
            macros[name] = f
            yield f


def program(functions, r, rounds):
    out = ["#include <immintrin.h>", "#include <stdio.h>", "#include <string.h>", f'#define ON __attribute__((noinline, target("{",".join(SETS)}")))',
           "_Alignas(64) unsigned char data[] = {", *(",".join(map(str, bits(r))) + "," for _ in range(BLOCKS)), "};",
           "_Alignas(64) int places[] = {", ",".join(f"{r.randrange(24)}" for k in range(256)), "};", "_Alignas(64) long long far[] = {", ",".join(str(r.randrange(24)) for k in range(128)), "};",
           "static _Alignas(64) unsigned char to[320];",
           "static __attribute__((noinline)) void say(const char *name, const void *p, int n) { printf(\"%s \", name); for (int i = 0; i < n; i++) printf(\"%02x\", ((const unsigned char *)p)[i]); puts(\"\"); }"]
    names = []
    for f in functions:
        lines = []
        loose = re.search("loadu|storeu|_(load|store)_s[sd]", f.name)
        index = "far" if "_i64" in f.name else "places" if "_i32" in f.name else None
        for k in range(rounds if f.args or f.constants else 1):
            given = []
            for a in f.args:
                if a.endswith("*"):
                    off = r.randrange(1, 64) if loose else 0
                    where = f"to + {64 * r.randrange(2) + off}" if "const" not in a and "_load_mask" not in f.name else f"data + {off + 64 * r.randrange(BLOCKS // 4 - 4)}"
                    given.append(f"({a})({where})")
                elif index and re.fullmatch(r"__m\d+i", a) and not (len([x for x in given if x.startswith("*")]) if "scatter" in f.name else f.ret == a and "mask" in f.name and not given):
                    given.append(f"*(const {a} *)({index} + {(8 if index == 'far' else 16) * r.randrange(12)})")
                elif size_of(a): given.append(f"*(const {a} *)(data + {size_of(a) * r.randrange(BLOCKS * 16 // size_of(a))})")
                elif a.startswith("__mmask"): given.append(f"({a}){r.choice([r.getrandbits(64), r.getrandbits(64), 0, 1, 2, (1 << 64) - 1]):#x}ull")
                else:
                    t = {"unsigned int": "unsigned"}.get(a, a)
                    v = (NUMBERS[t] % r.randrange(BLOCKS * 16 // WIDTH[t])).replace("in)", "data)", 1)
                    if re.search("_s[lr][la]i_|_kshift", f.name) and t == "unsigned": v = str(r.choice([0, 1, 7, 8, 15, 16, 31, 32, 63, 64, 200]))
                    given.append(v)
            given += [str(r.choice(c)) for c in f.constants]
            call = f"{f.name}({', '.join(given)})"
            if f.ret == "void": lines.append(f'memset(to, {k * 7 + 1}, sizeof to); {call}; _mm_sfence(); say("{f.name}", to, sizeof to);')
            else: lines.append(f'{{ {f.ret} x = {call}; say("{f.name}", &x, sizeof x);{" say(" + chr(34) + f.name + chr(34) + ", to, 200);" if "_kortest_" in f.name or "_ktest_" in f.name else ""} }}')
        out.append(f"static ON void t{f.name}(void) {{\n" + "\n".join(lines) + "\n}")
        names.append(f"t{f.name}();")
    checks = " || ".join(f'!__builtin_cpu_supports("{x}")' for x in SETS)
    return "\n".join(out) + f'\nint main(void) {{\nif ({checks}) {{ puts("none"); return 0; }}\n' + "\n".join(names) + "\nreturn 0; }\n"


# Which of two NaNs comes out, and what's above the part that a cast is about, isn't told.
def alike(a, b):
    name, x, y = b.split(" ")[0], a.split(" ")[-1], b.split(" ")[-1]
    if m := re.search(r"_cast(?:ps|pd|si)(128|256)_", name): return x[:int(m[1]) // 4] == y[:int(m[1]) // 4]
    kind = re.search(r"_(ps|pd|ss|sd)$", name) or re.search(r"_(ps|pd)$", name)
    if not re.search(r"_fn?m(add|sub)|_(add|mul|sub|div|scalef|range|reduce_(add|mul))_", name) or len(x) != len(y) or not kind: return False
    code, size = ("<f", 8) if kind[1][1] == "s" and kind[1] != "sd" else ("<d", 16)
    one = [struct.unpack(code, bytes.fromhex(z[i:i + size]))[0] for z in (x, y) for i in range(0, len(z), size)]
    half = len(one) // 2
    near = "reduce_" in name
    return all(x[i * size:(i + 1) * size] == y[i * size:(i + 1) * size] or one[i] != one[i] and one[i + half] != one[i + half]
               or near and abs(one[i] - one[i + half]) <= 1e-5 * abs(one[i]) for i in range(half))


def compare(folder, i, functions, seed, rounds, other):
    """What's wrong with these functions, or None without the processor for them."""
    open(f"{folder}/{i}.c", "w").write(program(functions, random.Random(seed * 1000 + i), rounds))
    ways = [[ROOT + "/build/npkcee", "-O0"], [ROOT + "/build/npkcee", "-O2", *(["-march=skylake-avx512"] if i % 2 else [])], [other, "-O1" if other == "gcc" else "-O0"]]
    said = []
    for k, cc in enumerate(ways):
        p = subprocess.run([*cc, "-w", "-ffp-contract=off", f"{i}.c", "-o", f"{i}.{k}"], cwd=folder, capture_output=True, text=True)
        if p.returncode: return [f"{' '.join(cc)} refuses {i}.c:\n{p.stderr[:1500]}"], 0
        p = subprocess.run([f"{folder}/{i}.{k}"], capture_output=True, text=True)
        said.append(p.stdout.split("\n"))
        if p.returncode: return [f"{' '.join(cc)}: the program of {i}.c ends with {p.returncode}, after {said[-1][-2:]}"], 0
    if said[-1][0] == "none": return None, 0
    bad = {}
    for way, mine in zip(ways, said[:-1]):
        if len(mine) != len(said[-1]): return [f"{len(mine)} answers from {i}.c, and {len(said[-1])} with {other}"], 0
        for a, b in zip(mine, said[-1]):
            if a != b and not alike(a, b): bad.setdefault(b.split(" ")[0], f"{b.split(' ')[0]} {way[1]}: {a.split(' ')[-1][:128]}\n    and {other}'s {b.split(' ')[-1][:128]}")
    return list(bad.values()), len(said[-1])


# What's the same however the registers are given out, and what only brings the mask to where it's needed.
def normal(line):
    line = re.sub(r"\s*#.*", "", line).strip()
    if not line or re.match(r"\.|ret|kmov|vzeroupper|mov[zs]|#", line): return None
    line = re.sub(r"\s+", " ", line)
    if m := re.match(r"(vfn?m\w+?)(132|213|231)(\w+) ((?:\{r\w-sae\}, )?)([^,]+), ([^,]+), (%[xyz]mm\d+)(.*)", line):     # which one is lost, and what it was
        a, b, d = m[5], m[6], m[7]
        product, sum_ = {"132": ((d, a), b), "213": ((b, d), a), "231": ((a, b), d)}[m[2]]
        return f"{m[1]}{m[3]} {m[4]}{'*'.join(sorted(product))}, {sum_}, {d}{m[8]}"
    if m := re.match(r"vpsh([lr])d([wdq]) \$(\d+), ([^,]+), ([^,]+), (.*)", line):      # to the right is to the left the other way round
        bits, n, a, b = {"w": 16, "d": 32, "q": 64}[m[2]], int(m[3]), m[4], m[5]
        if m[1] == "r": n, a, b = -n, b, a
        return f"vpshld{m[2]} ${n % bits}, {a if n % bits else ''}, {b}, {m[6]}" if n % bits or m[1] == "l" else f"vpshld{m[2]} $0, , {a}, {m[6]}"
    line = line.replace("{vex} ", "")
    line = re.sub(r"^vmov(apd|dqa\d*|dqu\d*|upd|ups) ", "vmovaps ", line)
    line = re.sub(r"^v(p?)(andn?|x?or)(ps|pd|d|q) ", r"v\2 ", line)
    if m := re.match(r"(v(?:add|mul|and|or|xor|padd|pmul|pmax|pmin|pavg|pmadd|pcmpeq|ptest|cmpeq|fc?mulc)\w*) ((?:\{r\w-sae\}, )?)(\S+), (\S+), (.*)", line): line = f"{m[1]} {m[2]}{', '.join(sorted((m[3], m[4])))}, {m[5]}"
    if m := re.match(r"vp?blendm(\w+) (\S+), (\S+), \3 (.*)", line): line = f"vmovaps {m[2]}, {m[3]} {m[4]}"
    return re.sub("vmovnt(pd|dq) ", "vmovntps ", line).replace("vcvtph2psx ", "vcvtph2ps ")


@functools.cache
def assembler():
    return subprocess.run([ROOT + "/build/npkcee", "-print-prog-name=llvm-mc"], capture_output=True, text=True).stdout.strip()


def codes(cc, folder, i, name):
    p = subprocess.run([*cc, "-w", "-S", f"{i}.c", "-o", f"{i}.{name}.s"], cwd=folder, capture_output=True, text=True)
    if p.returncode: return p.stderr[:1500]
    text = open(f"{folder}/{i}.{name}.s").read()
    if name == "npkcee":             # an asm's text is as the header has it: the assembler's printer has one way for each instruction
        text = subprocess.run([assembler(), "-triple=x86_64"], input=text, capture_output=True, text=True).stdout
    r, at = {}, None
    for line in text.split("\n"):
        if m := re.match(r"try_(\w+):", line): at = r.setdefault(m[1], [])
        elif re.match(r"\w+:", line): at = None
        elif at is not None and (n := normal(line)): at.append(n)
    return r


# These have a sequence of instructions, and Clang another one.
APART_FROM = re.compile("bitshuffle|cvtness_sbh|cvtpbh|2intersect|_sqrt_(round_)?s|conj_pch|_reduce_m|_p[bh]h?_mask|_mask3?_fc?madd(_round)?_sch|_sh[lr]di_")


def same_code(folder, i, functions, seed, other):
    """Does each of these come to the same instructions?"""
    r = random.Random(f"{seed} {i}")
    text = ["#include <immintrin.h>"]
    for f in functions:
        params = [f"{t} a{k}" for k, t in enumerate(f.args)]
        given = ["3" if t == "unsigned int" and re.search("_s[lr][la]i_|_kshift", f.name) else f"a{k}" for k, t in enumerate(f.args)]
        call = f"{f.name}({', '.join(given + [str(r.choice(c)) for c in f.constants])})"
        text.append(f"{f.ret} try_{f.name}({', '.join(params) or 'void'}) {{ {'return ' if f.ret != 'void' else ''}{call}; }}")
    open(f"{folder}/{i}.c", "w").write("\n".join(text) + "\n")
    sets = ["-m" + x for x in SETS + LATER]
    more = [] if other == "gcc" else ["-msha512", "-msm3", "-msm4", "-mamx-tile"]
    ours, theirs = codes([ROOT + "/build/npkcee", "-O2", *sets], folder, i, "npkcee"), codes([other, "-O2", *sets, *more], folder, i, "other")
    if isinstance(ours, str) or isinstance(theirs, str): return [ours if isinstance(ours, str) else theirs]
    return [f"{f.name}: {ours.get(f.name)}\n    and {other} {theirs.get(f.name)}" for f in functions
            if ours.get(f.name) != theirs.get(f.name) and not APART_FROM.search(f.name)]


def main():
    words = sys.argv[1:]
    code = "--code" in words
    if code: words.remove("--code")
    def option(name, otherwise):
        if name not in words: return otherwise
        i = words.index(name)
        value = words[i + 1]
        del words[i:i + 2]
        return value
    other, some, only, keep = option("--other", "clang-20"), int(option("--some", 1)), option("--only", ""), option("--keep", "")
    rounds, seed = int(words[0]) if words else 6, int(words[1]) if len(words) > 1 else 1
    functions = [f for f in found() if re.search(only, f.name)]
    functions = functions[seed % some::some]
    these = {f.name for f in found(HEADERS[:4])}
    theirs = subprocess.run([other, "-print-file-name=include"], capture_output=True, text=True).stdout.strip()
    there = set(re.findall(r"\b_\w+", "".join(open(h, errors="replace").read() for h in glob.glob(theirs + "/*intrin.h"))))
    ours = [f.name for f in functions if f.name not in there]
    functions = [f for f in functions if f.name in there]
    # In which order all of them are brought together shows with some numbers, and that's GCC's.
    if other != "gcc": functions = [f for f in functions if not re.search(r"reduce_(add|mul|max|min)_p", f.name)]
    with tempfile.TemporaryDirectory(prefix="npkcee-avx512-") as folder:
        if keep: os.makedirs(keep, exist_ok=True)
        folder = keep or folder
        apart = [functions[i:i + APART] for i in range(0, len(functions), APART)]
        later = {f.name for f in found(HEADERS[4:])}
        if not code: apart = [[f for f in part if f.name in later and other != "gcc"] for part in apart]
        with ThreadPoolExecutor(os.cpu_count()) as pool: bad = [x for l in pool.map(lambda x: same_code(folder, f"code{x[0]}", x[1], seed, other), enumerate(apart)) for x in l]
        if code or bad:
            print("\n".join(bad))
            print(f"{len(functions)} functions, and {len(bad)} of them are other instructions than with {other}")
            return bool(bad)
        alike_ = sum(map(len, apart))
        functions = [f for f in functions if f.name in these]
        apart = [functions[i:i + APART] for i in range(0, len(functions), APART)]
        with ThreadPoolExecutor(os.cpu_count()) as pool: results = list(pool.map(lambda x: compare(folder, x[0], x[1], seed, rounds, other), enumerate(apart)))
    if any(bad is None for bad, _ in results):
        print(f"this processor has no AVX-512, so nothing is tried. {alike_} of the later functions are the same instructions as {other}'s")
        return 0
    bad = [line for lines, _ in results for line in lines]
    print("\n".join(bad[:40]))
    print(f"{len(functions)} of AVX-512's functions, {sum(n for _, n in results)} answers, {len(bad)} functions wrong" + f"; {alike_} of the later ones are the same instructions as {other}'s" + (f"; {len(ours)} aren't {other}'s" if ours else ""))
    return bool(bad)


if __name__ == "__main__":
    sys.exit(main())
