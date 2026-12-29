#!/usr/bin/env python3
"""Stop npkcee at any moment, and see that nothing is left behind.

    tests/stopping.py [ROUNDS]

INT, TERM and HUP, to npkcee alone as make sends them and to all that it runs as Ctrl-C does, at ROUNDS
moments (6 of them if nothing is said) from its start to its end. It has to end by the signal, at once,
with no folder in $TMPDIR, no program that still runs, and no file that's half written. One that's all
there can stay: then the signal came when the work was done, and npkcee had only its folder to clear.
"""
import concurrent.futures, glob, os, shutil, signal, subprocess, sys, tempfile, time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NPKCEE = ROOT + "/build/npkcee"
# Whoever started this may ignore some of them, as a shell does for `&`, and that goes on to what's started here.
for sig in signal.SIGINT, signal.SIGTERM, signal.SIGHUP:
    signal.signal(sig, signal.SIG_DFL)
rounds = int(sys.argv[1]) if len(sys.argv) > 1 else 6
# Every step of this takes some time, and none of them long.
PROGRAM = "".join(f"int f{i}(int *p, int n) {{ int s = {i}; for (int k = 0; k < n; k++) {{ s += p[k] * {i + 3}; if (s > {i * 7}) s ^= p[n - k]; }} return s; }}\n"
                  for i in range(150)) + "int main(void) { return 0; }\n"
# A linker that makes half a file and goes on for long, and one that doesn't want to stop.
SLOW = "#!/bin/sh\nfor a; do [ \"$last\" = -o ] && echo half > \"$a\"; last=$a; done\necho $$ > {0}/pid\nwhile :; do sleep 0.05; done\n"
DEAF = "#!/bin/sh\ntrap '' TERM INT HUP\necho $$ > {0}/pid\nwhile :; do sleep 0.05; done\n"
bad = []
count = 0


def check(what, fine, more=""):
    global count
    count += 1
    if not fine:
        bad.append(f"{what}: {more}")


def running(folder):
    """The programs that have something to do with `folder`."""
    found = []
    for path in glob.glob("/proc/[0-9]*/cmdline"):
        try:
            with open(path, "rb") as f:
                words = f.read().decode(errors="replace")
        except OSError:
            continue
        if folder in words:
            found.append(words.replace("\0", " ")[:100])
    return found


def stopped(words, sig, when, to_all=False, before="", stdin=None, stdout=None, text=PROGRAM, tools=(), whole={}):
    """How npkcee ended, what's left, and how long it took. `when` is seconds, or a file to wait for, and what's in `whole` is all of a file."""
    folder = tempfile.mkdtemp(prefix="npkcee-stopping-")
    os.mkdir(folder + "/tmp")
    for name, content in (("a.c", text), ("was.o", "as it was"), *tools):
        with open(f"{folder}/{name}", "w") as f:
            f.write(content.replace("{0}", folder))
        os.chmod(f"{folder}/{name}", 0o755)
    known = set(os.listdir(folder)) | {"pid"}
    p = subprocess.Popen(["sh", "-c", before + 'exec "$0" "$@"', NPKCEE, *(w.replace("{0}", folder) for w in words)], cwd=folder, env=dict(os.environ, TMPDIR=folder + "/tmp"),
                         stdin=stdin or subprocess.DEVNULL, stdout=stdout or subprocess.DEVNULL, stderr=subprocess.PIPE, start_new_session=True)
    if isinstance(when, str):
        limit = time.time() + 20
        while not (os.path.exists(f"{folder}/{when}") and os.path.getsize(f"{folder}/{when}")) and time.time() < limit:
            time.sleep(0.01)
    else:
        try:
            p.wait(when)
        except subprocess.TimeoutExpired:
            pass
    if p.poll() is None:
        (os.killpg if to_all else os.kill)(p.pid, sig)
    start = time.time()
    try:
        p.wait(20)
    except subprocess.TimeoutExpired:
        os.killpg(p.pid, signal.SIGKILL)
        p.wait()
    took = time.time() - start
    alive = running(folder)
    with open(folder + "/was.o") as f:
        same = f.read() == "as it was"
    made = sorted(set(os.listdir(folder)) - known)
    for i, name in enumerate(made):
        with open(folder + "/" + name, "rb") as f:
            if name in whole and f.read() != whole[name]:
                made[i] += ", but not all of it"
    result = p.returncode, os.listdir(folder + "/tmp"), alive, made, same, took
    for pipe in p.stdin, p.stdout, p.stderr:
        if pipe:
            pipe.close()
    shutil.rmtree(folder, ignore_errors=True)
    return result


WAYS = [["-O2", "a.c", "-o", "made"], ["-O2", "-c", "a.c", "-o", "made"]]
WORKERS = max(2, min(8, (os.cpu_count() or 2) // 2))


def undisturbed(_):
    folder = tempfile.mkdtemp(prefix="npkcee-stopping-")
    with open(folder + "/a.c", "w") as f:
        f.write(PROGRAM)
    start = time.time()
    subprocess.run([NPKCEE, *WAYS[0]], cwd=folder, check=True)
    shutil.rmtree(folder)
    return time.time() - start


def all_of(words):
    """What's in each file that it makes when nothing stops it."""
    folder = tempfile.mkdtemp(prefix="npkcee-stopping-")
    with open(folder + "/a.c", "w") as f:
        f.write(PROGRAM)
    subprocess.run([NPKCEE, *words], cwd=folder, check=True)
    whole = {}
    for name in set(os.listdir(folder)) - {"a.c"}:
        with open(folder + "/" + name, "rb") as f:
            whole[name] = f.read()
    shutil.rmtree(folder)
    return whole


def time_needed():
    """As many at once as there'll be, so that the last moments are close to the end."""
    with concurrent.futures.ThreadPoolExecutor(WORKERS) as pool:
        return max(pool.map(undisturbed, range(WORKERS)))


# Where the machine has other things to do, that can be out of date a minute later, and every signal comes too late. Then it's measured again.
TRIES = 4
with concurrent.futures.ThreadPoolExecutor(WORKERS) as pool:
    whole = [all_of(way) for way in WAYS]
    for _ in range(TRIES):
        length = time_needed()
        jobs = [(way, sig, length * (i + 0.5) / rounds, to_all) for i in range(rounds) for sig in (signal.SIGINT, signal.SIGTERM, signal.SIGHUP) for to_all in (False, True) for way in WAYS]
        early = 0
        for job, (code, left, alive, made, same, took) in zip(jobs, pool.map(lambda job: stopped(*job, whole=whole[WAYS.index(job[0])]), jobs)):
            what = f"{job[1].name} after {job[2]:.2f} s{' to all' if job[3] else ''}, {' '.join(job[0])}"
            early += code == -job[1]
            check(what, code in (0, -job[1]) and not left and not alive and made in ([["made"]] if code == 0 else [["made"], []]) and took < 5, f"status {code}, in $TMPDIR {left}, running {alive}, made {made}, {took:.1f} s")
        if early > len(jobs) / 3:
            break
    check("most are stopped before they're done", early > len(jobs) / 3, f"{early} of {len(jobs)}")

# What -save-temps has left by then is all there, and so is a .dwo. With -c there's either that and the object file, or nothing.
APART = ["-O2", "-g", "-gsplit-dwarf", "-fdebug-compilation-dir=/here", "a.c", "-o", "made"]
for words, parts in (["-O2", "-save-temps", "a.c", "-o", "made"], 4), (APART, 2), (APART + ["-c"], 2):
    whole = all_of(words)
    with concurrent.futures.ThreadPoolExecutor(WORKERS) as pool:
        for _ in range(TRIES):
            jobs = [(sig, 1.4 * length * (i + 0.5) / rounds, to_all) for i in range(rounds) for sig in (signal.SIGINT, signal.SIGTERM) for to_all in (False, True)]
            results = list(pool.map(lambda job: stopped(words, *job, whole=whole), jobs))
            for (sig, when, to_all), (code, left, alive, made, same, took) in zip(jobs, results):
                fine = set(made) <= set(whole) and ("made" in made or code != 0) and (len(made) in (0, 2) or "-c" not in words)
                check(f"{sig.name} after {when:.2f} s{' to all' if to_all else ''}, {' '.join(words)}", code in (0, -sig) and not left and not alive and fine, f"status {code}, in $TMPDIR {left}, running {alive}, made {made}")
            halfway = "-save-temps" not in words or any(0 < len(made) < 4 for _, _, _, made, _, _ in results)
            if halfway:
                break
            length = time_needed()
        check("some of those are stopped halfway", len(whole) == parts and halfway, str([made for _, _, _, made, _, _ in results]))

SMALL = "int main(void) { return 0; }\n"
LONG = "".join(f"int a_function_with_a_name_of_some_length_{i}(int);\n" for i in range(20000))
slow, deaf = ("slow", SLOW), ("deaf", DEAF)
code, left, alive, made, same, took = stopped(["a.c", "--ld-path={0}/slow", "-o", "made"], signal.SIGTERM, "pid", text=SMALL, tools=[slow])
check("half of a file is taken away", (code, left, made) == (-15, [], []) and took < 5, f"{code} {left} {made} {took:.1f}")
code, left, alive, made, same, took = stopped(["a.c", "--ld-path={0}/deaf", "-o", "made"], signal.SIGTERM, "pid", text=SMALL, tools=[deaf])
check("a linker that won't stop has to", (code, left, [a for a in alive if "deaf" in a]) == (-15, [], []) and took < 10, f"{code} {left} {alive} {took:.1f}")
code, left, alive, made, same, took = stopped(["a.c", "--ld-path={0}/deaf", "-o", "was.o"], signal.SIGTERM, "pid", text=SMALL, tools=[deaf])
check("a file that nothing was written to stays", code == -15 and same, f"{code} {same}")
code, left, alive, made, same, took = stopped(["-O2", "-c", "a.c", "-o", "/dev/null"], signal.SIGTERM, length / 4)
check("/dev/null stays", os.path.exists("/dev/null") and not left, str(left))
# What whoever started npkcee ignores, as the shell does for `&` in a script and `nohup` does, stops nothing.
# LLVM's programs would take the file away and say that all went well.
with concurrent.futures.ThreadPoolExecutor(WORKERS) as pool:
    jobs = [(name, to_all, length * (i + 0.5) / rounds) for name in ("INT", "HUP") for to_all in (False, True) for i in range(rounds)]
    results = pool.map(lambda job: stopped(["-O2", "-c", "a.c", "-o", "made"], getattr(signal, "SIG" + job[0]), job[2], job[1], before=f"trap '' {job[0]}; "), jobs)
    for (name, to_all, when), (code, left, alive, made, same, took) in zip(jobs, results):
        check(f"{name} is ignored, after {when:.2f} s{' to all' if to_all else ''}", (code, left, made) == (0, [], ["made"]), f"{code} {left} {made}")
# Where npkcee itself waits: for what's typed, and for someone who reads.
code, left, alive, made, same, took = stopped(["-c", "-x", "c", "-", "-o", "made"], signal.SIGINT, 0.5, stdin=subprocess.PIPE)
check("waiting for what's typed", (code, left, made) == (-2, [], []) and took < 5, f"{code} {left} {made} {took:.1f}")
code, left, alive, made, same, took = stopped(["-E", "a.c"], signal.SIGTERM, 1.5, stdout=subprocess.PIPE, text=LONG)
check("waiting for a reader", (code, left) == (-15, []) and took < 5, f"{code} {left} {took:.1f}")

for b in bad:
    print(b)
print(f"{count} times that npkcee was stopped, {len(bad)} wrong")
sys.exit(len(bad) > 0)
