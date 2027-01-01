#!/usr/bin/env python3
"""Programs whose result is known, compiled with mixes of options that must not change it.

    tests/mixes.py [HOW MANY] [SEED]

The programs are those of tests/run, c-testsuite and GCC's torture tests. Each mix has a level of optimization and up to six options about position, sections, profiles,
stacks, registers, checks and the like. What a program prints and returns has to be what it is without them. Where it isn't, GCC gets the same options: if it goes wrong
there too, the program or the options are to blame.
"""
import concurrent.futures, glob, os, random, re, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + "/tests")
SUITES = os.path.join(ROOT, "build", "suites")
TORTURE = SUITES + "/gcc-tests/gcc/testsuite/gcc.c-torture/execute"
LEVELS = ["-O0", "-O1", "-O2", "-O3", "-Os", "-Oz", "-Og"]
# One of each line at most
CHOICES = [
    ["-fPIC", "-fpic", "-fPIE -pie", "-fno-pic -no-pie", "-static", "-static-pie", "-fPIC -fno-plt", "-fPIC -fno-semantic-interposition", "-fPIC -fsemantic-interposition"],
    ["-march=x86-64-v2", "-march=x86-64-v3", "-march=native", "-mtune=znver4", "-mavx2 -mno-vzeroupper", "-mavx512f -mprefer-vector-width=512"],
    ["-mcmodel=medium", "-mcmodel=large", "-mcmodel=small"],
    ["-g", "-g -gsplit-dwarf", "-g3", "-gdwarf-4", "-g1"],
    ["-ffunction-sections -fdata-sections -Wl,--gc-sections", "-ffunction-sections", "-fdata-sections"],
    ["-fno-omit-frame-pointer", "-fomit-frame-pointer", "-mno-omit-leaf-frame-pointer"],
    ["-fstack-protector-all", "-fstack-protector-strong", "-fstack-protector", "-fstack-clash-protection"],
    ["-fcf-protection=full", "-fcf-protection=branch", "-fcf-protection=none", "-mindirect-branch=thunk", "-mindirect-branch=thunk-inline", "-mharden-sls=all"],
    ["-mfunction-return=thunk", "-mfunction-return=thunk-inline"],
    ["-pg", "-pg -mfentry", "-finstrument-functions -DHOOKS", "-fpatchable-function-entry=5,2", "--coverage", "--coverage -fcondition-coverage", "-fprofile-generate"],
    ["-ftrivial-auto-var-init=pattern", "-ftrivial-auto-var-init=zero"],
    ["-fzero-call-used-regs=all", "-fzero-call-used-regs=used-gpr"],
    ["-fno-builtin", "-fno-jump-tables", "-fno-inline", "-fno-optimize-sibling-calls", "-fno-toplevel-reorder"],
    ["-fwrapv", "-fno-strict-aliasing", "-fno-delete-null-pointer-checks", "-fno-strict-overflow"],
    ["-mstackrealign", "-mno-red-zone", "-mpreferred-stack-boundary=5", "-mpreferred-stack-boundary=4"],
    ["-fexceptions", "-fexceptions -fnon-call-exceptions", "-fno-asynchronous-unwind-tables", "-funwind-tables"],
    ["-falign-functions=64", "-falign-loops=32", "-fno-integrated-as", "-save-temps", "-pipe"],
    ["-fharden-compares", "-fharden-conditional-branches", "-fharden-compares -fharden-conditional-branches"],
    ["-D_FORTIFY_SOURCE=1", "-D_FORTIFY_SOURCE=2", "-D_FORTIFY_SOURCE=3"],
    ["-frounding-math", "-ftrapping-math", "-ffp-contract=off", "-fmath-errno", "-fno-math-errno"],
    ["-fvisibility=hidden", "-fvisibility=protected", "-ftls-model=initial-exec", "-fcommon", "-fno-common"],
    ["-fsanitize=address", "-fsanitize=undefined", "-fsanitize=thread", "-fsanitize=leak", "-fsanitize=undefined -fsanitize-undefined-trap-on-error", "-fsanitize-coverage=trace-pc -DCOVERED"],
    ["-mretpoline", "-mlvi-cfi", "-mlvi-hardening", "-mseses", "-mspeculative-load-hardening", "-mbranches-within-32B-boundaries"],
    ["-fkeep-static-functions -fkeep-inline-functions", "-fkeep-static-consts", "-femit-all-decls", "-fkeep-persistent-storage-variables", "-fmin-function-alignment=32", "-frecord-gcc-switches", "-fno-ident"],
    ["-mincoming-stack-boundary=3", "-mno-tls-direct-seg-refs", "-mno-direct-extern-access", "-fstrict-volatile-bitfields"],
    ["-flto", "-fuse-ld=bfd", "-Wl,-z,now", "-Wl,--as-needed", "-s"],
]
# Only Clang has these, so GCC does without them.
CLANGS = {"-mretpoline", "-mlvi-cfi", "-mlvi-hardening", "-mseses", "-mspeculative-load-hardening", "-mbranches-within-32B-boundaries", "-femit-all-decls", "-fkeep-persistent-storage-variables"}
HOOKS = """void __attribute__((no_instrument_function)) __cyg_profile_func_enter(void *a, void *b) { }
void __attribute__((no_instrument_function)) __cyg_profile_func_exit(void *a, void *b) { }
"""
COVERED = "void __sanitizer_cov_trace_pc(void) { }\n"


# The first needs `(float) sin((double) x)` to become `sinf(x)`, which an option about exceptions rightly stops. The second reads past its array, and Clang's
# crashes as well. The third looks for a function that only the optimizer can leave out.
NOT_THESE = {"20030125-1.c", "921202-1.c", "compare-fp-3.c"}


def run(words, folder, seconds):
    try:
        r = subprocess.run(words, cwd=folder, stdin=subprocess.DEVNULL, capture_output=True, timeout=seconds)
        return r.returncode, r.stdout, r.stderr.decode(errors="replace")
    except subprocess.TimeoutExpired: return "timeout", b"", ""


def programs():
    known = {line.split()[0] for name in ("torture_known.txt",) for line in open(f"{ROOT}/tests/{name}") if line.strip() and not line.startswith("#")}
    for path in sorted(glob.glob(ROOT + "/tests/run/*.c") + glob.glob(SUITES + "/c-testsuite/tests/single-exec/*.c") + glob.glob(TORTURE + "/*.c") + glob.glob(TORTURE + "/ieee/*.c")):
        name = os.path.basename(path)
        if name in known or name[:-2] in known or name in NOT_THESE: continue
        head = open(path, errors="replace").read()
        own = re.match(r"/\* npkcee: (.*?) \*/", head)
        options = own[1].split() if own else []
        torture = path.startswith(TORTURE)
        if torture:
            for said in re.findall(r"dg-(?:additional-)?options {? ?\"(.*?)\"", head): options += [o for o in said.split() if o in ("-fwrapv", "-fgnu89-inline") or o.startswith(("-std=", "-D"))]
            if not any(o.startswith("-std=") for o in options): options.append("-std=gnu17")
            options.append("-fpermissive")                                   # they're from when C had fewer rules
        wanted = open(path + ".expected", "rb").read() if os.path.exists(path + ".expected") else None
        yield path, options, wanted


def build_and_run(cc, path, options, folder):
    extra = []
    for flag, text in ("-DHOOKS", HOOKS), ("-DCOVERED", COVERED):
        if flag in options:
            name = f"{folder}/{flag[2:]}.c"
            if not os.path.exists(name): open(name, "w").write(text); run(["gcc", "-O1", "-c", name, "-o", name[:-2] + ".o"], folder, 30)
            extra.append(name[:-2] + ".o")
    own = tempfile.mkdtemp(dir=folder)
    out = own + "/program"
    libraries = [o for o in options if o.startswith("-l")]
    code, _, err = run([cc, "-w", *(o for o in options if o not in libraries), "-I" + os.path.dirname(path), path, *extra, "-o", out, *libraries, "-lm"], own, 120)
    if code: return "doesn't compile", b"", err
    return run([out], own, 40)


def one(path, own, wanted, mix, folder):
    options = own + mix
    code, said, err = build_and_run(ROOT + "/build/npkcee", path, options, folder)
    if code == 0 and (wanted is None or said == wanted.split(b"\n--stderr--\n")[0]): return ""
    what = f"{code}, {err[:300] if code else ''}" if code else "prints something else"
    code, said, err = build_and_run("gcc", path, [o for o in options if o not in CLANGS], folder)
    also = "and GCC's goes" if code == 0 and (wanted is None or said == wanted.split(b"\n--stderr--\n")[0]) else "GCC's doesn't go either"
    return f"{also}: {os.path.relpath(path, ROOT)} {' '.join(options)}: {what}"


def main():
    many, seed = int(sys.argv[1]) if len(sys.argv) > 1 else 400, int(sys.argv[2]) if len(sys.argv) > 2 else 1
    r = random.Random(seed)
    there = list(programs())
    bad = both = 0
    with tempfile.TemporaryDirectory(prefix="npkcee-mixes-") as folder, concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
        jobs = []
        for _ in range(many):
            path, own, wanted = r.choice(there)
            mix = [r.choice(LEVELS)]
            for line in sorted(r.sample(range(len(CHOICES)), r.randrange(1, 7))): mix += r.choice(CHOICES[line]).split()
            jobs.append(pool.submit(one, path, own, wanted, mix, folder))
        for job in jobs:
            said = job.result()
            if said.startswith("and"): bad += 1; print(said, flush=True)
            elif said: both += 1; (print(said, flush=True) if "--both" in sys.argv else None)
    print(f"{many} programs with mixes of options: {bad} go wrong, and {both} don't go with GCC either")
    return bad > 0


if __name__ == "__main__": sys.exit(main())
