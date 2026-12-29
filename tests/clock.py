#!/usr/bin/env python3
"""What time it is, for __DATE__, __TIME__ and __TIMESTAMP__.

    tests/clock.py [ZONES [SEED]]

Headers that were written at many times, from 1901 to 2242 and just before and after the clocks change: in every time zone that
this machine has a file for (or ZONES of them), and by as many random rules in $TZ. npkcee has to say of each when that was as the C
library does, which GCC and Clang ask, and the time now is the clock's too. Then 500 files of a time zone are broken, and nothing
may come of that but another time.
"""
import calendar, concurrent.futures, os, random, shutil, subprocess, sys, tempfile, time

NPKCEE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "build", "npkcee")
FOLDER = os.environ.get("TZDIR") or "/usr/share/zoneinfo"
EARLY, LATE = -2 ** 31 + 1, 2 ** 33
seed = int(sys.argv[2]) if len(sys.argv) > 2 else 1
R = random.Random(seed)
zones = []
for d, _, files in os.walk(FOLDER):
    for name in files:
        with open(os.path.join(d, name), "rb") as f:
            if f.read(4) == b"TZif":
                zones.append(os.path.relpath(os.path.join(d, name), FOLDER))
zones.sort()
if len(sys.argv) > 1:
    zones = R.sample(zones, min(len(zones), int(sys.argv[1])))


def rule():
    def name():
        return R.choice(["EST", "ABCDEF", "<+05>", "<-0330>", "<A1-b>", "xyz"])

    def hours(most):
        return R.choice(["", "", "+", "-"]) + str(R.randint(0, most)) + R.choice(["", "", ":" + str(R.randint(0, 59)), f":{R.randint(0, 59):02}:{R.randint(0, 59):02}"])

    def change():
        day = R.choice([f"M{R.randint(1, 12)}.{R.randint(1, 5)}.{R.randint(0, 6)}", f"J{R.randint(1, 365)}", str(R.randint(0, 365))])
        return "," + day + R.choice(["", "/" + str(R.randint(0, 24)), "/" + hours(167).lstrip("+")])
    whole = R.choice(["", "", ":"]) + name() + hours(24)
    summer = R.choice(["", name() + R.choice(["", hours(24)])])
    days = R.choice([change() + change(), change() + change(), ""]) if summer else ""
    # Without the days it's as in the United States. The C library can have those from a file, and then it's New York's time for some.
    return whole + summer + days, whole + summer + (days or ",M3.2.0,M11.1.0" if summer else "")


def ahead(t):
    return calendar.timegm(time.localtime(t)) - int(t)


def times():
    """Some that say nothing, and the seconds around each change in between."""
    some = sorted(R.randint(EARLY, LATE) for _ in range(30)) + sorted(R.randint(0, 2 ** 31) for _ in range(20))
    found = list(some)
    for a, b in zip(some, some[1:]):
        b = min(b, a + 300 * 86400)
        if a < b and ahead(a) != ahead(b):
            while a + 1 < b:
                m = (a + b) // 2
                a, b = (m, b) if ahead(m) == ahead(a) else (a, m)
            found += [a - 1, a, b, b + 1]
    # In zones that count the odd seconds, the last second of some years is the 60th. npkcee calls it the 59th.
    return [t for t in found[:150] if time.localtime(t).tm_sec < 60]


# A name that's neither a file nor a rule is Greenwich's, and so is nothing.
jobs = []
for zone in zones + [":" + z for z in zones[::40]] + [os.path.join(FOLDER, z) for z in zones[::40]] + [rule() for _ in zones] + ["", ":", "garbage", "No/Where", "/no/such/file", "XYZ", "AB3", "<+5", "EST5EDT4,M3.2.0,M11.1.0", "zone.tab", "America", "/dev/zero", None]:
    zone, same = zone if isinstance(zone, tuple) else (zone, zone)
    if zone is None:
        os.environ.pop("TZ", None)
    else:
        os.environ["TZ"] = same
    time.tzset()
    then = times()
    jobs.append((zone, then, [time.asctime(time.localtime(t)) for t in then], ahead(time.time())))
top = tempfile.mkdtemp(prefix="npkcee-clock-")


def one(job):
    number, (zone, then, wanted, now) = job
    folder = f"{top}/{number}"
    os.mkdir(folder)
    for i, t in enumerate(then):
        with open(f"{folder}/{i}.h", "w") as f:
            f.write(f"{i} __TIMESTAMP__\n")
        os.utime(f"{folder}/{i}.h", (t, t))
    with open(folder + "/m.c", "w") as f:
        f.write("".join(f'#include "{i}.h"\n' for i in range(len(then))) + "now __DATE__ __TIME__\n")
    env = {k: v for k, v in os.environ.items() if k not in ("TZ", "SOURCE_DATE_EPOCH")}
    if zone is not None:
        env["TZ"] = zone
    before = int(time.time())
    r = subprocess.run([NPKCEE, "-E", "-P", "m.c"], cwd=folder, env=env, capture_output=True, text=True, timeout=60)
    clock = [time.strftime('now "%b %e %Y" "%H:%M:%S"', time.gmtime(t + now)) for t in range(before - 1, int(time.time()) + 1)]          # a second is a little late in one of Linux's two answers
    shutil.rmtree(folder)
    told = [line for line in r.stdout.splitlines() if line]
    if told[:-1] != [f'{i} "{w}"' for i, w in enumerate(wanted)]:
        wrong = [f"at {t} it's {w} and not {line}" for t, w, line in zip(then, wanted, told) if f'"{w}"' not in line] or [r.stderr[:300]]
        return f"TZ={zone}: {len(wrong)} wrong: {'; '.join(wrong[:3])}"
    return "" if told[-1] in clock else f"TZ={zone}: now it's {told[-1]} and not {clock}"


def broken(number):
    r = random.Random(seed * 100000 + number)
    with open(os.path.join(FOLDER, r.choice(["America/New_York", "Australia/Sydney", "Africa/Casablanca", "UTC"])), "rb") as f:
        data = bytearray(f.read())
    for _ in range(r.choice([1, 1, 2, 5, 30])):
        second = max(data.find(b"TZif", 4), 0)                              # where the header is of the times with 8 bytes
        at = r.choice([r.randrange(44), second + r.randrange(44), r.randrange(len(data) + 1)])
        how = r.randrange(4)
        if how == 0:
            del data[max(at, 1):]
        elif how == 1:
            data[at:at] = bytes(r.randrange(256) for _ in range(r.randrange(9)))
        elif at < len(data):
            data[at] = r.choice([0, 1, 127, 128, 255, r.randrange(256)])
    folder = f"{top}/broken.{number}"
    os.mkdir(folder)
    with open(folder + "/zone", "wb") as f:
        f.write(data)
    with open(folder + "/m.c", "w") as f:
        f.write("__DATE__ __TIME__ __TIMESTAMP__\n")
    env = {k: v for k, v in os.environ.items() if k != "SOURCE_DATE_EPOCH"}
    r = subprocess.run([NPKCEE, "-E", "-P", "m.c"], cwd=folder, env={**env, "TZ": folder + "/zone"}, capture_output=True, text=True, timeout=60)
    shutil.rmtree(folder)
    return "" if r.returncode == 0 and r.stdout.count('"') == 6 else f"broken file {number}: status {r.returncode}, {r.stdout[:200]} {r.stderr[:200]}"


with concurrent.futures.ThreadPoolExecutor(max(2, min(8, (os.cpu_count() or 2) // 2))) as pool:
    bad = [b for b in [*pool.map(one, enumerate(jobs)), *pool.map(broken, range(500))] if b]
shutil.rmtree(top)
for b in bad:
    print(b)
print(f"seed {seed}: {sum(len(j[1]) for j in jobs)} times in {len(zones)} zones and by {len(zones)} rules, and 500 broken files, {len(bad)} wrong")
sys.exit(len(bad) > 0)
