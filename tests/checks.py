#!/usr/bin/env python3
"""What -fsanitize= finds in the programs of tests/checks, against Clang and GCC.

    tests/checks.py [FILE.c...]

A file's `// options:` lines say how it's compiled, one way each, and with `only=` which compiler has that. The program is run for each `T(NUMBER, ...)` in it, with that number, and what
the checks say is compared: the line, and the words but for addresses. npkcee's program has to say what Clang's does or what GCC's does. A case
where all three differ is in DIFFERENT, with what's right. In a file with `// found by NUMBER` behind some lines, those are what has to be found, and nothing else: then nobody else is asked.
"""
import concurrent.futures, glob, os, re, shutil, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
COMPILERS = {"npkcee": ROOT + "/build/npkcee", "clang": "clang-20", "gcc": "gcc"}
# What npkcee's program has to say where it's right to say something else than both.
DIFFERENT = {
    ("rules.c", 49): r"index 3 out of bounds for type 'short\[\]'",         # the three write such a type in three ways
    ("rules.c", 54): r"index 4 out of bounds for type 'int\[\*\]'",         # and this one too
    ("unsigned.c", 11): r"index 4 out of bounds for type 'int\[0\]'",
    ("rules.c", 84): r"load of misaligned address ADDRESS for type 'struct S'",         # neither looks at a struct that's copied
    ("inner.c", 1): r"^fine$",
    ("inner_heap.c", 1): r"^fine$",
    ("inner.c", 2): r"^18: call to function .* through pointer to incorrect function type 'int \(\*\)\(int\)'",
}


def written(text):
    """What a file itself says of its cases: for each number, the lines of which one has to be found."""
    lines = {}
    for at, line in enumerate(text.split("\n"), 1):
        if m := re.search(r"// found by (\d+)$", line):
            lines.setdefault(int(m[1]), []).append(at)
    return lines


def build(way):
    compiler, path, options, out = way
    r = subprocess.run([COMPILERS[compiler], "-w", *options, path, "-o", out], capture_output=True, text=True)
    return r.returncode == 0 or r.stdout + r.stderr


def found(job):
    out, number = job
    # Where the kernel mixes the addresses more than the libraries for threads and memory expect, they start the program again without that.
    try:
        r = subprocess.run([out, str(number)], capture_output=True, timeout=60, env={**os.environ, "ASAN_OPTIONS": "detect_leaks=1", "TSAN_OPTIONS": "atexit_sleep_ms=200", "LC_ALL": "C"})
    except subprocess.TimeoutExpired:
        return ["it takes too long"]
    said = set()
    for line in (r.stderr + r.stdout).decode(errors="replace").split("\n"):
        if "runtime error: " in line:
            where, what = line.split("runtime error: ", 1)
            said.add(re.search(r":(\d+):\d+: $", where)[1] + ": " + what)
        elif line.startswith("SUMMARY: ") and "Undefined" not in line:
            # The kind of mistake, the line and the function. What's in one of the library's own functions has no line.
            what = re.sub(r" \(.*?\)( \(BuildId: \w+\))?", "", line[9:])
            place = re.search(r"([^/ ]+\.c):(\d+)", what)
            said.add(" ".join(what.split()[:2]) + (" line " + place[2] if place and place[1] in out else ""))
        elif line in ("fine", "takes"):
            said.add(line)
    return sorted(re.sub(r"0x[0-9a-f]+", "ADDRESS", re.sub(r" \[", "[", re.sub(r"\b(long|short) int\b", r"\1", s))) for s in said)


def main():
    paths = [os.path.abspath(p) for p in sys.argv[1:]] or sorted(glob.glob(ROOT + "/tests/checks/*.c"))
    folder = tempfile.mkdtemp(prefix="npkcee-checks-")
    ways, numbers = [], {}
    for path in paths:
        text = open(path).read()
        numbers[path] = sorted({int(n) for n in re.findall(r"\bT\((\d+)[,)]", text)})
        for k, options in enumerate(re.findall(r"^// options: (.*)$", text, re.M)):
            for compiler in COMPILERS:
                only = re.search(r" only=(\w+)$", options)
                if only and compiler not in ("npkcee", only[1]) or compiler == "gcc" and "-fsanitize=memory" in options:
                    continue
                words = [w.replace(",function", "") if compiler == "gcc" else w for w in options.split() if not (w.startswith("only=") or compiler == "gcc" and w == "-fno-sanitize=function")]
                ways.append((compiler, path, words, f"{folder}/{os.path.basename(path)}.{k}.{compiler}"))
    wrong = checked = 0
    with concurrent.futures.ThreadPoolExecutor(max(4, (os.cpu_count() or 4) // 2)) as pool:
        for way, good in zip(ways, pool.map(build, ways)):
            if good is not True:
                print(f"{way[0]} doesn't compile {os.path.basename(way[1])} with {' '.join(way[2])}:\n{good[:2000]}")
                shutil.rmtree(folder)
                sys.exit(1)
        jobs = [(way[3], n) for way in ways for n in numbers[way[1]]]
        said = dict(zip(jobs, pool.map(found, jobs)))
    for compiler, path, options, out in ways:
        if compiler != "npkcee":
            continue
        for n in numbers[path]:
            own = said[out, n]
            others = {c: said[out[:-6] + c, n] for c in ("clang", "gcc") if (out[:-6] + c, n) in said}
            checked += 1
            if lines := written(open(path).read()):
                right = f"line {' or '.join(map(str, lines[n]))}" if n in lines else "fine"
                # The library can miss a race, once in some thousand runs.
                for _ in range(3):
                    if n in lines and own == ["fine"]: own = found((out, n))
                good = own == ["fine"] if n not in lines else own and own != ["fine"] and all(o == "fine" or o in [f"ThreadSanitizer: data line {at}" for at in lines[n]] for o in own)
                if good: continue
                others = {"right": right}
            if own in others.values() or own and re.search(DIFFERENT.get((os.path.basename(path), n), "$^"), own[0]):
                continue
            wrong += 1
            print(f"{os.path.basename(path)} {n}, {' '.join(options)}:\n    npkcee {own}" + "".join(f"\n    {c:6} {o}" for c, o in others.items()))
    shutil.rmtree(folder)
    print(f"{checked} cases for the checks, {wrong} wrong")
    sys.exit(wrong > 0)


if __name__ == "__main__":
    main()
