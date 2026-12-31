#!/usr/bin/env python3
"""What a debugger sees of a program that npkcee compiled with -g.

    tests/debug.py

For each tests/debug/NAME.c, or NAME.S, gdb runs NAME.gdb on the program from npkcee and on
the one from Clang, both at -O0. All that gdb says has to be the same, but for addresses and
the compiler's name. It's the same with -gdwarf-4, and with -gsplit-dwarf for npkcee, where
gdb has to find the rest in a .dwo file. (Clang's own can't be compared with then: gdb loses
the size of an array of variable length in there.) Then every program of tests/run and
tests/debug is compiled in twelve ways, with -g1 and in older versions of DWARF too: LLVM's
checker has to find nothing wrong with it.
"""
import concurrent.futures, os, re, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
NPKCEE = os.path.join(HERE, "..", "build", "npkcee")
LEVELS = "-g -O0", "-g -O2", "-gdwarf-4 -O0", "-gdwarf-4 -O2", "-gdwarf-3 -O0", "-gdwarf-2 -O2", "-g1 -O2", "-g -gz -O0", "-gdwarf-4 -O2 --as-path=as -fno-integrated-as", \
    "-g -gsplit-dwarf -O2", "-gdwarf-4 -gsplit-dwarf -O0", "-g -gsplit-dwarf -gz -O2 --as-path=as -fno-integrated-as"
TALKS = "-g", "-gdwarf-4", "-g -gsplit-dwarf", "-gdwarf-4 -gsplit-dwarf", "-g -gsplit-dwarf --as-path=as -fno-integrated-as"


def run(words, **more):
    return subprocess.run(words, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors="replace", timeout=100, **more)


def talk(tmp, compiler, source, script, options):
    out = os.path.join(tempfile.mkdtemp(dir=tmp), os.path.basename(source)[:-2])
    r = run([compiler, *options.split(), "-O0", "-w", source, "-o", out, "-lm"])
    if r.returncode:
        return "doesn't compile: " + r.stdout[:500]
    if ("split" in options) != os.path.exists(out + ".dwo"):
        return "the .dwo is wrong"
    r = run(["gdb", "-batch", "-nx", "-x", script, out], stdin=subprocess.DEVNULL)
    t = re.sub(r"0x[0-9a-f]+", "0x", r.stdout.replace(out, "PROGRAM"))          # in this order: a folder's name can have 0x1 in it
    t = re.sub(r"[^ ]*tests/debug/", "", t)             # Clang shortens some of the paths
    t = re.sub(r"(?m)^(Producer is|\[Inferior|Using host|Compilation directory|Run till).*$", r"\1", t)
    return t


def one_talk(tmp, name, options):
    source = next(s for s in (os.path.join(HERE, "debug", name + e) for e in (".c", ".S")) if os.path.exists(s))
    script = os.path.join(HERE, "debug", name + ".gdb")
    mine, theirs = talk(tmp, NPKCEE, source, script, options), talk(tmp, "clang-20", source, script, options.split()[0])
    if "Error in sourced command file" in theirs or theirs.count("\n") < 5:
        return f"{name} {options}: gdb's own script doesn't work: {theirs[-200:]}"
    if mine == theirs:
        return ""
    a, b = mine.split("\n"), theirs.split("\n")
    at = next((i for i in range(min(len(a), len(b))) if a[i] != b[i]), min(len(a), len(b)))
    return f"{name} {options}, line {at + 1} of what gdb says:\n    npkcee:   {a[at:at + 2]}\n    Clang: {b[at:at + 2]}"


def one_check(tmp, source, level):
    out = os.path.join(tmp, os.path.basename(source)[:-2] + level.replace(" ", "") + ".o")
    with open(source, errors="replace") as f:
        options = re.findall(r"/\* npkcee: (.*?) \*/", f.readline())
    r = run([NPKCEE, *level.split(), "-w", "-c", source, "-o", out] + " ".join(options).split())
    if r.returncode:
        return f"{source} {level}: doesn't compile: {r.stdout[:300]}"
    for what in [out, out[:-2] + ".dwo"] if "split" in level else [out]:
        r = run(["llvm-dwarfdump-20", "--verify", what])
        if r.returncode:
            return f"{source} {level}: {r.stdout[-400:]}"
    return ""


def variables(out):
    """The functions of an object file, with the variables and parameters that a debugger hears of."""
    found, function = set(), ""
    for entry in run(["llvm-dwarfdump-20", "--debug-info", out]).stdout.split("\n\n"):
        tag = re.search(r"DW_TAG_(\w+)", entry)
        name = re.search(r'DW_AT_name\t\("(.*?)"\)', entry)
        if tag and name and tag[1] == "subprogram":
            function = name[1]
        elif tag and name and tag[1] in ("variable", "formal_parameter"):
            found.add(("" if re.search(r":   DW_TAG", entry) else function, name[1]))        # one that's in nothing has 3 spaces
    return found


def one_list(tmp, source):
    """With -O2 a variable can be gone, but not its name: Clang's list is no longer than npkcee's."""
    told = []
    for compiler in NPKCEE, "clang-20":
        out = os.path.join(tmp, os.path.basename(source)[:-2] + "." + os.path.basename(compiler) + ".names.o")
        if run([compiler, "-g", "-O2", "-w", "-c", source, "-o", out]).returncode:
            return ""                   # it needs options, or something that one of them doesn't have
        told.append(variables(out))
    lost = {x for x in told[1] - told[0] if x[0] and not x[0].startswith("__") and not x[1].startswith("__vla_expr")}       # those are from the compilers' own headers, and what stands outside of functions can be left out
    # Newer glibc's <math.h> has macros with variables in them (`__u`) for Clang, where others get __builtin_isless.
    with open(source, errors="replace") as f:
        written = set(re.findall(r"\w+", f.read()))
    lost = {x for x in lost if not x[1].startswith("__") or x[1] in written}
    return f"{source}, -O2: gdb hears nothing of {sorted(lost)[:5]}" if lost else ""


def main():
    names = sorted(f[:-4] for f in os.listdir(os.path.join(HERE, "debug")) if f.endswith(".gdb"))
    sources = [os.path.join(HERE, d, f) for d in ("run", "debug") for f in sorted(os.listdir(os.path.join(HERE, d))) if f.endswith((".c", ".S"))]
    with tempfile.TemporaryDirectory() as tmp, concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
        jobs = [pool.submit(one_talk, tmp, n, o) for n in names for o in TALKS]
        jobs += [pool.submit(one_check, tmp, s, l) for s in sources for l in LEVELS]
        jobs += [pool.submit(one_list, tmp, s) for s in sources if s.endswith(".c") and not s.endswith("/jump_first.c")]          # Clang never gets done with that one
        bad = [j.result() for j in jobs if j.result()]
    for b in bad:
        print(b)
    print(f"{len(TALKS) * len(names)} talks with gdb and {len(LEVELS) * len(sources)} files checked, {len(bad)} wrong")
    return bool(bad)


sys.exit(main())
