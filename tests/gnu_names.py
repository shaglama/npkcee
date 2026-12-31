#!/usr/bin/env python3
"""GCC's own names for the processor's instructions, and the functions for those that hardly any processor has: does npkcee have the same behind them?

    tests/gnu_names.py [ROUNDS] [SEED] [--keep DIR]

The names, such as __builtin_ia32_paddb128, are read from include/npkcee/builtinintrin.h, and GCC is asked for their types. Each one that this processor has
is given ROUNDS random vectors, numbers and constants, and has to give what GCC's gives, at -O0 and -O2. Of the others, such as those of XOP, Key Locker
and AVX10.2, the instructions are compared: a function that does nothing else has to come to GCC's.
"""
import os, random, re, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NPKCEE = ROOT + "/build/npkcee"
HEADER = ROOT + "/include/npkcee/"

# What GCC has to be told before it says anything of a name, and what this processor has to have.
ALL = """avx2 fma f16c bmi bmi2 lzcnt popcnt adx sha gfni vaes vpclmulqdq avxvnni avxifma avxvnniint8 avxvnniint16 avxneconvert sha512 sm3 sm4 rdrnd rdseed rtm fxsr xsave xsaveopt xsavec xsaves
    clflushopt clwb shstk mwait mwaitx clzero waitpkg movdiri movdir64b serialize pku wbnoinvd enqcmd cldemote hreset tsxldtrk uintr fma4 xop tbm lwp 3dnowa widekl raoint cmpccxadd usermsr movrs
    prefetchi prfchw aes pclmul fsgsbase rdpid sse4a ptwrite crc32 amx-tile""".split()
HERE = "avx2 fma f16c bmi bmi2 lzcnt popcnt adx aes pclmul crc32".split()
LINUX = {"lzcnt": "abm", "sha": "sha_ni", "pclmul": "pclmulqdq", "crc32": "sse4_2", "bmi": "bmi1"}
# What changes something else than its result, waits, or says something new each time. And what only some processors have.
NOT_RUN = re.compile("""monitor|mwait|umon|tpause|wbinvd|wbnoinvd|clzero|xsave|xrstor|fxrstor|fxsave|ssp|wrss|wruss|setssbsy|clrssbsy|xbegin|xend|xabort|xtest|rdtsc|rdpmc|rdrand|rdseed|movdir|
    enqcmd|hreset|serialize|pkru|xgetbv|xsetbv|clui|stui|testui|senduipi|encode|loadiwkey|kl_u8|eflags|rdpid|base|invpcid|clflush|clwb|cldemote|prefetch|ptwrite|tile|movnt|mxcsr|maskmov|gather|
    emms|vzero|xsusp|xresld|movrs|msr|aadd|aand|aor|axor|cmpccx|load|store|lddqu|vbcstne|
    vpcom|vpmacs|vpmadcs|vphadd|vphsub|vpcmov|vpperm|vprot|vpsh[al]|vfrcz|vpermil2|vfmadd(ss|sd)$|vfmaddsub|bextri|^pf|^pi2f|^pmulhrw$|pavgusb|pswapd|femms|vfmaddp|extrq|insertq|lwp|sha1|sha256|gf2p8|
    sha512|vsm[34]|vpdpw|vpdpbs|vpdpbu|madd52|cvtne|sm3|vaes|_v32qi$|pclmulqdq_v[24]di""".replace("\n", "").replace(" ", ""))
ELEMENTS = {"char": 1, "short int": 2, "int": 4, "long long int": 8, "float": 4, "double": 8}

# The rest, by the functions of <x86intrin.h>: what GCC's header is called, and the option for it.
RARE = {"xopintrin.h": "xop", "fma4intrin.h": "fma4", "lwpintrin.h": "lwp", "keylockerintrin.h": "widekl", "uintrintrin.h": "uintr", "raointintrin.h": "raoint", "cmpccxaddintrin.h": "cmpccxadd",
        "usermsrintrin.h": "usermsr", "ammintrin.h": "sse4a", "movrsintrin.h": "movrs", "sm4intrin.h": "sm4",
        **{f"avx10_2{h}intrin.h": "avx10.2" for h in ("-512bf16", "-512convert", "-512media", "-512minmax", "-512satcvt", "bf16", "convert", "media", "minmax", "satcvt")}}
BESIDE = ("avxvnniint8", "avxvnniint16")
# GCC has another instruction for the same there, or puts what's beside it in another order.
OTHERWISE = re.compile("_mm(256)?_cmov|_mm_roti|_mm_com(false|true)_epu|_mm_com(gt|eq)_epi|_mm_frcz_s|_mm_(aes|encode)|_mm_comi(n?)eq_sbh|_maskz?_(cvtbf8_ph|mpsadbw)|_m_prefetchrs")


def run(words, **more): return subprocess.run(words, capture_output=True, text=True, **more)


def split(text):
    parts, deep, now = [], 0, ""
    for c in text:
        deep += (c in "([") - (c in ")]")
        if c == "," and not deep: parts.append(now.strip()); now = ""
        else: now += c
    return parts + [now.strip()] if now.strip() else parts


def types(names):
    text = "struct Z;\n" + "".join(f"enum {{ e{i} = _Generic((typeof({n}) *)0, struct Z *: 1) }};\n" for i, n in enumerate(names))
    said = run(["gcc", "-w", "-march=x86-64", "-fmax-errors=0", "-fno-diagnostics-color", *("-m" + o for o in ALL), "-x", "c", "-", "-fsyntax-only"], input=text, env={**os.environ, "LC_ALL": "C"}).stderr
    found = {}
    for m in re.finditer(r"<stdin>:(\d+):\d+: error: '_Generic' selector of type '(.*?)' is not", said):
        whole = re.fullmatch(r"(.*?) ?\(\*\)\((.*)\)", m[2])
        found[names[int(m[1]) - 2]] = whole[1], [] if whole[2] == "void" else split(whole[2])
    return found


def value(r, t, constant, name):
    m = re.fullmatch(r"__vector\((\d+)\) (.*)", t)
    if m:
        size = ELEMENTS[m[2]]
        if m[2] in ("float", "double"): items = [str(r.choice([.5, -1.25, 3.75, 100., -7., 2.5, 1e3, -0., .25])) for _ in range(int(m[1]))]
        else: items = [str(r.choice([0, 1, -1, r.randrange(1 - (1 << 8 * size - 1), 1 << 8 * size - 1)])) for _ in range(int(m[1]))]
        return f"(V{m[1]}_{m[2].replace(' ', '_')}){{ {', '.join(items)} }}"
    if t in ("float", "double"): return r.choice(["0.5", "-1.25", "3.75"])
    if not constant: return str(r.randrange(32))
    if "vec_" in name: return str(r.randrange(int(re.search(r"_v(\d+)", name)[1])))
    if "dqi" in name or "palignr" in name: return str(8 * r.randrange(32))
    if "clmul" in name: return r.choice(["0", "1", "16", "17"])
    if "extract" in name or "insert" in name: return str(r.randrange(2))
    if re.search(r"vpermilpd$|roundsd|shufpd|blendpd$", name): return str(r.randrange(2))
    return str(r.randrange(4 if re.search(r"round|cmp[sp][sd]$|sha1rnds4", name) else 8))


def nobodys(a, b):
    """The instruction leaves it open where the highest bit of 0 is, and which sign what's no number has depends on who works it out."""
    name, *x = a.split()
    if name.startswith("bsr"): return True
    y = b.split()[1:]
    size = 8 if re.search(r"pd|sd", name) else 4
    if not re.match(r"(div|sqrt|mul|add|sub|h)", name) or len(x) != len(y) or len(x) % size: return False
    def plain(z): return [None if int.from_bytes(v, "little") & (1 << size * 8 - 1) - 1 > (0x7f800000 if size == 4 else 0x7ff0000000000000) else v for v in (bytes.fromhex("".join(z[i:i + size])) for i in range(0, len(z), size))]
    return plain(x) == plain(y)


def by_results(folder, rounds, seed):
    r = random.Random(seed)
    header = open(HEADER + "builtinintrin.h").read()
    names = re.findall(r"^(?:__NPKCEE_\w+ .*?|#define )(__builtin_ia32_\w+)\(", header, re.M)
    known, wrong, calls = types(names), [], []
    wrong += [f"GCC has no {n}" for n in names if n not in known]
    for n, (gives, takes) in known.items():
        short = n[15:]
        macro = f"#define {n}(" in header
        if NOT_RUN.search(short) or gives == "void" or any("*" in t for t in takes) or not all(re.sub(r"__vector\(\d+\) ", "", t) in (*ELEMENTS, "unsigned int", "short unsigned int", "unsigned char", "long long unsigned int") for t in takes): continue
        for _ in range(rounds):
            args = [value(r, t, (macro or "vec_" in short) and i == len(takes) - 1 and "__vector" not in t, short) for i, t in enumerate(takes)]
            calls.append(f"static void f{len(calls)}(void) {{ __typeof__({n}({', '.join(args)})) x = {n}({', '.join(args)}); show(\"{short}\", &x, sizeof x); }}\n")
    vectors = "".join(f"typedef {e} V{n}_{e.replace(' ', '_')} __attribute__((vector_size({n * size})));\n" for e, size in ELEMENTS.items() for n in (1, 2, 4, 8, 16, 32) if 8 <= n * size <= 32)
    text = ('#include <stdio.h>\nstatic void show(const char *n, const void *p, int k) { printf("%s", n); for (int i = 0; i < k; i++) printf(" %02x", ((const unsigned char *)p)[i]); puts(""); }\n'
            + vectors + "".join(calls) + "int main(void) {" + "".join(f" f{i}();" for i in range(len(calls))) + " }\n")
    open(folder + "/names.c", "w").write(text)
    said = {}
    for who, words in (("GCC", ["gcc", "-O1"]), ("npkcee -O0", [NPKCEE, "-O0"]), ("npkcee -O2", [NPKCEE, "-O2"])):
        p = run([*words, "-w", "-march=x86-64", *("-m" + o for o in HERE), "names.c", "-o", "names"], cwd=folder)
        if p.returncode: wrong.append(f"{who} can't compile {folder}/names.c: {p.stderr[:600]}"); continue
        said[who] = run([folder + "/names"]).stdout.split("\n")
    for who in said:
        if who != "GCC" and "GCC" in said:
            wrong += [f"{who}: {b}\n    and GCC: {a}" for a, b in zip(said["GCC"], said[who]) if a != b and not nobodys(a, b)] + (["not all of it ran"] if len(said[who]) != len(said["GCC"]) else [])
    return len(names), len(calls), wrong


def constant(name, takes, fixed, i, v):
    """What stands for the parameter `i` of `name`, which has to be a constant."""
    if "cmpccx" in name: return f"(_CMPCCX_ENUM){v}"
    if "NORM_ENUM" in takes[i]: return "(_MM_MANTISSA_NORM_ENUM)1"
    if "SIGN_ENUM" in takes[i]: return "(_MM_MANTISSA_SIGN_ENUM)2"
    if "round" in name and "roundscale" not in name and i == fixed[-1]: return "8" if re.search("cvtt|minmax", name) else "9"          # nothing of errors, and a way to round
    return str(v)


def as_one(line):
    """The same instruction, whatever it's called: one that adds a product has three names, and one that moves something has many."""
    line = re.sub(r"^kmov[bwdq] ", "kmov ", re.sub(r"^vmov(aps|apd|dqa|dqa32|dqa64) ", "vmov ", line))
    m = re.match(r"(vfn?m(?:add|sub)|vpmacss?ww|vpmacss?dd)(132|)(\w*) (%\w+),(%\w+),(.*)", line)
    if m and m[2]: return f"{m[1]}213{m[3]} {m[5]},{m[4]},{m[6]}"
    m = re.match(r"(vpmacss?(?:ww|dd)) (%\w+),(%\w+),(%\w+),(.*)", line)
    return f"{m[1]} {m[2]},{','.join(sorted((m[3], m[4])))},{m[5]}" if m else line


def by_code(folder):
    where = run(["gcc", "-print-file-name=include"]).stdout.strip() + "/"
    text, names = ["#include <x86intrin.h>\n"], []
    for h in RARE:
        t = re.sub(r"/\*.*?\*/", "", open(where + h).read(), flags=re.S)
        for before, after, name, args in re.findall(r"extern __inline(?:__)?\s*([\w ]*?\*?)\s*__attribute__\s*\(\(.*?\)\)\s*([\w ]*?)\s*(\w+)\s*\(([^)]*)\)\s*\{", t):
            ret = before.strip() or after.strip()
            if name in names or OTHERWISE.search(name): continue
            takes = [] if args in ("void", "") else [" ".join(a.split()) for a in args.split(",")]
            fixed = [2] if "lwp" in name and len(takes) == 3 else [1, 2] if "extracti" in name else [2, 3] if "inserti" in name else []
            fixed = fixed or [i for i, a in enumerate(takes) if re.match(r"const \w+ \w+$", a) and "void" not in a or "ENUM" in a or re.match(r"int \w+$", a) and "pbh" in name]
            names.append(name)
            for v in range(16) if "cmpccx" in name else range(4) if "permute2" in name else (3,):
                given = ", ".join(constant(name, takes, fixed, i, v) if i in fixed else re.search(r"(\w+)(\[\w*\])?$", a)[1] for i, a in enumerate(takes))
                own = ", ".join(a for i, a in enumerate(takes) if i not in fixed) or "void"
                text.append(f"{ret} t{len(text)}_{name}({own}) {{ {'' if ret == 'void' else 'return '}{name}({given}); }}\n")
    open(folder + "/rare.c", "w").write("".join(text))
    code = {}
    for who in ("gcc", NPKCEE):
        p = run([who, "-w", "-O2", "-march=x86-64", "-fcf-protection=none", "-fomit-frame-pointer", *("-m" + o for o in dict.fromkeys((*RARE.values(), *BESIDE))), "-c", "rare.c", "-o", "rare.o"], cwd=folder)
        if p.returncode: return 0, [f"{who} can't compile {folder}/rare.c: {p.stderr[:600]}"]
        listed = run(["objdump", "-d", "--no-show-raw-insn", "rare.o"], cwd=folder).stdout
        code[who] = {m[1]: [as_one(" ".join(line.split("\t", 1)[1].split("#")[0].split())) for line in m[2].split("\n") if "\t" in line and not re.search(r"\t(ret|nop|vzeroupper|xchg +%ax|cs nop|data16)", line)]
                     for m in re.finditer(r"<(t\d+_\w+)>:\n(.*?)(?:\n\n|\Z)", listed, re.S)}
    a, b = code["gcc"], code[NPKCEE]
    return len(a), [f"{n}: {' | '.join(b.get(n, ['nothing']))}\n    and GCC: {' | '.join(a[n])}" for n in a if a[n] != b.get(n)]


def main():
    args = sys.argv[1:]
    keep = args[args.index("--keep") + 1] if "--keep" in args else None
    if keep: args = args[:args.index("--keep")]; os.makedirs(keep, exist_ok=True)
    rounds, seed = int(args[0]) if args else 4, int(args[1]) if len(args) > 1 else 1
    has = set(re.search(r"^flags\s*: (.*)$", open("/proc/cpuinfo").read(), re.M)[1].split())
    with tempfile.TemporaryDirectory(prefix="npkcee-names-") as folder:
        folder = os.path.abspath(keep or folder)
        names, calls, wrong = by_results(folder, rounds, seed) if all(LINUX.get(h, h) in has for h in HERE) else (0, 0, [])
        if not names: print("this processor doesn't have all that's needed, so no name is tried")
        functions, more = by_code(folder)
    wrong += more
    print(f"{names} of GCC's names for instructions, {calls} calls, and the code of {functions} functions for rare processors, {len(wrong)} wrong")
    for w in wrong[:30]: print("  " + w)
    sys.exit(1 if wrong else 0)


main()
