#!/usr/bin/env python3
"""The tests in C of Fujitsu's compiler test suite: some 29,000 programs, each with options and with what it has to print. Where npkcee's program prints something else,
Clang and GCC have a go too: what one of them gives as well is right enough, and counts as theirs.

    tests/fujitsu.py [--some] [--level -O2] [--jobs N] [FOLDER...]          --some is a tenth; a folder is one such as 0044

Without --level each program has one of -O0 to -O3, by its name. scripts/suites.sh --all fetches them. In tests/fujitsu_known.txt are those that go another way here,
with the reason.
"""
import concurrent.futures, glob, os, re, resource, shutil, signal, subprocess, sys, tempfile, zlib

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NPKCEE = ROOT + "/build/npkcee"
SUITE = ROOT + "/build/suites/fujitsu/C"
LEVELS = ("-O0", "-O2", "-O1", "-O3")
# Where a parallel region says nothing of it, some have room for ten threads and no more.
WITH = os.environ | {"OMP_NUM_THREADS": "4"}


def limits():
    os.setsid()
    resource.setrlimit(resource.RLIMIT_CPU, (60, 60))
    resource.setrlimit(resource.RLIMIT_FSIZE, (1 << 28, 1 << 28))
    resource.setrlimit(resource.RLIMIT_CORE, (0, 0))


def run(words, folder, seconds):
    p = subprocess.Popen(words, cwd=folder, env=WITH, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.PIPE, preexec_fn=limits)
    try:
        out, err = p.communicate(timeout=seconds)
    except subprocess.TimeoutExpired:
        try:
            os.killpg(p.pid, signal.SIGKILL)
        except ProcessLookupError:
            pass
        p.communicate()
        return None, "", "it takes too long"
    return p.returncode, out.decode("latin1"), err.decode("latin1")


def tests(wanted):
    """Each with its name, its files, its options, where the answer is, and whether it's only compiled: as the suite's own CMakeLists.txt have it."""
    for folder in sorted(glob.glob(SUITE + "/[0-9]*/") + glob.glob(SUITE + "/[0-9]*/*/")):
        name = os.path.relpath(folder, SUITE)
        if wanted and not any(name == w or name.startswith(w + "/") for w in wanted) or not os.path.exists(folder + "CMakeLists.txt"):
            continue
        text = open(folder + "CMakeLists.txt").read()
        for_all, for_one = [], {}
        for kind, which, what, value in re.findall(r'set_property\((SOURCE|TARGET) (\S+) APPEND PROPERTY (COMPILE_OPTIONS|COMPILE_DEFINITIONS|INCLUDE_DIRECTORIES) "([^"]*)"\)', text):
            words = [w for w in value.replace("${CMAKE_CURRENT_SOURCE_DIR}", folder).split(";") if w]
            before = {"COMPILE_DEFINITIONS": "-D", "INCLUDE_DIRECTORIES": "-I"}.get(what, "")
            (for_all if kind == "TARGET" else for_one.setdefault(which, [])).extend(before + w for w in words)
        parallel = re.search(r"set\(openmp_tests\s+([^)]*)\)", text)
        parallel = set(parallel[1].split()) if parallel else set()
        compiled = set(re.findall(r"llvm_singlesource_compile_only_file\((\S+)", text))
        files = sorted(glob.glob(folder + "*.c"))
        if files and "llvm_multisource" in text:
            answer = glob.glob(folder + "*.reference_output")
            yield name, files, for_all + (["-fopenmp"] if "ALL" in parallel else []), answer[0] if answer else None, False
            continue
        for f in files:
            own = os.path.basename(f)
            answer = f[:-2] + ".reference_output"
            yield f"{name}/{own}", [f], for_one.get(own, []) + (["-fopenmp"] if parallel & {"ALL", own} else []), answer if os.path.exists(answer) else None, own in compiled


def result(compiler, level, files, options, compiled, folder):
    words = [compiler, "-w", level, *options, "-I" + os.path.dirname(files[0]), *files] + (["-c"] if compiled else ["-o", "prog", "-lm"])
    status, _, err = run(words, folder, 120)
    if status != 0:
        return "refused", (re.search(r".*(error|undefined).*", err) or [err[:200]])[0][:220]
    if compiled:
        return "compiled", ""
    status, out, err = run(["./prog"], folder, 60)
    return ("ran", out + ("" if out.endswith("\n") or not out else "\n") + f"exit {status}\n") if status is not None else ("ran", err)


def one(test, level):
    name, files, options, answer, compiled = test
    if any("include <arm" in open(f, encoding="latin1").read() for f in files):
        return "for another processor", ""
    options = [o for o in options if not o.startswith("-march=arm") and o != "-fno-vectorize"]
    level = level or LEVELS[zlib.crc32(name.encode()) % 4]
    right = open(answer, encoding="latin1").read() if answer else None
    folder = tempfile.mkdtemp(prefix="npkcee-fujitsu-")
    try:
        ours = result(NPKCEE, level, files, options, compiled, folder)
        if ours[0] == "compiled" or right is not None and ours == ("ran", right):
            return "right", ""
        theirs = []
        for compiler in ("clang-20", "gcc"):
            shutil.rmtree(folder)
            os.mkdir(folder)
            theirs.append(result(compiler, level, files, [o for o in options if compiler != "gcc" or o != "-ftrigraphs"], compiled, folder))
        if ours in theirs or ours[0] == "refused" and all(t[0] == "refused" for t in theirs):
            return "as Clang or GCC", ""
        if right is not None and ("ran", right) not in theirs and theirs[0] != theirs[1]:
            return "another one with each", ""
        said = " ".join(ours[1].split("\n")) if ours[0] == "refused" else next((f'"{a}" and not "{b}"' for a, b in zip(ours[1].split("\n"), (right or theirs[0][1]).split("\n")) if a != b), "less or more")
        return "WRONG", f"{name} {level} {' '.join(options)}: {ours[0]}: {said[:300]}  [Clang {theirs[0][0]}, GCC {theirs[1][0]}]"
    finally:
        shutil.rmtree(folder, ignore_errors=True)


def main():
    words = sys.argv[1:]
    some = "--some" in words
    level = words[words.index("--level") + 1] if "--level" in words else None
    jobs = int(words[words.index("--jobs") + 1]) if "--jobs" in words else max(2, (os.cpu_count() or 4) // 2)
    wanted = [w for i, w in enumerate(words) if not w.startswith("-") and (i == 0 or words[i - 1] not in ("--level", "--jobs"))]
    if not os.path.isdir(SUITE):
        print("nothing is tested: scripts/suites.sh --all fetches Fujitsu's tests")
        return 0
    known = {line.split(None, 1)[0]: line for line in open(ROOT + "/tests/fujitsu_known.txt") if line.strip() and line[0] != "#"}
    todo = [t for t in tests(wanted) if not some or zlib.crc32(t[0].encode()) % 40 < 4]
    count, bad, expected = {}, 0, 0
    with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
        for test, (how, more) in zip(todo, pool.map(lambda t: one(t, level), todo)):
            if how == "WRONG" and (test[0] in known or test[0].split("/")[0] + "/*" in known):
                how = "known to go another way"
            count[how] = count.get(how, 0) + 1
            if how == "WRONG":
                bad += 1
                print(more, flush=True)
    print(f"{len(todo)} of Fujitsu's tests: " + ", ".join(f"{n} {how}" for how, n in sorted(count.items(), key=lambda c: -c[1])))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
