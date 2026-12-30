#!/usr/bin/env python3
"""npkcee's headers for AVX, AVX2, FMA and F16C against Clang's: does everything in them give the same?

    tests/avx.py [ROUNDS] [SEED]

As with tests/sse.py, what's tried is read from npkcee's own headers: each function and each macro, with random bits, and with the numbers where
things change. The program is for any x86-64: only its functions have the attribute `target`, and it asks the processor first.
"""
import os, random, re, struct, subprocess, sys, tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from sse import NUMBERS, ROOT, WIDTH, bits

NOT_THESE = re.compile(r"undefined|zeroall|zeroupper")
SIZE = {"__m128": 16, "__m128d": 16, "__m128i": 16, "__m256": 32, "__m256d": 32, "__m256i": 32}
BLOCKS = 64


def headers():
    return "".join(open(f"{ROOT}/include/npkcee/{h}.h").read() for h in ("avxintrin", "avx2intrin", "fmaintrin", "f16cintrin"))


def functions():
    for ret, name, args in re.findall(r"^__NPKCEE_\w+ (.*?) ?\b(_\w+)\((.*?)\) \{", headers(), re.M):
        if not NOT_THESE.search(name):
            yield ret.strip(), name, [] if args == "void" else [re.sub(r"__\w+$", "", a.strip()).strip() for a in args.split(",")]


# With a number that has to be a constant: the name, what it gives, and what it takes before that.
def macros():
    for name, args, body in re.findall(r"^#define (_mm\w+)\(([^)]*)\) (.*)$", headers(), re.M):
        if "__NPKCEE_GATHER" in body:
            ret, index = re.search(r"GATHER\((\w+), (\w+),", body).groups()
            yield name, ret, (["mask", ret] if "_mask_" in name else []), index
        elif "__asm__" in body:
            ret = re.search(r"\(\{ (\w+) __r;", body)[1]
            yield name, ret, re.findall(r'"x"\(\((\w+)\)\(__\w\)\)', body), None


def program(r, rounds):
    out = ["#include <immintrin.h>", "#include <stdio.h>", "#include <string.h>", "#define ON __attribute__((noinline, target(\"avx2,fma,f16c\")))",
           "_Alignas(32) unsigned char data[] = {", *(",".join(map(str, bits(r))) + "," for _ in range(BLOCKS)), "};",
           "_Alignas(32) int places[] = {", ",".join(f"{r.randrange(24)}, {0 if k % 2 else r.randrange(24)}" for k in range(64)), "};",
           "_Alignas(32) long long far[] = {", ",".join(str(r.randrange(24)) for k in range(64)), "}; static _Alignas(32) unsigned char to[96];",
           "static __attribute__((noinline)) void say(const char *name, const void *p, int n) { printf(\"%s \", name); for (int i = 0; i < n; i++) printf(\"%02x\", ((const unsigned char *)p)[i]); puts(\"\"); }"]
    body = []
    def vector(a): return f"*(const {a} *)(data + {SIZE[a] * r.randrange(BLOCKS * 16 // SIZE[a])})"
    for ret, name, args in functions():
        lines = []
        shift = args[1:] == ["int"] and re.search(r"_s[lr][la]i_", name)
        lane = re.search("_(extract|insert)_", name)
        for k in range(rounds if args else 1):
            for n in ((0, 1, 7, 8, 15, 16, 31, 32, 63, 64, 100, -1) if shift else range({"8": 32, "6": 16, "2": 8, "4": 4}[name[-1]]) if lane else [None]):
                given = []
                for i, a in enumerate(args):
                    if n is not None and i == len(args) - 1:
                        given.append(str(n))
                    elif a.endswith("*"):
                        loose = r.randrange(1, 32) if re.search("loadu|storeu|lddqu|mask|broadcast", name) else 0
                        given.append(f"({a})(data + {loose + 32 * r.randrange(BLOCKS // 2 - 3)})" if "const" in a else f"({a})(to + {loose + (32 if i else 0)})")
                    elif a in SIZE:
                        given.append(vector(a))
                    else:
                        given.append((NUMBERS[a] % r.randrange(BLOCKS * 16 // WIDTH[a])).replace("in)", "data)", 1))
                call = f"{name}({', '.join(given)})"
                lines.append(f"memset(to, 9, 96); {call}; _mm_sfence(); say(\"{name}\", to, 96);" if ret == "void" else f"{{ {ret} x = {call}; say(\"{name}\", &x, sizeof x); }}")
        out.append(f"static ON void t{name}(void) {{\n" + "\n".join(lines) + "\n}")
        body.append(f"t{name}();")
    for name, ret, args, index in macros():
        lines = []
        for n in ((1, 2, 4, 8) if index else range(32) if "_cmp_" in name else range(2) if re.search("(extract|insert)[fi]128", name) else range(12) if "_round_" in name else range(5) if "_cvtps_ph" in name
                  else (0, 1, 3, 5, 8, 15, 16, 17, 31, 32, 40, 255) if re.search("alignr|s[lr]li_|bs[lr]li", name) else range(0, 256, 5)):
            for _ in range(rounds if index or "_cmp_" in name else 1):
                if index:
                    at = f"*(const {index} *)({'far' if '_i64' in name else 'places'} + {(4 if '_i64' in name else 8) * r.randrange(8)})"
                    kind = {"ps": "float", "pd": "double", "epi32": "int", "epi64": "long long"}[name.rsplit("_", 1)[1]]
                    given = f"(const {kind} *)(data + {4 * r.randrange(20)}), {at}"
                    if args: given = f"{vector(ret)}, {given}, {vector(ret)}"
                else:
                    given = ", ".join(vector(a) for a in args)
                lines.append(f"{{ {ret} x = {name}({given}, {n}); say(\"{name}\", &x, sizeof x); }}")
        out.append(f"static ON void t{name}(void) {{\n" + "\n".join(lines) + "\n}")
        body.append(f"t{name}();")
    body.append("t_other();")
    out.append("""static ON void t_other(void) {
    _mm256_zeroupper(); __m256 u = _mm256_undefined_ps(); u = _mm256_xor_ps(u, u); say("undefined", &u, 0);
    for (unsigned i = 0; i < 64; i++) { float f = _cvtsh_ss((unsigned short)(i * 1021)); int h = _cvtss_sh(f, 0); say("half", &f, 4); say("half", &h, 4); }
    __m256d c = _mm256_ceil_pd(*(const __m256d *)(data + 32)); __m256 g = _mm256_floor_ps(*(const __m256 *)(data + 64)); say("ceil", &c, 32); say("floor", &g, 32);
}""")
    return "\n".join(out) + "\nint main(void) {\nif (!__builtin_cpu_supports(\"avx2\") || !__builtin_cpu_supports(\"fma\") || !__builtin_cpu_supports(\"f16c\")) { puts(\"none\"); return 0; }\n" + "\n".join(body) + "\nreturn 0; }\n"


# Which of two NaNs comes out of a product and a sum, and with which sign, is up to how it's put together. And what's above the half that a cast is
# about can be anything.
def alike(a, b):
    name, x, y = b.split(" ")[0], a.split(" ")[-1], b.split(" ")[-1]
    if re.search(r"_cast\w+128_", name): return x[:32] == y[:32]
    if not re.search(r"_fn?m(add|sub)", name) or len(x) != len(y): return False
    code, size = ("<f", 8) if name[-1] == "s" and name[-2] != "s" or name.endswith("ss") else ("<d", 16)
    one = [struct.unpack(code, bytes.fromhex(z[i:i + size]))[0] for z in (x, y) for i in range(0, len(z), size)]
    half = len(one) // 2
    return all(x[i * size:(i + 1) * size] == y[i * size:(i + 1) * size] or one[i] != one[i] and one[i + half] != one[i + half] for i in range(half))


def main():
    rounds = int(sys.argv[1]) if len(sys.argv) > 1 else 4
    r = random.Random(int(sys.argv[2]) if len(sys.argv) > 2 else 1)
    with tempfile.TemporaryDirectory(prefix="npkcee-avx-") as tmp:
        open(tmp + "/a.c", "w").write(program(r, rounds))
        ways = ((ROOT + "/build/npkcee", "-O0"), (ROOT + "/build/npkcee", "-O2"), (ROOT + "/build/npkcee", "-O2", "-march=haswell"), ("clang-20", "-O0"))
        started = [subprocess.Popen([*cc, "-w", "-ffp-contract=off", "a.c", "-o", f"a{i}"], cwd=tmp, stderr=subprocess.PIPE, text=True) for i, cc in enumerate(ways)]
        said = []
        for i, p in enumerate(started):
            err = p.communicate()[1]
            if p.returncode:
                print(f"{ways[i]} refuses it:\n" + err[:1500])
                return 1
            p = subprocess.run([f"{tmp}/a{i}"], capture_output=True, text=True)
            said.append(p.stdout.split("\n"))
            if p.returncode:
                print(f"{ways[i]}: its program ends with {p.returncode}, after {said[-1][-3:]}")
                return 1
    if said[0][0] == "none":
        print("this processor has no AVX2, so nothing is tried")
        return 0
    bad = {}
    for mine in said[:-1]:
        if len(mine) != len(said[-1]):
            print(f"{len(mine)} answers, and Clang's program gives {len(said[-1])}")
            return 1
        for a, b in zip(mine, said[-1]):
            if a != b and not alike(a, b):
                bad.setdefault(b.split(" ")[0], (a, b))
    for name, (a, b) in list(bad.items())[:12]:
        print(f"{name}: {a.split(' ')[-1]}, and Clang's {b.split(' ')[-1]}")
    print(f"{len(list(functions())) + len(list(macros()))} of AVX's functions, {len(said[-1])} answers, {len(bad)} functions wrong")
    return bool(bad)


if __name__ == "__main__":
    sys.exit(main())
