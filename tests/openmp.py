#!/usr/bin/env python3
"""OpenMP. First random loops that threads share out, in programs that see by themselves whether each turn was done once and with the right values, and random regions
in each other, where it's about who has which variable, beside GCC. Then the tests of GCC 15: those of libgomp, which are programs that stop when something is wrong, and those that are only compiled, which npkcee has to take or refuse as GCC does.

    tests/openmp.py [--some] [NAME...]         --some is a quarter of GCC's
    tests/openmp.py --loops COUNT [SEED]
    tests/openmp.py --shares COUNT [SEED]

GCC's are fetched by scripts/suites.sh. A program counts if GCC compiles it and it ends well here. Then npkcee's has to end well too, or npkcee says that it doesn't have
what the test needs: how many those are is printed, and there may not be more than MOST. Of the others, tests/openmp_known.txt has those where the two don't agree.
"""
import concurrent.futures, glob, os, random, re, shutil, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path[:0] = [ROOT + "/tests", ROOT + "/tests/tools"]
import regions

NPKCEE = ROOT + "/build/npkcee"
TESTS = ROOT + "/build/suites/gcc15-tests"
SUITE = TESTS + "/libgomp/testsuite"
SOURCES = TESTS + "/gcc/testsuite"
KNOWN = ROOT + "/tests/openmp_known.txt"
MOST = 0
# Tasks that read a variable which the thread that made them goes on to change: what comes of it depends on who's first.
RACES = {"pr80809-1.c", "pr80809-2.c", "pr80809-3.c", "task-reduction-1.c"}
# What isn't one program in C for this machine and its processor.
SKIP = re.compile(r"dg-require-effective-target (offload|omp_usm|non_shared_as|hwloc|vect_simd_clones|tls_runtime_x|avx)|dg-do (compile|link|preprocess)|dg-shouldfail|oacc|dg-skip-if \"\" \{ \*-\*-\* \}")


def run(words, folder, seconds):
    try:
        # Threads that wait don't use the processor, which others here can need.
        env = {**os.environ, "OMP_NUM_THREADS": "4", "GOMP_SPINCOUNT": "0", "LC_ALL": "C"}
        r = subprocess.run(words, capture_output=True, cwd=folder, timeout=seconds, env=env)
    except subprocess.TimeoutExpired:
        return None, "it takes too long"
    return r.returncode, (r.stdout + r.stderr).decode(errors="replace")


def one(path):
    text = open(path, errors="replace").read()
    if SKIP.search(text) or os.path.basename(path) in RACES:
        return path, "not here", ""
    options = ["-w", "-O2"]
    for m in re.finditer(r"dg-(?:additional-)?options \"(.*?)\"([^\n]*)", text):
        if "target" not in m[2] or re.search(r"x86_64|i\?86", m[2]):
            options += m[1].split()
    if not any(o.startswith("-std") for o in options):
        options.append("-std=gnu23")                            # what GCC 15 has if nobody says
    more = [os.path.join(os.path.dirname(path), f) for m in re.findall(r"dg-additional-sources \"?(.*?)\"? \}", text) for f in m.split()]
    folder = tempfile.mkdtemp(prefix="npkcee-openmp-")
    try:
        for compiler in ("gcc", NPKCEE):
            code, said = run([compiler, "-fopenmp", *options, path, *more, "-lm", "-o", folder + "/a"], folder, 300)
            if code != 0:
                if compiler == "gcc":
                    return path, "not here", ""
                wants = re.search(r"npkcee (?:has no|can't|can only|only) .*", said)
                return path, "refused" if wants else "WRONG", wants[0] if wants else said[:600]
            code, said = run([folder + "/a"], folder, 60)
            if code != 0:
                if compiler == "gcc":
                    return path, "not here", ""
                return path, "WRONG", f"it ends with {code}: {said[:300]}"
            os.unlink(folder + "/a")
        return path, "right", ""
    finally:
        shutil.rmtree(folder, ignore_errors=True)


def taken(path):
    """Do both compilers take the file, or neither?"""
    text = open(path, errors="replace").read()
    options = ["-fopenmp", "-w", "-std=gnu23"]
    for m in re.finditer(r"dg-(?:additional-)?options \"(.*?)\"", text):
        options += [o for o in m[1].split() if o.startswith(("-std", "-f", "-O", "-m")) and "dump" not in o]
    said = [run([cc, *options, "-c", path, "-o", "/dev/null"], "/", 120) for cc in ("gcc", NPKCEE)]
    if "a mistake in npkcee itself" in said[1][1] or said[1][0] is None:
        return path, "npkcee fails", said[1][1][:300]
    theirs, mine = (code == 0 for code, _ in said)
    if theirs == mine or "dg-do preprocess" in text:
        return path, "", ""
    return path, "npkcee refuses it" if theirs else "npkcee takes it", (re.findall(r"(?:error|sorry, unimplemented): .*", said[1 if theirs else 0][1]) or [""])[0][:160]


def sources(names, some):
    paths = [p for folder in ("gcc.dg/gomp", "c-c++-common/gomp") for p in sorted(glob.glob(f"{SOURCES}/{folder}/*.c"))]
    if names:
        paths = [p for p in paths if any(n in os.path.basename(p) for n in names)]
    if some:
        paths = paths[1::4]
    known = dict(line.split(": ", 1)[::-1] for line in open(KNOWN).read().split("\n") if ": " in line and not line.startswith("#"))
    wrong = 0
    with concurrent.futures.ThreadPoolExecutor(max(2, (os.cpu_count() or 4) // 4)) as pool:
        for path, how, why in pool.map(taken, paths):
            name = "/".join(path.split("/")[-3:])
            if how != known.get(name, "") or how == "npkcee fails":
                wrong += 1
                print(f"{how or 'both do the same with it now'}: {name}    {why}")
    print(f"{len(paths)} of GCC's sources with OpenMP that are only compiled, {wrong} not taken or refused as they should be")
    return wrong > 0


KINDS = ["int", "unsigned", "long", "unsigned long", "short", "signed char", "unsigned char", "long long", "__int128", "unsigned __int128", "_BitInt(70)", "unsigned _BitInt(200)"]
BITS = {"__int128": 128, "unsigned __int128": 128, "_BitInt(70)": 70, "unsigned _BitInt(200)": 200, "int": 32, "unsigned": 32, "long": 64, "unsigned long": 64, "short": 16, "signed char": 8, "unsigned char": 8, "long long": 64}
SHARES = ["", "", "schedule(static)", "schedule(static, 1)", "schedule(static, 3)", "schedule(dynamic)", "schedule(dynamic, 5)", "schedule(guided)", "schedule(guided, 4)", "schedule(auto)", "schedule(runtime)",
          "schedule(monotonic: dynamic, 2)", "schedule(nonmonotonic: guided)"]


def head(r, name, outer, outers, most):
    """The head of a loop, and that of one which only counts, as a text for C."""
    ty = r.choice(KINDS)
    signed = not ty.startswith("unsigned")
    room = 100 if BITS[ty] == 8 else 1000
    low = r.randint(-room // 2, room // 2) if signed else r.randint(0, room // 2)
    if r.random() < 0.1 and most == 60:                 # not where an inner loop can go on from it
        low = {8: -120, 16: -32760, 32: -2**31 + 5, 64: -2**62}.get(BITS[ty], -2**63 + 9) if signed else 0
    turns, step = r.choice([0, 1, 2, 3, r.randint(4, most)]), r.choice([1, 1, 1, 2, 3, r.randint(4, 9)])
    top = low + turns * step
    if BITS[ty] == 8 and top > 100:
        turns = max(0, (100 - low) // step)
        top = low + turns * step
    low, top = str(low), str(top)
    if BITS[ty] >= 64:
        low += "l"; top += "l"
    if outer and outers in ("int", "long", "short", "long long") and r.random() < 0.3:
        # As long as the outer one says.
        low, top, ty, step = f"{outer} - {r.randint(0, 9)}", f"{outer} + {r.randint(0, 9)}", outers, 1
    slack = r.randint(0, step - 1) if step > 1 else 0
    if r.random() < 0.35 and not (outer and outer in top):
        # Downwards.
        end = f"{low} - {slack}" if slack and signed and BITS[ty] < 64 and int(low) > -100 else low
        how = r.choice([f"{name}--", f"--{name}"]) if step == 1 else r.choice([f"{name} -= {step}", f"{name} = {name} - {step}", f"{name} += -{step}"])
        return f"{ty} {name} = {top}; {r.choice([f'{name} > {end}', f'{end} < {name}'])}; {how}"
    how = r.choice([f"{name}++", f"++{name}", f"{name} += 1"]) if step == 1 else r.choice([f"{name} += {step}", f"{name} = {name} + {step}", f"{name} = {step} + {name}"])
    test = r.choice([f"{name} < {top}", f"{top} > {name}"] + ([f"{name} != {top}"] if step == 1 and not (outer and outer in top) else []))
    return f"{ty} {name} = {low}; {test}; {how}"


def loops(seed):
    r = random.Random(seed)
    text = ["#include <stdio.h>", "#include <string.h>", "static int seen[200000]; static long keys[200000];", "int main(void) {"]
    for n in range(12):
        many = r.choice([1, 1, 1, 2, 2, 3])
        names = ["i", "j", "k"][:many]
        heads = []
        for m, name in enumerate(names):
            heads.append(head(r, name, names[m - 1] if m else "", heads[-1].split(f" {names[m - 1]} =")[0] if m else "", [60, 20, 9][many - 1]))
        varies = any(re.search(rf"= {n} -", h) for n in names for h in heads[1:])
        loop = " ".join(f"for ({h})" for h in heads)
        key = " * 31 + ".join(f"(unsigned long) {name}" for name in names)
        how = r.choice(["parallel for", "parallel for", "parallel for simd", "for", "taskloop", "teams distribute", "teams distribute parallel for", "simd", "parallel master taskloop"])
        words = [f"#pragma omp {how}"]
        if many > 1:
            words.append(f"collapse({many})")
        if "for" in how and "distribute" not in how:
            words.append("" if varies else r.choice(SHARES))
        # After a reduction in tasks that no threads are around, those of a later region can wait for each other forever. That's libgomp: GCC's programs stop there as well.
        adds = r.random() < 0.7 and how != "taskloop"
        if adds:
            words.append(r.choice(["reduction(+: sum)", "reduction(+: sum) reduction(max: most)", "reduction(+: sum) reduction(^: mixed)"]))
        both = "reduction(max" in words[-1]
        mixes = "reduction(^" in words[-1]
        last = "taskloop" not in how and r.random() < 0.4
        if last:
            words.append("lastprivate(last)")
        first = "loop" not in how.split()[-1:] and "simd" not in how and r.random() < 0.4
        if first:
            words.append("firstprivate(five)")
        body = f"long key = {key}; int at;\n#pragma omp atomic capture\nat = count++;\nkeys[at] = key;"
        if adds:
            body += " sum += key;" + (" if (key > most) most = key;" if both else "") + (" mixed ^= (unsigned long) key * 7;" if mixes else "")
        if last:
            body += " last = key;"
        if first:
            body += " if (five != 5) bad = 1;"
        if r.random() < 0.3:
            body += " if (key & 1) continue; other++;".replace("other++", "at = 0")
        inside = f"{loop} {{ {body} }}"
        # Some go from tile to tile, and some have something between them, which is done as often before the inner loop as after it.
        between = many > 1 and r.random() < 0.4
        tiles = not varies and r.random() < 0.3
        if between:
            at = r.randint(1, many - 1)
            only = tiles and at == many - 1 and r.random() < 0.5        # the innermost one is tiled
            change = f"\n#pragma omp {r.choice(['tile sizes', 'unroll partial'])}({r.randint(1, 9)})\n" if only else ""
            inside = f"{' '.join(f'for ({h})' for h in heads[:at])} {{ int was = {names[0]}; __atomic_fetch_add(&before, 1, 0); {change}{' '.join(f'for ({h})' for h in heads[at:])} {{ {body} }} if (was != {names[0]}) bad = 3; __atomic_fetch_add(&after, 1, 0); }}"
        elif tiles:
            tile = f"tile sizes({', '.join(str(r.randint(1, 9)) for _ in names)})" if many > 1 or r.random() < 0.7 else f"unroll partial({r.randint(1, 9)})"
            inside = f"#pragma omp {tile}\n{inside}"
        directive = " ".join(w for w in words if w)
        if how == "taskloop":
            directive += " shared(count, bad, before, after)"                 # there are no threads around it that would share them
        if how == "for":
            directive = "#pragma omp parallel\n" + directive
        # The same one after the other, and what the keys are then.
        again = f"{{ long key = {key}; int at = want++; seen[at] = 0; long *found = 0; for (int q = 0; q < count; q++) if (!used[q] && keys[q] == key) {{ found = &keys[q]; used[q] = 1; break; }} if (!found) bad = 2; wsum += key; if (key > wmost) wmost = key; wmixed ^= (unsigned long) key * 7; wlast = key; }}"
        text.append(f"  {{ int count = 0, want = 0, five = 5, bad = 0, before = 0, after = 0; unsigned long sum = 0, wsum = 0, mixed = 0, wmixed = 0; long most = -(1l << 62) * 2, wmost = most, last = 0, wlast = 0; static char used[200000]; memset(used, 0, sizeof used);")
        text.append(directive + "\n" + inside)
        text.append(f"  {loop} {again}")
        checks = ["bad", "count != want", "before != after"] + (["before > count", "count && !before"] if between else []) + (["sum != wsum"] if adds else []) + (["want && most != wmost"] if both else []) + (["mixed != wmixed"] if mixes else []) + (["want && last != wlast"] if last else [])
        text.append(f'  if ({" || ".join(checks)}) printf("loop {n}: %d, %d of %d turns, %ld for %ld, %ld for %ld\\n", bad, count, want, sum, wsum, last, wlast); }}')
    text.append("  return 0; }")
    return "\n".join(text) + "\n"


def try_loops(seed):
    folder = tempfile.mkdtemp(prefix="npkcee-openmp-")
    try:
        with open(folder + "/a.c", "w") as f:
            f.write(loops(seed))
        for level in ("-O0", "-O2"):
            code, said = run([NPKCEE, "-w", "-fopenmp", level, "a.c", "-o", "a"], folder, 300)
            if code == 0:
                code, said = run(["./a"], folder, 60)
            if code != 0 or said:
                return f"seed {seed} {level}: {said[:600]}"
        return ""
    finally:
        shutil.rmtree(folder, ignore_errors=True)


def all_loops(count, seed):
    with concurrent.futures.ThreadPoolExecutor(max(2, (os.cpu_count() or 4) // 4)) as pool:
        wrong = [w for w in pool.map(try_loops, range(seed, seed + count)) if w]
    print("\n".join(wrong[:5] + [f"{12 * count} random loops shared out, {len(wrong)} programs wrong"]))
    return bool(wrong)


class Shares(regions.Statements):
    """Some of the statements are in regions, and it's about who has which variable: everybody the same one, or each a copy, and what's left of that after it.
    One thread does it all, so it comes out the same every time."""

    def taken(self, chance, left, most=2):
        """Some of the names that are left, which then aren't any more."""
        some = [left.pop(self.r.randrange(len(left))) for _ in range(self.r.randint(1, most)) if left] if self.r.random() < chance else []
        return some

    def body(self, depth, own, read, write, shared, inside, target):
        for v in own:
            # On the line of the brace, so that a smaller program has it too.
            self.lines[-1] += f" {v} = {self.sum([n for n in read if n not in own])};"
        for _ in range(self.r.randint(1, 3)):
            if self.r.random() < (0.55 if depth < 5 else 0.1): self.region(depth, read, write, shared, inside, target)
            else: self.statement(depth, read, write, [])

    def region(self, depth, read, write, shared, inside, target):
        """`shared` are the ones that are everybody's here, `inside` says what this is in, and `target` whether that's for another device."""
        r = self.r
        kinds = ["simd", "task", "task", "parallel", "parallel", "parallel for", "critical"]
        if inside == "parallel": kinds += ["for", "for", "single", "master", "sections", "taskloop", "taskloop"]
        if not target: kinds += ["target", "target", "target parallel for", "target teams distribute parallel for", "target data", "target simd", "teams"]
        if inside in ("simd", "teams"): kinds = ["simd"] if inside == "simd" else ["parallel", "parallel for", "distribute", "distribute parallel for"]
        if inside in ("teams", "single", "critical", "for", "task"): kinds = [k for k in kinds if k != "teams"]
        if inside: kinds = [k for k in kinds if k != "teams"]
        kind = r.choice(kinds)
        loops = kind.split()[-1] in ("for", "simd", "distribute", "taskloop")
        words = kind.split()
        left = [v for v in write if v in shared] if words[0] in ("for", "single", "sections", "distribute", "taskloop") else list(write)
        clauses, copies, private, reduced, last = [], [], [], [], []
        if kind not in ("critical", "master", "target data"):
            private = self.taken(0.3, left)
            clauses += [f"private({', '.join(private)})"] * bool(private)
            if kind != "simd":
                copies = self.taken(0.4, left)
                clauses += [f"firstprivate({', '.join(copies)})"] * bool(copies)
            if words[-1] in ("for", "simd", "sections", "taskloop") or words[-1] == "parallel" or kind == "teams":
                reduced = self.taken(0.4, left, 1)
                clauses += [f"reduction({r.choice('+^|')}: {', '.join(reduced)})"] * bool(reduced)
            if words[-1] in ("for", "simd", "sections", "taskloop") and "distribute" not in kind:
                last = self.taken(0.3, left, 1)
                clauses += [f"lastprivate({', '.join(last)})"] * bool(last)
            if kind in ("task", "parallel", "taskloop", "teams"):
                more = self.taken(0.4, left)
                clauses += [f"shared({', '.join(more)})"] * bool(more)
        if words[0] == "target" and kind != "target data":
            maps = self.taken(0.4, left)
            clauses += [f"map({r.choice(['tofrom', 'to', 'always, tofrom'])}: {', '.join(maps)})"] * bool(maps)
            clauses += [r.choice(["defaultmap(tofrom: scalar)", "defaultmap(firstprivate: scalar)", "defaultmap(default)"])] * (r.random() < 0.3)
            clauses += ["map(x, y, z, s)"] * (r.random() < 0.3)
        if kind == "target data": clauses += [f"map(tofrom: {r.choice(write)})"]
        if kind == "teams": clauses += ["num_teams(1)"]
        if kind == "critical": clauses = [f"({self.fresh('alone')})"]
        r.shuffle(clauses)
        self.add(depth, f"#pragma omp {' '.join([kind] + clauses)}")
        # What's in here is as private as the innermost region says.
        mine = private + copies + reduced + last
        if words[0] in ("parallel", "teams") or "parallel" in words or "teams" in words: here = [v for v in write if v not in mine]
        elif kind in ("task", "taskloop") or words[0] == "target": here = []
        else: here = [v for v in shared if v not in mine]
        within = {"parallel": "parallel", "teams": "teams", "simd": "simd", "target": "", "target data": "data"}.get(kind, "simd" if words[-1] == "simd" else kind if kind in ("task", "critical") else "for")
        inner = target or words[0] == "target" and kind != "target data"
        now = [v for v in write if v not in reduced]
        see = [v for v in read if v not in reduced]
        fresh = private + last
        if loops:
            i = self.fresh("i")
            low, turns, step = r.randint(-3, 5), r.randint(1, 5), r.choice([1, 1, 2])
            self.add(depth, r.choice([f"for (int {i} = {low}; {i} < {low + turns * step}; {i} += {step}) {{", f"for (int {i} = {low + turns * step}; {i} > {low}; {i} -= {step}) {{"]))
            self.body(depth + 1, fresh, see + [i], now, here, within, inner)
        elif kind == "sections":
            self.add(depth, "{")
            for _ in range(r.randint(1, 3)):
                self.add(depth, "#pragma omp section")
                self.add(depth, "{")
                self.body(depth + 1, fresh, see, now, here, "for", inner)
                for v in reduced: self.add(depth + 1, f"{v} {clauses[[c.startswith('reduction') for c in clauses].index(True)][10]}= {self.sum(see)};")
                self.add(depth, "}")
        else:
            self.add(depth, "{")
            self.body(depth + 1, fresh, see, now, here, within, inner)
        if kind != "sections":
            for v in reduced: self.add(depth + 1, f"{v} {clauses[[c.startswith('reduction') for c in clauses].index(True)][10]}= {self.sum(see)};")
        self.add(depth, "}")
        # A task may be done at once or later, and may only use what's still there then.
        if kind == "task": self.add(depth, "#pragma omp taskwait")

    def text(self):
        for _ in range(self.r.randint(3, 6)):
            self.region(1, self.NUMBERS, self.NUMBERS, [], "", False)
            self.add(1, "show();")
        return self.program(True)


def all_shares(count, seed):
    alone = lambda words, folder, seconds: run(["env", "OMP_NUM_THREADS=1", *words], folder, seconds)
    with concurrent.futures.ThreadPoolExecutor(max(2, (os.cpu_count() or 4) // 4)) as pool:
        return regions.count(pool.map(lambda n: regions.beside_gcc(Shares(n).text(), n, ["-fopenmp"], alone), range(seed, seed + count)), "regions of OpenMP")


def main():
    names = [a for a in sys.argv[1:] if a and a != "--some"]
    if names[:1] == ["--loops"]:
        sys.exit(all_loops(int(names[1]), int(names[2]) if len(names) > 2 else 1))
    if names[:1] == ["--shares"]:
        sys.exit(all_shares(int(names[1]), int(names[2]) if len(names) > 2 else 1))
    bad = not names and all_loops(40, 1)
    bad = not names and all_shares(100, 1) or bad
    paths = [p for folder in ("libgomp.c", "libgomp.c-c++-common") for p in sorted(glob.glob(f"{SUITE}/{folder}/*.c"))]
    if "--some" in sys.argv:
        paths = paths[::4]
    if names:
        paths = [p for p in paths if any(n in os.path.basename(p) for n in names)]
    if not os.path.isdir(SOURCES):
        print("GCC's tests for OpenMP aren't here: scripts/suites.sh fetches them")
        sys.exit(bad)
    count = {"right": 0, "refused": 0, "WRONG": 0, "not here": 0}
    bad = sources(names, "--some" in sys.argv) or bad
    # Each has threads of its own.
    with concurrent.futures.ThreadPoolExecutor(max(2, (os.cpu_count() or 4) // 4)) as pool:
        for path, how, why in pool.map(one, paths):
            count[how] += 1
            if how == "WRONG" or how == "refused" and names:
                print(f"{os.path.relpath(path, SUITE)}: {how}: {why}")
            elif how == "refused" and "-v" in os.environ.get("SHOW", ""):
                print(f"{os.path.basename(path)}: {why}")
    print(f"{count['right']} of GCC's tests for OpenMP right, {count['refused']} need what npkcee doesn't have, {count['WRONG']} wrong ({count['not here']} aren't for here)")
    sys.exit(bad or count["WRONG"] > 0 or count["refused"] > MOST and not names)


if __name__ == "__main__":
    main()
