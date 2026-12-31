#!/usr/bin/env python3
"""What the attributes and options about calls with -m32 come to together, against GCC: `regparm`, `sseregparm`, `stdcall` and their like, -mregparm=, -mrtd and -msseregparm.

    tests/called.py [PROGRAMS] [SEED]

Each program has 40 functions with some of these attributes, and is built with some of the options, in two halves by npkcee and by GCC. Whoever has the functions and whoever
calls them, every argument and what comes back have to arrive. tests/abi.py has more kinds of types.
"""
import concurrent.futures, os, random, shutil, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + "/tests/tools")
import low

TYPES = {"double": "%s", "float": "%s", "int": "%s", "long long": "%s", "struct one": "%s.d", "_Complex float": "__real__ %s", "v4": "%s[0]", "char": "%s", "struct three": "%s.c"}
WAYS = ["", "regparm(1)", "regparm(3)", "regparm(0)", "cdecl", "stdcall", "fastcall", "thiscall", "cdecl, regparm(2)", "stdcall, regparm(1)"]
OPTIONS = ["", "-mregparm=2", "-mrtd", "-msseregparm", "-mrtd -mregparm=3", "-mregparm=1 -msseregparm", "-mrtd -msseregparm", "-mrtd -mno-rtd -mregparm=3"]
HEAD = "typedef float v4 __attribute__((vector_size(16)));\nstruct one { double d; };\nstruct three { char a, b, c; };\nint printf(const char *, ...);\n"


def value(t, n): return {"struct one": f"(struct one) {{ {n} }}", "struct three": f"(struct three) {{ 1, 2, {n} }}", "v4": f"(v4) {{ {n} }}", "_Complex float": f"{n} + 0.5fi"}.get(t, str(n))


def halves(r, options):
    has, calls = [HEAD], []
    for n in range(40):
        ways = ", ".join(w for w in (r.choice(WAYS), r.choice(["", "", "sseregparm"])) if w)
        # LLVM can't have a vector on the stack of a function that takes its arguments off it, so there are no more than two of them.
        kinds = [r.choice(list(TYPES)) for _ in range(r.randint(0, 9))]
        off = "std" in ways or "fast" in ways or "this" in ways or "-mrtd" in options
        kinds = ["double" if t == "v4" and off else t for t in kinds]
        back = r.choice(["double", "float", "int", "long long", "_Complex float", "struct one"])
        sig = f"{f'__attribute__(({ways})) ' if ways else ''}{back} f{n}({', '.join(f'{t} p{i}' for i, t in enumerate(kinds)) or 'void'})"
        has.append(f"{sig} {{ printf(\"f{n}{' %g' * len(kinds)}\\n\"{''.join(', (double) (' + TYPES[t] % f'p{i}' + ')' for i, t in enumerate(kinds))}); return {value(back, n + 7)}; }}")
        calls.append((sig, f"{{ {back} back = f{n}({', '.join(value(t, i + 1) for i, t in enumerate(kinds))}); printf(\"%g\\n\", (double) ({TYPES[back] % 'back'})); }}"))
    return "\n".join(has) + "\n", HEAD + "\n".join(s + ";" for s, _ in calls) + "\nint main(void) {\n" + "\n".join(c for _, c in calls) + "\nreturn 0; }\n"


def check(seed):
    r = random.Random(seed)
    options = r.choice(OPTIONS)
    folder = tempfile.mkdtemp(prefix="npkcee-called-")
    try:
        for name, text in zip("ab", halves(r, options)): open(f"{folder}/{name}.c", "w").write(text)
        level = r.choice(["-O0", "-O2"])
        # The library was built without these options. A `printf` takes any number of arguments, so it goes with them, and a `puts` made of it doesn't.
        for who in ("gcc", ROOT + "/build/npkcee"):
            for half in "ab":
                p = subprocess.run([who, *low.words(), "-w", "-std=gnu17", "-march=x86-64", "-fno-builtin", level, *options.split(), "-c", f"{half}.c", "-o", f"{os.path.basename(who)}-{half}.o"], cwd=folder, capture_output=True, text=True)
                if p.returncode: return seed, f"{who} {level} {options} refuses {half}.c: {p.stderr[:600]}"
        said = {}
        for a in ("gcc", "npkcee"):
            for b in ("gcc", "npkcee"):
                subprocess.run(["gcc", *low.words(), f"{a}-a.o", f"{b}-b.o", "-o", "p"], cwd=folder, check=True, capture_output=True)
                p = subprocess.run(["./p"], cwd=folder, capture_output=True, text=True, errors="replace", timeout=20)
                said[a, b] = p.stdout.split("\n") + [f"ends with {p.returncode}"]
        for (a, b), lines in said.items():
            for ours, theirs in zip(lines, said["gcc", "gcc"]):
                if ours != theirs: return seed, f"{level} {options}, functions by {a} and calls by {b}: {ours!r}, and should be {theirs!r}"
        return seed, ""
    finally:
        shutil.rmtree(folder)


def main():
    count, seed = (int(a) for a in (sys.argv[1:] + ["100", "1"][len(sys.argv) - 1:])[:2])
    why = low.missing()
    if why: print(f"nothing is tested: {why}"); return 0
    bad = 0
    with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
        for s, why in pool.map(check, range(seed, seed + count)):
            if why:
                bad += 1
                if bad < 6: print(f"seed {s}: {why}")
    print(f"{40 * count} functions in {count} programs, {bad} programs go wrong")
    return bool(bad)


if __name__ == "__main__":
    sys.exit(main())
