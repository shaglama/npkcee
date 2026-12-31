#!/usr/bin/env python3
"""What's C, and what isn't: lines made by going through lists, beside GCC and Clang.

    tests/takes.py [K/N] [GROUP...]        only every N-th line, from the K-th on. The groups are operators, words, values and constants.

`operators` is every operator with every kind of type, and every two of them. `words` is every two words that a declaration can have, for every sort of
declaration in every place where one can be. `values` is every form of a first value for every kind of variable, and `constants` has expressions wherever a
constant has to be. That's 80,000 lines. npkcee has to take or refuse each as GCC does, or as Clang does. KNOWN has the rest, with the reason.
"""
import collections, concurrent.futures, itertools, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NPKCEE = ROOT + "/build/npkcee"

# --- operators -------------------------------------------------------------------------------------------------

KINDS = {"b": "_Bool b;", "c": "char c;", "i": "int i;", "u": "unsigned long u;", "n": "_BitInt(17) n;", "e": "enum E e;", "f": "float f;",
         "z": "_Complex double z;", "dec": "_Decimal64 dec;", "p": "int *p;", "pc": "const int *pc;", "pv": "void *pv;", "pcv": "const void *pcv;",
         "pf": "int (*pf)(int);", "pi": "struct I *pi;", "pp": "int **pp;", "s": "struct S s;", "t": "struct T t;", "uu": "union U uu;", "a": "int a[4];",
         "ap": "int (*ap)[4];", "v": "int v __attribute__((vector_size(16)));", "w": "float w __attribute__((vector_size(16)));", "fn": "int fn(int);",
         "vf": "void vf(void);", "np": "typeof(nullptr) np;", "ai": "_Atomic int ai;", "ci": "extern const int ci;", "pr": "int *restrict pr;",
         "pch": "char *pch;", "puc": "unsigned char *puc;"}
TWO = ["({x}) + ({y})", "({x}) - ({y})", "({x}) * ({y})", "({x}) / ({y})", "({x}) % ({y})", "({x}) & ({y})", "({x}) << ({y})", "({x}) < ({y})",
       "({x}) == ({y})", "({x}) && ({y})", "({x}), ({y})", "{x} = {y}", "{x} += {y}", "{x} -= {y}", "{x} *= {y}", "{x} %= {y}", "{x} |= {y}", "{x} <<= {y}",
       "i ? {x} : {y}", "{x} ?: {y}", "{x}[{y}]", "({{ typeof({x}) q = {y}; (void) 0; }})", "fn({x}), {y}"]
ONE = ["+{x}", "-{x}", "~{x}", "!{x}", "*{x}", "&{x}", "++{x}", "{x}--", "sizeof({x})", "sizeof {x}", "_Alignof(typeof({x}))", "(int) {x}", "(float) {x}",
       "(void *) {x}", "(void) {x}", "(struct S) {x}", "(_Bool) {x}", "({{ switch ({x}) {{ default: }} 0; }})", "({{ if ({x}) i = 1; 0; }})",
       "({{ while ({x}) break; 0; }})", "{x}.a", "{x}->a", "{x}(1)", "{x}()", "(typeof(nullptr)) {x}", "_Generic({x}, default: 1)", "&*{x}", "*&{x}",
       "&{x}[1]", "__real__ {x}", "__builtin_constant_p({x})", "({{ return {x}; 0; }})", "({{ static int q = sizeof {x}; q; }})", "(_BitInt(9)) {x}",
       "(int *) {x}", "(enum E) {x}", "(_Decimal32) {x}", "(union U) {x}", "({{ constexpr int q = {x}; 0; }})", "({{ typeof({x}) q = {{ {x} }}; 0; }})",
       "({{ typeof({x}) q = {{ }}; 0; }})", "({{ goto *{x}; 0; }})", "({{ int q[{x}]; 0; }})", "_Generic({x}, int: 1, float: 2)", "1 << {x}",
       "__builtin_abs({x})", '({{ __asm__("" : "+r"({x})); 0; }})', "({{ struct {{ int m : 3; }} q = {{ {x} }}; 0; }})"]
TYPES = "enum E { A, B }; struct S { int a; }; struct T { int a; float b; }; union U { int a; float b; }; struct I;\n"


def operators():
    for form, count in [(f, 1) for f in ONE] + [(f, 2) for f in TWO]:
        for names in itertools.product(KINDS, repeat=count):
            e = form.format(**dict(zip("xy", names)))
            declared = " ".join(KINDS[k] for k in sorted({*names, "i", "fn"}))
            yield e, f"{TYPES}{declared}\nint test(void) {{ (void) ({e}); return 0; }}\n"


# --- the words of a declaration -----------------------------------------------------------------------------------

WORDS = ["static", "extern", "register", "auto", "typedef", "_Thread_local", "constexpr", "inline", "_Noreturn", "const", "volatile", "restrict", "_Atomic",
         "_Alignas(16)", "[[deprecated]]", "__attribute__((unused))", "[[noreturn]]", "[[nodiscard]]", "[[maybe_unused]]", "[[fallthrough]]", "[[unsequenced]]",
         "__extension__", "_Alignas(1)", "[[gnu::aligned(8)]]"]
SORTS = {"int": "int {n}", "fun": "int {n}(void)", "ptr": "int *{n}", "arr": "int {n}[3]", "vla": "int {n}[k]", "open": "int {n}[]", "st": "struct S {n}",
         "none": "int", "tag": "struct Q {{ int a; }}", "enum": "enum Q {{ QA }}", "init": "int {n} = 3", "binit": "int {n}[] = {{ 1, 2 }}",
         "vinit": "int {n} = k", "bf": "int {n} : 3", "void": "void {n}", "fp": "int (*{n})(void)", "inc": "struct None {n}"}
PLACES = {"file": "{d};", "block": "void f(int k) {{ {d}; }}", "param": "void f(int k, {d});", "pdef": "void f(int k, {d}) {{ }}",
          "member": "struct M {{ int k; {d}; }};", "for": "void f(int k) {{ for ({d}; k; ) k = 0; }}", "cast": "void f(int k) {{ (void) sizeof({d}); }}",
          "comp": "void f(int k) {{ (void) ({d}) {{ }}; }}", "if": "int k; int main(void) {{ {d}; {{ {d}; }} }}", "body": "{d} {{ }}"}


def words():
    for (where, place), (sort, d) in itertools.product(PLACES.items(), SORTS.items()):
        for some in [(w,) for w in WORDS] + list(itertools.combinations(WORDS, 2)):
            text = " ".join(some) + " " + d.format(n="" if where in ("cast", "comp") else "x")
            outside = "extern int k;\n" if where in ("file", "if") else ""
            yield f"{where}, {sort}: {' '.join(some)}", f"struct S {{ int a; }};\n{outside}{place.format(d=text)}\n"


# --- first values --------------------------------------------------------------------------------------------------

VARIABLES = {"int": "int x", "ptr": "int *x", "cptr": "const char *x", "st": "struct S x", "nest": "struct N x", "un": "union U x", "arr": "int x[3]",
             "open": "int x[]", "chr": "char x[4]", "copen": "char x[]", "aos": "struct S x[2]", "aa": "int x[2][2]", "aopen": "int x[][2]", "flex": "struct F x",
             "cplx": "_Complex double x", "vec": "V x", "bool": "_Bool x", "enum": "enum E x", "fp": "int (*x)(void)", "vla": "int x[k]", "bit": "struct B x",
             "np": "typeof(nullptr) x", "wc": "__WCHAR_TYPE__ x[]", "ac": "char x[2][4]", "at": "_Atomic int x", "dec": "_Decimal64 x", "anon": "struct A x",
             "big": "_BitInt(200) x", "pa": "int (*x)[3]"}
VALUES = ["1", "1.5", "{ 1 }", "{ }", "{ 1, 2 }", "{ 1, 2, 3, 4, 5 }", "{ { 1 } }", "{ { } }", "{ { 1, 2 } }", "{ { 1 }, { 2 } }",
          "{ { 1, 2 }, { 3, 4 }, { 5 } }", "{ { { 1 } } }", "0", "nullptr", "(void *) 0", "{ 0 }", '"abc"', '{ "abc" }', '"abcd"', '"abcde"', '{ "ab", "cd" }',
          'L"ab"', "{ .a = 1 }", "{ .b = 1 }", "{ .a = 1, .a = 2 }", "{ .zz = 1 }", "{ [0] = 1 }", "{ [1] = 1, 2 }", "{ [2] = 1, 2 }", "{ [5] = 1 }",
          "{ [-1] = 1 }", "{ [0 ... 1] = 3 }", "{ [1 ... 0] = 3 }", "{ [0].a = 1 }", "{ .a[0] = 1 }", "{ .s.a = 1 }", "{ .s = { 1 } }", "{ .s = 1 }",
          "{ .s = 1, .s.b = 2 }", "{ [0][1] = 2 }", "s", "{ s }", "{ s, 1 }", "a", "{ a }", "&i", "{ &i, 0 }", "f", "{ f }", "{ f, f }", "i", "{ i }",
          "{ i, i }", "A", "{ A, B }", "1i", "{ 1i }", "{ 1, 2i }", "(struct S) { 1, 2 }", "(int[]) { 1, 2 }", "{ (int[]) { 1, 2 } }", "(int[3]) { 1, 2 }", "v",
          "{ v }", "{ .n = 1, .m = { 1, 2 } }", "{ 1, { 1, 2 } }", "{ 1, 2, 3 }", "{ .a = }", "{ , }", "{ 1, }", "{ 1 2 }", "{ a: 1 }", "{ [0] 1 }", "{ .a 1 }",
          "{ .in = 1 }", "{ 5, .in = 1 }", "{ [0] = { 1 }, 5 }", "{ { .a = 1 }, .b = 2 }", "{ {{ 1, 2 }} }", '"a" "b"', '("abc")', '{ ("abc") }', "({ 1; })",
          "__func__", "sizeof x", "{ sizeof x }", "x", "{ .a = 1, 2, 3 }", "{ [i] = 1 }", "{ [1.0] = 1 }", "{ [A] = 1 }", "'a'", "{ 'a', 'b', 0 }", "&s",
          "{ &s, &s }", "&&lab", "-1", "1e400", "1 / 0", "300"]
WAYS = {"static": "static {t} = {i};", "block": "void g(int k) {{ lab: {t} = {i}; }}", "sblock": "void g(int k) {{ lab: static {t} = {i}; }}",
        "constexpr": "constexpr {t} = {i};", "lit": "void g(int k) {{ (void) ({n}) {i}; }}", "auto": "void g(int k) {{ lab: extern {t}; auto y = {i}; }}"}
THERE = 'struct S { int a, b; }; struct N { struct S s; int c; }; union U { int a; float b; struct S s; }; struct F { int n; int m[]; }; struct B { int a : 3; unsigned : 2; int b : 5; }; struct A { int o; union { int in; float fl; }; }; typedef int V __attribute__((vector_size(16))); enum E { A, B }; extern int i, a[3]; extern struct S s; extern V v; int f(void);\n'


def values():
    for (way, text), (kind, d), v in itertools.product(WAYS.items(), VARIABLES.items(), VALUES):
        if way == "lit" and not v.startswith("{") or kind == "vla" and way in ("static", "constexpr"): continue
        bare = d.replace(" x", "").replace("*x", "*").replace("(x)", "()")
        yield f"{way}, {kind}: {v}", THERE + text.format(t=d, i=v, n=bare) + "\n"


# --- constants -----------------------------------------------------------------------------------------------------

EXPRESSIONS = ["1", "1 + 1", "(int) 1.5", "(int) 1.5f + 1", "1.5 > 1", "(int) (1.5 + 1)", "1 ? 2 : 3", "1 ? 2 : 1 / 0", "1 ", " 1 / 0", "0 && f()", "1 ? 2 : f()",
               "1, 2", "(1, 2)", "sizeof(int)", "sizeof(int[k])", "sizeof i", "sizeof f()", "_Alignof(int)", "_Alignof(struct S)", "i", "ci", "sci", "ce", "A",
               "(enum E) 1", "'a'", "L'a'", '"abc"[1]', '"abc"[0] == \'a\'', '*"abc"', "&i == 0", "&i != 0", "(long) &i", "(int) (long) &i", "(char *) 5 == 0",
               '!"abc"', "!&i", "&i - &i", "&a[1] - &a[0]", "&a[1] == &a[2]", "(long) &a[1] - (long) &a[0]", "(long) &((struct S *) 0)->b",
               "__builtin_offsetof(struct S, b)", "(int) __builtin_offsetof(struct S, b)", "(int) &((struct S *) 0)->b", "nullptr == 0", "nullptr == nullptr",
               "(int) nullptr", "(_Bool) nullptr", "(void *) 0 == 0", "(int) (void *) 0", "(long) (void *) 5", "__builtin_constant_p(1)", "__builtin_constant_p(i)",
               "__builtin_choose_expr(1, 2, i)", "__builtin_types_compatible_p(int, int)", '__builtin_strlen("abc")', "__builtin_popcount(7)", "__builtin_clz(1)",
               "__builtin_bswap32(1)", "__builtin_abs(-3)", "__builtin_isnan(1.0)", "__builtin_expect(1, 1)", "(int) __builtin_inf()", "__builtin_inf() > 1",
               "(int) __builtin_sqrt(4.0)", "__builtin_add_overflow_p(1, 2, 3)", "_Generic(1, int: 1, default: 2)", "_Generic(i, int: 1, default: i)", "({ 1; })",
               "~0", "-1", "!0", "-(-2147483647 - 1)", "1 << 31", "1 << 32", "1 << -1", "-1 << 1", "-1 >> 1", "2147483647 + 1", "2147483647 * 2", "1 / 0", "1 % 0",
               "(-2147483647 - 1) / -1", "0x80000000", "4294967295u + 1", "(unsigned char) 300", "(signed char) 200", "(_Bool) 5", "(_Bool) 0.5", "1.0", "1.0f", "1i",
               "(int) 1i", "__real__ 1i", "__imag__ 2i", "(long long) 1 << 40", "sizeof(struct I)", "sizeof(void)", "sizeof f", "_Countof a",
               "sizeof a / sizeof a[0]", "(int) sizeof(char[3])", "a[1]", "sa[1]", "csa[1]", "cea[1]", "ces.b", "css.b", "(struct S) { 1, 2 }.b",
               "((struct S) { 1, 2 }).b", "(int[]) { 1, 2 }[1]", "(int) { 3 }", "(constexpr int) { 3 }", "(static const int) { 3 }", "+1", "+'a'", "1 == 1.0",
               "(float) 0.1 == 0.1", "(float) 0.1 == 0.1f", "0.1 + 0.2 == 0.3", "(int) (0.1 + 0.2) * 10", "(int) 1e10", "(unsigned) -1.0", "(int) 1e400", "1e400 > 0",
               "(long) 0x7fffffffffffffff + 1", "3000000000", "0b101", "0o17", "1'000", "true", "false", "true + true", "1wb", "(int) 5uwb", "1.5df > 1",
               "(int) 1.5df", "__LINE__", "__COUNTER__ >= 0", "__func__[0]", "f == 0", "f != 0", "!f", "&f == f", "(long) f", "&&lab != 0", "x++", "i = 1",
               "(void) 0", "(1 ? 0 : i)", "(0 ? i : 5)", "1 ?: i", "0 ?: 4", "(int) 3.99", "- 5 / 2", "-5 % 3", "5u - 6 > 0", "sizeof(1 ? 1 : 1.0)", "(char) 0x1ff",
               '"a" "b"[1]', 'sizeof "abc"', 'sizeof L"abc"', "_Alignof(max_t)", "(int) (float) 16777217", "16777217.0f == 16777216", "(1 ? (void *) 0 : &i) == 0",
               "((void) 1, 2)", "ce + 1", "&ce == 0", "ced > 1", "(int) ced", "cep == 0", "1 || 1 / 0"]
NEEDED = {"enum": "enum Z {{ Q = {e} }};", "case": "void g(int j, int k) {{ lab: switch (j) {{ case {e}: ; }} }}",
          "sassert": 'void g(int k) {{ lab: static_assert({e}, ""); }}', "width": "struct W {{ int m : {e}; }};",
          "align": "void g(int k) {{ lab:; _Alignas({e}) int q; }}", "len": "int q[{e}];", "static": "void g(int k) {{ lab:; static long q = {e}; }}",
          "sdouble": "static double q = {e};", "constexpr": "void g(int k) {{ lab:; constexpr int q = {e}; }}", "desig": "int q[100] = {{ [{e}] = 1 }};",
          "npc": "int *q = {e};", "choose": "void g(int k) {{ lab:; __builtin_choose_expr({e}, i, 1) = 3; }}", "bitint": "_BitInt({e}) q;",
          "vsize": "typedef int VV __attribute__((vector_size(({e}) * 4)));"}
AROUND = 'struct S { int a, b; }; struct I; enum E { A, B }; extern int i, a[4]; extern const int ci; static const int sci = 5; constexpr int ce = 5; static int sa[] = { 1, 2 }; static const int csa[] = { 1, 2 }; constexpr int cea[] = { 1, 2 }; constexpr struct S ces = { 1, 2 }; static const struct S css = { 1, 2 }; constexpr double ced = 2.0; constexpr int *cep = 0; int f(void); typedef long double max_t; extern int x;\n'


def constants():
    for (where, text), e in itertools.product(NEEDED.items(), EXPRESSIONS):
        yield f"{where}: {e}", AROUND + text.format(e=e) + "\n"


# What npkcee takes or refuses alone, and why that's no matter.
KNOWN = re.compile("|".join([
    # A sum of a _Bool and a pointer isn't C, though both others take it when it's written this way.
    r"b \+= ",
    # An attribute before `[[ ]]`, or `__extension__` after one, is taken wherever it stands.
    r"__attribute__\(\(unused\)\) (\[\[|__extension__)", r"\]\] __extension__", r"^(param|pdef), .*: __extension__$",
    # `auto` and _Thread_local with nothing declared, and what a register can't have when nobody asks for its address.
    r"auto _Thread_local$", r"^comp, .*: register", r"^file, open: _Thread_local ",
    # npkcee works out more than has to be known: floating numbers, addresses and what isn't chosen.
    r"^(align|bitint|case|choose|constexpr|desig|enum|len|npc|sassert|vsize|width|static|sdouble): ", r"^constexpr, (dec|flex): ", r"^sblock, bool: &&lab",
]))
# Of those only the ones that npkcee takes.
STRICT = re.compile(r"^(align|bitint|case|choose|constexpr|desig|enum|len|npc|sassert|vsize|width|static|sdouble): ")
REFUSED = {"constexpr: ({ 1; })", "desig: \"abc\"[0] == 'a'", "vsize: __builtin_bswap32(1)"}


def takes(compiler, text):
    r = subprocess.run([compiler, "-std=gnu23", "-w", "-fsyntax-only", "-x", "c", "-"], input=text.encode(), capture_output=True)
    return r.returncode == 0, r.stderr.decode(errors="replace")


def one(line):
    what, text = line
    mine, said = takes(NPKCEE, text)
    if "mistake in npkcee itself" in said: return what, "npkcee fails", said
    if mine == takes("gcc", text)[0] or mine == takes("clang-20", text)[0]: return None
    if KNOWN.search(what) and (mine or not STRICT.search(what) or what in REFUSED): return what, "", ""
    return what, "takes" if mine else "refuses", said


def main():
    names = [a for a in sys.argv[1:] if "/" not in a]
    k, n = map(int, next((a for a in sys.argv[1:] if "/" in a), "1/1").split("/"))
    lines = [line for make in (operators, words, values, constants) if not names or make.__name__ in names for line in make()][k - 1::n]
    count = collections.Counter()
    with concurrent.futures.ThreadPoolExecutor(max(4, os.cpu_count() or 4)) as pool:
        for r in pool.map(one, lines):
            if r is None: continue
            count[r[1]] += 1
            if r[1] and count[r[1]] <= 20: print(f"npkcee {r[1]} alone: {r[0]}    {next((m for m in r[2].splitlines() if 'error' in m), '')[:160]}")
    bad = sum(v for w, v in count.items() if w)
    print(f"{len(lines)} lines, of which npkcee alone takes or refuses {bad}, and {count['']} that are known")
    return bad > 0


if __name__ == "__main__":
    sys.exit(main())
