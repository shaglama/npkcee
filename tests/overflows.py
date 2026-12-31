#!/usr/bin/env python3
"""The warnings about calls that write past the end, beside GCC's and Clang's, and what a format makes beside what printf makes of it.

    tests/overflows.py [COUNT] [FIRST_SEED] [-j N]

COUNT files with 150 calls each: functions of the C library that write to a variable, to a member of a struct in others, or by a pointer to
one, with a length, a text or a format that fits, or that has one byte too many for the member or for all there is. npkcee may only warn
where GCC or Clang does, with or without _FORTIFY_SOURCE, or where more is written than there is in all, or where the C library would stop
the program for it. And where they both do without _FORTIFY_SOURCE, npkcee has to. Then as many formats for sprintf, whose length another
program has printf count. npkcee has to have the same number where it's all known, and no larger one where it isn't.
"""
import argparse, concurrent.futures, os, random, re, subprocess, sys, tempfile

NPKCEE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "build", "npkcee")
CALLS = 150
CHECKED = ["-O2", "-U_FORTIFY_SOURCE", "-D_FORTIFY_SOURCE=3"]
HEAD = """#define _GNU_SOURCE
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/random.h>
#include <sys/socket.h>
#include <unistd.h>
void use(void *);
"""
# `D` is where to, `N` how many bytes, and `T` a text that has as many with the 0 at its end.
WRITERS = """memcpy(D, f, N)|memmove(D, f, N)|memset(D, 1, N)|mempcpy(D, f, N)|bcopy(f, D, N)|bzero(D, N)|explicit_bzero(D, N)|strcpy(D, T)|stpcpy(D, T)|strcat(D, T)
strncpy(D, f, N)|stpncpy(D, f, N)|strncat(D, f, N - 1)|strncat(D, T, 99)|sprintf(D, T)|sprintf(D, "%s", T)|sprintf(D, "%*d", N - 1, k)|vsprintf(D, T, ap)
snprintf(D, N, "%s", f)|vsnprintf(D, N, f, ap)|read(0, D, N)|pread(0, D, N, 0)|fread(D, 1, N, stdin)|fread(D, N, 1, stdin)|fgets(D, N, stdin)|gethostname(D, N)
strlcpy(D, f, N)|strlcat(D, f, N)|readlink("x", D, N)|recv(0, D, N, 0)|getcwd(D, N)|getentropy(D, N)|__builtin_memcpy(D, f, N)|__builtin_strcpy(D, T)
(memcpy)(D, f, N)|__builtin___memcpy_chk(D, f, N, __builtin_object_size(D, 0))|__builtin___strncpy_chk(D, f, N, -1)""".replace("\n", "|").split("|")
SCALARS = {"char": 1, "short": 2, "int": 4, "long": 8, "void *": 8}


class Types:
    """Random structs, one in another, with where each member is."""

    def __init__(self, r):
        self.r, self.text, self.known = r, [], []
        for k in range(5):
            self.make(k)

    def make(self, k):
        r, members, size, align, open_ended = self.r, [], 0, 1, False
        count = r.randint(1, 4)
        for i in range(count):
            last, n, kind = i == count - 1 and count > 1, r.randint(2, 12), r.random()
            inner = [t for t in range(k) if not self.known[t][3]]
            if last and kind < .3:
                n = r.choice(["", "0", "1"])
                open_ended = n == ""
                form, all_of_it, its, about = "char %s" + f"[{n}]", int(n or 0), 1, ("ending", int(n or 0))
            elif kind < .5:
                form, all_of_it, its, about = "char %s" + f"[{n}]", n, 1, ("array", n)
            elif kind < .6:
                rows = r.randint(1, 3)
                form, all_of_it, its, about = "char %s" + f"[{rows}][{n}]", rows * n, 1, ("rows", (rows, n))
            elif kind < .7:
                form, all_of_it, its, about = f"union {{ char u[{n}]; long l; }} %s", (n + 7) // 8 * 8, 8, ("union", n)
            elif kind < .85 and inner:
                t = r.choice(inner)
                rows = r.choice([0, 0, 2])
                form, all_of_it, its, about = f"struct s{t} %s" + (f"[{rows}]" if rows else ""), self.known[t][1] * (rows or 1), self.known[t][2], ("structs", (t, rows))
            else:
                name = r.choice(list(SCALARS))
                form, all_of_it, its, about = name + " %s", SCALARS[name], SCALARS[name], ("scalar", SCALARS[name])
            at = (size + its - 1) // its * its
            members.append((form % f"m{i}", f"m{i}", at, about))
            size, align = at + all_of_it, max(align, its)
        self.known.append((members, (size + align - 1) // align * align, align, open_ended))
        self.text.append(f"struct s{k} {{ {'; '.join(m[0] for m in members)}; }};")

    def way(self, t):
        """To some member: `.m1.m2`, how far it's in, how much room it has, whether it's a pointer already, and whether there can be more than its own room."""
        r = self.r
        _, name, at, (kind, more) = r.choice(self.known[t][0])
        if kind in ("array", "ending"):
            return f".{name}", at, more, True, kind == "ending"
        if kind == "rows":
            row = r.randrange(more[0])
            return f".{name}[{row}]", at + row * more[1], more[1], True, False
        if kind == "union":
            return f".{name}.u", at, more, True, True
        if kind == "structs":
            row = r.randrange(more[1] or 1)
            if r.random() < .2:
                return f".{name}{f'[{row}]' if more[1] else ''}", at + row * self.known[more[0]][1], self.known[more[0]][1], False, False
            rest, further, room, pointer, loose = self.way(more[0])
            return f".{name}{f'[{row}]' if more[1] else ''}{rest}", at + row * self.known[more[0]][1] + further, room, pointer, loose
        return f".{name}", at, more, False, False


def place(r, types):
    """What's declared before the call, a pointer, the room of the member, all the room if it's known, and whether that's what counts."""
    loose = False
    base = r.choice(["extern", "static", "local", "array", "array", "pointer", "pointer", "plain", "plain", "rows", "literal", "number"])
    n = r.randint(2, 16)
    if base == "plain":
        before, e, part, whole = r.choice(["extern ", "static ", ""]) + f"char v[{n}];", "v", n, n
    elif base == "rows":
        row = r.randrange(3)
        before, e, part, whole = f"extern char v[3][{n}];", f"v[{row}]", n, (3 - row) * n
    elif base == "literal":
        before, e, part, whole = "", f"(char[{n}]){{ 0 }}", n, n
    elif base == "number":
        name = r.choice(list(SCALARS))
        before, e, part, whole = f"{name} v = 0;", "(void *)&v", SCALARS[name], SCALARS[name]
    else:
        t = r.randrange(5)
        members, size, _, open_ended = types.known[t]
        way, at, part, pointer, loose = types.way(t)
        if base == "pointer":
            before, start, whole = f"struct s{t} *p = q;", r.choice([f"p->{way[1:]}", f"(*p){way}"]), None
        elif base == "array" and not open_ended:
            one = r.randrange(3)
            before, start, whole = f"extern struct s{t} v[3];", f"v[{one}]{way}", (3 - one) * size - at
        else:
            before, start, whole = {"extern": "extern ", "static": "static "}.get(base, "") + f"struct s{t} v;", "v" + way, size - at
            if open_ended and base == "extern":
                whole = None
        e = start if pointer else r.choice(["(char *)&", "(void *)&"]) + start
        if not pointer:
            return before + (" use(&v);" if " v" in before else ""), e, part, whole, loose
    if part > 2 and r.random() < .3 and base != "number":
        in_it = r.randint(1, part - 1)
        e = r.choice([f"{e} + {in_it}", f"&{e}[{in_it}]" if base != "literal" else f"{e} + {in_it}", f"({e} + {in_it})"])
        part, whole = part - in_it, whole and whole - in_it
    return before + (" use(&v);" if " v" in before else ""), e, part, whole, loose


def writing(r, types):
    """What's in a function with one call. Is it sure that it writes past the end, does the C library stop it, and is it one that others mind and that's fine?"""
    before, e, part, whole, loose = place(r, types)
    n = max(1, r.choice([part, part + 1, part + 1, part + 9] + ([whole, whole + 1, whole + 1, whole + 30] if whole else [])))
    call = r.choice(WRITERS)
    around = r.choice(["%s;"] * 6 + ["if (k) %s;", "if (sizeof(int) == 4) %s;", "switch (k) { case 1: %s; }", "switch (4) { case 4: %s; }", "(void)(k ? %s : 0);", "do %s; while (k++ < 3);"])
    if "?" in around and call.startswith(("bzero", "bcopy", "explicit_bzero")):         # they give nothing back
        around = "%s;"
    text = re.sub(r"\b[DNT]\b", lambda m: {"D": e, "N": str(n), "T": '"' + "x" * (n - 1) + '"'}[m[0]], call)
    past, by_member = whole is not None and n > whole, not re.match(r"\(?(__builtin_)?(mem|b[cz]|expl|p?read\(|fread|recv|getentropy)|__", call)
    fine = False
    if call.startswith("strncat("):         # it always puts a 0 at the end, and what it copies stops where the text does. GCC and Clang only look at how much it may be
        known = "T, 99" in call
        past = past or n > part and (known or n == 1)
        # Of a row of an array GCC counts what's in the others as well.
        fine = known and (n <= part or whole is not None and n <= whole or loose and whole is None)
    return f"{before} {around % text}", past, by_member and n > part, fine


# What can stand between the % and the letter, and the types that go with h, l and the like.
FLAGS = dict.fromkeys("di", "-+ 0'") | dict.fromkeys("xXo", "-#0") | dict.fromkeys("fega", "-+ #0")
SIZES = {"": "int", "hh": "int", "h": "int", "l": "long", "ll": "long long", "z": "size_t", "j": "long"}


def conversion(r):
    """One conversion, its arguments, and whether what it makes is known now."""
    kind = r.choice("ddiuxXosscc%fegap")
    if kind == "%":
        return "%%", [], True
    flags = "".join(f for f in FLAGS.get(kind, "-") if r.random() < .15)
    width, precision, size, args = "", "", "", []
    if r.random() < .3:
        width = r.choice([str(r.randint(1, 12)), "*"])
        args += [str(r.randint(-12, 12))] * (width == "*")
    if r.random() < .3 and kind not in "cp":
        precision = r.choice([".", f".{r.randint(0, 9)}", ".*"])
        args += [str(r.randint(-3, 9))] * (precision == ".*")
    if kind in "diuxXo":
        size = r.choice(["", ""] + list(SIZES))
        value = r.choice([0, 1, -1, 7, 8, 9, 10, 99, 100, -99, 255, 256, 65535, 65536, 2**31 - 1, -2**31, r.randint(-10**6, 10**6)] + ([2**62, -2**62, 10**15, 2**32] if SIZES[size] != "int" else []))
        args.append(f"({SIZES[size]}){r.choice([f'{value}LL', f'{value}LL', 'k'])}")
    elif kind == "s":
        args.append(r.choice([f'"{"y" * r.randint(0, 9)}"', "f", "name", "name + 2"]))
    else:
        args.append(r.choice({"c": ["'x'", "k"], "p": ["f"]}.get(kind, ["x", "1.5"])))
    known = kind == "c" or kind in "diuxXos" and args[-1][-1] not in "kf"
    return f"%{flags}{width}{precision}{size}{kind}", args, known


def printing(r):
    parts, args, known = [], [], True
    for _ in range(r.randint(1, 4)):
        if r.random() < .4:
            parts.append("t" * r.randint(1, 5))
        else:
            part, more, sure = conversion(r)
            parts.append(part)
            args += more
            known = known and sure
    return ", ".join(['"' + "".join(parts) + '"'] + args), known


def messages(command, path, first):
    p = subprocess.run([*command, "-c", "-o", os.devnull, path], capture_output=True, text=True, errors="replace", timeout=300)
    told = {}
    # What GCC says of a header is about the call that the function was inlined from.
    for m in re.finditer(r"(?:^|at )" + re.escape(path) + r":(\d+):\d+:? ?(?:(?:warning|error): (.*)|\n\S+ (?:warning|error): (.*))", p.stderr, re.M):
        text = m[2] or m[3] or ""
        if re.search(r"overflow|fortify|exceed|too large|larger|bigger|past the end|NPKCEE-TYP-19[56]|attribute-warning|user-defined", text) and "overread" not in text:
            told.setdefault(int(m[1]) - first, text)
    return told, p


def check(seed, folder):
    r = random.Random(seed)
    types = Types(r)
    head = HEAD + "\n".join(types.text) + '\nstatic const char name[] = "a name";\n'
    first = head.count("\n") + 1
    path = os.path.join(folder, f"{seed}.c")
    signature = "(void *q, const char *f, int k, va_list ap, double x)"

    # Where it goes.
    calls = [writing(r, types) for _ in range(CALLS)]
    with open(path, "w") as f:
        f.write(head + "".join(f"void f{i}{signature} {{ {re.sub(r'\bv\b', f'v{i}', c[0])} }}\n" for i, c in enumerate(calls)))
    bad, told = [], {}
    for name, command in (("gcc", ["gcc", "-O0"]), ("checked gcc", ["gcc", *CHECKED]), ("clang", ["clang-20", "-O0"]), ("checked clang", ["clang-20", *CHECKED]), ("npkcee", [NPKCEE, "-O0"]), ("checked npkcee", [NPKCEE, *CHECKED])):
        told[name], p = messages(command, path, first)
        if p.returncode:
            return [f"{seed}: {name} refuses the calls\n{p.stderr[:900]}"], 0, 0
    for i, (text, past, stopped, fine) in enumerate(calls):
        theirs = [name for name in told if "npkcee" not in name and i in told[name]]
        for name in ("npkcee", "checked npkcee"):
            if i in told[name] and not theirs and not past and not (stopped and name != "npkcee"):
                bad.append(f"{seed}: {text}\n    only {name} warns: {told[name][i]}")
            elif i not in told[name] and "gcc" in theirs and "clang" in theirs and not fine:
                bad.append(f"{seed}: {text}\n    {name} says nothing. GCC: {told['gcc'][i]}")

    # What a format makes: with no room at all each call is told of, with its number.
    formats = [printing(r) for _ in range(CALLS)]
    with open(path, "w") as f:
        f.write(head + "".join(f"void f{i}(char *to, const char *f, int k, double x) {{ __builtin___sprintf_chk(to, 0, 0, {text}); }}\n" for i, (text, _) in enumerate(formats)))
    mine, p = messages([NPKCEE, "-O0"], path, first)
    if p.returncode:
        return [f"{seed}: npkcee refuses the formats\n{p.stderr[:900]}"], 0, 0
    with open(path, "w") as f:
        f.write(head + "int main(void) { const char *f = \"\"; int k = 0; double x = 0;\n" + "".join(f'printf("%d\\n", snprintf(0, 0, {text}));\n' for text, _ in formats) + "}\n")
    exe = path[:-2]
    p = subprocess.run(["gcc", "-w", path, "-o", exe], capture_output=True, text=True, timeout=300)
    if p.returncode:
        return [f"{seed}: GCC refuses the formats\n{p.stderr[:900]}"], 0, 0
    lengths = [int(n) for n in subprocess.run([exe], capture_output=True, text=True, timeout=60).stdout.split()]
    os.remove(exe)
    for i, ((text, known), length) in enumerate(zip(formats, lengths)):
        m = re.search(r"writes? (?:at least )?(\d+) bytes?", mine.get(i, ""))
        if not m or (int(m[1]) != length + 1 if known else int(m[1]) > length + 1):
            bad.append(f"{seed}: sprintf(d, {text}) makes {length + 1} bytes, {'all known' if known else 'at least'}: {mine.get(i, 'npkcee says nothing')}")
    return bad, sum(i in told["npkcee"] for i in range(CALLS)), sum(known for _, known in formats)


def main():
    p = argparse.ArgumentParser()
    p.add_argument("count", nargs="?", type=int, default=40)
    p.add_argument("first", nargs="?", type=int, default=1)
    p.add_argument("-j", type=int, default=os.cpu_count())
    a = p.parse_args()
    wrong = told = known = 0
    with tempfile.TemporaryDirectory(prefix="npkcee-overflows.") as folder, concurrent.futures.ThreadPoolExecutor(a.j) as pool:
        for bad, warned, sure in pool.map(lambda s: check(s, folder), range(a.first, a.first + a.count)):
            for b in bad:
                print(b)
            wrong, told, known = wrong + len(bad), told + warned, known + sure
    print(f"{a.count * CALLS} calls, of which npkcee warns of {told}, and as many formats, of which {known} are all known: {wrong} wrong")
    return wrong > 0


sys.exit(main())
