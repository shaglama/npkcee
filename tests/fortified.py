#!/usr/bin/env python3
"""The C library's checks of lengths, which _FORTIFY_SOURCE asks for, beside GCC's and Clang's.

    tests/fortified.py [COUNT] [FIRST_SEED] [-j N]

COUNT programs at random levels from 1 to 3, with random structs. Each has 30 places to write to: an array, a member of a struct in
others, what malloc, calloc, realloc, alloca or an allocator of its own gave, with a length that's known or not, or a point somewhere
inside. Functions of the C library write there, up to just before and just after where the member ends and where it all ends.
npkcee's program has to stop where GCC's and Clang's both do, but for the pointers of LOOSE. It may only stop where one of them does, or
where the end of it all is passed. Where what's written fits, it has to be there. And __builtin_object_size and its dynamic sister may say
no less than the truth, nor know less than both, or the other way round for the least that there is.
"""
import argparse, concurrent.futures, os, random, re, subprocess, sys, tempfile

NPKCEE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "build", "npkcee")
COMPILERS = {"npkcee": NPKCEE, "gcc": "gcc", "clang": "clang-20"}
PLACES = 30
BEFORE = "(offsetof({}, {}) < 3 ? 0L : -3L)"        # a pointer to what comes before a member. GCC takes it for one to the member's start, and Clang doesn't
# One of the arrays in an array, in a struct that's laid over something else, at a place that only the running program knows. If nothing comes
# after it in that struct, Clang goes by its own end, GCC by that of the member under the struct, and npkcee by the end of it all.
LOOSE = re.compile(r"\(struct s\d \*\)\(?&?(v|v\.y|p->y)(\[| \+ )off[\])].*?m\d\[\d\](?!\.)")

HEAD = r"""
#include <signal.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>
#include <alloca.h>
#include <sys/wait.h>
#define ALONE static __attribute__((noinline))
#define SEEN(p) __asm__ volatile("" : "+r"(p) : : "memory")
static char *volatile hidden_text;
static int zeros;
static FILE *many;
/* Allocators of the program's own, and checks of its own, as glibc writes them. */
ALONE __attribute__((alloc_size(1))) void *own1(size_t n) { void *p = calloc(1, n + 64); SEEN(p); return p; }
ALONE __attribute__((alloc_size(3, 1))) void *own2(size_t n, char *no, int m) { void *p = calloc(1, n * m + 64); SEEN(p); return p; }
ALONE void *unknown(void *p) { SEEN(p); return p; }
#if _FORTIFY_SOURCE > 2
#define SIZE __builtin_dynamic_object_size
#else
#define SIZE __builtin_object_size
#endif
#define CHECKED extern inline __attribute__((always_inline, gnu_inline, artificial))
CHECKED char *mine1(int no, char *to, const char *from, size_t n) { if (n > SIZE(to, 1)) abort(); return (memcpy)(to, from, n); }
CHECKED char *mine2(const char *from, char *to, size_t n) { size_t least = SIZE(to, 1) < SIZE(from, 1) ? SIZE(to, 1) : SIZE(from, 1); if (n > least) abort(); return (memcpy)(to, from, n); }
/* The parameter is another by the time that it's asked. */
CHECKED char *moved(char *to, const char *from, size_t n) { char *was = to; to += 1; if (n > 1 && n - 1 > SIZE(to, 1)) abort(); return (memcpy)(was, from, n); }
CHECKED char *through(char *to, const char *from, size_t n) { return mine1(1, to, from, n); }
static inline char *plainly(char *to, const char *from, size_t n) { return memcpy(to, from, n); }
"""

TAIL = r"""
static void stopped(int n) { _exit(99); }
static char mark(long n, long room, long off, void (*f)(long, long, long))
{
    int status;
    pid_t child = fork();
    if (!child) { signal(SIGABRT, stopped); f(n, room, off); _exit(98); }
    waitpid(child, &status, 0);
    return !WIFEXITED(status) || WEXITSTATUS(status) == 98 ? '#' : WEXITSTATUS(status) == 99 ? '!' : '0' + WEXITSTATUS(status);
}
int main(void)
{
    static char text[4096];
    hidden_text = text;
    zeros = open("/dev/zero", 0);
    many = fopen("/dev/zero", "r");
    for (int i = 0; i < 4095; i++) text[i] = 'a' + i % 26;
    static const long rooms[][2] = { { 24, 0 }, { 33, 1 }, { 64, 3 } };
    for (int k = 0; k < sizeof cases / sizeof *cases; k++)
        for (int i = 0; i < 3; i++) {
            long all, part, room = rooms[i][0], off = rooms[i][1], last = 0, order[8];
            truths[k](room, off, &all, &part);
            printf("%d %ld %ld ", k, all, part);
            fflush(stdout);
            sizes[k](room, off);
            long asked[] = { 1, part - 1, part, part + 1, all - 1, all, all + 1, all + 7 };
            for (int a = 0; a < 8; a++) for (int b = a + 1; b < 8; b++) if (asked[b] < asked[a]) { long t = asked[a]; asked[a] = asked[b]; asked[b] = t; }
            for (int a = 0; a < 8; a++) if (asked[a] > last) { last = asked[a]; printf(" %ld%c", last, mark(last, room, off, cases[k])); }
            putchar('\n');
        }
    return 0;
}
"""
HEAD = HEAD.replace("#include <alloca.h>\n", "#include <alloca.h>\n#include <fcntl.h>\n")

# What writes `n` bytes to `d`. `text` is that long, with the 0 at its end.
WRITERS = ["memcpy(d, text, n)", "memmove(d, text, n)", "memset(d, 'q', n)", "mempcpy(d, text, n)", "bcopy(text, d, n)", "bzero(d, n)", "explicit_bzero(d, n)",
           "strcpy(d, text)", "stpcpy(d, text)", "strcat(d, text)", "strncpy(d, text, n)", "stpncpy(d, text, n)", "strncat(d, text, n - 1)", "sprintf(d, \"%s\", text)",
           "snprintf(d, n, \"%s\", text)", "read(zeros, d, n)", "pread(zeros, d, n, 0)", "fread(d, 1, n, many)", "fread(d, n, 1, many)", "fgets(d, n, many)", "gethostname(d, n)",
           "strlcpy(d, text, n)", "strlcat(d, text, n)", "readlink(\"/proc/self/cwd\", d, n)", "mine1(1, d, text, n)", "mine2(text, d, n)", "moved(d, text, n)", "through(d, text, n)",
           "plainly(d, text, n)", "(memcpy)(d, text, n)", "__builtin___memcpy_chk(d, text, n, SIZE(d, 0))"]


class Types:
    """Random structs, one in another, and a way to each array of char in them."""

    def __init__(self, r):
        self.r, self.text, self.known = r, [], []
        for k in range(4):
            self.known.append(self.make(k))

    def make(self, k):
        r, members, open_ended = self.r, [], False
        count = r.randint(1, 4)
        for i in range(count):
            kind, last, name = r.random(), i == count - 1, f"m{i}"
            inner = [t for t in range(k) if last and count > 1 or not self.known[t][1]]
            if last and r.random() < .35 and count > 1:
                size = r.choice(["", "0", "1", "1", str(r.randint(2, 9))])
                members.append((f"char {name}[{size}]", name, "array", size))
                open_ended = open_ended or size == ""
            elif kind < .4:
                size = str(r.randint(1, 20))
                members.append((f"char {name}[{size}]", name, "array", size))
            elif kind < .55:
                members.append((f"{r.choice(['int', 'short', 'long', 'char', 'void *'])} {name}", name, "other", ""))
            elif kind < .62:
                size, more = str(r.randint(1, 9)), r.choice(["", "", "[2]"])
                members.append((f"char {name}{more}[3][{size}]", name, "rows", more))
            elif kind < .72:
                size = str(r.randint(1, 12))
                members.append((f"union {{ long l; char u[{size}]; struct {{ char v[2]; char w[{size}]; }}; }} {name}", name, "union", size))
            elif inner:
                t = r.choice(inner)
                open_ended = open_ended or self.known[t][1]
                if r.random() < .4 and not self.known[t][1]:
                    members.append((f"struct s{t} {name}[{r.randint(1, 3)}]", name, "structs", t))
                else:
                    members.append((f"struct s{t} {name}", name, "struct", t))
            else:
                members.append((f"int {name}", name, "other", ""))
        self.text.append(f"struct s{k} {{ {'; '.join(m[0] for m in members)}; }};")
        return members, open_ended

    def way(self, t, depth=0):
        """To an array of char in s`t`: `.m1.m2`, and whether its length is said. None if there's no such array."""
        r = self.r
        for _ in range(6):
            _, name, kind, more = r.choice(self.known[t][0])
            if kind == "array":
                return f".{name}", more != ""
            if kind == "rows":
                return f".{name}{f'[{r.randint(0, 1)}]' if more else ''}[{r.randint(0, 2)}]", True
            if kind == "union":
                return f".{name}.{r.choice('uvw')}", True
            if kind in ("struct", "structs"):
                rest = self.way(more, depth + 1)
                if rest:
                    return f".{name}{'[0]' if kind == 'structs' else ''}{rest[0]}", rest[1]
        return None


def place(r, types):
    """Declarations, a pointer to char, and in C how much there is up to the end of the whole, and of the member."""
    number = lambda most: r.choice([str(r.randint(1, most)), "room"])
    if r.random() < .55:
        t = r.randrange(4)
        found = types.way(t)
        if found:
            way, said = found
            s, open_ended = f"struct s{t}", types.known[t][1]
            base = r.choice(["local", "static", "array", "some of array", "malloc", "malloc", "calloc", "own", "unknown", "alloca", "over", "over"])
            if open_ended and base in ("array", "some of array", "calloc", "local", "static"):
                base = "malloc"
            skip = "0"
            if base in ("local", "static"):
                before, at, whole = f"{'static ' if base == 'static' else ''}{s} v;", "v", f"sizeof({s})"
            elif base in ("array", "some of array"):
                one = r.choice(["0", "1", "2"]) if base == "array" else "off % 3"
                before, at, whole, skip = f"{s} v[3];", f"v[{one}]", f"3 * sizeof({s})", f"({one}) * sizeof({s})"
            elif base == "over":        # the struct is laid over something else
                one, store = r.choice(["0", "1", "off"]), r.choice(["", "static "])
                over = f"struct {{ int x; char y[sizeof({s}) + 9]; int z; }}"
                before, under, whole, skip = r.choice([
                    (f"{store}char v[sizeof({s}) + 9];", r.choice([f"&v[{one}]", f"(v + {one})"]), f"(sizeof({s}) + 9)", one),
                    (f"{store}long v[(sizeof({s}) + 7) / 8 + 3];", r.choice([f"&v[{one}]", f"(v + {one})"]), f"8 * ((sizeof({s}) + 7) / 8 + 3)", f"8 * {one}"),
                    (f"{store}{over} v;", f"&v.y[{one}]", f"sizeof({over})", f"4 + {one}"), (f"{store}{over} v;", "&v", f"sizeof({over})", "0"),
                    (f"{over} *p = unknown(malloc(sizeof *p));", r.choice([f"&p->y[{one}]", f"(p->y + {one})"]), f"sizeof({over})", f"4 + {one}")])
                at = f"(*({s} *){under})"
            elif base == "calloc":
                one = r.choice("01")
                before, at, whole, skip = f"{s} *p = calloc(2, sizeof *p);", r.choice([f"p[{one}]", f"(p + {one})[0]"]), f"2 * sizeof({s})", f"{one} * sizeof({s})"
            else:
                more = r.choice(["0", number(40)]) if not open_ended else number(40)
                get = {"malloc": "malloc(%s)", "own": r.choice(["own1(%s)", "own2(%s, 0, 1)"]), "unknown": "unknown(malloc(%s))", "alloca": "alloca(%s)"}[base]
                whole = f"(sizeof({s}) + {more})"
                before, at = f"{s} *p = {get % whole};", r.choice(["(*p)", "p[0]"])
            size = f"sizeof((({s} *)0)->{way[1:]})" if said else None
            before_it = f"{skip} + offsetof({s}, {way[1:]})"
            inner = r.choice(["0", "0", "0", "1", "off", BEFORE.format(s, way[1:])])
            e = {"0": f"{at}{way}"}.get(inner, r.choice([f"{at}{way} + {inner}", f"&{at}{way}[{inner}]"] if inner in ("1", "off") else [f"{at}{way} + {inner}"]))
            e = r.choice([e, e, e, f"(char *)({e})", f"(void *)({e})"]).replace("(*p).", r.choice(["(*p).", "p->"]))
            if base == "over" and r.random() < .7:
                e = e.replace(at + ".", f"({at[2:-1]})->")
            all_there = f"(long)({whole}) - (long)({before_it}) - ({inner})"
            return before, e, all_there, f"(long){size} - ({inner if inner in ('0', '1', 'off') else 0})" if size else all_there
    base = r.choice(["local", "static", "malloc", "calloc", "realloc", "own", "alloca", "vla", "rows", "fives", "either", "walk", "two of them", "literal"])
    n = number(40)
    before, at, whole = {
        "local": lambda: (f"char v[{n if n != 'room' else 21}];", "v", n if n != "room" else "21"),
        "static": lambda: (f"static char v[{n if n != 'room' else 21}];", "v", n if n != "room" else "21"),
        "malloc": lambda: (f"char *p = malloc({n});", "p", n),
        "calloc": lambda: (f"char *p = calloc({n}, 2);", "p", f"2 * {n}"),
        "realloc": lambda: (f"char *p = malloc(3); p = realloc(p, {n});", "p", n),
        "own": lambda: r.choice([(f"char *p = own1({n});", "p", n), (f"char *p = own2({n}, 0, 2);", "p", f"2 * {n}")]),
        "alloca": lambda: (f"char *p = alloca({n});", "p", n),
        "vla": lambda: ("char v[room];", "v", "room"),
        "rows": lambda: ("char v[3][room];", "v[1]", "2 * room"),
        "fives": lambda: ("char v[room][5];", "v[off]", "5 * (room - off)"),
        "either": lambda: (f"char *p = off ? malloc({n}) : malloc({n});", "p", n),
        "walk": lambda: (f"char *p = malloc({n} + off); for (long i = 0; i < off; i++) p++;", "p", n),
        "two of them": lambda: (f"char *q = malloc(room), v[19]; char *p = off ? q : v;", "p", "(off ? room : 19)"),
        "literal": lambda: ("", "(char[23]) { 0 }", "23"),
    }[base]()
    inner = r.choice(["0", "0", "0", "off", "2"]) if whole not in "123" else "0"
    e = at if inner == "0" else r.choice([f"{at} + {inner}", f"&({at})[{inner}]"])
    there = f"(long)({whole}) - ({inner})"
    return before, e, there, f"5L - ({inner})" if base == "fives" else there


def program(r):
    types = Types(r)
    text = [HEAD] + types.text
    told = []
    for k in range(PLACES):
        before, e, whole, part = place(r, types)
        write = r.choice(WRITERS)
        told.append(f"{before} {write.replace('d, ', e + ', ', 1) if '(d, ' in write else write.replace(' d', ' ' + e, 1)}")
        direct = r.random() < .7        # the place itself is what the function gets, or a variable with it
        call = write.replace("(d,", f"({e},").replace(" d,", f" {e},").replace("SIZE(d", f"SIZE({e}") if direct else write
        clean = f"char *d = {e}; if (n <= {part}) unknown(d), (memset)(d, 0, {part});"
        text.append(f"""
ALONE void truth{k}(long room, long off, long *all, long *part) {{ *all = {whole}; *part = {part}; }}
ALONE void size{k}(long room, long off)
{{
    {before}
#define S(m) (long)__builtin_object_size({e}, m), (long)__builtin_dynamic_object_size({e}, m)
    printf("%ld,%ld %ld,%ld %ld,%ld %ld,%ld", S(0), S(1), S(2), S(3));
#undef S
}}
ALONE void case{k}(long n, long room, long off)
{{
    {before}
    char *text = hidden_text;
    text[n - 1] = 0;
    {clean if direct else clean.replace('char *d', 'char *d')}
    if (n > {part}) d[0] = 0;
    SEEN(text);
    {call};
    if (n > {part}) _exit(0);
    unsigned sum = 1;
    d = unknown(d);
    for (long i = 0; i < n; i++) sum = sum * 31 + (unsigned char)d[i];
    _exit(sum % 74 + 1);
}}""")
    for name, args in (("truth", "long, long, long *, long *"), ("size", "long, long"), ("case", "long, long, long")):
        text.append(f"static void (*{name}s[])({args}) = {{ {', '.join(name + str(k) for k in range(PLACES))} }};")
    options = [r.choice(["-O1", "-O2", "-O2", "-O3", "-Os"]), f"-D_FORTIFY_SOURCE={r.choice('12233')}", r.choice(["-w"] * 4 + [f"-fstrict-flex-arrays={n}" for n in range(4)])]
    return "\n".join(text) + TAIL, options, told


def room(n):
    return float("inf") if n == -1 else n


def check(seed, folder):
    r = random.Random(seed)
    text, options, told = program(r)
    path = os.path.join(folder, f"{seed}.c")
    with open(path, "w") as f:
        f.write(text)
    out = {}
    for name, compiler in COMPILERS.items():
        exe = os.path.join(folder, f"{seed}.{name}")
        p = subprocess.run([compiler, "-w", *options, path, "-o", exe], capture_output=True, text=True, timeout=300)
        if p.returncode and name == "npkcee":
            return [f"{seed}: {' '.join(options)} npkcee fails\n{p.stderr[:1500]}"], 0, 0
        if p.returncode:        # GCC 15 divides by zero for one of them
            return [], 0, 0
        p = subprocess.run([exe], stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, text=True, errors="replace", timeout=300)
        if p.returncode:
            return [f"{seed}: the program that {name} made ends with {p.returncode}"], 0, 0
        out[name] = p.stdout.splitlines()
        os.remove(exe)
    bad, tries, stops = [], 0, 0
    for mine, gcc, clang in zip(out["npkcee"], out["gcc"], out["clang"]):
        rows = [x.split() for x in (mine, gcc, clang)]
        k, whole, part = (int(x) for x in rows[0][:3])
        about = f"{seed}: {' '.join(options)} place {k}: {told[k]}"
        early, loose = ": -3L)" in told[k], LOOSE.search(told[k]) is not None
        if len(set(tuple(x[:3]) for x in rows)) != 1 or len(set(len(x) for x in rows)) != 1:
            bad.append(f"{about}\n    npkcee {mine}\n    GCC    {gcc}\n    Clang  {clang}")
            continue
        for mode in range(4):
            for kind in range(2):
                n, g, c = (int(x[3 + mode].split(",")[kind]) for x in rows)
                if mode < 2:
                    fine = room(n) >= (whole if mode == 0 else min(part, whole)) and (early or min(room(g), room(c)) <= room(n) <= (float("inf") if loose else max(room(g), room(c))))
                else:
                    fine = min(g, c) <= n <= max(whole, 0)
                tries += 1
                if not fine:
                    bad.append(f"{about}\n    {['', 'dynamic '][kind]}size {mode}: npkcee says {n}, GCC {g} and Clang {c}, with {whole} there, and {part} in the member")
        # At -O3 Clang 20 loses track of which argument of own2 says the length, since one isn't used, and stops what fits too.
        lost = "own2" in told[k] and "-O3" in options
        # A little before a member GCC and Clang can both say that there's no room at all. All others stop at that, but the C library's fgets reads nothing.
        silent = early and "fgets(" in told[k]
        for n, g, c in zip(*(x[7:] for x in rows)):
            length = int(n[:-1])
            tries += 1
            stops += n[-1] == "!"
            both, none = g[-1] == c[-1] == "!", "!" not in (g[-1], c[-1]) and not silent
            if both and n[-1] != "!" and not lost and not early and not loose or none and n[-1] == "!" and length <= whole or length <= part and n[-1] in "!#" or length <= part and none and n[-1] not in (g[-1], c[-1]):
                bad.append(f"{about}\n    {length} bytes, with {whole} there, and {part} in the member: npkcee {n[-1]}, GCC {g[-1]}, Clang {c[-1]}  (! is stopped, and # has crashed)")
    if not bad:
        os.remove(path)
    return bad, tries, stops


def main():
    p = argparse.ArgumentParser()
    p.add_argument("count", nargs="?", type=int, default=100)
    p.add_argument("first", nargs="?", type=int, default=1)
    p.add_argument("-j", type=int, default=os.cpu_count())
    a = p.parse_args()
    wrong = tries = stops = 0
    with tempfile.TemporaryDirectory(prefix="npkcee-fortified.") as folder, concurrent.futures.ThreadPoolExecutor(a.j) as pool:
        for bad, tried, stopped in pool.map(lambda s: check(s, folder), range(a.first, a.first + a.count)):
            for b in bad:
                print(b)
            wrong, tries, stops = wrong + len(bad), tries + tried, stops + stopped
    print(f"{a.count} programs, {tries} sizes and lengths, of which npkcee stopped {stops}: {wrong} wrong")
    return wrong > 0


sys.exit(main())
