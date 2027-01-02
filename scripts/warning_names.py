#!/usr/bin/env python3
"""Writes src/driver/warning_names.npk: the warnings that GCC 15 and Clang 20 have, by the names that they answer with when they're asked."""
import os, re, subprocess, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
gcc = subprocess.run(["gcc", "--help=warnings", "-Q"], capture_output=True, text=True, check=True).stdout
clang = subprocess.run(["diagtool-20", "list-warnings"], capture_output=True, text=True, check=True).stdout + subprocess.run(["diagtool-20", "tree"], capture_output=True, text=True, check=True).stdout
names = {m[1].rstrip("-") for m in re.finditer(r"^\s+-W([\w+-]+)", gcc, re.M)} | set(re.findall(r"-W([#\w+-]+)", clang))
# Those of Fortran, and what's no name of a warning. A few that GCC doesn't list.
names = sorted((n for n in names if not n.startswith("no-")), key=str) + ["everything", "error", "system-headers", "traditional-conversion", "traditional", "synth", "normalized", "larger-than"]
names = sorted(set(names))
# GCC says of these that they're for C++, Objective-C, D or Fortran.
with tempfile.TemporaryDirectory() as folder:
    open(folder + "/x.c", "w").close()
    def asked(names):
        return subprocess.run(["gcc", *("-W" + n for n in names), "-c", "x.c"], cwd=folder, capture_output=True, text=True, env={**os.environ, "LC_ALL": "C"}).stderr
    nobodys = set(re.findall(r"unrecognized command-line option '-W([#\w+-]+)'", asked(names)))
    said = asked(n for n in names if n not in nobodys)
others = sorted(set(re.findall(r"option '-W([\w+-]+)=?[^']*' is valid for .* but not for C\b", said)) & set(names))


def in_rows(names):
    rows, row = [], " "
    for n in names:
        if len(row) + len(n) > 158:
            rows.append(row)
            row = " "
        row += n + " "
    return rows + [row]


rows, other_rows = in_rows(names), in_rows(others)


with open(ROOT + "/src/driver/warning_names.npk", "w") as f:
    f.write(f"""// Written by scripts/warning_names.py: the names of the warnings that GCC 15 and Clang 20 have. npkcee takes them all, whether it has such a warning or not. Any other
// is a slip, or a question of a configure script's.

mod:warning_names;

fixed string[{len(rows)}]:NAMES = [
""" + ",\n".join(f'    "{r}"' for r in rows) + f""" ];

// And those that are for another language than C.
fixed string[{len(other_rows)}]:OF_OTHERS = [
""" + ",\n".join(f'    "{r}"' for r in other_rows) + f""" ];

// Is `name` one of those in `list`? What comes after a `=` is no part of that.
func:is_called = bool(string:list, string:name) never fails {{
    int64:n = 0i64;
    while (n < name.len && name.ptr[n] != 61u8) decreases name.len - n {{ n += 1i64; }}
    if (n == 0i64) {{ pass false; }}
    int64:from = 1i64;
    for (int64:k in 1i64...list.len) {{
        if (list.ptr[k] != 32u8) {{ continue; }}
        if (k - from == n) {{
            bool:same = true;
            for (int64:j in 0i64...n) {{ if (list.ptr[from + j] != name.ptr[j]) {{ same = false; break; }} }}
            if (same) {{ pass true; }}
        }}
        from = k + 1i64;
    }}
    pass false;
}};

// Does somebody have a warning called `name`?
pub func:is_warning = bool(string:name) never fails {{
    for (int64:i in 0i64...{len(rows)}i64) {{ if (raw is_called(NAMES[i], name)) {{ pass true; }} }}
    pass false;
}};

// Is it only for C++ or some other language?
pub func:is_of_others = bool(string:name) never fails {{
    for (int64:i in 0i64...{len(other_rows)}i64) {{ if (raw is_called(OF_OTHERS[i], name)) {{ pass true; }} }}
    pass false;
}};
""")
print(len(names), "names,", len(others), "of them for other languages")
