#!/usr/bin/env python3
"""Writes npkcee's headers for AVX-512: include/npkcee/avx512*.h.

    scripts/avx512.py [--check]

Almost all of its thousands of functions come in the same few forms, for three widths: the instruction as it is, with a mask that leaves
some elements as they were, and with one that makes them zero. So what's written down here is each instruction once, with the types that it
takes, from Intel's Intrinsics Guide and the instructions' own descriptions. With --check the files have to be what this would write.
tests/avx512.py tries all of them against Clang's.
"""
import os, re, sys

import only64

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HERE = ROOT + "/include/npkcee/"
SIZES = (512, 256, 128)
OLD = set(re.findall(r"(?:\b|^#define )(_mm\w*|_[a-z]\w*)\(", "".join(open(HERE + h).read() for h in ("mmintrin.h", "xmmintrin.h", "emmintrin.h", "pmmintrin.h", "tmmintrin.h",
          "smmintrin.h", "wmmintrin.h", "avxintrin.h", "avx2intrin.h", "fmaintrin.h", "f16cintrin.h", "laterintrin.h")), re.M))
SCALAR = {"ss": "ps", "sd": "pd", "sh": "ph"}
ELEMENT = {"ps": "float", "pd": "double", "ph": "_Float16", "epi8": "char", "epi16": "short", "epi32": "int", "epi64": "long long"}


def vec(kind, n):
    return f"__m{n}" + {"ps": "", "pd": "d", "ph": "h", "bh": "bh"}.get(SCALAR.get(kind, kind), "i")


def width(kind): return {"ps": 32, "pd": 64, "ph": 16, "ss": 32, "sd": 64, "sh": 16, "bh": 16}.get(kind) or int(re.search(r"\d+$", kind)[0])
def px(n): return "_mm" if n == 128 else f"_mm{n}"
def mask(lanes): return f"__mmask{max(8, lanes)}"
def lanes_type(kind, n): return vec(kind, n) if kind == "ph" else f"__v{n // width(kind)}" + {8: "q", 16: "h", 32: "s", 64: "d"}[width(kind)] + ("i" if kind.startswith("ep") else "f")


# A vector of whole numbers that has a sign, or none.
def whole(kind, n, signed=None):
    signed = not kind.startswith("epu") if signed is None else signed
    return f"__v{n // width(kind)}" + {8: "qs", 16: "hi", 32: "si", 64: "di"}[width(kind)] if signed else f"__v{n // width(kind)}" + {8: "qu", 16: "hu", 32: "su", 64: "du"}[width(kind)]


# --- the files ----------------------------------------------------------------------------------------------------------------

files = {}
now = None
made = {}


def start(name, title, needs):
    global now
    now = files[name] = [f"// {title}\n// scripts/avx512.py writes this file: change that, and not this.", needs]


def section(title): now.append("\n// --- " + (title + " ").ljust(110, "-"))
def raw(text): now.append(text)


def note(name):
    if name in OLD: return False
    if name in made: raise SystemExit(f"{name} is made twice")
    made[name] = len(made)
    return True


def fn(sets, ret, name, params, body):
    if note(name): now.append(f"__NPKCEE_{sets} {ret} {name}({', '.join(params) or 'void'}) {{ {body} }}")


def macro(name, params, body):
    if note(name): now.append(f"#define {name}({', '.join(params)}) {body}")


def by_size(sets, n): return sets if n == 512 else sets + "VL" if sets != "F" else "VL"


# One instruction at one width: `args` are the types it takes. What it takes that has to be a constant is in `const`, and `insn` has those
# as %[i] and %[n] then, with what else comes in front of the registers: "vpshufd %[n], ". `dest` says that the first one is also where the
# result goes.
def forms(sets, n, base, insn, ret, args, lanes, const=(), dest=False, which="pmz", m3=None, name=None):
    k = mask(lanes)
    names = ["__a", "__b", "__c", "__d"][:len(args)]
    given = [f"{t} {x}" for t, x in zip(args, names)]
    kind = ("D" if dest else str(len(args))) + "N" * len(const)
    start_ = name or px(n)
    if not const:
        text = f'"{insn} "'
        if "p" in which: fn(sets, ret, f"{start_}_{base}", given, f"__NPKCEE_{kind}({text})" if dest else f"__NPKCEE_{kind}({ret}, {text})")
        if "m" in which:
            if dest: fn(sets, ret, f"{start_}_mask_{base}", [given[0], f"{k} __u", *given[1:]], f"__NPKCEE_{kind}M({text})")
            else: fn(sets, ret, f"{start_}_mask_{base}", [f"{ret} __w", f"{k} __u", *given], f"__NPKCEE_{kind}M({text})")
        if "z" in which: fn(sets, ret, f"{start_}_maskz_{base}", [f"{k} __u", *given], f"__NPKCEE_{kind}Z({text})" if dest else f"__NPKCEE_{kind}Z({ret}, {text})")
        if m3: fn(sets, ret, f"{start_}_mask3_{base}", [*given, f"{k} __u"], f'__NPKCEE_D3("{m3} ")')
        return
    cast = [f"({t})(__{x})" for t, x in zip(args, "abcd")]
    names, consts = [f"__{x}" for x in "abcd"][:len(args)], list(const)
    cs = ["(" + c + ")" for c in consts]
    u = f"({k})(__u)"
    if "p" in which: macro(f"{start_}_{base}", names + consts, f'__NPKCEE_{kind}({ret}, "{insn}", {", ".join(cast + cs)})')
    if "m" in which:
        if dest: macro(f"{start_}_mask_{base}", [names[0], "__u", *names[1:], *consts], f'__NPKCEE_{kind}M({ret}, "{insn}", {", ".join([cast[0], u, *cast[1:], *cs])})')
        else: macro(f"{start_}_mask_{base}", ["__w", "__u", *names, *consts], f'__NPKCEE_{kind}M({ret}, "{insn}", {", ".join([f"({ret})(__w)", u, *cast, *cs])})')
    if "z" in which: macro(f"{start_}_maskz_{base}", ["__u", *names, *consts], f'__NPKCEE_{kind}Z({ret}, "{insn}", {", ".join([u, *cast, *cs])})')
    if m3: macro(f"{start_}_mask3_{base}", [*names, "__u", *consts], f'__NPKCEE_{kind}3({ret}, "{m3}", {", ".join([*cast, u, *cs])})')


# The same for all three widths. `args` and `ret` are kinds, or (kind, how many times narrower it is than the widest).
def all_widths(sets, base, insn, ret, args, by=None, sizes=SIZES, **more):
    def typed(x, n): return vec(x, n) if isinstance(x, str) else vec(x[0], max(128, n // x[1])) if isinstance(x, tuple) else x[0]
    for n in sizes:
        forms(by_size(sets, n), n, base, insn, typed(ret, n), [typed(a, n) for a in args], n // (by or width(ret if isinstance(ret, str) else ret[0])), **more)


# With a mask, by what there is without one. The optimizer makes one instruction of the two.
def picked(sets, base, kind, args, sizes=SIZES, name=None, which="mz"):
    for n in sizes:
        t, v, k = vec(kind, n), lanes_type(kind, n), mask(n // width(kind))
        names = ["__a", "__b", "__c"][:len(args)]
        given = [f"{vec(a, n) if a in ELEMENT or a.startswith('epu') else a} {x}" for a, x in zip(args, names)]
        call = f"({v}){name(n) if name else f'{px(n)}_{base}'}({', '.join(names)})"
        s = by_size(sets, n)
        if "m" in which: fn(s, t, f"{px(n)}_mask_{base}", [f"{t} __w", f"{k} __u", *given], f"return ({t})__builtin_npkcee_pick(__u, {call}, ({v})__w);")
        if "z" in which: fn(s, t, f"{px(n)}_maskz_{base}", [f"{k} __u", *given], f"return ({t})__builtin_npkcee_pick(__u, {call}, ({v}){{ 0 }});")


def rows(text): return [line.split() for line in text.strip().split("\n")]


# --- what the forms stand for ------------------------------------------------------------------------------------------------------

HELPERS = r'''
#define __NPKCEE_TARGET(__sets) static __inline__ __attribute__((__always_inline__, __unused__, __target__(__sets)))
#define __NPKCEE_F __NPKCEE_TARGET("avx512f")
#define __NPKCEE_VL __NPKCEE_TARGET("avx512vl")

// An instruction in its forms: 1, 2 for as many registers as it takes, and D where the first of three is also where the result goes. M is
// with a mask, Z with one that makes zeros, and 3 with one that leaves what's in the third. K gives a mask itself. An N is for each constant.
#define __NPKCEE_1(__t, __i) __t __r; __asm__(__i "%1, %0" : "=v"(__r) : "v"(__a)); return __r;
#define __NPKCEE_1M(__i) __asm__(__i "%2, %0%{%1%}" : "+v"(__w) : "Yk"(__u), "v"(__a)); return __w;
#define __NPKCEE_1Z(__t, __i) __t __r; __asm__(__i "%2, %0%{%1%}%{z%}" : "=v"(__r) : "Yk"(__u), "v"(__a)); return __r;
#define __NPKCEE_2(__t, __i) __t __r; __asm__(__i "%2, %1, %0" : "=v"(__r) : "v"(__a), "v"(__b)); return __r;
#define __NPKCEE_2M(__i) __asm__(__i "%3, %2, %0%{%1%}" : "+v"(__w) : "Yk"(__u), "v"(__a), "v"(__b)); return __w;
#define __NPKCEE_2Z(__t, __i) __t __r; __asm__(__i "%3, %2, %0%{%1%}%{z%}" : "=v"(__r) : "Yk"(__u), "v"(__a), "v"(__b)); return __r;
#define __NPKCEE_D(__i) __asm__(__i "%2, %1, %0" : "+v"(__a) : "v"(__b), "v"(__c)); return __a;
#define __NPKCEE_DM(__i) __asm__(__i "%3, %2, %0%{%1%}" : "+v"(__a) : "Yk"(__u), "v"(__b), "v"(__c)); return __a;
#define __NPKCEE_DZ(__i) __asm__(__i "%3, %2, %0%{%1%}%{z%}" : "+v"(__a) : "Yk"(__u), "v"(__b), "v"(__c)); return __a;
#define __NPKCEE_D3(__i) __asm__(__i "%2, %1, %0%{%3%}" : "+v"(__c) : "v"(__a), "v"(__b), "Yk"(__u)); return __c;
#define __NPKCEE_K2(__t, __i) __t __r; __asm__(__i "%2, %1, %0" : "=k"(__r) : "v"(__a), "v"(__b)); return __r;
#define __NPKCEE_K2M(__t, __i) __t __r; __asm__(__i "%3, %2, %0%{%1%}" : "=k"(__r) : "Yk"(__u), "v"(__a), "v"(__b)); return __r;

#define __NPKCEE_1N(__t, __i, __a, __n) (__extension__({ __t __r; __asm__(__i "%1, %0" : "=v"(__r) : "v"(__a), [n] "i"(__n)); __r; }))
#define __NPKCEE_1NM(__t, __i, __w, __u, __a, __n) (__extension__({ __t __r = __w; __asm__(__i "%2, %0%{%1%}" : "+v"(__r) : "Yk"(__u), "v"(__a), [n] "i"(__n)); __r; }))
#define __NPKCEE_1NZ(__t, __i, __u, __a, __n) (__extension__({ __t __r; __asm__(__i "%2, %0%{%1%}%{z%}" : "=v"(__r) : "Yk"(__u), "v"(__a), [n] "i"(__n)); __r; }))
#define __NPKCEE_2N(__t, __i, __a, __b, __n) (__extension__({ __t __r; __asm__(__i "%2, %1, %0" : "=v"(__r) : "v"(__a), "v"(__b), [n] "i"(__n)); __r; }))
#define __NPKCEE_2NM(__t, __i, __w, __u, __a, __b, __n) \
    (__extension__({ __t __r = __w; __asm__(__i "%3, %2, %0%{%1%}" : "+v"(__r) : "Yk"(__u), "v"(__a), "v"(__b), [n] "i"(__n)); __r; }))
#define __NPKCEE_2NZ(__t, __i, __u, __a, __b, __n) \
    (__extension__({ __t __r; __asm__(__i "%3, %2, %0%{%1%}%{z%}" : "=v"(__r) : "Yk"(__u), "v"(__a), "v"(__b), [n] "i"(__n)); __r; }))
#define __NPKCEE_DN(__t, __i, __a, __b, __c, __n) (__extension__({ __t __r = __a; __asm__(__i "%2, %1, %0" : "+v"(__r) : "v"(__b), "v"(__c), [n] "i"(__n)); __r; }))
#define __NPKCEE_DNM(__t, __i, __a, __u, __b, __c, __n) \
    (__extension__({ __t __r = __a; __asm__(__i "%3, %2, %0%{%1%}" : "+v"(__r) : "Yk"(__u), "v"(__b), "v"(__c), [n] "i"(__n)); __r; }))
#define __NPKCEE_DNZ(__t, __i, __u, __a, __b, __c, __n) \
    (__extension__({ __t __r = __a; __asm__(__i "%3, %2, %0%{%1%}%{z%}" : "+v"(__r) : "Yk"(__u), "v"(__b), "v"(__c), [n] "i"(__n)); __r; }))
#define __NPKCEE_DN3(__t, __i, __a, __b, __c, __u, __n) \
    (__extension__({ __t __r = __c; __asm__(__i "%2, %1, %0%{%3%}" : "+v"(__r) : "v"(__a), "v"(__b), "Yk"(__u), [n] "i"(__n)); __r; }))
#define __NPKCEE_K1N(__t, __i, __a, __n) (__extension__({ __t __r; __asm__(__i "%1, %0" : "=k"(__r) : "v"(__a), [n] "i"(__n)); __r; }))
#define __NPKCEE_K1NM(__t, __i, __u, __a, __n) (__extension__({ __t __r; __asm__(__i "%2, %0%{%1%}" : "=k"(__r) : "Yk"(__u), "v"(__a), [n] "i"(__n)); __r; }))
#define __NPKCEE_K2N(__t, __i, __a, __b, __n) (__extension__({ __t __r; __asm__(__i "%2, %1, %0" : "=k"(__r) : "v"(__a), "v"(__b), [n] "i"(__n)); __r; }))
#define __NPKCEE_K2NM(__t, __i, __u, __a, __b, __n) \
    (__extension__({ __t __r; __asm__(__i "%3, %2, %0%{%1%}" : "=k"(__r) : "Yk"(__u), "v"(__a), "v"(__b), [n] "i"(__n)); __r; }))

#define __NPKCEE_1NN(__t, __i, __a, __m, __n) (__extension__({ __t __r; __asm__(__i "%1, %0" : "=v"(__r) : "v"(__a), [i] "i"(__m), [n] "i"(__n)); __r; }))
#define __NPKCEE_1NNM(__t, __i, __w, __u, __a, __m, __n) \
    (__extension__({ __t __r = __w; __asm__(__i "%2, %0%{%1%}" : "+v"(__r) : "Yk"(__u), "v"(__a), [i] "i"(__m), [n] "i"(__n)); __r; }))
#define __NPKCEE_1NNZ(__t, __i, __u, __a, __m, __n) \
    (__extension__({ __t __r; __asm__(__i "%2, %0%{%1%}%{z%}" : "=v"(__r) : "Yk"(__u), "v"(__a), [i] "i"(__m), [n] "i"(__n)); __r; }))
#define __NPKCEE_2NN(__t, __i, __a, __b, __m, __n) \
    (__extension__({ __t __r; __asm__(__i "%2, %1, %0" : "=v"(__r) : "v"(__a), "v"(__b), [i] "i"(__m), [n] "i"(__n)); __r; }))
#define __NPKCEE_2NNM(__t, __i, __w, __u, __a, __b, __m, __n) \
    (__extension__({ __t __r = __w; __asm__(__i "%3, %2, %0%{%1%}" : "+v"(__r) : "Yk"(__u), "v"(__a), "v"(__b), [i] "i"(__m), [n] "i"(__n)); __r; }))
#define __NPKCEE_2NNZ(__t, __i, __u, __a, __b, __m, __n) \
    (__extension__({ __t __r; __asm__(__i "%3, %2, %0%{%1%}%{z%}" : "=v"(__r) : "Yk"(__u), "v"(__a), "v"(__b), [i] "i"(__m), [n] "i"(__n)); __r; }))
#define __NPKCEE_DNN(__t, __i, __a, __b, __c, __m, __n) \
    (__extension__({ __t __r = __a; __asm__(__i "%2, %1, %0" : "+v"(__r) : "v"(__b), "v"(__c), [i] "i"(__m), [n] "i"(__n)); __r; }))
#define __NPKCEE_DNNM(__t, __i, __a, __u, __b, __c, __m, __n) \
    (__extension__({ __t __r = __a; __asm__(__i "%3, %2, %0%{%1%}" : "+v"(__r) : "Yk"(__u), "v"(__b), "v"(__c), [i] "i"(__m), [n] "i"(__n)); __r; }))
#define __NPKCEE_DNNZ(__t, __i, __u, __a, __b, __c, __m, __n) \
    (__extension__({ __t __r = __a; __asm__(__i "%3, %2, %0%{%1%}%{z%}" : "+v"(__r) : "Yk"(__u), "v"(__b), "v"(__c), [i] "i"(__m), [n] "i"(__n)); __r; }))
#define __NPKCEE_K2NN(__t, __i, __a, __b, __m, __n) \
    (__extension__({ __t __r; __asm__(__i "%2, %1, %0" : "=k"(__r) : "v"(__a), "v"(__b), [i] "i"(__m), [n] "i"(__n)); __r; }))
#define __NPKCEE_K2NNM(__t, __i, __u, __a, __b, __m, __n) \
    (__extension__({ __t __r; __asm__(__i "%3, %2, %0%{%1%}" : "=k"(__r) : "Yk"(__u), "v"(__a), "v"(__b), [i] "i"(__m), [n] "i"(__n)); __r; }))

// From memory and to it.
#define __NPKCEE_LM(__t, __i) __asm__(__i "%2, %0%{%1%}" : "+v"(__w) : "Yk"(__u), "m"(*(const __t *)__p)); return __w;
#define __NPKCEE_LZ(__t, __i, __v) __t __r; __asm__(__i "%2, %0%{%1%}%{z%}" : "=v"(__r) : "Yk"(__u), "m"(*(const __v *)__p)); return __r;
#define __NPKCEE_SM(__t, __i) __asm__(__i "%2, %0%{%1%}" : "+m"(*(__t *)__p) : "Yk"(__u), "v"(__a));
'''

TYPES = r'''
typedef float __m512 __attribute__((__vector_size__(64), __may_alias__));
typedef double __m512d __attribute__((__vector_size__(64), __may_alias__));
typedef long long __m512i __attribute__((__vector_size__(64), __may_alias__));
typedef __m512 __m512_u __attribute__((__aligned__(1)));
typedef __m512d __m512d_u __attribute__((__aligned__(1)));
typedef __m512i __m512i_u __attribute__((__aligned__(1)));
typedef float __v16sf __attribute__((__vector_size__(64)));
typedef double __v8df __attribute__((__vector_size__(64)));
typedef long long __v8di __attribute__((__vector_size__(64)));
typedef unsigned long long __v8du __attribute__((__vector_size__(64)));
typedef int __v16si __attribute__((__vector_size__(64)));
typedef unsigned int __v16su __attribute__((__vector_size__(64)));
typedef short __v32hi __attribute__((__vector_size__(64)));
typedef unsigned short __v32hu __attribute__((__vector_size__(64)));
typedef char __v64qi __attribute__((__vector_size__(64)));
typedef signed char __v64qs __attribute__((__vector_size__(64)));
typedef unsigned char __v64qu __attribute__((__vector_size__(64)));
typedef unsigned char __mmask8;
typedef unsigned short __mmask16;
typedef unsigned int __mmask32;
typedef unsigned long long __mmask64;

typedef enum { _MM_CMPINT_EQ, _MM_CMPINT_LT, _MM_CMPINT_LE, _MM_CMPINT_UNUSED, _MM_CMPINT_NE, _MM_CMPINT_NLT, _MM_CMPINT_GE = 5, _MM_CMPINT_NLE, _MM_CMPINT_GT = 6 } _MM_CMPINT_ENUM;
typedef enum { _MM_MANT_NORM_1_2, _MM_MANT_NORM_p5_2, _MM_MANT_NORM_p5_1, _MM_MANT_NORM_p75_1p5 } _MM_MANTISSA_NORM_ENUM;
typedef enum { _MM_MANT_SIGN_src, _MM_MANT_SIGN_zero, _MM_MANT_SIGN_nan } _MM_MANTISSA_SIGN_ENUM;
typedef enum { _MM_TERNLOG_A = 0xF0, _MM_TERNLOG_B = 0xCC, _MM_TERNLOG_C = 0xAA } _MM_TERNLOG_ENUM;
'''


# --- AVX512F, and AVX512VL for the narrower ones --------------------------------------------------------------------------------------

def loads_and_stores(sets, kinds, aligned):
    """`kinds`: the kind, and the instruction for memory that's aligned and for any."""
    for kind, a, u in kinds:
        for n in SIZES:
            s, k, t = by_size(sets, n), mask(n // width(kind)), vec(kind, n)
            old = kind in ("ps", "pd")
            p = "const void *__p" if not old or n == 512 else f"const {ELEMENT[kind]} *__p"
            q = "void *__p" if not old or n == 512 else f"{ELEMENT[kind]} *__p"
            for word, insn, there in (("load", a, t), ("loadu", u, t + "_u")):
                if not insn: continue
                fn(s, t, f"{px(n)}_{word}_{kind}", [p], f"return *(const {there} *)__p;")
                fn(s, t, f"{px(n)}_mask_{word}_{kind}", [f"{t} __w", f"{k} __u", "const void *__p"], f'__NPKCEE_LM({there}, "{insn} ")')
                fn(s, t, f"{px(n)}_maskz_{word}_{kind}", [f"{k} __u", "const void *__p"], f'__NPKCEE_LZ({t}, "{insn} ", {there})')
            for word, insn, there in (("store", a, t), ("storeu", u, t + "_u")):
                if not insn: continue
                fn(s, "void", f"{px(n)}_{word}_{kind}", [q, f"{t} __a"], f"*({there} *)__p = __a;")
                fn(s, "void", f"{px(n)}_mask_{word}_{kind}", ["void *__p", f"{k} __u", f"{t} __a"], f'__NPKCEE_SM({there}, "{insn} ")')


FMA = rows("""
    fmadd vfmadd
    fmsub vfmsub
    fnmadd vfnmadd
    fnmsub vfnmsub""")


def compares(sets, kinds):
    names = {"eq": "==", "lt": "<", "le": "<=", "neq": "!=", "ge": ">=", "gt": ">"}
    for kind, insn in kinds:
        for n in SIZES:
            s, k, t = by_size(sets, n), mask(n // width(kind)), vec(kind, n)
            macro(f"{px(n)}_cmp_{kind}_mask", ["__a", "__b", "__n"], f'__NPKCEE_K2N({k}, "{insn} %[n], ", ({t})(__a), ({t})(__b), (__n))')
            macro(f"{px(n)}_mask_cmp_{kind}_mask", ["__u", "__a", "__b", "__n"], f'__NPKCEE_K2NM({k}, "{insn} %[n], ", ({k})(__u), ({t})(__a), ({t})(__b), (__n))')
            for word, sign in names.items():
                fn(s, k, f"{px(n)}_cmp{word}_{kind}_mask", [f"{t} __a", f"{t} __b"], f"return __builtin_npkcee_mask(({whole(kind, n)})__a {sign} ({whole(kind, n)})__b);")
                fn(s, k, f"{px(n)}_mask_cmp{word}_{kind}_mask", [f"{k} __u", f"{t} __a", f"{t} __b"], f"return __u & {px(n)}_cmp{word}_{kind}_mask(__a, __b);")


def tests(sets, kinds):
    for kind in kinds:
        for n in SIZES:
            s, k, t = by_size(sets, n), mask(n // width(kind)), vec(kind, n)
            for word, sign in ("test", "!="), ("testn", "=="):
                fn(s, k, f"{px(n)}_{word}_{kind}_mask", [f"{t} __a", f"{t} __b"], f"return __builtin_npkcee_mask(({whole(kind, n)})(__a & __b) {sign} 0);")
                fn(s, k, f"{px(n)}_mask_{word}_{kind}_mask", [f"{k} __u", f"{t} __a", f"{t} __b"], f"return __u & {px(n)}_{word}_{kind}_mask(__a, __b);")


def moves(sets, kinds):
    """What a mask picks: from one of two, or from one and zeros."""
    for kind in kinds:
        for n in SIZES:
            s, k, t, v = by_size(sets, n), mask(n // width(kind)), vec(kind, n), lanes_type(kind, n)
            fn(s, t, f"{px(n)}_mask_mov_{kind}", [f"{t} __w", f"{k} __u", f"{t} __a"], f"return ({t})__builtin_npkcee_pick(__u, ({v})__a, ({v})__w);")
            fn(s, t, f"{px(n)}_maskz_mov_{kind}", [f"{k} __u", f"{t} __a"], f"return ({t})__builtin_npkcee_pick(__u, ({v})__a, ({v}){{ 0 }});")
            fn(s, t, f"{px(n)}_mask_blend_{kind}", [f"{k} __u", f"{t} __a", f"{t} __b"], f"return ({t})__builtin_npkcee_pick(__u, ({v})__b, ({v})__a);")


def larger(sets, kinds):
    for kind in kinds:
        for op, sign in ("max", ">"), ("min", "<"):
            for n in SIZES:
                t, v = vec(kind, n), whole(kind, n)
                fn(by_size(sets, n), t, f"{px(n)}_{op}_{kind}", [f"{t} __a", f"{t} __b"], f"return ({t})__builtin_npkcee_pick(__builtin_npkcee_mask(({v})__a {sign} ({v})__b), ({v})__a, ({v})__b);")
            picked(sets, f"{op}_{kind}", kind, [kind, kind])


def spreads(sets, kinds):
    """The same number everywhere, from one of the ordinary registers."""
    for kind in kinds: picked(sets, f"set1_{kind}", kind, [ELEMENT[kind]], name=lambda n: f"{px(n)}_set1_{kind}" + ("x" if kind == "epi64" and n < 512 else ""))


def shifts(sets, kinds):
    """By a number for all. As one that's written it can be any, as with SSE's: more than there are bits leaves nothing."""
    for kind, letter, names in kinds:
        bits = width(kind)
        for name, op in names:
            insn = "vp" + name + letter
            all_widths(sets, f"{name}_{kind}", insn, kind, [kind, ["__m128i"]])
            for n in SIZES:
                s, t = by_size(sets, n), vec(kind, n)
                v = f"__v{n // bits}" + {16: "h", 32: "s", 64: "d"}[bits] + ("i" if name == "sra" else "u")
                body = f"return (__m{n}i)(({v})__a >> (__n > {bits - 1} ? {bits - 1} : __n));" if name == "sra" else f"return __n > {bits - 1} ? (__m{n}i){{ 0 }} : (__m{n}i)(({v})__a {op} __n);"
                fn(s, t, f"{px(n)}_{name}i_{kind}", [f"{t} __a", "unsigned int __n"], body)
            picked(sets, f"{name}i_{kind}", kind, [kind, "unsigned int"])


def conversions(sets, table):
    """`name instruction from to`: the wider of the two fills the register, and the other as much of one as it needs."""
    for name, insn, a, b in rows(table):
        wide = max(width(a), width(b))
        all_widths(sets, name, insn, (b, wide // width(b)), [(a, wide // width(a))], by=wide)


def rounding(sets, base, insn, ret, args, by, letter="R", n=512, **more):
    """The forms with a constant that says how to round, or with `r` that nothing is told of errors."""
    forms(sets, n, base, f"{insn} %{letter}[n]", ret, args, by, const=("__n",), **more)


def scalar(sets, base, insn, kind, letter="R", args=2, const=(), plain=True, sae=True):
    """One number at a time. What's above it comes from the first of the two."""
    t = vec(kind, 128)
    if const: forms(sets, 128, f"{base}_{kind}", f"{insn} " + "".join(f"%[{'n' if len(const) == 1 else 'i'}], " for _ in const[:1]), t, [t] * args, 1, const=const)
    else: forms(sets, 128, f"{base}_{kind}", insn, t, [t] * args, 1, which="pmz" if plain else "mz")
    if sae and const: forms(sets, 128, f"{base}_round_{kind}", f"{insn} %[i], %r[n]", t, [t] * args, 1, const=("__m", "__n"))
    elif sae: forms(sets, 128, f"{base}_round_{kind}", f"{insn} %{letter}[n]", t, [t] * args, 1, const=("__n",))


def gathers():
    for index, form in ("i32", "d"), ("i64", "q"):
        for kind, letter in ("epi32", "d"), ("epi64", "q"), ("ps", "ps"), ("pd", "pd"):
            wide = max(32 if index == "i32" else 64, width(kind))
            insn = ("vpgather" if kind.startswith("e") else "vgather") + form + letter
            to = ("vpscatter" if kind.startswith("e") else "vscatter") + form + letter
            for n in SIZES:
                lanes = n // wide
                t, i, k = vec(kind, max(128, n * width(kind) // wide)), vec("i", max(128, lanes * int(index[1:]))), mask(lanes)
                if n == 512:
                    macro(f"_mm512_{index}gather_{kind}", ["__i", "__p", "__n"], f'__NPKCEE_GATHER512({t}, "{insn}", ({t}){{ 0 }}, ({k})-1, ({i})(__i), (__p), (__n))')
                    macro(f"_mm512_mask_{index}gather_{kind}", ["__w", "__u", "__i", "__p", "__n"], f'__NPKCEE_GATHER512({t}, "{insn}", ({t})(__w), ({k})(__u), ({i})(__i), (__p), (__n))')
                else: macro(f"{px(n)}_mmask_{index}gather_{kind}", ["__w", "__u", "__i", "__p", "__n"], f'__NPKCEE_GATHER512({t}, "{insn}", ({t})(__w), ({k})(__u), ({i})(__i), (__p), (__n))')
                macro(f"{px(n)}_{index}scatter_{kind}", ["__p", "__i", "__a", "__n"], f'__NPKCEE_SCATTER("{to}", ({k})-1, (__p), ({i})(__i), ({t})(__a), (__n))')
                macro(f"{px(n)}_mask_{index}scatter_{kind}", ["__p", "__u", "__i", "__a", "__n"], f'__NPKCEE_SCATTER("{to}", ({k})(__u), (__p), ({i})(__i), ({t})(__a), (__n))')


def narrowing(sets, table):
    """Whole numbers in fewer bits: cut off, or the nearest there is, in a register or in memory."""
    for a, b, letters in rows(table):
        for s_, word in ("", ""), ("s", "s"), ("us", "us"):
            insn, wide = f"vpmov{word}{letters}", width(a)
            all_widths(sets, f"cvt{s_}{a}_{b}", insn, (b, wide // width(b)), [a], by=wide)
            for n in SIZES:
                bytes_ = n // wide * width(b) // 8
                t = {2: "unsigned short", 4: "unsigned int", 8: "unsigned long long", 16: "__m128i_u", 32: "__m256i_u"}[bytes_]
                fn(by_size(sets, n), "void", f"{px(n)}_mask_cvt{s_}{a}_storeu_{b}", ["void *__p", f"{mask(n // wide)} __u", f"{vec(a, n)} __a"],
                   f'typedef {t} __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "{insn} ")')


def reductions(kinds, sets, sizes):
    """All elements as one. The order is GCC's: the upper half with the lower, and so on, and the lower with the upper in the last 16 bytes."""
    for kind in kinds:
        real = kind in ("ps", "pd", "ph")
        w = width(kind)
        for op in "add mul max min and or".split():
            for sign in ("epi", "epu") if op in ("max", "min") and not real else ("epi",):
                if real and op in ("and", "or"): continue
                name = kind if real else f"{sign}{w}"
                c = ELEMENT[kind] if sign == "epi" else {8: "unsigned char", 16: "unsigned short", 32: "unsigned int", 64: "unsigned long long"}[w]
                for n in sizes:
                    if n != 512 and w > 16: continue
                    lanes, t = n // w, vec(kind, n)
                    start_ = {"add": "0", "or": "0", "mul": "1", "and": "-1"}.get(op)
                    if op in ("max", "min"):
                        low = {"ps": "__builtin_inff()", "pd": "__builtin_inf()", "ph": "__builtin_inff16()"}.get(kind)
                        if real: start_ = "-" + low if op == "max" else low
                        elif sign == "epu": start_ = "0" if op == "max" else "-1"
                        else:
                            top = {8: "0x7f", 16: "0x7fff", 32: "0x7fffffff", 64: "0x7fffffffffffffffLL"}[w]
                            start_ = f"-{top} - 1" if op == "max" else top
                    s, v = by_size(sets, n), lanes_type(kind, n) if real else whole(name, n)
                    fn(s, c, f"{px(n)}_reduce_{op}_{name}", [f"{t} __a"], f"typedef {c} __e; __NPKCEE_REDUCE_{op.upper()}(__a)")
                    fn(s, c, f"{px(n)}_mask_reduce_{op}_{name}", [f"{mask(lanes)} __u", f"{t} __a"],
                       f"return {px(n)}_reduce_{op}_{name}(({t})__builtin_npkcee_pick(__u, ({v})__a, ({v}){{ 0 }} + ({c})({start_})));")


def real_math(sets, kind):
    t = vec(kind, 512)
    lanes = 512 // width(kind)
    for op, sign in ("add", "+"), ("sub", "-"), ("mul", "*"), ("div", "/"):
        for n in SIZES: fn(by_size(sets, n), vec(kind, n), f"{px(n)}_{op}_{kind}", [f"{vec(kind, n)} __a", f"{vec(kind, n)} __b"], f"return __a {sign} __b;")
        picked(sets, f"{op}_{kind}", kind, [kind, kind])
        rounding(sets, f"{op}_round_{kind}", f"v{op}{kind}", t, [t, t], lanes)
    for op in "max", "min":
        all_widths(sets, f"{op}_{kind}", f"v{op}{kind}", kind, [kind, kind])
        rounding(sets, f"{op}_round_{kind}", f"v{op}{kind}", t, [t, t], lanes, "r")
    all_widths(sets, f"sqrt_{kind}", f"vsqrt{kind}", kind, [kind])
    rounding(sets, f"sqrt_round_{kind}", f"vsqrt{kind}", t, [t], lanes)
    all_widths(sets, f"scalef_{kind}", f"vscalef{kind}", kind, [kind, kind])
    rounding(sets, f"scalef_round_{kind}", f"vscalef{kind}", t, [t, t], lanes)
    all_widths(sets, f"getexp_{kind}", f"vgetexp{kind}", kind, [kind])
    rounding(sets, f"getexp_round_{kind}", f"vgetexp{kind}", t, [t], lanes, "r")
    bits = {"ps": "0x7fffffff7fffffffLL", "pd": "0x7fffffffffffffffLL", "ph": "0x7fff7fff7fff7fffLL"}[kind]
    for n in SIZES if kind == "ph" else (512,): fn(by_size(sets, n), vec(kind, n), f"{px(n)}_abs_{kind}", [f"{vec(kind, n)} __a"], f"return ({vec(kind, n)})((__m{n}i)__a & {bits});")
    if kind != "ph": fn(sets, t, f"_mm512_mask_abs_{kind}", [f"{t} __w", f"{mask(lanes)} __u", f"{t} __a"], f"return _mm512_mask_mov_{kind}(__w, __u, _mm512_abs_{kind}(__a));")
    for op in ("rcp", "rsqrt") if kind == "ph" else ("rcp14", "rsqrt14"): all_widths(sets, f"{op}_{kind}", f"v{op}{kind}", kind, [kind])
    all_widths(sets, f"roundscale_{kind}", f"vrndscale{kind} %[n], ", kind, [kind], const=("__n",))
    forms(sets, 512, f"roundscale_round_{kind}", f"vrndscale{kind} %[i], %r[n]", t, [t], lanes, const=("__m", "__n"))
    for word, how in (("floor", "_MM_FROUND_TO_NEG_INF"), ("ceil", "_MM_FROUND_TO_POS_INF")) if kind != "ph" else ():
        macro(f"_mm512_{word}_{kind}", ["__a"], f"_mm512_roundscale_{kind}((__a), {how})")
        macro(f"_mm512_mask_{word}_{kind}", ["__w", "__u", "__a"], f"_mm512_mask_roundscale_{kind}((__w), (__u), (__a), {how})")
    for n in SIZES:
        t_, k = vec(kind, n), mask(n // width(kind))
        both = "((__s) << 2 | (__m))"
        macro(f"{px(n)}_getmant_{kind}", ["__a", "__m", "__s"], f'__NPKCEE_1N({t_}, "vgetmant{kind} %[n], ", ({t_})(__a), {both})')
        macro(f"{px(n)}_mask_getmant_{kind}", ["__w", "__u", "__a", "__m", "__s"], f'__NPKCEE_1NM({t_}, "vgetmant{kind} %[n], ", ({t_})(__w), ({k})(__u), ({t_})(__a), {both})')
        macro(f"{px(n)}_maskz_getmant_{kind}", ["__u", "__a", "__m", "__s"], f'__NPKCEE_1NZ({t_}, "vgetmant{kind} %[n], ", ({k})(__u), ({t_})(__a), {both})')
        if n < 512: continue
        macro(f"_mm512_getmant_round_{kind}", ["__a", "__m", "__s", "__n"], f'__NPKCEE_1NN({t_}, "vgetmant{kind} %[i], %r[n]", ({t_})(__a), {both}, (__n))')
        macro(f"_mm512_mask_getmant_round_{kind}", ["__w", "__u", "__a", "__m", "__s", "__n"], f'__NPKCEE_1NNM({t_}, "vgetmant{kind} %[i], %r[n]", ({t_})(__w), ({k})(__u), ({t_})(__a), {both}, (__n))')
        macro(f"_mm512_maskz_getmant_round_{kind}", ["__u", "__a", "__m", "__s", "__n"], f'__NPKCEE_1NNZ({t_}, "vgetmant{kind} %[i], %r[n]", ({k})(__u), ({t_})(__a), {both}, (__n))')
    if kind != "ph":
        for n in SIZES:
            t_ = vec(kind, n)
            forms(by_size(sets, n), n, f"fixupimm_{kind}", f"vfixupimm{kind} %[n], ", t_, [t_, t_, vec("i", n)], n // width(kind), const=("__n",), dest=True)
        forms(sets, 512, f"fixupimm_round_{kind}", f"vfixupimm{kind} %[i], %r[n]", t, [t, t, "__m512i"], lanes, const=("__m", "__n"), dest=True)
    for name, insn in FMA + [["fmaddsub", "vfmaddsub"], ["fmsubadd", "vfmsubadd"]]:
        all_widths(sets, f"{name}_{kind}", f"{insn}213{kind}", kind, [kind] * 3, dest=True, m3=f"{insn}231{kind}")
        rounding(sets, f"{name}_round_{kind}", f"{insn}213{kind}", t, [t] * 3, lanes, dest=True, m3=f"{insn}231{kind} %R[n]")


def real_scalars(sets, kind):
    t, c = vec(kind, 128), {"ss": "float", "sd": "double", "sh": "_Float16"}[kind]
    for op in "add", "sub", "mul", "div": scalar(sets, op, f"v{op}{kind}", kind)
    for op in "max", "min": scalar(sets, op, f"v{op}{kind}", kind, "r")
    scalar(sets, "sqrt", f"vsqrt{kind}", kind)
    scalar(sets, "scalef", f"vscalef{kind}", kind)
    scalar(sets, "getexp", f"vgetexp{kind}", kind, "r")
    for op in ("rcp", "rsqrt") if kind == "sh" else ("rcp14", "rsqrt14"): scalar(sets, op, f"v{op}{kind}", kind, sae=False)
    scalar(sets, "roundscale", f"vrndscale{kind}", kind, const=("__n",))
    both = "((__s) << 2 | (__m))"
    for word, more, consts in ("getmant", ", 4", []), ("getmant_round", ", (__n)", ["__n"]):
        i = f'"vgetmant{kind} %[i], %r[n]"'
        macro(f"_mm_{word}_{kind}", ["__a", "__b", "__m", "__s"] + consts, f"__NPKCEE_2NN({t}, {i}, ({t})(__a), ({t})(__b), {both}{more})")
        macro(f"_mm_mask_{word}_{kind}", ["__w", "__u", "__a", "__b", "__m", "__s"] + consts, f"__NPKCEE_2NNM({t}, {i}, ({t})(__w), (__mmask8)(__u), ({t})(__a), ({t})(__b), {both}{more})")
        macro(f"_mm_maskz_{word}_{kind}", ["__u", "__a", "__b", "__m", "__s"] + consts, f"__NPKCEE_2NNZ({t}, {i}, (__mmask8)(__u), ({t})(__a), ({t})(__b), {both}{more})")
    if kind != "sh":
        forms(sets, 128, f"fixupimm_{kind}", f"vfixupimm{kind} %[n], ", t, [t, t, "__m128i"], 1, const=("__n",), dest=True)
        forms(sets, 128, f"fixupimm_round_{kind}", f"vfixupimm{kind} %[i], %r[n]", t, [t, t, "__m128i"], 1, const=("__m", "__n"), dest=True)
    for name, insn in FMA:
        forms(sets, 128, f"{name}_{kind}", f"{insn}213{kind}", t, [t] * 3, 1, dest=True, m3=f"{insn}231{kind}")
        rounding(sets, f"{name}_round_{kind}", f"{insn}213{kind}", t, [t] * 3, 1, n=128, dest=True, m3=f"{insn}231{kind} %R[n]")
    macro(f"_mm_cmp_{kind}_mask", ["__a", "__b", "__n"], f'__NPKCEE_K2N(__mmask8, "vcmp{kind} %[n], ", ({t})(__a), ({t})(__b), (__n))')
    macro(f"_mm_mask_cmp_{kind}_mask", ["__u", "__a", "__b", "__n"], f'__NPKCEE_K2NM(__mmask8, "vcmp{kind} %[n], ", (__mmask8)(__u), ({t})(__a), ({t})(__b), (__n))')
    macro(f"_mm_cmp_round_{kind}_mask", ["__a", "__b", "__m", "__n"], f'__NPKCEE_K2NN(__mmask8, "vcmp{kind} %[i], %r[n]", ({t})(__a), ({t})(__b), (__m), (__n))')
    macro(f"_mm_mask_cmp_round_{kind}_mask", ["__u", "__a", "__b", "__m", "__n"], f'__NPKCEE_K2NNM(__mmask8, "vcmp{kind} %[i], %r[n]", (__mmask8)(__u), ({t})(__a), ({t})(__b), (__m), (__n))')
    macro(f"_mm_comi_round_{kind}", ["__a", "__b", "__m", "__n"], f"((int)_mm_cmp_round_{kind}_mask((__a), (__b), (__m), (__n)))")
    fn(sets, t, f"_mm_mask_move_{kind}", [f"{t} __w", "__mmask8 __u", f"{t} __a", f"{t} __b"], f'__NPKCEE_2M("vmov{kind} ")')
    fn(sets, t, f"_mm_maskz_move_{kind}", ["__mmask8 __u", f"{t} __a", f"{t} __b"], f'__NPKCEE_2Z({t}, "vmov{kind} ")')
    fn(sets, t, f"_mm_mask_load_{kind}", [f"{t} __w", "__mmask8 __u", f"const {c} *__p"], f'typedef {c} __t __attribute__((__aligned__(1))); __NPKCEE_LM(__t, "vmov{kind} ")')
    fn(sets, t, f"_mm_maskz_load_{kind}", ["__mmask8 __u", f"const {c} *__p"], f'typedef {c} __t __attribute__((__aligned__(1))); __NPKCEE_LZ({t}, "vmov{kind} ", __t)')
    fn(sets, "void", f"_mm_mask_store_{kind}", [f"{c} *__p", "__mmask8 __u", f"{t} __a"], f'typedef {c} __t __attribute__((__aligned__(1))); __NPKCEE_SM(__t, "vmov{kind} ")')
    # to whole numbers and from them
    for word, how in ("cvt", "R"), ("cvtt", "r"):
        for name, ctype, insn in (("i32", "int", "si"), ("si32", "int", "si"), ("u32", "unsigned int", "usi"), ("i64", "long long", "si"), ("si64", "long long", "si"), ("u64", "unsigned long long", "usi")):
            full = f"v{word}{kind}2{insn}"
            if name.startswith("si") and kind == "sh": continue
            if not name.startswith("si"):
                fn(sets, ctype, f"_mm_{word}{kind}_{name}", [f"{t} __a"], f'{ctype} __r; __asm__("{full} %1, %0" : "=r"(__r) : "v"(__a)); return __r;')
            macro(f"_mm_{word}_round{kind}_{name}", ["__a", "__n"], f'(__extension__({{ {ctype} __r; __asm__("{full} %{how}2%1, %0" : "=r"(__r) : "v"(({t})(__a)), "i"(__n)); __r; }}))')
    for name, ctype, insn in (("i32", "int", "sil"), ("si32", "int", "sil"), ("u32", "unsigned int", "usil"), ("i64", "long long", "siq"), ("si64", "long long", "siq"), ("u64", "unsigned long long", "usiq")):
        full = "vcvt" + insn[:-1] + "2" + kind + insn[-1]
        if name.startswith("si") and kind == "sh": continue
        if not name.startswith("si"): fn(sets, t, f"_mm_cvt{name}_{kind}", [f"{t} __a", f"{ctype} __b"], f'{t} __r; __asm__("{full} %2, %1, %0" : "=v"(__r) : "v"(__a), "r"(__b)); return __r;')
        if name.endswith("32") and kind == "sd": continue               # each fits, so there's nothing to round
        macro(f"_mm_cvt_round{name}_{kind}", ["__a", "__b", "__n"], f'(__extension__({{ {t} __r; __asm__("{full} %2, %R3%1, %0" : "=v"(__r) : "v"(({t})(__a)), "r"(({ctype})(__b)), "i"(__n)); __r; }}))')


def write_f():
    start("avx512fintrin.h", "AVX-512, its foundation: 64 bytes at a time, 32 registers, and masks that say which elements an instruction is about.",
          "#ifndef __NPKCEE_AVX512FINTRIN_H\n#define __NPKCEE_AVX512FINTRIN_H\n#pragma npkcee later\n\n#include <avx2intrin.h>\n#include <f16cintrin.h>\n#include <fmaintrin.h>")
    raw(TYPES)
    names = [f"_MM_PERM_{a}{b}{c}{d}" for a in "ABCD" for b in "ABCD" for c in "ABCD" for d in "ABCD"]
    lines = [", ".join(names[i:i + 12]) for i in range(0, 256, 12)]
    raw("typedef enum {\n    " + ",\n    ".join(lines) + "\n} _MM_PERM_ENUM;")
    raw(HELPERS)

    section("numbers put together")
    for t, v in ("__m512", "ps"), ("__m512d", "pd"), ("__m512i", "si512"), ("__m512i", "epi32"):
        fn("F", t, f"_mm512_setzero_{v}", [], f"return ({t}){{ 0 }};")
        fn("F", t, "_mm512_undefined_" + v, [], f"return ({t}){{ 0 }};")
    fn("F", "__m512", "_mm512_setzero", [], "return (__m512){ 0 };")
    fn("F", "__m512", "_mm512_undefined", [], "return (__m512){ 0 };")
    for kind, v, lanes in ("epi8", "__v64qi", 64), ("epi16", "__v32hi", 32), ("epi32", "__v16si", 16), ("epi64", "__v8di", 8), ("ps", "__v16sf", 16), ("pd", "__v8df", 8):
        c, t = ELEMENT[kind], vec(kind, 512)
        fn("F", t, f"_mm512_set1_{kind}", [f"{c} __a"], f"return ({t})({v}){{ {', '.join(['__a'] * lanes)} }};")
        up = [f"__{i}" for i in range(lanes)]
        params = [f"{c} __e{i}" for i in range(lanes)]
        fn("F", t, f"_mm512_set_{kind}", params[::-1], f"return ({t})({v}){{ {', '.join(f'__e{i}' for i in range(lanes))} }};")
        if width(kind) >= 32:
            fn("F", t, f"_mm512_setr_{kind}", params, f"return ({t})({v}){{ {', '.join(f'__e{i}' for i in range(lanes))} }};")
            fn("F", t, f"_mm512_set4_{kind}", params[:4][::-1], f"return ({t})({v}){{ {', '.join(['__e0, __e1, __e2, __e3'] * (lanes // 4))} }};")
            fn("F", t, f"_mm512_setr4_{kind}", params[:4], f"return ({t})({v}){{ {', '.join(['__e0, __e1, __e2, __e3'] * (lanes // 4))} }};")
    spreads("F", ("epi32", "epi64"))

    section("the same bits as another type")
    for a, ta in ("ps", "__m512"), ("pd", "__m512d"), ("si512", "__m512i"):
        for b, tb in ("ps", "__m512"), ("pd", "__m512d"), ("si512", "__m512i"):
            if a != b: fn("F", tb, f"_mm512_cast{a}_{b}", [f"{ta} __a"], f"return ({tb})__a;")
    for v, t in ("ps", ""), ("pd", "d"), ("si", "i"):
        for n in 128, 256:
            small, big = (f"si{n}", "si512") if v == "si" else (f"{v}{n}", f"{v}512")
            lanes = n // (32 if v == "ps" else 64)
            total = 512 // (32 if v == "ps" else 64)
            first = ", ".join(map(str, range(lanes)))
            zeros = ", ".join([first] + [str(lanes)] * (total - lanes))
            fn("F", f"__m512{t}", f"_mm512_cast{small}_{big}", [f"__m{n}{t} __a"], f"return __builtin_shufflevector(__a, __a, {', '.join([first] + ['-1'] * (total - lanes))});")
            fn("F", f"__m512{t}", f"_mm512_zext{small}_{big}", [f"__m{n}{t} __a"], f"return __builtin_shufflevector(__a, (__m{n}{t}){{ 0 }}, {zeros});")
            fn("F", f"__m{n}{t}", f"_mm512_cast{big}_{small}", [f"__m512{t} __a"], f"return __builtin_shufflevector(__a, __a, {first});")

    section("from memory and to it")
    fn("F", "__m512i", "_mm512_load_si512", ["const void *__p"], "return *(const __m512i *)__p;")
    fn("F", "__m512i", "_mm512_loadu_si512", ["const void *__p"], "return *(const __m512i_u *)__p;")
    fn("F", "void", "_mm512_store_si512", ["void *__p", "__m512i __a"], "*(__m512i *)__p = __a;")
    fn("F", "void", "_mm512_storeu_si512", ["void *__p", "__m512i __a"], "*(__m512i_u *)__p = __a;")
    loads_and_stores("F", (("ps", "vmovaps", "vmovups"), ("pd", "vmovapd", "vmovupd"), ("epi32", "vmovdqa32", "vmovdqu32"), ("epi64", "vmovdqa64", "vmovdqu64")), True)
    fn("F", "void", "_mm512_stream_ps", ["float *__p", "__m512 __a"], '__asm__ __volatile__("vmovntps %1, %0" : "=m"(*(__m512 *)__p) : "v"(__a));')
    fn("F", "void", "_mm512_stream_pd", ["double *__p", "__m512d __a"], '__asm__ __volatile__("vmovntpd %1, %0" : "=m"(*(__m512d *)__p) : "v"(__a));')
    fn("F", "void", "_mm512_stream_si512", ["__m512i *__p", "__m512i __a"], '__asm__ __volatile__("vmovntdq %1, %0" : "=m"(*__p) : "v"(__a));')
    fn("F", "__m512i", "_mm512_stream_load_si512", ["void *__p"], '__m512i __r; __asm__("vmovntdqa %1, %0" : "=v"(__r) : "m"(*(__m512i *)__p)); return __r;')
    for kind, insn in ("epi32", "vpcompressd"), ("epi64", "vpcompressq"), ("ps", "vcompressps"), ("pd", "vcompresspd"): squeezes("F", kind, insn)
    raw('''// What the numbers in __i say, __n bytes for each, from __p on. The mask is empty after it.
#define __NPKCEE_GATHER512(__t, __name, __w, __u, __i, __p, __n) (__extension__({ __t __r = __w; unsigned short __k = __u; \\
    __asm__(__name " (%2,%3,%c4), %0%{%1%}" : "+&v"(__r), "+&Yk"(__k) : "r"((const void *)__p), "v"(__i), "i"(__n) : "memory"); __r; }))
#define __NPKCEE_SCATTER(__name, __u, __p, __i, __a, __n) (__extension__({ unsigned short __k = __u; \\
    __asm__ __volatile__(__name " %3, (%1,%2,%c4)%{%0%}" : "+&Yk"(__k) : "r"((void *)__p), "v"(__i), "v"(__a), "i"(__n) : "memory"); (void)0; }))''')
    gathers()

    section("what a mask picks")
    moves("F", ("ps", "pd", "epi32", "epi64"))

    section("arithmetic with floating-point numbers")
    for kind in "ps", "pd": real_math("F", kind)

    section("one number at a time")
    for kind in "ss", "sd": real_scalars("F", kind)
    forms("F", 128, "cvtss_sd", "vcvtss2sd", "__m128d", ["__m128d", "__m128"], 1, which="mz")
    forms("F", 128, "cvtsd_ss", "vcvtsd2ss", "__m128", ["__m128", "__m128d"], 1, which="mz")
    rounding("F", "cvt_roundss_sd", "vcvtss2sd", "__m128d", ["__m128d", "__m128"], 1, "r", n=128)
    rounding("F", "cvt_roundsd_ss", "vcvtsd2ss", "__m128", ["__m128", "__m128d"], 1, "R", n=128)
    fn("F", "float", "_mm512_cvtss_f32", ["__m512 __a"], "return __a[0];")
    fn("F", "double", "_mm512_cvtsd_f64", ["__m512d __a"], "return __a[0];")
    fn("F", "int", "_mm512_cvtsi512_si32", ["__m512i __a"], "return ((__v16si)__a)[0];")

    section("arithmetic with whole numbers")
    for kind, v in ("epi32", "__v16su"), ("epi64", "__v8du"):
        for op, sign in ("add", "+"), ("sub", "-"):
            fn("F", "__m512i", f"_mm512_{op}_{kind}", ["__m512i __a", "__m512i __b"], f"return (__m512i)(({v})__a {sign} ({v})__b);")
            picked("F", f"{op}_{kind}", kind, [kind, kind])
    fn("F", "__m512i", "_mm512_mullo_epi32", ["__m512i __a", "__m512i __b"], "return (__m512i)((__v16su)__a * (__v16su)__b);")
    picked("F", "mullo_epi32", "epi32", ["epi32", "epi32"])
    fn("F", "__m512i", "_mm512_mullox_epi64", ["__m512i __a", "__m512i __b"], "return (__m512i)((__v8du)__a * (__v8du)__b);")
    fn("F", "__m512i", "_mm512_mask_mullox_epi64", ["__m512i __w", "__mmask8 __u", "__m512i __a", "__m512i __b"], "return _mm512_mask_mov_epi64(__w, __u, _mm512_mullox_epi64(__a, __b));")
    all_widths("F", "mul_epi32", "vpmuldq", "epi64", ["epi32", "epi32"])
    all_widths("F", "mul_epu32", "vpmuludq", "epi64", ["epi32", "epi32"])
    larger("F", ("epi32", "epi64", "epu32", "epu64"))
    for kind, letter in ("epi32", "d"), ("epi64", "q"):
        all_widths("F", f"abs_{kind}", "vpabs" + letter, kind, [kind])
        for op, body in ("and", "__a & __b"), ("or", "__a | __b"), ("xor", "__a ^ __b"), ("andnot", "~__a & __b"):
            for n in SIZES: fn(by_size("F", n), vec(kind, n), f"{px(n)}_{op}_{kind}", [f"{vec(kind, n)} __a", f"{vec(kind, n)} __b"], f"return {body};")
            picked("F", f"{op}_{kind}", kind, [kind, kind])
            if kind == "epi64": fn("F", "__m512i", f"_mm512_{op}_si512", ["__m512i __a", "__m512i __b"], f"return {body};")
        for name in "rol", "ror":
            all_widths("F", f"{name}_{kind}", f"vp{name}{letter} %[n], ", kind, [kind], const=("__n",))
            all_widths("F", f"{name}v_{kind}", f"vp{name}v{letter}", kind, [kind, kind])
        for name in "sllv", "srlv", "srav": all_widths("F", f"{name}_{kind}", f"vp{name}{letter}", kind, [kind, kind])
        all_widths("F", f"ternarylogic_{kind}", f"vpternlog{letter} %[n], ", kind, [kind] * 3, const=("__n",), dest=True)
    shifts("F", (("epi32", "d", (("sll", "<<"), ("srl", ">>"), ("sra", ">>"))), ("epi64", "q", (("sll", "<<"), ("srl", ">>"), ("sra", ">>")))))

    section("elements in other places")
    for kind, lo, hi in ("ps", "vunpcklps", "vunpckhps"), ("pd", "vunpcklpd", "vunpckhpd"), ("epi32", "vpunpckldq", "vpunpckhdq"), ("epi64", "vpunpcklqdq", "vpunpckhqdq"):
        all_widths("F", f"unpacklo_{kind}", lo, kind, [kind, kind])
        all_widths("F", f"unpackhi_{kind}", hi, kind, [kind, kind])
    all_widths("F", "movehdup_ps", "vmovshdup", "ps", ["ps"])
    all_widths("F", "moveldup_ps", "vmovsldup", "ps", ["ps"])
    all_widths("F", "movedup_pd", "vmovddup", "pd", ["pd"])
    all_widths("F", "shuffle_epi32", "vpshufd %[n], ", "epi32", ["epi32"], const=("__n",))
    for kind in "ps", "pd":
        all_widths("F", f"shuffle_{kind}", f"vshuf{kind} %[n], ", kind, [kind, kind], const=("__n",))
        all_widths("F", f"permute_{kind}", f"vpermil{kind} %[n], ", kind, [kind], const=("__n",))
        all_widths("F", f"permutevar_{kind}", f"vpermil{kind}", kind, [kind, "epi32"])
    all_widths("F", "permutex_pd", "vpermpd %[n], ", "pd", ["pd"], const=("__n",), sizes=(512, 256))
    all_widths("F", "permutex_epi64", "vpermq %[n], ", "epi64", ["epi64"], const=("__n",), sizes=(512, 256))
    for kind, insn in ("epi32", "vpermd"), ("epi64", "vpermq"), ("ps", "vpermps"), ("pd", "vpermpd"):
        for n in 512, 256:
            t, i, k = vec(kind, n), vec("i", n), mask(n // width(kind))
            fn(by_size("F", n), t, f"{px(n)}_permutexvar_{kind}", [f"{i} __a", f"{t} __b"], f'{t} __r; __asm__("{insn} %2, %1, %0" : "=v"(__r) : "v"(__a), "v"(__b)); return __r;')
            forms(by_size("F", n), n, f"permutexvar_{kind}", insn, t, [i, t], n // width(kind), which="mz")
    for kind, letter in ("epi32", "d"), ("epi64", "q"), ("ps", "ps"), ("pd", "pd"): permutes("F", kind, letter)
    for kind, letter in ("epi32", "d"), ("epi64", "q"): all_widths("F", f"alignr_{kind}", f"valign{letter} %[n], ", kind, [kind, kind], const=("__n",))
    for name, insn, kind, sizes in (("f32x4", "vshuff32x4", "ps", (512, 256)), ("f64x2", "vshuff64x2", "pd", (512, 256)), ("i32x4", "vshufi32x4", "epi32", (512, 256)), ("i64x2", "vshufi64x2", "epi64", (512, 256))):
        all_widths("F", f"shuffle_{name}", f"{insn} %[n], ", kind, [kind, kind], const=("__n",), sizes=sizes)
    parts("F", (("f32x4", "ps", 128, (512, 256)), ("i32x4", "epi32", 128, (512, 256)), ("f64x4", "pd", 256, (512,)), ("i64x4", "epi64", 256, (512,))))
    for name, insn, kind in ("broadcastss_ps", "vbroadcastss", "ps"), ("broadcastsd_pd", "vbroadcastsd", "pd"), ("broadcastd_epi32", "vpbroadcastd", "epi32"), ("broadcastq_epi64", "vpbroadcastq", "epi64"):
        for n in SIZES if name != "broadcastsd_pd" else (512, 256): forms(by_size("F", n), n, name, insn, vec(kind, n), [vec(kind, 128)], n // width(kind))
    spread_parts("F", (("f32x4", "ps", 128, (512, 256)), ("i32x4", "epi32", 128, (512, 256)), ("f64x4", "pd", 256, (512,)), ("i64x4", "epi64", 256, (512,))))

    section("other kinds of numbers")
    conversions("F", """
        cvtepi8_epi32 vpmovsxbd epi8 epi32
        cvtepi8_epi64 vpmovsxbq epi8 epi64
        cvtepi16_epi32 vpmovsxwd epi16 epi32
        cvtepi16_epi64 vpmovsxwq epi16 epi64
        cvtepi32_epi64 vpmovsxdq epi32 epi64
        cvtepu8_epi32 vpmovzxbd epi8 epi32
        cvtepu8_epi64 vpmovzxbq epi8 epi64
        cvtepu16_epi32 vpmovzxwd epi16 epi32
        cvtepu16_epi64 vpmovzxwq epi16 epi64
        cvtepu32_epi64 vpmovzxdq epi32 epi64
        cvtepi32_ps vcvtdq2ps epi32 ps
        cvtepu32_ps vcvtudq2ps epi32 ps
        cvtepi32_pd vcvtdq2pd epi32 pd
        cvtepu32_pd vcvtudq2pd epi32 pd
        cvtps_epi32 vcvtps2dq ps epi32
        cvtps_epu32 vcvtps2udq ps epi32
        cvttps_epi32 vcvttps2dq ps epi32
        cvttps_epu32 vcvttps2udq ps epi32
        cvtpd_epi32 vcvtpd2dq pd epi32
        cvtpd_epu32 vcvtpd2udq pd epi32
        cvttpd_epi32 vcvttpd2dq pd epi32
        cvttpd_epu32 vcvttpd2udq pd epi32
        cvtps_pd vcvtps2pd ps pd
        cvtpd_ps vcvtpd2ps pd ps
        cvtph_ps vcvtph2ps epi16 ps""")
    for name, insn, a, b, lanes, letter in (("cvt_roundepi32_ps", "vcvtdq2ps", "__m512i", "__m512", 16, "R"), ("cvt_roundepu32_ps", "vcvtudq2ps", "__m512i", "__m512", 16, "R"),
            ("cvt_roundps_epi32", "vcvtps2dq", "__m512", "__m512i", 16, "R"), ("cvt_roundps_epu32", "vcvtps2udq", "__m512", "__m512i", 16, "R"), ("cvtt_roundps_epi32", "vcvttps2dq", "__m512", "__m512i", 16, "r"),
            ("cvtt_roundps_epu32", "vcvttps2udq", "__m512", "__m512i", 16, "r"), ("cvt_roundpd_epi32", "vcvtpd2dq", "__m512d", "__m256i", 8, "R"), ("cvt_roundpd_epu32", "vcvtpd2udq", "__m512d", "__m256i", 8, "R"),
            ("cvtt_roundpd_epi32", "vcvttpd2dq", "__m512d", "__m256i", 8, "r"), ("cvtt_roundpd_epu32", "vcvttpd2udq", "__m512d", "__m256i", 8, "r"), ("cvt_roundps_pd", "vcvtps2pd", "__m256", "__m512d", 8, "r"),
            ("cvt_roundpd_ps", "vcvtpd2ps", "__m512d", "__m256", 8, "R"), ("cvt_roundph_ps", "vcvtph2ps", "__m256i", "__m512", 16, "r")): rounding("F", name, insn, b, [a], lanes, letter)
    all_widths("F", "cvtps_ph", "vcvtps2ph %[n], ", ("epi16", 2), ["ps"], by=32, const=("__n",))
    for form, names in ("", ["__a"]), ("_mask", ["__w", "__u", "__a"]), ("_maskz", ["__u", "__a"]):
        macro(f"_mm512{form}_cvt_roundps_ph", names + ["__n"], f"_mm512{form}_cvtps_ph({', '.join(f'({x})' for x in names)}, (__n))")
        if form:
            for n in 256, 128: macro(f"{px(n)}{form}_cvt_roundps_ph", names + ["__n"], f"{px(n)}{form}_cvtps_ph({', '.join(f'({x})' for x in names)}, (__n))")
    fn("F", "__m512d", "_mm512_cvtepi32lo_pd", ["__m512i __a"], "return _mm512_cvtepi32_pd(_mm512_castsi512_si256(__a));")
    fn("F", "__m512d", "_mm512_mask_cvtepi32lo_pd", ["__m512d __w", "__mmask8 __u", "__m512i __a"], "return _mm512_mask_cvtepi32_pd(__w, __u, _mm512_castsi512_si256(__a));")
    fn("F", "__m512d", "_mm512_cvtepu32lo_pd", ["__m512i __a"], "return _mm512_cvtepu32_pd(_mm512_castsi512_si256(__a));")
    fn("F", "__m512d", "_mm512_mask_cvtepu32lo_pd", ["__m512d __w", "__mmask8 __u", "__m512i __a"], "return _mm512_mask_cvtepu32_pd(__w, __u, _mm512_castsi512_si256(__a));")
    fn("F", "__m512d", "_mm512_cvtpslo_pd", ["__m512 __a"], "return _mm512_cvtps_pd(_mm512_castps512_ps256(__a));")
    fn("F", "__m512d", "_mm512_mask_cvtpslo_pd", ["__m512d __w", "__mmask8 __u", "__m512 __a"], "return _mm512_mask_cvtps_pd(__w, __u, _mm512_castps512_ps256(__a));")
    fn("F", "__m512", "_mm512_cvtpd_pslo", ["__m512d __a"], "return _mm512_zextps256_ps512(_mm512_cvtpd_ps(__a));")
    fn("F", "__m512", "_mm512_mask_cvtpd_pslo", ["__m512 __w", "__mmask8 __u", "__m512d __a"], "return _mm512_zextps256_ps512(_mm512_mask_cvtpd_ps(_mm512_castps512_ps256(__w), __u, __a));")
    narrowing("F", """
        epi32 epi8 db
        epi32 epi16 dw
        epi64 epi8 qb
        epi64 epi16 qw
        epi64 epi32 qd""")

    section("comparisons, which give a mask")
    compares("F", (("epi32", "vpcmpd"), ("epu32", "vpcmpud"), ("epi64", "vpcmpq"), ("epu64", "vpcmpuq")))
    for kind in "ps", "pd":
        for n in SIZES:
            s, k, t = by_size("F", n), mask(n // width(kind)), vec(kind, n)
            macro(f"{px(n)}_cmp_{kind}_mask", ["__a", "__b", "__n"], f'__NPKCEE_K2N({k}, "vcmp{kind} %[n], ", ({t})(__a), ({t})(__b), (__n))')
            macro(f"{px(n)}_mask_cmp_{kind}_mask", ["__u", "__a", "__b", "__n"], f'__NPKCEE_K2NM({k}, "vcmp{kind} %[n], ", ({k})(__u), ({t})(__a), ({t})(__b), (__n))')
            if n < 512: continue
            macro(f"_mm512_cmp_round_{kind}_mask", ["__a", "__b", "__m", "__n"], f'__NPKCEE_K2NN({k}, "vcmp{kind} %[i], %r[n]", ({t})(__a), ({t})(__b), (__m), (__n))')
            macro(f"_mm512_mask_cmp_round_{kind}_mask", ["__u", "__a", "__b", "__m", "__n"], f'__NPKCEE_K2NNM({k}, "vcmp{kind} %[i], %r[n]", ({k})(__u), ({t})(__a), ({t})(__b), (__m), (__n))')
            for i, word in enumerate("eq lt le unord neq nlt nle ord".split()):
                fn("F", k, f"_mm512_cmp{word}_{kind}_mask", [f"{t} __a", f"{t} __b"], f'__NPKCEE_K2({k}, "vcmp{kind} ${i}, ")')
                fn("F", k, f"_mm512_mask_cmp{word}_{kind}_mask", [f"{k} __u", f"{t} __a", f"{t} __b"], f'__NPKCEE_K2M({k}, "vcmp{kind} ${i}, ")')
    tests("F", ("epi32", "epi64"))

    section("masks themselves")
    mask_functions("F", 16)
    fn("F", "__mmask16", "_mm512_int2mask", ["int __a"], "return (__mmask16)__a;")
    fn("F", "int", "_mm512_mask2int", ["__mmask16 __a"], "return __a;")
    fn("F", "__mmask16", "_mm512_kmov", ["__mmask16 __a"], "return __a;")
    for word, body in ("kand", "__a & __b"), ("kandn", "~__a & __b"), ("kor", "__a | __b"), ("kxnor", "~(__a ^ __b)"), ("kxor", "__a ^ __b"):
        fn("F", "__mmask16", f"_mm512_{word}", ["__mmask16 __a", "__mmask16 __b"], f"return (__mmask16)({body});")
    fn("F", "__mmask16", "_mm512_knot", ["__mmask16 __a"], "return (__mmask16)~__a;")
    fn("F", "__mmask16", "_mm512_kunpackb", ["__mmask16 __a", "__mmask16 __b"], "return (__mmask16)(__a << 8 | (__b & 255));")
    fn("F", "__mmask16", "_kunpackb_mask16", ["__mmask8 __a", "__mmask8 __b"], "return (__mmask16)(__a << 8 | __b);")
    fn("F", "int", "_mm512_kortestz", ["__mmask16 __a", "__mmask16 __b"], "return (__a | __b) == 0;")
    fn("F", "int", "_mm512_kortestc", ["__mmask16 __a", "__mmask16 __b"], "return (__a | __b) == 65535;")

    section("all elements as one")
    raw('''#define __NPKCEE_REDUCE(__v, __how) { __e __z[sizeof(__v) / sizeof(__e)]; *(__typeof__(__v) __attribute__((__aligned__(1))) *)__z = (__v); \\
    for (int __n = sizeof(__v) / sizeof(__e) / 2; __n > 0; __n /= 2) for (int __k = 0; __k < __n; __k++) { \
        int __low = __n * sizeof(__e) < 16; __e __x = __z[__k + (__low ? 0 : __n)], __y = __z[__k + (__low ? __n : 0)]; __z[__k] = (__e)(__how); } \\
    return __z[0]; }
#define __NPKCEE_REDUCE_ADD(__v) __NPKCEE_REDUCE(__v, _Generic(__x, float: __x + __y, double: __x + __y, default: (unsigned long long)__x + (unsigned long long)__y))
#define __NPKCEE_REDUCE_MUL(__v) __NPKCEE_REDUCE(__v, _Generic(__x, float: __x * __y, double: __x * __y, default: (unsigned long long)__x * (unsigned long long)__y))
#define __NPKCEE_REDUCE_MAX(__v) __NPKCEE_REDUCE(__v, __x > __y ? __x : __y)
#define __NPKCEE_REDUCE_MIN(__v) __NPKCEE_REDUCE(__v, __x < __y ? __x : __y)
#define __NPKCEE_REDUCE_AND(__v) __NPKCEE_REDUCE(__v, (unsigned long long)__x & (unsigned long long)__y)
#define __NPKCEE_REDUCE_OR(__v) __NPKCEE_REDUCE(__v, (unsigned long long)__x | (unsigned long long)__y)''')
    list(reductions(("ps", "pd", "epi32", "epi64"), "F", (512,)) or ())


def permutes(sets, kind, letter):
    """Elements of two registers, by the numbers in a third: those are lost, or the first ones are."""
    for n in SIZES:
        s, t, i, lanes = by_size(sets, n), vec(kind, n), vec("i", n), n // width(kind)
        if kind == "ph":                        # GCC has no masks for it
            forms(s, n, f"permutex2var_{kind}", f"vpermt2{letter}", t, [t, i, t], lanes, dest=True, which="p")
            continue
        forms(s, n, f"permutex2var_{kind}", f"vpermt2{letter}", t, [t, i, t], lanes, dest=True)
        there = f"({i})" if t != i else ""
        back = f"({t})" if t != i else ""
        fn(s, t, f"{px(n)}_mask2_permutex2var_{kind}", [f"{t} __a", f"{i} __b", f"{mask(lanes)} __u", f"{t} __c"],
           f'__asm__("vpermi2{letter} %3, %2, %0%{{%1%}}" : "+v"(__b) : "Yk"(__u), "v"(__a), "v"(__c)); return {back}__b;')


def parts(sets, table):
    """A quarter or a half of a register, taken out or put in."""
    for name, kind, part, sizes in table:
        i = "i" if kind.startswith("e") else "f"
        for n in sizes:
            s, big, small = by_size(sets, n), vec(kind, n), vec(kind, part)
            forms(s, n, f"extract{name}" + f"_{kind}", f"vextract{name} %[n], ", small, [big], part // width(kind), const=("__n",))
            forms(s, n, f"insert{name}", f"vinsert{name} %[n], ", big, [big, small], n // width(kind), const=("__n",))


def spread_parts(sets, table):
    """A quarter or a half again and again. The instruction for that only takes it from memory, and shuffling does the same."""
    for name, kind, part, sizes in table:
        for n in sizes:
            s, big, small = by_size(sets, n), vec(kind, n), vec(kind, part)
            each = part // (32 if kind == "ps" else 64)
            picks = ", ".join(str(i % each) for i in range(n // (32 if kind == "ps" else 64)))
            fn(s, big, f"{px(n)}_broadcast_{name}", [f"{small} __a"], f"return __builtin_shufflevector(__a, __a, {picks});")
            picked(sets, f"broadcast_{name}", kind, [small], sizes=(n,))


def mask_functions(sets, n):
    t, full = f"__mmask{n}", {8: "255", 16: "65535", 32: "0xffffffffu", 64: "~0ull"}[n]
    for word, body in ("kand", "__a & __b"), ("kandn", "~__a & __b"), ("kor", "__a | __b"), ("kxnor", "~(__a ^ __b)"), ("kxor", "__a ^ __b"):
        fn(sets, t, f"_{word}_mask{n}", [f"{t} __a", f"{t} __b"], f"return ({t})({body});")
    fn(sets, t, f"_knot_mask{n}", [f"{t} __a"], f"return ({t})~__a;")
    fn(sets, "unsigned char", f"_kortestz_mask{n}_u8", [f"{t} __a", f"{t} __b"], "return (__a | __b) == 0;")
    fn(sets, "unsigned char", f"_kortestc_mask{n}_u8", [f"{t} __a", f"{t} __b"], f"return (__a | __b) == {full};")
    fn(sets, "unsigned char", f"_kortest_mask{n}_u8", [f"{t} __a", f"{t} __b", "unsigned char *__c"], f"*__c = (__a | __b) == {full}; return (__a | __b) == 0;")
    c = {8: "u32", 16: "u32", 32: "u32", 64: "u64"}[n]
    ct = "unsigned long long" if n == 64 else "unsigned int"
    fn(sets, ct, f"_cvtmask{n}_{c}", [f"{t} __a"], "return __a;")
    fn(sets, t, f"_cvt{c}_mask{n}", [f"{ct} __a"], f"return ({t})__a;")
    fn(sets, t, f"_load_mask{n}", [f"{t} *__p"], "return *__p;")
    fn(sets, "void", f"_store_mask{n}", [f"{t} *__p", f"{t} __a"], "*__p = __a;")
    fn(sets, t, f"_kshiftli_mask{n}", [f"{t} __a", "unsigned int __n"], f"return __n > {n - 1} ? 0 : ({t})(__a << __n);")
    fn(sets, t, f"_kshiftri_mask{n}", [f"{t} __a", "unsigned int __n"], f"return __n > {n - 1} ? 0 : ({t})(__a >> __n);")


# KTEST and KADD are of other sets than the rest.
def mask_tests(sets, n):
    t = f"__mmask{n}"
    fn(sets, t, f"_kadd_mask{n}", [f"{t} __a", f"{t} __b"], f"return ({t})(__a + __b);")
    fn(sets, "unsigned char", f"_ktestz_mask{n}_u8", [f"{t} __a", f"{t} __b"], "return (__a & __b) == 0;")
    fn(sets, "unsigned char", f"_ktestc_mask{n}_u8", [f"{t} __a", f"{t} __b"], "return (~__a & __b) == 0;")
    fn(sets, "unsigned char", f"_ktest_mask{n}_u8", [f"{t} __a", f"{t} __b", "unsigned char *__c"], "*__c = (~__a & __b) == 0; return (__a & __b) == 0;")


# --- the sets that came with it, and after it --------------------------------------------------------------------------------------------

def begin(name, title, sets):
    guard = "__NPKCEE_" + name.replace(".", "_").upper()
    text = f"#ifndef {guard}\n#define {guard}\n#pragma npkcee later\n\n#include <avx512fintrin.h>\n"
    for word, target in sets: text += f'\n#define __NPKCEE_{word} __NPKCEE_TARGET("{target}")\n#define __NPKCEE_{word}VL __NPKCEE_TARGET("{target},avx512vl")'
    start(name, title, text)


def write_bw():
    begin("avx512bwintrin.h", "AVX-512's bytes and shorts.", [("BW", "avx512bw")])
    section("from memory and to it")
    loads_and_stores("BW", (("epi8", None, "vmovdqu8"), ("epi16", None, "vmovdqu16")), False)
    section("what a mask picks")
    moves("BW", ("epi8", "epi16"))
    spreads("BW", ("epi8", "epi16"))
    section("arithmetic")
    for kind, letter, v in ("epi8", "b", "__v64qu"), ("epi16", "w", "__v32hu"):
        for op, sign in ("add", "+"), ("sub", "-"):
            fn("BW", "__m512i", f"_mm512_{op}_{kind}", ["__m512i __a", "__m512i __b"], f"return (__m512i)(({v})__a {sign} ({v})__b);")
            picked("BW", f"{op}_{kind}", kind, [kind, kind])
        all_widths("BW", f"abs_{kind}", f"vpabs{letter}", kind, [kind])
        for op in "adds", "subs":
            all_widths("BW", f"{op}_{kind}", f"vp{op}{letter}", kind, [kind, kind])
            all_widths("BW", f"{op}_{kind.replace('i', 'u')}", f"vp{op[:-1]}us{letter}", kind, [kind, kind])
        all_widths("BW", f"avg_{kind.replace('i', 'u')}", f"vpavg{letter}", kind, [kind, kind])
        larger("BW", (kind, kind.replace("i", "u")))
    fn("BW", "__m512i", "_mm512_mullo_epi16", ["__m512i __a", "__m512i __b"], "return (__m512i)((__v32hu)__a * (__v32hu)__b);")
    picked("BW", "mullo_epi16", "epi16", ["epi16", "epi16"])
    for name, insn in ("mulhi_epi16", "vpmulhw"), ("mulhi_epu16", "vpmulhuw"), ("mulhrs_epi16", "vpmulhrsw"), ("maddubs_epi16", "vpmaddubsw"): all_widths("BW", name, insn, "epi16", ["epi16", "epi16"])
    all_widths("BW", "madd_epi16", "vpmaddwd", "epi32", ["epi16", "epi16"])
    forms("BW", 512, "sad_epu8", "vpsadbw", "__m512i", ["__m512i"] * 2, 8, which="p")
    all_widths("BW", "dbsad_epu8", "vdbpsadbw %[n], ", "epi16", ["epi8", "epi8"], const=("__n",))
    for name in "sllv", "srlv", "srav": all_widths("BW", f"{name}_epi16", f"vp{name}w", "epi16", ["epi16", "epi16"])
    shifts("BW", (("epi16", "w", (("sll", "<<"), ("srl", ">>"), ("sra", ">>"))),))
    macro("_mm512_bslli_epi128", ["__a", "__n"], '__NPKCEE_1N(__m512i, "vpslldq %[n], ", (__m512i)(__a), (__n))')
    macro("_mm512_bsrli_epi128", ["__a", "__n"], '__NPKCEE_1N(__m512i, "vpsrldq %[n], ", (__m512i)(__a), (__n))')
    section("elements in other places")
    for name, insn, kind, args, by in (("packs_epi16", "vpacksswb", "epi8", "epi16", 8), ("packs_epi32", "vpackssdw", "epi16", "epi32", 16), ("packus_epi16", "vpackuswb", "epi8", "epi16", 8),
            ("packus_epi32", "vpackusdw", "epi16", "epi32", 16), ("unpacklo_epi8", "vpunpcklbw", "epi8", "epi8", 8), ("unpackhi_epi8", "vpunpckhbw", "epi8", "epi8", 8),
            ("unpacklo_epi16", "vpunpcklwd", "epi16", "epi16", 16), ("unpackhi_epi16", "vpunpckhwd", "epi16", "epi16", 16), ("shuffle_epi8", "vpshufb", "epi8", "epi8", 8)):
        all_widths("BW", name, insn, kind, [args, args], by=by)
    all_widths("BW", "alignr_epi8", "vpalignr %[n], ", "epi8", ["epi8", "epi8"], const=("__n",))
    all_widths("BW", "shufflehi_epi16", "vpshufhw %[n], ", "epi16", ["epi16"], const=("__n",))
    all_widths("BW", "shufflelo_epi16", "vpshuflw %[n], ", "epi16", ["epi16"], const=("__n",))
    for n in SIZES: forms(by_size("BW", n), n, "permutexvar_epi16", "vpermw", vec("i", n), [vec("i", n)] * 2, n // 16)
    permutes("BW", "epi16", "w")
    for name, insn, kind in ("broadcastb_epi8", "vpbroadcastb", "epi8"), ("broadcastw_epi16", "vpbroadcastw", "epi16"):
        for n in SIZES: forms(by_size("BW", n), n, name, insn, vec(kind, n), ["__m128i"], n // width(kind))
    section("other kinds of numbers")
    conversions("BW", """
        cvtepi8_epi16 vpmovsxbw epi8 epi16
        cvtepu8_epi16 vpmovzxbw epi8 epi16""")
    narrowing("BW", "epi16 epi8 wb")
    section("comparisons, which give a mask")
    compares("BW", (("epi8", "vpcmpb"), ("epu8", "vpcmpub"), ("epi16", "vpcmpw"), ("epu16", "vpcmpuw")))
    tests("BW", ("epi8", "epi16"))
    section("masks themselves")
    sign_masks("BW", ("epi8", "epi16"))
    for n in 32, 64:
        mask_functions("BW", n)
        mask_tests("BW", n)
    for name in "_mm512_kunpackw", "_kunpackw_mask32":
        a = "__mmask32" if name.startswith("_mm") else "__mmask16"
        fn("BW", "__mmask32", name, [f"{a} __a", f"{a} __b"], "return (__mmask32)__a << 16 | (__b & 65535);")
    for name in "_mm512_kunpackd", "_kunpackd_mask64":
        a = "__mmask64" if name.startswith("_mm") else "__mmask32"
        fn("BW", "__mmask64", name, [f"{a} __a", f"{a} __b"], "return (__mmask64)__a << 32 | (__b & 0xffffffffull);")
    section("all elements as one")
    list(reductions(("epi8", "epi16"), "BW", (256, 128)) or ())


def sign_masks(sets, kinds):
    """A mask of the elements' signs, and what makes all bits of them."""
    for kind in kinds:
        for n in SIZES:
            s, k, t, v = by_size(sets, n), mask(n // width(kind)), vec(kind, n), whole(kind, n)
            fn(s, k, f"{px(n)}_movepi{width(kind)}_mask", [f"{t} __a"], f"return __builtin_npkcee_mask(({v})__a);")
            fn(s, t, f"{px(n)}_movm_{kind}", [f"{k} __a"], f"return ({t})__builtin_npkcee_pick(__a, ~({v}){{ 0 }}, ({v}){{ 0 }});")


def write_dq():
    begin("avx512dqintrin.h", "AVX-512's instructions for eight longs, for the bits of floating-point numbers, and what had been left out before.", [("DQ", "avx512dq")])
    section("arithmetic")
    fn("DQ", "__m512i", "_mm512_mullo_epi64", ["__m512i __a", "__m512i __b"], "return (__m512i)((__v8du)__a * (__v8du)__b);")
    for n in 256, 128: fn("DQVL", vec("i", n), f"{px(n)}_mullo_epi64", [f"{vec('i', n)} __a", f"{vec('i', n)} __b"], f"return (__m{n}i)((__v{n // 64}du)__a * (__v{n // 64}du)__b);")
    picked("DQ", "mullo_epi64", "epi64", ["epi64", "epi64"])
    for kind in "ps", "pd":
        t, lanes = vec(kind, 512), 512 // width(kind)
        for op, body in ("and", "&"), ("or", "|"), ("xor", "^"), ("andnot", "&"):
            fn("DQ", t, f"_mm512_{op}_{kind}", [f"{t} __a", f"{t} __b"], f"return ({t})({'~' if op == 'andnot' else ''}(__m512i)__a {body} (__m512i)__b);")
            picked("DQ", f"{op}_{kind}", kind, [kind, kind])
        all_widths("DQ", f"range_{kind}", f"vrange{kind} %[n], ", kind, [kind, kind], const=("__n",))
        forms("DQ", 512, f"range_round_{kind}", f"vrange{kind} %[i], %r[n]", t, [t, t], lanes, const=("__m", "__n"))
        all_widths("DQ", f"reduce_{kind}", f"vreduce{kind} %[n], ", kind, [kind], const=("__n",))
        forms("DQ", 512, f"reduce_round_{kind}", f"vreduce{kind} %[i], %r[n]", t, [t], lanes, const=("__m", "__n"))
        for n in SIZES:
            k, t_ = mask(n // width(kind)), vec(kind, n)
            letter = {512: "z", 256: "y", 128: "x"}[n]
            macro(f"{px(n)}_fpclass_{kind}_mask", ["__a", "__n"], f'__NPKCEE_K1N({k}, "vfpclass{kind}{letter} %[n], ", ({t_})(__a), (__n))')
            macro(f"{px(n)}_mask_fpclass_{kind}_mask", ["__u", "__a", "__n"], f'__NPKCEE_K1NM({k}, "vfpclass{kind}{letter} %[n], ", ({k})(__u), ({t_})(__a), (__n))')
    for kind in "ss", "sd":
        t = vec(kind, 128)
        for op in "range", "reduce": scalar("DQ", op, f"v{op}{kind}", kind, const=("__n",))
        macro(f"_mm_fpclass_{kind}_mask", ["__a", "__n"], f'__NPKCEE_K1N(__mmask8, "vfpclass{kind} %[n], ", ({t})(__a), (__n))')
        macro(f"_mm_mask_fpclass_{kind}_mask", ["__u", "__a", "__n"], f'__NPKCEE_K1NM(__mmask8, "vfpclass{kind} %[n], ", (__mmask8)(__u), ({t})(__a), (__n))')
    section("elements in other places")
    parts("DQ", (("f32x8", "ps", 256, (512,)), ("i32x8", "epi32", 256, (512,)), ("f64x2", "pd", 128, (512, 256)), ("i64x2", "epi64", 128, (512, 256))))
    spread_parts("DQ", (("f32x8", "ps", 256, (512,)), ("i32x8", "epi32", 256, (512,)), ("f64x2", "pd", 128, (512, 256)), ("i64x2", "epi64", 128, (512, 256))))
    for n in 512, 256: forms(by_size("DQ", n), n, "broadcast_f32x2", "vbroadcastf32x2", vec("ps", n), ["__m128"], n // 32)
    for n in SIZES: forms(by_size("DQ", n), n, "broadcast_i32x2", "vbroadcasti32x2", vec("i", n), ["__m128i"], n // 32)
    section("other kinds of numbers")
    for a, x in ("ps", "ps"), ("pd", "pd"):
        for b, y in ("epi64", "qq"), ("epu64", "uqq"):
            conversions("DQ", f"cvt{a}_{b} vcvt{x}2{y} {a} {b}\ncvtt{a}_{b} vcvtt{x}2{y} {a} {b}\ncvt{b}_{a} vcvt{y}2{x} {b} {a}")
            small = "__m256" if a == "ps" else "__m512d"
            rounding("DQ", f"cvt_round{a}_{b}", f"vcvt{x}2{y}", "__m512i", [small], 8)
            rounding("DQ", f"cvtt_round{a}_{b}", f"vcvtt{x}2{y}", "__m512i", [small], 8, "r")
            rounding("DQ", f"cvt_round{b}_{a}", f"vcvt{y}2{x}", small, ["__m512i"], 8)
    section("masks themselves")
    sign_masks("DQ", ("epi32", "epi64"))
    mask_functions("DQ", 8)
    mask_tests("DQ", 8)
    mask_tests("DQ", 16)


def write_cd():
    begin("avx512cdintrin.h", "AVX-512's instructions that find equal elements, so that a loop can be done many turns at a time although some write to the same place.", [("CD", "avx512cd")])
    for kind, letter in ("epi32", "d"), ("epi64", "q"):
        all_widths("CD", f"conflict_{kind}", f"vpconflict{letter}", kind, [kind])
        all_widths("CD", f"lzcnt_{kind}", f"vplzcnt{letter}", kind, [kind])
    for n in SIZES:
        fn(by_size("CD", n), vec("i", n), f"{px(n)}_broadcastmb_epi64", ["__mmask8 __a"], f'{vec("i", n)} __r; __asm__("vpbroadcastmb2q %1, %0" : "=v"(__r) : "k"(__a)); return __r;')
        fn(by_size("CD", n), vec("i", n), f"{px(n)}_broadcastmw_epi32", ["__mmask16 __a"], f'{vec("i", n)} __r; __asm__("vpbroadcastmw2d %1, %0" : "=v"(__r) : "k"(__a)); return __r;')


def write_more():
    sets = [("VBMI", "avx512vbmi"), ("VBMI2", "avx512vbmi2"), ("VNNI", "avx512vnni"), ("IFMA", "avx512ifma"), ("BITALG", "avx512bitalg"), ("POPCNT", "avx512vpopcntdq"),
            ("BF16", "avx512bf16"), ("INTERSECT", "avx512vp2intersect"), ("GFNI", "gfni,avx512bw")]
    begin("avx512moreintrin.h", "The sets of instructions that came after the first of AVX-512: VBMI, VBMI2, VNNI, IFMA, BITALG, VPOPCNTDQ, BF16 and VP2INTERSECT, and GFNI's with masks.", sets)
    section("VBMI and VBMI2: bytes in other places")
    for n in SIZES: forms(by_size("VBMI", n), n, "permutexvar_epi8", "vpermb", vec("i", n), [vec("i", n)] * 2, n // 8)
    for n in SIZES: forms(by_size("VBMI", n), n, "multishift_epi64_epi8", "vpmultishiftqb", vec("i", n), [vec("i", n)] * 2, n // 8)
    permutes("VBMI", "epi8", "b")
    for kind, insn in ("epi8", "vpcompressb"), ("epi16", "vpcompressw"): squeezes("VBMI2", kind, insn)
    for kind, letter in ("epi16", "w"), ("epi32", "d"), ("epi64", "q"):
        for way in "shld", "shrd":
            all_widths("VBMI2", f"{way}i_{kind}", f"vp{way}{letter} %[n], ", kind, [kind, kind], const=("__n",))
            all_widths("VBMI2", f"{way}v_{kind}", f"vp{way}v{letter}", kind, [kind] * 3, dest=True)
    section("VNNI and IFMA: products that are added to a sum")
    for name in "dpbusd", "dpbusds", "dpwssd", "dpwssds": all_widths("VNNI", f"{name}_epi32", f"vp{name}", "epi32", ["epi32"] * 3, dest=True)
    for name, insn in ("madd52lo_epu64", "vpmadd52luq"), ("madd52hi_epu64", "vpmadd52huq"): all_widths("IFMA", name, insn, "epi64", ["epi64"] * 3, dest=True)
    section("BITALG and VPOPCNTDQ: counting bits")
    for sets_, kind, letter in ("BITALG", "epi8", "b"), ("BITALG", "epi16", "w"), ("POPCNT", "epi32", "d"), ("POPCNT", "epi64", "q"): all_widths(sets_, f"popcnt_{kind}", f"vpopcnt{letter}", kind, [kind])
    for n in SIZES:
        s, k, t = by_size("BITALG", n), mask(n // 8), vec("i", n)
        fn(s, k, f"{px(n)}_bitshuffle_epi64_mask", [f"{t} __a", f"{t} __b"], f'__NPKCEE_K2({k}, "vpshufbitqmb ")')
        fn(s, k, f"{px(n)}_mask_bitshuffle_epi64_mask", [f"{k} __u", f"{t} __a", f"{t} __b"], f'__NPKCEE_K2M({k}, "vpshufbitqmb ")')
    section("BF16: floats with the upper half of their bits")
    raw("typedef __bf16 __bfloat16;\ntypedef __bf16 __m128bh __attribute__((__vector_size__(16), __may_alias__));\ntypedef __bf16 __m256bh __attribute__((__vector_size__(32), __may_alias__));\ntypedef __bf16 __m512bh __attribute__((__vector_size__(64), __may_alias__));")
    all_widths("BF16", "cvtne2ps_pbh", "vcvtne2ps2bf16", "bh", ["ps", "ps"])
    for n in SIZES:
        s, to, t = by_size("BF16", n), vec("bh", max(128, n // 2)), vec("ps", n)
        forms(s, n, "cvtneps_pbh", "vcvtneps2bf16", to, [t], n // 32)
        forms(s, n, "dpbf16_ps", "vdpbf16ps", t, [t, vec("bh", n), vec("bh", n)], n // 32, dest=True)
        # each is the upper half of a float
        wide = f"(__m{n})_mm{n if n > 128 else ''}_slli_epi32(_mm{n if n > 128 else ''}_cvtepi16_epi32((__m{max(128, n // 2)}i)"
        fn(s, t, f"{px(n)}_cvtpbh_ps", [f"{to} __a"], f"return {wide}__a), 16);")
        picked("BF16", "cvtpbh_ps", "ps", [to], sizes=(n,))
    fn("BF16", "float", "_mm_cvtsbh_ss", ["__bf16 __a"], "return (float)__a;")
    fn("BF16VL", "__bf16", "_mm_cvtness_sbh", ["float __a"], '__m128bh __r; __asm__("vcvtneps2bf16 %1, %0" : "=v"(__r) : "v"((__m128){ __a })); return __r[0];')
    section("VP2INTERSECT: which elements are among the other's, both ways")
    for kind, letter in ("epi32", "d"), ("epi64", "q"):
        for n in SIZES:
            k, t = mask(n // width(kind)), vec("i", n)
            fn(by_size("INTERSECT", n), "void", f"{px(n)}_2intersect_{kind}", [f"{t} __a", f"{t} __b", f"{k} *__p", f"{k} *__q"],
               f'__asm__("vp2intersect{letter} %3, %2, %%k2; kmovw %%k2, %k0; kmovw %%k3, %k1" : "=r"(*__p), "=r"(*__q) : "v"(__a), "v"(__b) : "k2", "k3");')
    section("GFNI with 64 bytes, and with masks")
    for n in SIZES:
        s = by_size("GFNI", n)
        t = vec("i", n)
        forms(s, n, "gf2p8mul_epi8", "vgf2p8mulb", t, [t, t], n // 8)
        for name in "gf2p8affineinv", "gf2p8affine": forms(s, n, f"{name}_epi64_epi8", f"v{name}qb %[n], ", t, [t, t], n // 8, const=("__n",))


def write_fp16():
    begin("avx512fp16intrin.h", "AVX-512's _Float16.", [("FP16", "avx512fp16")])
    for n in 128, 256, 512: raw(f"typedef _Float16 __m{n}h __attribute__((__vector_size__({n // 8}), __may_alias__));\ntypedef __m{n}h __m{n}h_u __attribute__((__aligned__(1)));")
    for n in 128, 256, 512: raw(f"typedef _Float16 __v{n // 16}hf __attribute__((__vector_size__({n // 8})));\ntypedef __bf16 __v{n // 16}bf __attribute__((__vector_size__({n // 8})));")
    section("numbers put together")
    for n in SIZES:
        s, t, lanes = by_size("FP16", n), vec("ph", n), n // 16
        params = [f"_Float16 __e{i}" for i in range(lanes)]
        values = ", ".join(f"__e{i}" for i in range(lanes))
        fn("FP16", t, f"{px(n)}_set_ph", params[::-1], f"return ({t}){{ {values} }};")
        fn("FP16", t, f"{px(n)}_setr_ph", params, f"return ({t}){{ {values} }};")
        fn("FP16", t, f"{px(n)}_set1_ph", ["_Float16 __a"], f"return ({t}){{ {', '.join(['__a'] * lanes)} }};")
        fn(s, t, f"{px(n)}_set1_pch", ["_Float16 _Complex __a"], f"_Float16 __r = __real__ __a, __i = __imag__ __a; return ({t}){{ {', '.join(['__r, __i'] * (lanes // 2))} }};")
        fn("FP16", t, f"{px(n)}_setzero_ph", [], f"return ({t}){{ 0 }};")
        fn("FP16", t, f"{px(n)}_undefined_ph", [], f"return ({t}){{ 0 }};")
        fn("FP16", "_Float16", f"{px(n)}_cvtsh_h", [f"{t} __a"], "return __a[0];")
        fn("FP16", t, f"{px(n)}_load_ph", ["const void *__p"], f"return *(const {t} *)__p;")
        fn("FP16", t, f"{px(n)}_loadu_ph", ["const void *__p"], f"return *(const {t}_u *)__p;")
        fn("FP16", "void", f"{px(n)}_store_ph", ["void *__p", f"{t} __a"], f"*({t} *)__p = __a;")
        fn("FP16", "void", f"{px(n)}_storeu_ph", ["void *__p", f"{t} __a"], f"*({t}_u *)__p = __a;")
        for v, other in ("ps", f"__m{n}"), ("pd", f"__m{n}d"), (f"si{n}", f"__m{n}i"):
            fn(s, other, f"{px(n)}_castph_{v}", [f"{t} __a"], f"return ({other})__a;")
            fn(s, t, f"{px(n)}_cast{v}_ph", [f"{other} __a"], f"return ({t})__a;")
        for small in 128, 256:
            if small >= n: continue
            first = ", ".join(map(str, range(small // 16)))
            all_ = ", ".join([first] + [str(small // 16)] * ((n - small) // 16))
            fn(s, t, f"{px(n)}_zextph{small}_ph{n}", [f"__m{small}h __a"], f"return __builtin_shufflevector(__a, (__m{small}h){{ 0 }}, {all_});")
            fn(s, t, f"{px(n)}_castph{small}_ph{n}", [f"__m{small}h __a"], f"return __builtin_shufflevector(__a, __a, {', '.join([first] + ['-1'] * ((n - small) // 16))});")
            fn(s, f"__m{small}h", f"{px(n)}_castph{n}_ph{small}", [f"{t} __a"], f"return __builtin_shufflevector(__a, __a, {first});")
        k = mask(lanes)
        fn(s, t, f"{px(n)}_mask_blend_ph", [f"{k} __u", f"{t} __a", f"{t} __b"], "return __builtin_npkcee_pick(__u, __b, __a);")
        i = vec("i", n)
        fn(s, t, f"{px(n)}_permutexvar_ph", [f"{i} __a", f"{t} __b"], f'__NPKCEE_2({t}, "vpermw ")')
        fn(s, t, f"{px(n)}_conj_pch", [f"{t} __a"], f"return ({t})(({i})__a ^ (long long)0x8000000080000000);")
        v, k2 = f"__v{n // 32}sf", mask(n // 32)
        fn(s, t, f"{px(n)}_mask_conj_pch", [f"{t} __w", f"{k2} __u", f"{t} __a"], f"return ({t})__builtin_npkcee_pick(__u, ({v}){px(n)}_conj_pch(__a), ({v})__w);")
        fn(s, t, f"{px(n)}_maskz_conj_pch", [f"{k2} __u", f"{t} __a"], f"return ({t})__builtin_npkcee_pick(__u, ({v}){px(n)}_conj_pch(__a), ({v}){{ 0 }});")
    fn("FP16", "__m128h", "_mm_set_sh", ["_Float16 __a"], "return (__m128h){ __a };")
    fn("FP16", "__m128h", "_mm_load_sh", ["const void *__p"], "return (__m128h){ *(const _Float16 *)__p };")
    fn("FP16", "void", "_mm_store_sh", ["void *__p", "__m128h __a"], "*(_Float16 *)__p = __a[0];")
    fn("FP16", "__m128h", "_mm_move_sh", ["__m128h __a", "__m128h __b"], "__a[0] = __b[0]; return __a;")
    fn("FP16", "__m128i", "_mm_cvtsi16_si128", ["short __a"], "return (__m128i)(__v8hi){ __a };")
    fn("FP16", "short", "_mm_cvtsi128_si16", ["__m128i __a"], "return ((__v8hi)__a)[0];")
    permutes("FP16", "ph", "w")
    section("arithmetic")
    real_math("FP16", "ph")
    all_widths("FP16", "reduce_ph", "vreduceph %[n], ", "ph", ["ph"], const=("__n",))
    forms("FP16", 512, "reduce_round_ph", "vreduceph %[i], %r[n]", "__m512h", ["__m512h"], 32, const=("__m", "__n"))
    section("one number at a time")
    real_scalars("FP16", "sh")
    scalar("FP16", "reduce", "vreducesh", "sh", const=("__n",))
    for i, word in enumerate(("eq", "lt", "le", "gt", "ge", "neq")):
        for quiet in "", "u":
            how = {"eq": ("_CMP_EQ_OS", "_CMP_EQ_OQ"), "lt": ("_CMP_LT_OS", "_CMP_LT_OQ"), "le": ("_CMP_LE_OS", "_CMP_LE_OQ"), "gt": ("_CMP_GT_OS", "_CMP_GT_OQ"), "ge": ("_CMP_GE_OS", "_CMP_GE_OQ"),
                   "neq": ("_CMP_NEQ_US", "_CMP_NEQ_UQ")}[word][bool(quiet)]
            fn("FP16", "int", f"_mm_{quiet}comi{word}_sh", ["__m128h __a", "__m128h __b"], f"return _mm_cmp_sh_mask(__a, __b, {how});")
    macro("_mm_comi_sh", ["__a", "__b", "__n"], "((int)_mm_cmp_sh_mask((__a), (__b), (__n)))")
    for a, b, ta, tb, letter in ("sh", "ss", "__m128", "__m128h", "r"), ("sh", "sd", "__m128d", "__m128h", "r"), ("ss", "sh", "__m128h", "__m128", "R"), ("sd", "sh", "__m128h", "__m128d", "R"):
        forms("FP16", 128, f"cvt{a}_{b}", f"vcvt{a}2{b}", ta, [ta, tb], 1)
        rounding("FP16", f"cvt_round{a}_{b}", f"vcvt{a}2{b}", ta, [ta, tb], 1, letter, n=128)
    section("complex numbers: each two are one")
    complex_products()
    section("other kinds of numbers")
    for a, b, insn, name in (("ph", "epi32", "ph2dq", ""), ("ph", "epu32", "ph2udq", ""), ("ph", "epi64", "ph2qq", ""), ("ph", "epu64", "ph2uqq", ""), ("ph", "epi16", "ph2w", ""), ("ph", "epu16", "ph2uw", ""),
                             ("epi32", "ph", "dq2ph", ""), ("epu32", "ph", "udq2ph", ""), ("epi64", "ph", "qq2ph", ""), ("epu64", "ph", "uqq2ph", ""), ("epi16", "ph", "w2ph", ""), ("epu16", "ph", "uw2ph", ""),
                             ("ph", "pd", "ph2pd", ""), ("pd", "ph", "pd2ph", ""), ("ph", "ps", "ph2psx", "x"), ("ps", "ph", "ps2phx", "x")):
        wide = max(width(a), width(b))
        for cut in ("", "t") if a == "ph" and b.startswith("e") else ("",):
            for n in SIZES:
                to, of = vec(b, max(128, n * width(b) // wide)), vec(a, max(128, n * width(a) // wide))
                forms(by_size("FP16", n), n, f"cvt{cut}{name}{a}_{b}", f"vcvt{cut}{insn}", to, [of], n // wide)
                if n == 512:
                    letter = "r" if cut or b in ("ps", "pd") else "R"
                    rounding("FP16", f"cvt{cut}{name}_round{a}_{b}", f"vcvt{cut}{insn}", to, [of], n // wide, letter)
    section("comparisons, which give a mask")
    for n in SIZES:
        k, t = mask(n // 16), vec("ph", n)
        macro(f"{px(n)}_cmp_ph_mask", ["__a", "__b", "__n"], f'__NPKCEE_K2N({k}, "vcmpph %[n], ", ({t})(__a), ({t})(__b), (__n))')
        macro(f"{px(n)}_mask_cmp_ph_mask", ["__u", "__a", "__b", "__n"], f'__NPKCEE_K2NM({k}, "vcmpph %[n], ", ({k})(__u), ({t})(__a), ({t})(__b), (__n))')
        letter = {512: "z", 256: "y", 128: "x"}[n]
        macro(f"{px(n)}_fpclass_ph_mask", ["__a", "__n"], f'__NPKCEE_K1N({k}, "vfpclassph{letter} %[n], ", ({t})(__a), (__n))')
        macro(f"{px(n)}_mask_fpclass_ph_mask", ["__u", "__a", "__n"], f'__NPKCEE_K1NM({k}, "vfpclassph{letter} %[n], ", ({k})(__u), ({t})(__a), (__n))')
    macro("_mm512_cmp_round_ph_mask", ["__a", "__b", "__m", "__n"], '__NPKCEE_K2NN(__mmask32, "vcmpph %[i], %r[n]", (__m512h)(__a), (__m512h)(__b), (__m), (__n))')
    macro("_mm512_mask_cmp_round_ph_mask", ["__u", "__a", "__b", "__m", "__n"], '__NPKCEE_K2NNM(__mmask32, "vcmpph %[i], %r[n]", (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__m), (__n))')
    macro("_mm_fpclass_sh_mask", ["__a", "__n"], '__NPKCEE_K1N(__mmask8, "vfpclasssh %[n], ", (__m128h)(__a), (__n))')
    macro("_mm_mask_fpclass_sh_mask", ["__u", "__a", "__n"], '__NPKCEE_K1NM(__mmask8, "vfpclasssh %[n], ", (__mmask8)(__u), (__m128h)(__a), (__n))')
    section("all elements as one")
    list(reductions(("ph",), "FP16", SIZES) or ())


def complex_products():
    """The result can't go where one of the two factors is. For the scalar ones, what's above comes from the first. X3K keeps what's in the first or the
    third where the mask has a 0: it needs that and the mask twice, and so has them in variables."""
    raw('''#define __NPKCEE_X2(__t, __i, __a, __b, __n) (__extension__({ __t __r; __asm__(__i " %R3%2, %1, %0" : "=&v"(__r) : "v"(__a), "v"(__b), "i"(__n)); __r; }))
#define __NPKCEE_X2M(__t, __i, __w, __u, __a, __b, __n) (__extension__({ __t __r = __w; __asm__(__i " %R4%3, %2, %0%{%1%}" : "+&v"(__r) : "Yk"(__u), "v"(__a), "v"(__b), "i"(__n)); __r; }))
#define __NPKCEE_X2Z(__t, __i, __u, __a, __b, __n) (__extension__({ __t __r; __asm__(__i " %R4%3, %2, %0%{%1%}%{z%}" : "=&v"(__r) : "Yk"(__u), "v"(__a), "v"(__b), "i"(__n)); __r; }))
#define __NPKCEE_X3(__t, __i, __a, __b, __c, __n) (__extension__({ __t __r = __c; __asm__(__i " %R3%2, %1, %0" : "+&v"(__r) : "v"(__a), "v"(__b), "i"(__n)); __r; }))
#define __NPKCEE_X3M(__t, __i, __a, __u, __b, __c, __n) (__extension__({ __t __r = __c; __asm__(__i " %R4%3, %2, %0%{%1%}" : "+&v"(__r) : "Yk"(__u), "v"(__a), "v"(__b), "i"(__n)); __r; }))
#define __NPKCEE_X3Z(__t, __i, __u, __a, __b, __c, __n) (__extension__({ __t __r = __c; __asm__(__i " %R4%3, %2, %0%{%1%}%{z%}" : "+&v"(__r) : "Yk"(__u), "v"(__a), "v"(__b), "i"(__n)); __r; }))
#define __NPKCEE_X3K(__t, __i, __keep, __k, __a, __u, __b, __c, __w, __n) (__extension__({ __t __v1 = __a, __v2 = __b, __v3 = __c, __r = __v3, __s = __w; __k __m = __u; \\
    __asm__(__i " %R4%3, %2, %0%{%1%}" : "+&v"(__r) : "Yk"(__m), "v"(__v1), "v"(__v2), "i"(__n)); __asm__(__keep : "+v"(__s) : "Yk"(__m), "v"(__r)); __s; }))''')
    for kind, sizes in ("pch", SIZES), ("sch", (128,)):
        for n in sizes:
            s, t, k = by_size("FP16", n) if kind == "pch" else "FP16", vec("ph", n), mask(n // 32 if kind == "pch" else 1)
            keep = '"vmovaps %2, %0%{%1%}"' if kind == "pch" else '"vmovss %2, %0, %0%{%1%}"'
            for word in "", "c":
                for name in [f"f{word}mul"] + ([f"{word}mul"] if kind == "pch" or True else []):
                    i = f'"vf{word}mulc{"ph" if kind == "pch" else "sh"}"'
                    for more, const in ("", "4"), ("_round", "(__n)"):
                        if more and (n < 512 and kind == "pch"): continue
                        extra = ["__n"] if more else []
                        base = f"{name}{more}_{kind}"
                        macro(f"{px(n)}_{base}", ["__a", "__b"] + extra, f"__NPKCEE_X2({t}, {i}, ({t})(__a), ({t})(__b), {const})")
                        macro(f"{px(n)}_mask_{base}", ["__w", "__u", "__a", "__b"] + extra, f"__NPKCEE_X2M({t}, {i}, ({t})(__w), ({k})(__u), ({t})(__a), ({t})(__b), {const})")
                        macro(f"{px(n)}_maskz_{base}", ["__u", "__a", "__b"] + extra, f"__NPKCEE_X2Z({t}, {i}, ({k})(__u), ({t})(__a), ({t})(__b), {const})")
                i = f'"vf{word}maddc{"ph" if kind == "pch" else "sh"}"'
                for more, const in ("", "4"), ("_round", "(__n)"):
                    if more and (n < 512 and kind == "pch"): continue
                    extra = ["__n"] if more else []
                    base = f"f{word}madd{more}_{kind}"
                    a, b, c, u = f"({t})(__a)", f"({t})(__b)", f"({t})(__c)", f"({k})(__u)"
                    macro(f"{px(n)}_{base}", ["__a", "__b", "__c"] + extra, f"__NPKCEE_X3({t}, {i}, {a}, {b}, {c}, {const})")
                    macro(f"{px(n)}_mask_{base}", ["__a", "__u", "__b", "__c"] + extra, f"__NPKCEE_X3K({t}, {i}, {keep}, {k}, {a}, {u}, {b}, {c}, __v1, {const})")
                    third = f"__NPKCEE_X3M({t}, {i}, {a}, {u}, {b}, {c}, {const})"
                    macro(f"{px(n)}_mask3_{base}", ["__a", "__b", "__c", "__u"] + extra, third if kind == "pch" else f"__NPKCEE_X3K({t}, {i}, {keep}, {k}, {a}, {u}, {b}, {c}, __v3, {const})")
                    macro(f"{px(n)}_maskz_{base}", ["__u", "__a", "__b", "__c"] + extra, f"__NPKCEE_X3Z({t}, {i}, {u}, {a}, {b}, {c}, {const})")


def squeezes(sets, kind, insn):
    """The elements that a mask picks side by side, and back again."""
    out = insn.replace("compress", "expand")
    for n in SIZES:
        s, k, t = by_size(sets, n), mask(n // width(kind)), vec(kind, n)
        forms(s, n, f"compress_{kind}", insn, t, [t], n // width(kind), which="mz")
        forms(s, n, f"expand_{kind}", out, t, [t], n // width(kind), which="mz")
        fn(s, "void", f"{px(n)}_mask_compressstoreu_{kind}", ["void *__p", f"{k} __u", f"{t} __a"], f'__NPKCEE_SM({t}_u, "{insn} ")')
        fn(s, t, f"{px(n)}_mask_expandloadu_{kind}", [f"{t} __w", f"{k} __u", "const void *__p"], f'__NPKCEE_LM({t}_u, "{out} ")')
        fn(s, t, f"{px(n)}_maskz_expandloadu_{kind}", [f"{k} __u", "const void *__p"], f'__NPKCEE_LZ({t}, "{out} ", {t}_u)')


def write_avx10():
    begin("avx10intrin.h", "AVX10.2, and MOVRS and SM4 with 64 bytes: no processor has them yet.", [("TEN", "avx10.2"), ("MOVRS", "movrs,avx512bw"), ("SM4", "sm4,avx512f")])
    T, half = "TEN", lambda n: max(128, n // 2)
    section("work with __bf16")
    for n in SIZES:
        t, lanes = vec("bh", n), n // 16
        for op in "add", "sub", "mul", "div", "max", "min", "scalef": forms(T, n, f"{op}_pbh", f"v{op}bf16", t, [t, t], lanes)
        for op in "rsqrt", "sqrt", "rcp", "getexp": forms(T, n, f"{op}_pbh", f"v{op}bf16", t, [t], lanes)
        for op, insn in ("roundscale", "vrndscale"), ("reduce", "vreduce"): forms(T, n, f"{op}_pbh", f"{insn}bf16 %[n], ", t, [t], lanes, const=("__n",))
        for op in "fmadd", "fmsub", "fnmadd", "fnmsub": forms(T, n, f"{op}_pbh", f"v{op}213bf16", t, [t] * 3, lanes, dest=True, m3=f"v{op}231bf16")
        k, both = mask(lanes), "((__s) << 2 | (__m))"
        macro(f"{px(n)}_getmant_pbh", ["__a", "__m", "__s"], f'__NPKCEE_1N({t}, "vgetmantbf16 %[n], ", ({t})(__a), {both})')
        macro(f"{px(n)}_mask_getmant_pbh", ["__w", "__u", "__a", "__m", "__s"], f'__NPKCEE_1NM({t}, "vgetmantbf16 %[n], ", ({t})(__w), ({k})(__u), ({t})(__a), {both})')
        macro(f"{px(n)}_maskz_getmant_pbh", ["__u", "__a", "__m", "__s"], f'__NPKCEE_1NZ({t}, "vgetmantbf16 %[n], ", ({k})(__u), ({t})(__a), {both})')
        letter = {512: "z", 256: "y", 128: "x"}[n]
        macro(f"{px(n)}_fpclass_pbh_mask", ["__a", "__n"], f'__NPKCEE_K1N({k}, "vfpclassbf16{letter} %[n], ", ({t})(__a), (__n))')
        macro(f"{px(n)}_mask_fpclass_pbh_mask", ["__u", "__a", "__n"], f'__NPKCEE_K1NM({k}, "vfpclassbf16{letter} %[n], ", ({k})(__u), ({t})(__a), (__n))')
        macro(f"{px(n)}_cmp_pbh_mask", ["__a", "__b", "__n"], f'__NPKCEE_K2N({k}, "vcmpbf16 %[n], ", ({t})(__a), ({t})(__b), (__n))')
        macro(f"{px(n)}_mask_cmp_pbh_mask", ["__u", "__a", "__b", "__n"], f'__NPKCEE_K2NM({k}, "vcmpbf16 %[n], ", ({k})(__u), ({t})(__a), ({t})(__b), (__n))')
    # The flags say which one is above the other, or that there's no telling.
    for word, first, second, flag in ("gt", "__a", "__b", "a"), ("ge", "__a", "__b", "ae"), ("lt", "__b", "__a", "a"), ("le", "__b", "__a", "ae"):
        fn(T, "int", f"_mm_comi{word}_sbh", ["__m128bh __a", "__m128bh __b"], f'char __r; __asm__("vcomisbf16 %2, %1" : "=@cc{flag}"(__r) : "v"({first}), "v"({second})); return __r;')
    fn(T, "int", "_mm_comieq_sbh", ["__m128bh __a", "__m128bh __b"], 'char __r, __p; __asm__("vcomisbf16 %3, %2" : "=@cce"(__r), "=@ccnp"(__p) : "v"(__a), "v"(__b)); return __r & __p;')
    fn(T, "int", "_mm_comineq_sbh", ["__m128bh __a", "__m128bh __b"], 'char __r, __p; __asm__("vcomisbf16 %3, %2" : "=@ccne"(__r), "=@ccp"(__p) : "v"(__a), "v"(__b)); return __r | __p;')
    section("other formats: bf8 and hf8 are two of 8 bits")
    for n in SIZES:
        small, whole_, ph, ps, lanes = vec("i", half(n)), vec("i", n), vec("ph", n), vec("ps", n), n // 16
        forms(T, n, "cvtx2ps_ph", "vcvt2ps2phx", ph, [ps, ps], lanes)
        if n == 512: forms(T, n, "cvtx_round2ps_ph", "vcvt2ps2phx %R[n]", ph, [ps, ps], lanes, const=("__n",))
        for to in "bf8", "hf8":
            for s, s_ in ("", ""), ("s", "s_"):
                forms(T, n, f"cvt{s_}biasph_{to}", f"vcvtbiasph2{to}{s}", small, [whole_, ph], lanes)
                forms(T, n, f"cvt{s_}2ph_{to}", f"vcvt2ph2{to}{s}", whole_, [ph, ph], n // 8)
                forms(T, n, f"cvt{s_}ph_{to}", f"vcvtph2{to}{s}", small, [ph], lanes)
        forms(T, n, "cvthf8_ph", "vcvthf82ph", ph, [small], lanes)
        # the upper half of an _Float16 with the same exponent
        fn(T, ph, f"{px(n)}_cvtbf8_ph", [f"{small} __a"], f"return ({ph}){px(n)}_slli_epi16({px(n)}_cvtepi8_epi16(__a), 8);")
        fn(T, ph, f"{px(n)}_mask_cvtbf8_ph", [f"{ph} __w", f"{mask(lanes)} __u", f"{small} __a"], f"return __builtin_npkcee_pick(__u, {px(n)}_cvtbf8_ph(__a), __w);")
        fn(T, ph, f"{px(n)}_maskz_cvtbf8_ph", [f"{mask(lanes)} __u", f"{small} __a"], f"return __builtin_npkcee_pick(__u, {px(n)}_cvtbf8_ph(__a), ({ph}){{ 0 }});")
    section("sums of products")
    for n in SIZES:
        i, which = vec("i", n), "pmz" if n == 512 else "mz"
        for signs in "bssd", "bssds", "bsud", "bsuds", "buud", "buuds", "wsud", "wsuds", "wusd", "wusds", "wuud", "wuuds":
            forms(T, n, f"dp{signs}_epi32", f"vpdp{signs}", i, [i] * 3, n // 32, dest=True, which=which)
        forms(T, n, "dpph_ps", "vdpphps", vec("ps", n), [vec("ps", n), vec("ph", n), vec("ph", n)], n // 32, dest=True)
        forms(T, n, "mpsadbw_epu8", "vmpsadbw %[n], ", i, [i, i], n // 16, const=("__n",), which=which)
    section("the smaller and the larger one, in all the ways that IEEE 754 has for it")
    for kind, insn in ("pbh", "bf16"), ("ph", "ph"), ("ps", "ps"), ("pd", "pd"):
        for n in SIZES:
            t = vec("bh" if kind == "pbh" else kind, n)
            forms(T, n, f"minmax_{kind}", f"vminmax{insn} %[n], ", t, [t, t], n // (16 if kind == "pbh" else width(kind)), const=("__n",))
            if n == 512 and kind != "pbh": forms(T, n, f"minmax_round_{kind}", f"vminmax{insn} %[i], %r[n]", t, [t, t], n // width(kind), const=("__m", "__n"))
    for kind in "sh", "ss", "sd": scalar(T, "minmax", f"vminmax{kind}", kind, const=("__n",))
    section("whole numbers, where what doesn't fit is the largest or the smallest there is")
    for n in SIZES:
        i = vec("i", n)
        for kind, name in ("bh", "bf16"), ("ph", "ph"), ("ps", "ps"):
            for cut, letter in ("", "R"), ("t", "r"):
                for to, end in ("epi8", "ibs"), ("epu8", "iubs"):
                    insn, lanes = f"vcvt{cut}{name}2{end}", n // width(kind)
                    forms(T, n, f"ipcvt{cut}s_{name}_{to}", insn, i, [vec(kind, n)], lanes)
                    if n == 512 and kind != "bh": forms(T, n, f"ipcvt{cut}s_round{name}_{to}", f"{insn} %{letter}[n]", i, [vec(kind, n)], lanes, const=("__n",))
        for kind in "pd", "ps":
            for to, end in ("epi32", "dqs"), ("epu32", "udqs"), ("epi64", "qqs"), ("epu64", "uqqs"):
                wide = max(width(kind), width(to))
                takes, gives, lanes = vec(kind, max(128, n * width(kind) // wide)), vec("i", max(128, n * width(to) // wide)), n // wide
                forms(T, n, f"cvtts_{kind}_{to}", f"vcvtt{kind}2{end}", gives, [takes], lanes)
                if n == 512: forms(T, n, f"cvtts_round{kind}_{to}", f"vcvtt{kind}2{end} %r[n]", gives, [takes], lanes, const=("__n",))
    for kind in "sd", "ss":
        t = vec(kind, 128)
        for to, end, gives in ("epi32", "sis", "int"), ("epu32", "usis", "unsigned"), ("epi64", "sis", "long long"), ("epu64", "usis", "unsigned long long"):
            fn(T, gives, f"_mm_cvtts_{kind}_{to}", [f"{t} __a"], f'{gives} __r; __asm__("vcvtt{kind}2{end} %1, %0" : "=r"(__r) : "v"(__a)); return __r;')
            macro(f"_mm_cvtts_round{kind}_{to}", ["__a", "__n"], f'(__extension__({{ {gives} __r; __asm__("vcvtt{kind}2{end} %r[n]%1, %0" : "=r"(__r) : "v"(({t})(__a)), [n] "i"(__n)); __r; }}))')
    section("one element, with zeros above it")
    fn(T, "__m128i", "_mm_move_epi32", ["__m128i __a"], "return (__m128i)(__v4si){ ((__v4si)__a)[0], 0, 0, 0 };")
    fn(T, "__m128i", "_mm_move_epi16", ["__m128i __a"], "return (__m128i)(__v8hi){ ((__v8hi)__a)[0], 0, 0, 0, 0, 0, 0, 0 };")
    section("MOVRS: from memory that others read too, and SM4")
    for n in SIZES:
        s, i = by_size("MOVRS", n), vec("i", n)
        for kind, letter in ("epi8", "b"), ("epi16", "w"), ("epi32", "d"), ("epi64", "q"):
            k = mask(n // width(kind))
            fn(s, i, f"{px(n)}_loadrs_{kind}", ["const void *__p"], f'{i} __r; __asm__("vmovrs{letter} %1, %0" : "=v"(__r) : "m"(*(const {i}_u *)__p)); return __r;')
            fn(s, i, f"{px(n)}_mask_loadrs_{kind}", [f"{i} __w", f"{k} __u", "const void *__p"], f'__NPKCEE_LM({i}_u, "vmovrs{letter} ")')
            fn(s, i, f"{px(n)}_maskz_loadrs_{kind}", [f"{k} __u", "const void *__p"], f'__NPKCEE_LZ({i}, "vmovrs{letter} ", {i}_u)')
    for name in "sm4key4", "sm4rnds4": forms("SM4", 512, f"{name}_epi32", f"v{name}", "__m512i", ["__m512i"] * 2, 16, which="p")


def main():
    write_f()
    write_bw()
    write_dq()
    write_cd()
    write_more()
    write_fp16()
    write_avx10()
    bad = 0
    for name, lines in files.items():
        text = only64.guarded("\n".join(lines) + "\n\n#endif\n")
        if "--check" in sys.argv:
            if open(HERE + name).read() != text: print(f"{name} isn't what this script writes"); bad = 1
        else: open(HERE + name, "w").write(text)
    if "--names" in sys.argv: print("\n".join(made))
    else: print(f"{len(files)} headers with {len(made)} functions")
    return bad


if __name__ == "__main__":
    sys.exit(main())
