#!/usr/bin/env python3
"""What an object file says of each variable and function, against GCC and Clang: its kind, size, binding, visibility, how it's aligned, and what the section it's in is for.

    tests/objects.py [FILES] [SEED]
"""
import concurrent.futures, os, random, re, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CCS = {"npkcee": ROOT + "/build/npkcee", "gcc": "gcc", "clang": "clang-20"}
TYPES = [("char", "", "1"), ("int", "", "7"), ("double", "", "1.5"), ("long double", "", "2.5L"), ("char", "[3]", '"ab"'), ("char", "[16]", '"abc"'), ("char", "[40]", '"abc"'), ("int", "[9]", "{ 1 }"),
         ("struct S", "", "{ 1, 2, 3 }"), ("struct S", "[5]", "{ { 1 } }"), ("struct F", "", "{ 2, { 5, 6 } }"), ("int *", "", "&there"), ("const char *", "", '"text"'), ("const char *", "[4]", '{ "text" }'), ("void (*", ")(void)", "called"), ("union U", "", "{ 1 }"),
         ("struct E", "", "{ }"), ("int", "[0]", "{ }"), ("_Complex float", "", "1.0f"), ("struct P", "", "{ 1, 2 }"), ("__int128", "", "5"), ("wchar_t", "[4]", 'L"abc"'), ("struct K", "", "{ 1 }"), ("struct R", "", "{ &there }")]
SPEC = ["", "", "", "static ", "const ", "static const ", "volatile ", "const volatile ", "_Thread_local ", "static _Thread_local ", "extern ", "extern const "]
VAR = ["", "", "", "aligned(64)", "aligned(2)", "aligned", 'section(".mine")', 'section(".data.mine")', 'section(".rodata.mine")', 'section(".bss.mine")', 'section("mine")', 'section(".init_array")', "used", "retain, used", "weak", 'visibility("hidden")', 'visibility("protected")', 'visibility("internal")',
       "common", "nocommon", "unused", "no_reorder", "externally_visible", 'section(".noinit")', 'section(".persistent")', 'section(".tdata.mine")', 'section(".tbss.mine")', 'section(".ldata")', 'section(".lbss.x")', "noinit", "persistent", "may_alias", "no_icf", "nodirect_extern_access", "nonstring"]
FUN = ["", "", "", "noinline", "cold", "hot", "aligned(64)", "aligned(4)", 'section(".mine")', 'section(".text.mine")', "used", "used, retain", "weak", 'visibility("hidden")', 'visibility("protected")', "constructor", "constructor(200)", "destructor(300)", "naked", "noreturn", "always_inline", "flatten",
       "no_icf", "noipa", "nocf_check", "patchable_function_entry(4)", "patchable_function_entry(6, 2)", "no_reorder", "gnu_inline", "zero_call_used_regs(\"all\")", "ms_abi", "optimize(0)", "target(\"avx2\")", "simd", "leaf", "gnu_unique_object"]
OPTIONS = ["", "", "-fPIC", "-fdata-sections", "-ffunction-sections -fdata-sections", "-fcommon", "-fno-common", "-O2", "-O2 -fPIC", "-Os", "-O2 -fcommon -fPIC", "-fvisibility=hidden", "-fno-zero-initialized-in-bss", "-mcmodel=large", "-mcmodel=medium", "-ffunction-sections -O2", "-fno-pic", "-O2 -fmerge-all-constants", "-falign-functions=32", "-O0 -g"]
HEAD = """typedef __WCHAR_TYPE__ wchar_t;
struct S { char a; long b; short c; }; struct F { int n; int m[]; }; union U { int a; double b; }; struct E { }; struct P { char a; int b; } __attribute__((packed)); struct K { const int k; }; struct R { int *const p; };
extern int there; void called(void);
"""


def line(r, i):
    if r.random() < 0.7:
        t, after, value = r.choice(TYPES)
        spec, a = r.choice(SPEC), r.choice(VAR)
        v = "" if "extern" in spec else r.choice(["", "", f" = {value}", f" = {value}", " = {0}" if after or t.startswith(("struct S", "struct K")) and not after.startswith(")") else " = 0" if not t.startswith(("struct", "union")) else ""])
        if t == "struct E" or after == "[0]": v = r.choice(["", " = { }"])
        if spec.startswith("extern"): v = f"; static void *volatile use{i} = {'&' if after != ')(void)' else ''}v{i}"
        if a == "persistent" and (t.endswith("*") or "there" in value or value == "called") or after == "[0]" and a == "noinit": a = ""         # GCC forgets the first if it's an address, and LLVM thinks that nothing is a lot
        if re.search(r"bss|noinit", a): v = v if v.startswith(";") else ""
        a = f" __attribute__(({a}))" if a else ""
        keep = f" static void *volatile keep{i} __attribute__((used)) = (void *) &v{i};" if "static" in spec and "_Thread" not in spec else ""
        return f"{spec}{t}{' ' if not t.endswith('*') else ''}v{i}{after}{a}{v};{keep}"
    a = r.choice(FUN)
    spec = r.choice(["", "", "static ", "inline ", "extern inline ", "static inline "])
    body = r.choice(["{ return a + 1; }", "{ return a * there; }", "{ called(); return a; }", '{ static int n; return n++ + a; }', '{ static const char t[] = "words"; return t[a & 3]; }', "{ static _Thread_local int m = 3; return m += a; }"])
    if a == "naked": body = '{ __asm__("ret"); }'
    if a == "noreturn": body = "{ for (;;) called(); }"
    if "structor" in a: return f"__attribute__(({a})) {spec}void v{i}(void) {{ called(); }}"
    keep = f" static void *volatile keep{i} __attribute__((used)) = (void *) v{i};" if "static" in spec else ""
    return f"{f'__attribute__(({a})) ' if a else ''}{spec}int v{i}(int a) {body}{keep}"


def run(words):
    return subprocess.run(words, capture_output=True, text=True, errors="replace", timeout=60)


def told(cc, options, path, out):
    """For each name what the file says, or None if it isn't compiled, with the lines that aren't."""
    r = run([cc, "-w", "-std=gnu17", *options.split(), "-c", path, "-o", out])
    if r.returncode: return None, {int(m) for m in re.findall(r"\.c:(\d+):\d+: (?:fatal )?error", r.stderr)} or {(-1, r.stderr.strip()[-300:])}
    text = run(["readelf", "-SsW", out]).stdout
    sections = {}
    for m in re.finditer(r"^ *\[ *(\d+)\] (\S*) +(\S+) +[0-9a-f]+ [0-9a-f]+ ([0-9a-f]+) +([0-9a-f]+) +([A-Za-z]*) +\d+ +\d+ +(\d+)$", text, re.M): sections[m[1]] = (m[2], m[3], m[6], int(m[7]))
    names = {}
    for m in re.finditer(r"^ *\d+: ([0-9a-f]+) +(\d+|0x[0-9a-f]+) (\w+) +(\w+) +(\w+) +(?:\[.*?\] +)?(\S+) (\S+)$", text, re.M):
        at, size, kind, bind, seen, where, name = m.groups()
        name = re.sub(r"\.\d+$", "", name).split(".")[-1] if "." in name else name
        if not re.fullmatch(r"v\d+|[nmt]|there|called", name) or kind == "SECTION": continue
        at = int(at, 16)
        if where in sections:
            section, what, flags, align = sections[where]
            own = section if "mine" in section or re.match(r"\.(noinit|persistent|ld|lb|init_array)", section) else ""
            place = f"{own or 'its own' * bool(re.search(r'[.]v[0-9]+$', section))} {what} {''.join(sorted(flags.replace('M', '').replace('S', '').replace('l', '') if not own else flags))}"
            align = min(at & -at if at else 1 << 20, align)             # which can be more than was asked for, by luck
        else: place, align = where, at if where == "COM" else 0
        # LLVM has nothing for "internal" but "hidden", so Clang's are that too.
        names.setdefault(name, []).append((kind, "" if kind == "FUNC" else size, bind, seen.replace("INTERNAL", "HIDDEN"), place, align))
    return names, set()


def one(folder, k, seed):
    r = random.Random(f"{seed}/{k}")
    options = r.choice(OPTIONS)
    lines = [line(r, i) for i in range(12)]
    if "no-zero-init" in options: lines = [l for l in lines if "noinit" not in l]               # LLVM can't keep the one out of the file and not the others
    path = f"{folder}/{k}.c"
    first = HEAD.count("\n") + 1
    said, seen = [], {}
    for _ in range(6):
        with open(path, "w") as f: f.write(HEAD + "\n".join(lines) + "\n")
        wrong = {}
        for name, cc in CCS.items():
            seen[name], bad = told(cc, options, path, f"{folder}/{k}.{name}.o")
            for b in bad: wrong.setdefault(b, set()).add(name)
        if not wrong: break
        # Two variables that can't share a section: one compiler says it of the first, and another of the second. And npkcee doesn't write one that nothing needs.
        clash = {b for b in wrong if type(b) is int and "section(" in lines[b - first]}
        clash = clash if {w for b in clash for w in wrong[b]} >= {"gcc", "clang"} else set()
        for b, who in wrong.items():
            if type(b) is tuple:
                if who == {"npkcee"}: return [f"{k}: {who} fails without a line, {options}: {b[1]}"], 0
                return said, 0
            if b in clash: lines[b - first] = ""; continue
            if who == {"npkcee"}: said.append(f"only npkcee refuses, {options}: {lines[b - first]}")
            if "npkcee" not in who and len(who) == 2: said.append(f"only npkcee takes, {options}: {lines[b - first]}")
            lines[b - first] = ""
    else: return said, 0
    for name in sorted(set(seen["gcc"]) | set(seen["npkcee"]) | set(seen["clang"])):
        mine, g, c = (seen[w].get(name, []) for w in ("npkcee", "gcc", "clang"))
        at = next((l for l in lines if re.search(rf"\b{name}\b", l)), "")
        asked = re.search(r"\baligned\((\d+)", at) if name[0] == "v" else None
        def same(a, b): return sorted(x[:5] for x in a) == sorted(x[:5] for x in b)
        if (same(mine, g) or same(mine, c)) and not (asked and any(x[0] != "NOTYPE" and x[4] != "UND" and x[5] < int(asked[1]) for x in mine)): continue
        said.append(f"{name}, {options}: {at}\n    npkcee {mine}\n    GCC    {g}\n    Clang  {c}")
    return said, len(seen["npkcee"])


def main():
    files, seed = int(sys.argv[1]) if len(sys.argv) > 1 else 200, int(sys.argv[2]) if len(sys.argv) > 2 else 1
    bad = names = 0
    with tempfile.TemporaryDirectory(prefix="npkcee-objects-") as folder, concurrent.futures.ThreadPoolExecutor(int(os.environ.get("JOBS", os.cpu_count()))) as pool:
        for said, n in pool.map(lambda k: one(folder, k, seed), range(files)):
            names += n
            for s in said: bad += 1; print(s)
    print(f"{names} names in {files} files: " + (f"{bad} aren't what GCC or Clang says of them" if bad else "each is what GCC or Clang says of it"))
    return bad > 0


if __name__ == "__main__": sys.exit(main())
