#!/usr/bin/env python3
"""Writes src/contracts/attribute_table.npk: where an attribute has nothing to say, by what GCC answers to each one on each sort of thing."""
import os, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GCC = sys.argv[1] if len(sys.argv) > 1 else "gcc"

# Those that take nothing in brackets
BARE = """packed noreturn unused used weak common nocommon always_inline noinline gnu_inline transparent_union may_alias warn_unused_result artificial hot cold
    pure const leaf nothrow returns_nonnull no_instrument_function stack_protect no_stack_protector nonstring no_profile_instrument_function musttail naked
    ms_abi sysv_abi ms_struct gcc_struct interrupt no_caller_saved_registers flatten noclone noipa no_icf no_reorder uninitialized externally_visible designated_init
    retain returns_twice no_split_stack unsequenced reproducible flag_enum nocf_check force_align_arg_pointer noplt no_sanitize_address no_sanitize_thread
    no_sanitize_undefined no_address_safety_analysis no_sanitize_coverage tainted_args nodirect_extern_access cf_check indirect_return expected_throw maybe_unused
    noinit persistent no_callee_saved_registers volatile transaction_callable transaction_safe transaction_pure transaction_unsafe transaction_may_cancel_outer""".split()
WITH = {"aligned": "8", "section": '"x"', "visibility": '"hidden"', "constructor": "", "destructor": "", "cleanup": "clean", "tls_model": '"local-exec"',
    "format": "printf, 1, 2", "format_arg": "1", "nonnull": "", "sentinel": "", "optimize": '"O2"', "assume_aligned": "16", "alloc_size": "1", "alloc_align": "1",
    "access": "read_only, 1", "counted_by": "n", "patchable_function_entry": "1", "no_sanitize": '"address"', "zero_call_used_regs": '"used"', "error": '"x"',
    "warning": '"x"', "target": '"avx"', "symver": '"a@b"', "warn_if_not_aligned": "8", "null_terminated_string_arg": "1", "target_clones": '"avx", "default"',
    "simd": "", "malloc": "", "function_return": '"keep"', "indirect_branch": '"keep"', "nonnull_if_nonzero": "1, 2", "strict_flex_array": "1", "fd_arg": "2", "fd_arg_read": "2", "fd_arg_write": "2",
    "scalar_storage_order": '"big-endian"', "regparm": "2", "alias": '"clean"', "ifunc": '"clean"', "weakref": '"clean"'}
START = "void clean(int *p) { }\n"
# In the order of their bits: see `Sort` in src/parse/attributes.npk
SORTS = ["@ void f(char *p, int n);", "@ void f(char *p, int n) { }", "@ int v;", "void f(void) { @ int v; v = 0; }", "void f(void) { @ static int v; v = 0; }",
    "void f(@ int p);", "struct s { int n; @ int m; };", "typedef int t @;", "typedef void t(char *, int) @;", "struct @ s { int a; };", "union @ s { int a; };",
    "enum @ e { X };", "enum e { X @ };", "void (*v)(char *p, int n) @;", "struct s { void (*m)(char *p, int n) @; };", "typedef void (*t)(char *p, int n) @;",
    "void f(void (*p)(char *p, int n) @);", "void f(void) { void (*v)(char *p, int n) @ = 0; v = 0; }", "void f(void) { goto l; l: @; }"]
# What GCC says here is about the type in the example, or about something besides, so npkcee has a look for itself.
OWN = {name: {0, 1} for name in "gnu_inline warn_unused_result artificial pure const malloc returns_nonnull interrupt no_caller_saved_registers format format_arg alloc_size alloc_align assume_aligned sentinel".split()}
OWN |= {"maybe_unused": set(range(19)), "cleanup": {17}, "nonstring": {2, 3, 4, 5, 6, 7, 13, 17}, "transparent_union": {7, 9, 10}, "designated_init": {7}, "flag_enum": {7}, "counted_by": {6, 14}, "tls_model": {2, 3, 4, 13, 17}, "visibility": {4}, "packed": {7},
    "interrupt": {0, 1, 8, 13, 14, 15, 16, 17}, "format": {0, 1, 8, 13, 14, 15, 16, 17}, "format_arg": {0, 1, 8, 13, 14, 15, 16, 17}, "returns_nonnull": {0, 1, 8, 13, 14, 15, 16, 17},
    "warn_unused_result": {0, 1, 8, 13, 14, 15, 16, 17}, "common": {0, 1}, "nocommon": {0, 1}, "strict_flex_array": {6, 14},
    "scalar_storage_order": {0, 1, 2, 3, 4, 6, 7, 8, 9, 10, 13, 14, 15, 17}}
OWN |= {name: {0, 1, 2, 3, 4, 13, 17} for name in ("alias", "ifunc", "weakref")}
OWN |= {name: {0, 1, 8, 13, 14, 15, 16, 17} for name in ("alloc_size", "alloc_align", "assume_aligned", "sentinel")}

def says(name, args, sort):
    with tempfile.NamedTemporaryFile("w", suffix=".c") as f:
        f.write(START + '#line 1 "x.c"\n' + SORTS[sort].replace("@", f"__attribute__(({name}{args}))", 1) + "\n")
        f.flush()
        r = subprocess.run([GCC, "-std=gnu17", "-S", "-o", "/dev/null", f.name], capture_output=True, text=True, errors="replace")
    if r.returncode: return "error"
    return "warning" if re.search(r"^x\.c:1:.*warning: .*\[-Wattributes\]", r.stderr, re.M) else ""

jobs = [(name, "", i) for name in BARE for i in range(len(SORTS))] + [(name, f"({args})" if args else "", i) for name, args in WITH.items() for i in range(len(SORTS))]
with ThreadPoolExecutor(os.cpu_count()) as pool: found = dict(zip(((n, i) for n, _, i in jobs), pool.map(lambda job: says(*job), jobs)))
rows = []
for name in sorted([*BARE, *WITH]):
    masks = [sum(1 << i for i in range(len(SORTS)) if found[name, i] == what and i not in OWN.get(name, ())) for what in ("warning", "error")]
    rows.append((name, *masks, name in BARE))
# GCC 15 doesn't know these, which are for the same things as `ms_abi`.
rows += [(name, *next(r for r in rows if r[0] == "ms_abi")[1:]) for name in ("preserve_all", "preserve_most", "preserve_none")]
# These have rules of their own, that need no trying.
rows.append(("nodiscard", (1 << len(SORTS)) - 1 & ~(1 | 2 | 1 << 9 | 1 << 10 | 1 << 11), 0, False))
rows.append(("fallthrough", (1 << len(SORTS)) - 1, 0, True))
rows.append(("assume", (1 << len(SORTS)) - 1, 0, False))

def array(name, kind, values, wide=12):
    lines = [", ".join(values[i:i + wide]) for i in range(0, len(values), wide)]
    return f"pub fixed {kind}[{len(values)}]:{name} = [\n    " + ",\n    ".join(lines) + " ];\n"

with open(ROOT + "/src/contracts/attribute_table.npk", "w") as f:
    f.write("// Written by scripts/attribute_table.py. A bit of a number is for a sort of thing: see `Sort` in attributes.npk.\n\nmod:attribute_table;\n\n"
        f"pub fixed int64:ATTRIBUTES = {len(rows)}i64;\n" + array("CALLED", "string", [f'"{r[0]}"' for r in rows], 8)
        + "// Things that have no use for the attribute\n" + array("USELESS", "int64", [f"{r[1]}i64" for r in rows])
        + "// Things that can't have it\n" + array("WRONG", "int64", [f"{r[2]}i64" for r in rows])
        + "// Those that take nothing in brackets\n" + array("BARE", "bool", ["true" if r[3] else "false" for r in rows]))
