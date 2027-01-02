#!/usr/bin/env python3
"""Do functions compiled by npkcee and by Clang understand each other?

    tests/abi.py [COUNT] [SEED] [-j N] [--other gcc] [--ms] [--m32] [--no-387]

Makes COUNT random functions (10,000 if not said), 50 to a program: with records of
every shape, bit-fields, packed and aligned ones, long doubles and __int128s, some of
them variadic. Half of those are called through an inline function that passes its `...`
on, except by Clang, which can't do that; and with GCC half of those with narrow arguments
are called with something above these in their registers. Each program is in two halves, one with the
functions and one that calls them, and every value that crosses is printed on both sides.
It's built four ways, with npkcee and the other compiler on either side, and all four
have to print the same. The sizes and offsets that each half sees are printed too. With --ms
most of the functions are called as Windows' are, with the attribute `ms_abi`, and with --m32
as on the i386, some of them with an attribute that has arguments in registers. --no-387 is beside that one:
floating-point numbers come back in whole registers, as -mno-fp-ret-in-387 asks for.
"""
import argparse, concurrent.futures, os, random, shutil, subprocess, sys, tempfile

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "tools"))
import low

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NPKCEE = os.path.join(ROOT, "build", "npkcee")
PER_FILE = 50

# Vectors, whose elements are printed one at a time: the name, the type of an element, and how many.
VECTORS = {"v%d%s" % (n, w): (t, n) for t, w, sizes in (("signed char", "qi", (1, 2, 4, 8, 16, 32, 64)), ("short", "hi", (2, 4, 8)), ("int", "si", (1, 2, 4, 8, 16)),
           ("long", "di", (1, 2, 4, 8)), ("float", "sf", (1, 2, 4, 8, 16)), ("double", "df", (1, 2, 4, 8)), ("__int128", "ti", (1, 2)), ("half", "hf", (2, 4, 8, 16, 32))) for n in sizes}
SIZES = {"signed char": 1, "short": 2, "int": 4, "long": 8, "float": 4, "double": 8, "__int128": 16, "half": 2}

SCALARS = ["char", "signed char", "unsigned char", "short", "unsigned short", "int", "unsigned", "long", "unsigned long",
           "long long", "float", "double", "long double", "_Bool", "void *", "__int128", "unsigned __int128", "enum small",
           "_Complex float", "_Complex double", "_Complex long double", "_Complex int", "_Complex char", "_Complex long"] + list(VECTORS)
WEIGHTS = [6, 2, 4, 4, 4, 12, 4, 8, 4, 2, 10, 12, 4, 2, 4, 2, 2, 2, 4, 4, 2, 2, 2, 2] + [1] * len(VECTORS)
# And whole numbers of any width, from C23.
WIDTHS = {"bits7": 7, "bits65": 65, "ubits100": 100, "bits128": 128, "bits200": 200, "ubits512": 512}
SCALARS += list(WIDTHS)
WEIGHTS += [1] * len(WIDTHS)
# And the smallest and the largest floating type.
OTHERS = {"half": "_Float16", "brain": "__bf16", "quad": "__float128", "chalf": "_Complex _Float16", "cquad": "_Complex _Float128"}
SCALARS += list(OTHERS)
DECIMAL = {"float": "dec32", "double": "dec64", "quad": "dec128", "long double": "dec128"}
WEIGHTS += [3, 2, 4, 2, 2]
M32 = "--m32" in sys.argv
# With it GCC looks for what libgcc's functions give back in the wrong place, so there's nothing here that needs one.
NO_387 = "--no-387" in sys.argv
NEED_LIBGCC = {"half": "float", "quad": "double", "chalf": "_Complex float"}
WAYS = ["stdcall", "fastcall", "thiscall", "cdecl", "regparm(0)", "regparm(1)", "regparm(2)", "regparm(3)", "regparm(3)", "stdcall, regparm(2)", "cdecl, regparm(1)"]
if M32:
    # There's no __int128. Vectors of 8 bytes and less go in MMX's registers with GCC, where neither npkcee nor Clang puts them, and not all of the others are there.
    KEPT = [i for i, t in enumerate(SCALARS) if "int128" not in t and t not in ("_Complex long double", "cquad", "brain") and (t not in VECTORS or SIZES[VECTORS[t][0]] * VECTORS[t][1] == 16 and VECTORS[t][0] not in ("__int128", "half"))]
    SCALARS, WEIGHTS = [SCALARS[i] for i in KEPT], [WEIGHTS[i] for i in KEPT]
SMALL = ["int", "unsigned", "long", "unsigned long", "long long", "double", "void *", "_Complex float", "_Complex int", "v2si", "v2sf", "v4hi", "bits7", "half"]
WHOLE = {"signed char": 8, "unsigned char": 8, "short": 16, "unsigned short": 16, "int": 32, "unsigned": 32, "long": 64, "unsigned long": 64, "long long": 64}


# Bit-fields beside what goes in the other kind of register: where each half of these goes
# is decided by where exactly the bits are. Three of them are in every program.
TELLING = [["double", ("int", 8), ("int", 8)], [("long", 33), "float"], ["float", ("int", 20), ("int", 20)], [("int", 31), ("int", 2), "double"],
           ["double", ("long", 40)], [("unsigned", 1), "float", "float", "float"], ["float", "float", ("short", 9), ("short", 9)], [("long", 60), ("long", 60)],
           ["float", ("char", 3), "float", "float"], [("int", 32), ("int", 32), "double"], ["double", "float", ("int", 1)]]

if M32:
    WHOLE["long"] = WHOLE["unsigned long"] = 32
    TELLING = [[("long long", m[1]) if m[0] == "long" else m for m in one] for one in TELLING]
    VECTORS = {v: ("long long" if t == "long" else t, n) for v, (t, n) in VECTORS.items() if v in SCALARS}
    SIZES["long long"] = 8


class Maker:
    def __init__(self, seed, gcc=False, avx=False, ms=False):
        self.seed, self.gcc, self.avx, self.ms = seed, gcc, avx, ms
        self.r = random.Random(seed)
        self.records = []           # (name, C text, size guess, members)
        self.lines = []

    def scalar(self):
        t = self.r.choices(SCALARS, WEIGHTS)[0]
        if NO_387: return NEED_LIBGCC.get(t, t)
        # Clang has no decimal numbers.
        if self.gcc and not self.ms and t in DECIMAL and self.r.random() < 0.2:
            return DECIMAL[t]
        # And GCC 13 loses half of the bytes of a union with a vector of one __int128. Two _Float16 are passed another way by Clang.
        # And GCC 15 loses the second eight bytes of a struct with four _Complex _Float16.
        return "half" if t == "brain" and not self.gcc else "quad" if t == "chalf" and self.gcc else "float" if t in ("v1sf", "v2hf") and not self.gcc else "v2di" if t == "v1ti" and self.gcc else t

    def type(self, record_chance):
        if self.records and self.r.random() < record_chance:
            return self.r.choice(self.records)
        return self.scalar()

    # `fill` and `show` for something of type `t` that `path` names.
    def fill(self, t, path, out, depth=0):
        r = self.r
        if not isinstance(t, str):
            for kind, mt, name, n in t[2]:
                if kind == "bits":
                    out.append("%s.%s = (%s)NEXT;" % (path, name, mt))
                elif kind == "array":
                    v = "i%d" % depth
                    inner = []
                    self.fill(mt, "%s.%s[%s]" % (path, name, v), inner, depth + 1)
                    out.append("for (int %s = 0; %s < %d; %s++) { %s }" % (v, v, n, v, " ".join(inner)))
                else:
                    self.fill(mt, "%s.%s" % (path, name), out, depth)
                if t[1] == "union":
                    break
        elif t in VECTORS:
            for i in range(VECTORS[t][1]):
                self.fill(VECTORS[t][0], "%s[%d]" % (path, i), out, depth)
        elif t.startswith("_Complex"):
            for part in ("__real__", "__imag__"):
                self.fill(t[9:], "%s %s" % (part, path), out, depth)
        elif t in ("chalf", "cquad"):
            for part in ("__real__", "__imag__"):
                self.fill(t[1:], "%s %s" % (part, path), out, depth)
        elif t in ("float", "double", "long double", "half", "quad", "dec32", "dec64", "dec128"):
            out.append("%s = (%s)((int)(NEXT %% 20001) - 10000) / 8;" % (path, t))
        elif t == "void *":
            out.append("%s = (void *)NEXT;" % path)
        elif t in WIDTHS:
            out.append("%s = (%s)NEXT;" % (path, t))
            for _ in range((WIDTHS[t] - 1) // 64):
                out.append("%s = %s << 64 | (%s)NEXT;" % (path, path, t))
        elif t.endswith("__int128"):
            out.append("%s = (%s)NEXT << 64 | NEXT;" % (path, t))
        elif t == "enum small":
            out.append("%s = (enum small)(NEXT %% 3);" % path)
        else:
            out.append("%s = (%s)NEXT;" % (path, t))

    def show(self, t, path, out, depth=0):
        if not isinstance(t, str):
            for kind, mt, name, n in t[2]:
                if kind == "array":
                    v = "i%d" % depth
                    inner = []
                    self.show(mt, "%s.%s[%s]" % (path, name, v), inner, depth + 1)
                    out.append("for (int %s = 0; %s < %d; %s++) { %s }" % (v, v, n, v, " ".join(inner)))
                elif kind == "bits":
                    out.append('printf(" %%lld", (long long)%s.%s);' % (path, name))
                else:
                    self.show(mt, "%s.%s" % (path, name), out, depth)
                if t[1] == "union":
                    break
        elif t in VECTORS:
            for i in range(VECTORS[t][1]):
                self.show(VECTORS[t][0], "%s[%d]" % (path, i), out, depth)
        elif t.startswith("_Complex"):
            for part in ("__real__", "__imag__"):
                self.show(t[9:], "%s %s" % (part, path), out, depth)
        elif t in ("chalf", "cquad"):
            for part in ("__real__", "__imag__"):
                self.show(t[1:], "%s %s" % (part, path), out, depth)
        elif t in ("float", "double", "half", "brain", "quad", "dec32", "dec64", "dec128"):
            out.append('printf(" %%.4f", (double)%s);' % path)
        elif t == "long double":
            out.append('printf(" %%.4Lf", %s);' % path)
        elif t == "void *":
            out.append('printf(" %%p", %s);' % path)
        elif t in WIDTHS:
            for k in reversed(range((WIDTHS[t] + 63) // 64)):
                out.append('printf("%s%%llx", (unsigned long long)(%s >> %d));' % ("_" if k + 1 < (WIDTHS[t] + 63) // 64 else " ", path, 64 * k if WIDTHS[t] > 64 else 0))
        elif t.endswith("__int128"):
            out.append('printf(" %%llx:%%llx", (unsigned long long)((unsigned __int128)%s >> 64), (unsigned long long)%s);' % (path, path))
        else:
            out.append('printf(" %%lld", (long long)%s);' % path)

    def record(self):
        r = self.r
        n = len(self.records)
        kind = "union" if r.random() < 0.15 else "struct"
        members, text = [], []
        count = r.choices([0, 1, 2, 3, 4, 5, 7], [1, 8, 12, 9, 5, 3, 2])[0]
        same = self.scalar() if r.random() < 0.25 else None
        for i in range(count):
            name = "m%d" % i
            t = same or self.type(0.25)
            # Clang loses the first half of a union with a __float128 and a struct that ends in a whole number. GCC doesn't, and neither does npkcee.
            if kind == "union" and t == "quad" and not self.gcc: t = "double"
            if isinstance(t, str) and t in WHOLE and r.random() < 0.3:
                bits = WHOLE[t]
                if r.random() < 0.12:
                    nameless = r.choice([0, 0, r.randint(1, bits)])
                    # GCC and Clang differ on those, and npkcee does as GCC (tests/unnamed.py).
                    text.append("%s : %d;" % (t, nameless if self.gcc else 0))
                width = r.randint(1, bits)
                members.append(("bits", t, name, width))
                text.append("%s %s : %d;" % (t, name, width))
                continue
            tn = t if isinstance(t, str) else t[0]
            extra = " __attribute__((aligned(%d)))" % r.choice([1, 2, 4, 8, 16, 32]) if r.random() < 0.04 else ""
            if r.random() < 0.2:
                k = r.randint(1, 5)
                members.append(("array", t, name, k))
                text.append("%s %s[%d]%s;" % (tn, name, k, extra))
            else:
                members.append(("one", t, name, 0))
                text.append("%s %s%s;" % (tn, name, extra))
        after = ""
        if r.random() < 0.07:
            after = " __attribute__((packed))"
        elif r.random() < 0.04:
            after = " __attribute__((aligned(%d)))" % r.choice([4, 8, 16, 32])
        name = "%s r%d" % (kind, n)
        self.lines.append("%s { %s }%s;" % (name, " ".join(text), after))
        self.records.append((name, kind, members))

    def helpers(self):
        for t in self.records:
            tag = t[0].split()[1]
            out = []
            self.fill(t, "(*p)", out)
            self.lines.append("static void fill_%s(%s *p) { memset(p, 0, sizeof *p); %s }" % (tag, t[0], " ".join(out)))
            out = []
            self.show(t, "(*p)", out)
            self.lines.append("static void show_%s(const %s *p) { %s }" % (tag, t[0], " ".join(out)))
        for i, t in enumerate(SCALARS + (sorted(set(DECIMAL.values())) if self.gcc and not self.ms else [])):
            out = []
            self.fill(t, "(*p)", out)
            self.lines.append("static void fill_s%d(%s *p) { %s }" % (i, t, " ".join(out)))
            out = []
            self.show(t, "(*p)", out)
            self.lines.append("static void show_s%d(%s const *p) { %s }" % (i, t, " ".join(out)))
        out = []
        for t in self.records:
            out.append('printf("%s %%zu %%zu", sizeof(%s), __alignof__(%s));' % (t[0], t[0], t[0]))
            for kind, mt, name, n in t[2]:
                if kind != "bits":
                    out.append('printf(" %%zu", offsetof(%s, %s));' % (t[0], name))
                else:
                    # Where its bits are: all of them on, and look.
                    out.append('{ %s x; memset(&x, 0, sizeof x); x.%s = (%s)-1; for (size_t i = 0; i < sizeof x; i++) printf("%%02x", ((unsigned char *)&x)[i]); }' % (t[0], name, mt))
            out.append('puts("");')
        self.lines.append("static void layout(void) { %s }" % "\n    ".join(out))

    @staticmethod
    def tag(t):
        return "s%d" % (SCALARS + sorted(set(DECIMAL.values()))).index(t) if isinstance(t, str) else t[0].split()[1]

    @staticmethod
    def name(t):
        return t if isinstance(t, str) else t[0]

    # Is there a vector of 32 bytes in it, or of 64?
    def has_wide(self, t):
        if isinstance(t, str):
            return t in VECTORS and SIZES[VECTORS[t][0]] * VECTORS[t][1] >= 32
        return any(self.has_wide(m[1]) for m in t[2])

    # Is there something in it that's aligned to 16 bytes on the i386's stack?
    def has_even(self, t):
        if isinstance(t, str): return t in VECTORS or t in ("quad", "dec128", "cquad")
        return any(self.has_even(m[1]) for m in t[2])

    def program(self):
        r = self.r
        self.lines += ["#include <stdio.h>", "#include <string.h>", "#include <stddef.h>", "#include <stdarg.h>",
                       "enum small { ONE, TWO, THREE };",
                       "static unsigned long long state;",
                       "static unsigned long long next(void) { state = state * 6364136223846793005ULL + 1442695040888963407ULL; return state >> 11 ^ state << 40; }",
                       "#define NEXT next()"]
        for v, (t, n) in VECTORS.items():
            self.lines.append("typedef %s %s __attribute__((vector_size(%d)));" % (OTHERS.get(t, t), v, SIZES[t] * n))
        for t, bits in WIDTHS.items():
            self.lines.append("typedef %s_BitInt(%d) %s;" % ("unsigned " if t[0] == "u" else "", bits, t))
        self.lines.append("#ifdef __clang__\n#define _Float128 __float128\n#endif")
        if self.gcc and not self.ms:
            self.lines.append("typedef _Decimal32 dec32; typedef _Decimal64 dec64; typedef _Decimal128 dec128;")
        for t, text in OTHERS.items():
            self.lines.append("typedef %s %s;" % (text, t))
        for k in range(3):
            members, text = [], []
            for i, t in enumerate(TELLING[(self.seed * 3 + k) % len(TELLING)]):
                members.append(("one", t, "m%d" % i, 0) if isinstance(t, str) else ("bits", t[0], "m%d" % i, t[1]))
                text.append("%s m%d;" % (t, i) if isinstance(t, str) else "%s m%d : %d;" % (t[0], i, t[1]))
            name = "struct r%d" % len(self.records)
            self.lines.append("%s { %s };" % (name, " ".join(text)))
            self.records.append((name, "struct", members))
        for _ in range(r.randint(8, 16)):
            self.record()
        self.helpers()
        header, callee, caller = self.lines, [], []
        for f in range(PER_FILE):
            ret = None if r.random() < 0.1 else self.type(0.55)
            # GCC's own functions lose one of these where they have to align the stack, as ecx says where it was.
            if NO_387 and ret == "long double": ret = "double"
            # Without AVX, GCC returns the large vectors in memory and Clang in several registers. A vector of
            # one float is GCC's in memory and Clang's in a register: see scalar(). npkcee does as GCC, both times.
            if not self.gcc and isinstance(ret, str) and (ret == "v1df" or ret in VECTORS and SIZES[VECTORS[ret][0]] * VECTORS[ret][1] > (64 if self.avx == 2 else 32 if self.avx else 16)):
                ret = "v4si"
            params = [self.type(0.45) for _ in range(r.choices(range(12), [1, 4, 5, 5, 4, 3, 3, 2, 2, 2, 1, 1])[0])]
            rest = None
            # LLVM doesn't keep to what the ABI has for a vector of 32 bytes with a name, in a function with `...`: Clang and npkcee pass it in memory,
            # and then Clang loses count of the registers.
            wide = self.avx and any(self.has_wide(t) for t in params)
            if params and r.random() < 0.3 and not wide:
                # What the default promotions change can't be asked for.
                promoted = {"char", "signed char", "unsigned char", "short", "unsigned short", "float", "_Bool", "enum small"}
                rest = [t for t in (self.type(0.4) for _ in range(r.randint(0, 9))) if not (isinstance(t, str) and t in promoted)]
                # Of what has more than eight bytes the address is passed there, and GCC 15 reads it as if it were the thing itself.
                if self.ms: rest = [t for t in rest if t in SMALL]
                if isinstance(params[-1], str) and params[-1] in promoted:
                    params.append("int")
            sig = "%s f%d(%s)" % (self.name(ret) if ret else "void", f, ", ".join("%s a%d" % (self.name(t), i) for i, t in enumerate(params)) + (", ..." if rest is not None else "") or "void")
            ms = self.ms and r.random() < 0.8
            if ms: sig = "__attribute__((ms_abi)) " + sig
            # LLVM miscounts where one of these is aligned to 16 bytes and the function takes it off the stack itself, so npkcee refuses that.
            even = any(self.has_even(t) for t in params)
            if M32 and rest is None and not even and r.random() < 0.5: sig = "__attribute__((%s)) " % r.choice(WAYS) + sig
            # Which Clang doesn't have.
            if M32 and "gcc" in sys.argv and r.random() < 0.4: sig = "__attribute__((sseregparm)) " + sig
            header.append(sig + ";")
            body = ['printf("f%d gets");' % f]
            for i, t in enumerate(params):
                body.append("show_%s(&a%d);" % (self.tag(t), i))
            if rest is not None:
                body.append("va_list v; va_start(v, a%d);" % (len(params) - 1))
                # Part of the way with a copy. (Not `va_copy(w, v); va_end(v);` with nothing
                # between: LLVM 20 takes out the va_start then, and Clang's programs crash.)
                turn = r.randrange(len(rest)) if rest and r.random() < 0.4 else -1
                which = "v"
                for i, t in enumerate(rest):
                    if i == turn:
                        body.append("va_list w; va_copy(w, v);")
                        which = "w"
                    body.append("{ %s x = va_arg(%s, %s); show_%s(&x); }" % (self.name(t), which, self.name(t), self.tag(t)))
                if which == "w":
                    body.append("va_end(w);")
                body.append("va_end(v);")
            body.append('puts("");')
            if ret:
                body.append("%s x; state = %d; fill_%s(&x); return x;" % (self.name(ret), r.randrange(1 << 40), self.tag(ret)))
            text = "%s {\n    %s\n}" % (sig, "\n    ".join(body))
            if ms:
                for word in ("va_start", "va_copy", "va_end", "va_list"): text = text.replace(word, "__builtin_ms_" + word)
            callee.append(text)
            body = ["state = %d;" % r.randrange(1 << 40)]
            args = params + (rest or [])
            for i, t in enumerate(args):
                body.append("%s a%d; fill_%s(&a%d);" % (self.name(t), i, self.tag(t), i))
            body.append('printf("f%d given");' % f)
            for i, t in enumerate(args):
                body.append("show_%s(&a%d);" % (self.tag(t), i))
            body.append('puts("");')
            call = "f%d(%s)" % (f, ", ".join("a%d" % i for i in range(len(args))))
            if rest is not None and f % 2 and not ms:
                named = ", ".join("a%d" % i for i in range(len(params)))
                caller.append("#ifdef __clang__\n#define by_f%d f%d\n#else\nstatic inline __attribute__((always_inline)) %s { %sf%d(%s, __builtin_va_arg_pack()); }\n#endif"
                              % (f, f, sig.replace("f%d(" % f, "by_f%d(" % f, 1), "return " if ret else "", f, named))
                call = "by_" + call
            # A call from assembly needn't widen a narrow argument: Clang's functions count on that, GCC's don't.
            narrow = [i for i, t in enumerate(params) if isinstance(t, str) and t in NARROW] if self.gcc and rest is None else []
            if narrow and r.random() < 0.5:
                types = ", ".join("unsigned" if i in narrow else self.name(t) for i, t in enumerate(params))
                body.append("%s = (void *)f%d;" % (sig[:sig.index(" f%d(" % f)] + " (*volatile wide)(%s)" % types, f))
                call = "wide(%s)" % ", ".join("0x%xu | (%s)a%d" % (r.randrange(1 << 32) >> NARROW[params[i]] << NARROW[params[i]], ["unsigned char", "unsigned short"][NARROW[params[i]] == 16], i) if i in narrow else "a%d" % i for i in range(len(params)))
            if ret:
                body.append('%s x = %s; printf("f%d returns"); show_%s(&x); puts("");' % (self.name(ret), call, f, self.tag(ret)))
            else:
                body.append(call + ";")
            caller.append("static void c%d(void) {\n    %s\n}" % (f, "\n    ".join(body)))
        head = "\n".join(header) + "\n"
        a = head + "void callee_layout(void) { layout(); }\n" + "\n".join(callee) + "\n"
        b = head + "void callee_layout(void);\n" + "\n".join(caller) + "\nint main(void) { layout(); callee_layout(); %s return 0; }\n" % " ".join("c%d();" % f for f in range(PER_FILE))
        return a, b


# The widths of what's widened when it's passed.
NARROW = {"char": 8, "signed char": 8, "unsigned char": 8, "short": 16, "unsigned short": 16}


def check(seed, other, keep, avx, ms):
    folder = tempfile.mkdtemp(prefix="npkcee-abi-")
    try:
        a, b = Maker(seed, "gcc" in other, avx, ms).program()
        for name, text in (("a.c", a), ("b.c", b)):
            with open(os.path.join(folder, name), "w") as f:
                f.write(text)
        level = ["-O0", "-O2"][seed % 2]
        # Some builds of GCC are for a newer processor if nothing is said, and pass vectors of 32 bytes in one register.
        plain = ["-march=x86-64"] if "gcc" in other else []
        level = [level, ["", "-mavx2", "-mavx512f"][avx]] if avx else [level]
        said = " ".join(level) + (" -m32" if M32 else "")
        if M32: level = [*level, *low.words(), "-msse2"]
        if NO_387: level, said = [*level, "-mno-fp-ret-in-387"], said + " -mno-fp-ret-in-387"
        for who, command in (("npkcee", [NPKCEE, "-w", *level]), ("other", [other, "-w", "-std=gnu17", *plain, *level])):
            for half in "ab":
                r = subprocess.run(command + ["-c", half + ".c", "-o", "%s-%s.o" % (who, half)], cwd=folder, capture_output=True, timeout=120)
                if ms and who == "other" and b"internal compiler error" in r.stderr:
                    return seed, None           # GCC 15 fails on some of its own calls of this kind
                if r.returncode != 0:
                    return seed, "%s can't compile %s.c: %s" % (who, half, r.stderr.decode(errors="replace")[:500])
        wanted = None
        for x, y in (("other", "other"), ("npkcee", "npkcee"), ("npkcee", "other"), ("other", "npkcee")):
            subprocess.run(["clang-20", *(low.words() if M32 else []), x + "-a.o", y + "-b.o", "-o", "p"], cwd=folder, check=True, capture_output=True)
            r = subprocess.run(["./p"], cwd=folder, capture_output=True, timeout=20)
            got = (r.returncode, r.stdout.decode(errors="replace").split("\n"))
            if got[0] != 0:
                if x == y == "other" and avx: return seed, None
                return seed, "functions by %s, calls by %s (%s): stopped with %d" % (x, y, said, got[0])
            # Each value has to arrive as it was sent, too: or all four could be wrong.
            if x == y == "other":
                at = next((i for i, line in enumerate(got[1]) if " given" in line and got[1][i + 1] != line.replace(" given", " gets")), None)
                # With AVX that's so for both of the others now and then, and then it proves nothing.
                if at is not None: return seed, None if avx else "the other compiler doesn't agree with itself: " + got[1][at]
            wanted = wanted or got
            if got != wanted:
                at = next((i for i in range(len(wanted[1])) if got[1][i:i + 1] != wanted[1][i:i + 1]), -1)
                return seed, "functions by %s, calls by %s (%s): returned %d; line %d is\n    %s\nand should be\n    %s" % (x, y, said, got[0], at + 1, "".join(got[1][at:at + 1]), wanted[1][at])
        return seed, None
    finally:
        if keep:
            print(folder)
        else:
            shutil.rmtree(folder)


def main():
    p = argparse.ArgumentParser()
    p.add_argument("count", nargs="?", type=int, default=10000)
    p.add_argument("seed", nargs="?", type=int, default=1)
    p.add_argument("-j", type=int, default=os.cpu_count())
    p.add_argument("--other", default="clang-20")
    p.add_argument("--m32", action="store_true", help="for the i386")
    p.add_argument("--no-387", action="store_true", help="with -mno-fp-ret-in-387")
    p.add_argument("--avx", action="store_true", help="for processors with AVX2, where vectors of 32 bytes go in one register")
    p.add_argument("--avx512", action="store_true", help="and for those with AVX-512, where vectors of 64 bytes do too")
    p.add_argument("--ms", action="store_true", help="Windows' way to call functions")
    p.add_argument("--keep", action="store_true")
    a = p.parse_args()
    why = low.missing() if a.m32 else ""
    if why: print(f"nothing is tested: {why}"); return
    files = (a.count + PER_FILE - 1) // PER_FILE
    bad = 0
    with concurrent.futures.ThreadPoolExecutor(a.j) as pool:
        for seed, why in pool.map(lambda s: check(s, a.other, a.keep, 2 if a.avx512 else int(a.avx), a.ms), range(a.seed, a.seed + files)):
            if why:
                bad += 1
                if bad <= 10:
                    print("seed %d: %s" % (seed, why))
    print("%d functions in %d programs, each built 4 ways with %s: %d programs differ" % (files * PER_FILE, files, a.other, bad))
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
