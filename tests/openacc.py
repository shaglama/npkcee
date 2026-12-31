#!/usr/bin/env python3
"""OpenACC. First random programs with regions, loops, data and reductions in each other, which have to print what GCC's do. Then the tests of GCC 15: those of
libgomp, which are programs that stop when something is wrong, and those that are only compiled, which npkcee has to take or refuse as GCC does.

    tests/openacc.py [--some] [NAME...]         --some is a quarter of GCC's
    tests/openacc.py --random COUNT [SEED]

GCC's are fetched by scripts/suites.sh, and count if GCC compiles them for this machine alone and they end well here. In tests/openacc_known.txt are those where the
two don't agree, with the reason.
"""
import concurrent.futures, glob, os, re, shutil, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path[:0] = [ROOT + "/tests", ROOT + "/tests/tools"]
import regions
from openmp import NPKCEE, TESTS, run

SUITE = TESTS + "/libgomp/testsuite"
SOURCES = TESTS + "/gcc/testsuite"
KNOWN = ROOT + "/tests/openacc_known.txt"
# What isn't one program in C for this machine and its processor.
SKIP = re.compile(r"dg-skip-if.*\"-DACC_MEM_SHARED=1\"|openacc_nvidia_accel_selected *} *}|dg-do run { target openacc_n|dg-do (compile|link)")
HOST = ["-DACC_MEM_SHARED=1", "-DACC_DEVICE_TYPE_host=1", '-DACC_DEVICE_TYPE="host"']
JOBS = max(2, (os.cpu_count() or 4) // 4)
os.environ["ACC_DEVICE_TYPE"] = "host"


def one(path):
    text = open(path, errors="replace").read()
    if SKIP.search(text):
        return path, "not here", ""
    options = ["-fopenacc", "-w", "-std=gnu23", "-I" + os.path.dirname(path), *HOST]
    for m in re.finditer(r"dg-(?:additional-)?options \"(.*?)\"", text):
        options += [o for o in m[1].split() if o.startswith(("-D", "-O", "-f", "-std")) and not o.startswith(("-foffload", "-fopt-info", "-fdump"))]
    more = [os.path.join(os.path.dirname(path), f) for m in re.findall(r"dg-additional-sources \"?(.*?)\"? \}", text) for f in m.split()]
    folder = tempfile.mkdtemp(prefix="npkcee-openacc-")
    try:
        for compiler in ("gcc", NPKCEE):
            code, said = run([compiler, "-O2", *options, path, *more, "-lm", "-o", folder + "/a"], folder, 300)
            if code != 0:
                return path, "not here" if compiler == "gcc" else "refused", re.sub(r".*?error: ", "", said, count=1, flags=re.S)[:200].split("\n")[0]
            code, said = run([folder + "/a"], folder, 60)
            if (code != 0) != ("dg-shouldfail" in text):
                return path, "not here" if compiler == "gcc" else "WRONG", f"it ends with {code}: {said[:300]}"
            os.unlink(folder + "/a")
        return path, "right", ""
    finally:
        shutil.rmtree(folder, ignore_errors=True)


def taken(path):
    """Do both compilers take the file, or neither?"""
    text = open(path, errors="replace").read()
    options = ["-fopenacc", "-w", "-std=gnu23"] + (["-fopenmp"] if "goacc-gomp" in path else [])
    for m in re.finditer(r"dg-(?:additional-)?options \"(.*?)\"", text):
        options += [o for o in m[1].split() if o.startswith(("-std", "-D", "-O", "-fopen", "-fno-open"))]
    said = [run([cc, *options, "-c", path, "-o", "/dev/null"], "/", 120) for cc in ("gcc", NPKCEE)]
    if "a mistake in npkcee itself" in said[1][1] or said[1][0] is None:
        return path, "npkcee fails", said[1][1][:300]
    theirs, mine = (code == 0 for code, _ in said)
    if theirs == mine:
        return path, "", ""
    return path, "npkcee refuses it" if theirs else "npkcee takes it", (re.findall(r"error: .*", said[1 if theirs else 0][1]) or [""])[0][:160]


class Program(regions.Statements):
    """Some of the statements are in regions of OpenACC."""

    def loop(self, depth, readable, writable, loops, levels, before="", clauses="", outside=(), adds=(), inner=None):
        """`levels` are the ones that a loop in here can still have, and `adds` the variables that a reduction can be about,
        here and in the loops in here."""
        r = self.r
        many = r.choice([1, 1, 2])
        names = [self.fresh("i") for _ in range(many)]
        # Some count with a variable of the function's, which is as it was after the loop.
        mine = [r.choice([True, True, bool(outside)]) for _ in names]
        used = []
        for k, own in enumerate(mine):
            if not own:
                left = [v for v in outside if v not in used and v not in loops]
                if left:
                    names[k] = r.choice(left)
                    used.append(names[k])
                else:
                    mine[k] = True
        words = [clauses]
        if many == 2:
            words.append(r.choice(["collapse(2)", "tile(2, 3)", "tile(*, 2)"]))
        own = []
        level = r.random()
        if levels and level < 0.5:
            word = r.choice(levels)
            words.append(word)
            levels = levels[levels.index(word) + 1:]
        elif level < 0.7:
            words.append("seq")
        elif level < 0.8:
            words.append("independent")
        if r.random() < 0.3 and writable:
            free = [v for v in writable if v not in loops and v not in used]
            if free:
                own = [r.choice(free)]
                words.append(f"private({own[0]})")
        free = [v for v in adds if v not in own and v not in used and v in writable]
        reduced = r.choice(free) if free and r.random() < 0.6 else ""
        op = r.choice(["+", "^", "|", "max", "min"])
        if reduced:
            words.append(f"reduction({op}: {reduced})")
        self.add(depth, f"#pragma acc {before}loop {' '.join(w for w in words if w)}")
        for k, name in enumerate(names):
            low, turns, step = r.randint(-3, 5), r.randint(0, 6), r.choice([1, 1, 2])
            ty = r.choice(["int ", "int ", "long "]) if mine[k] else ""
            head = r.choice([f"{ty}{name} = {low}; {name} < {low + turns * step}; {name} += {step}", f"{ty}{name} = {low + turns * step}; {name} > {low}; {name} -= {step}"])
            self.add(depth, f"for ({head})" + (" {" if k + 1 == many else ""))
        inside = [v for v in writable if v not in used and v != reduced and v not in own]
        read = [v for v in readable if v != reduced and v not in own and v not in used] + names
        for v in own:
            self.add(depth + 1, f"{v} = {self.sum(read)};")
        read, inside = read + own, inside + own
        self.statements(depth + 1, read, inside, loops + names)
        if r.random() < 0.4 and depth < 7:
            self.loop(depth + 1, read, inside, loops + names, levels, adds=adds if inner is None else inner, outside=[v for v in outside if v not in used and v not in own and v != reduced])
        if reduced:
            value = self.sum(read)
            self.add(depth + 1, f"{reduced} {op}= {value};" if op in "+^|" else f"{{ int v = {value}; if (v {'>' if op == 'max' else '<'} {reduced}) {reduced} = v; }}")
        self.add(depth, "}")

    def region(self, depth, numbers):
        r = self.r
        kind = r.choice(["parallel", "parallel", "serial", "kernels"])
        words = []
        left = list(numbers)
        r.shuffle(left)
        own = []
        if kind != "kernels":
            if r.random() < 0.4:
                own.append(left.pop()); words.append(f"private({own[0]})")
            if r.random() < 0.4:
                words.append(f"firstprivate({left.pop()})")
        for word in ("copy", "copyin", "present"):
            if r.random() < 0.25:
                words.append(f"{word}({left.pop()})")
        if r.random() < 0.3: words.append("copy(x, y) copyin(z[0:2])")
        if r.random() < 0.3: words.append(r.choice(["async", "async(1)", "wait", "wait(1, 2)", f"if({r.randint(0, 1)})", "default(present)"]))
        read = [v for v in numbers if v not in own]
        levels = ["gang", "worker", "vector"]
        # GCC's `serial` keeps what a loop's reduction comes to only if a clause names the variable.
        adds = [v for v in read if kind != "serial" or f"copy({v})" in words]
        if r.random() < 0.4:
            unnamed = [v for v in read if not any(v in w for w in words)]
            self.loop(depth, read, read, [], levels, before=kind + " ", clauses=" ".join(words), outside=unnamed, adds=unnamed, inner=adds)
            return
        reduced = ""
        if kind != "kernels" and r.random() < 0.3 and left:
            reduced = left.pop()
            words.append(f"reduction(+: {reduced})")
            read.remove(reduced)
        self.add(depth, f"#pragma acc {kind} {' '.join(words)}")
        self.add(depth, "{")
        for v in own:
            self.add(depth + 1, f"{v} = {self.sum(read)};")
        read += own
        for _ in range(r.randint(1, 3)):
            if r.random() < 0.6: self.loop(depth + 1, read, read, [], levels, outside=read, adds=adds)
            else: self.statement(depth + 1, read, read, [])
        if reduced: self.add(depth + 1, f"{reduced} += {self.sum(read)};")
        self.add(depth, "}")

    def text(self):
        r = self.r
        numbers = self.NUMBERS
        for _ in range(r.randint(3, 6)):
            kind = r.random()
            if kind < 0.6:
                self.region(1, numbers)
            elif kind < 0.85:
                v = r.choice(numbers)
                self.add(1, f"#pragma acc data {r.choice([f'copy({v})', f'copyin({v}) copy(x)', 'create(y) present(s)', 'copy(x[0:8], y[2:3]) default(present)'])}")
                self.add(1, "{")
                self.region(2, numbers)
                if r.random() < 0.5: self.add(2, f"#pragma acc update {r.choice(['self', 'device', 'host'])}({v})")
                self.region(2, numbers)
                self.add(1, "}")
            else:
                self.statement(1, numbers, numbers, [])
            if r.random() < 0.2: self.add(1, r.choice(["#pragma acc wait", "#pragma acc enter data copyin(x)", "#pragma acc wait(1) async(2)", "#pragma acc exit data delete(x) finalize"]))
            self.add(1, "show();")
        return self.program()


def all_random(count, seed):
    with concurrent.futures.ThreadPoolExecutor(JOBS) as pool:
        return regions.count(pool.map(lambda n: regions.beside_gcc(Program(n).text(), n, ["-fopenacc"], run), range(seed, seed + count)), "OpenACC")


def main():
    names = [a for a in sys.argv[1:] if a and a != "--some"]
    if names[:1] == ["--random"]:
        sys.exit(all_random(int(names[1]), int(names[2]) if len(names) > 2 else 1))
    bad = not names and all_random(100, 1)
    if not os.path.isdir(SUITE + "/libgomp.oacc-c-c++-common"):
        print("GCC's tests for OpenACC aren't here: scripts/suites.sh fetches them")
        sys.exit(bad)
    def those(root, *folders):
        paths = [p for f in folders for p in sorted(glob.glob(f"{root}/{f}/*.c")) if not names or any(n in os.path.basename(p) for n in names)]
        return paths[::4] if "--some" in sys.argv else paths
    known = dict(line.split(": ", 1)[::-1] for line in open(KNOWN).read().split("\n") if ": " in line and not line.startswith("#"))
    count = {"right": 0, "WRONG": 0, "refused": 0, "not here": 0, "taken": 0}
    with concurrent.futures.ThreadPoolExecutor(JOBS) as pool:
        for path, how, why in pool.map(taken, those(SOURCES, "gcc.dg/goacc", "c-c++-common/goacc", "c-c++-common/goacc-gomp")):
            name = "/".join(path.split("/")[-3:])
            count["taken"] += 1
            if how != known.get(name, "") or how == "npkcee fails":
                bad = True
                print(f"{how or 'both do the same with it now'}: {name}    {why}")
        for path, how, why in pool.map(one, those(SUITE, "libgomp.oacc-c", "libgomp.oacc-c-c++-common")):
            name = "/".join(path.split("/")[-2:])
            count[how] += 1
            if how in ("WRONG", "refused") and known.get(name) != how:
                bad = True
                print(f"{name}: {how}: {why}")
    print(f"{count['taken']} of GCC's sources with OpenACC that are only compiled, {count['right']} of its programs right, {count['refused']} refused, {count['WRONG']} wrong ({count['not here']} aren't for here)")
    sys.exit(bad)


if __name__ == "__main__":
    main()
