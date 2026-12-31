#!/usr/bin/env python3
"""Writes src/driver/warning_names.npk: the warnings that GCC 15 and Clang 20 have, by the names that they answer with when they're asked."""
import os, re, subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
gcc = subprocess.run(["gcc", "--help=warnings", "-Q"], capture_output=True, text=True, check=True).stdout
clang = subprocess.run(["diagtool-20", "list-warnings"], capture_output=True, text=True, check=True).stdout + subprocess.run(["diagtool-20", "tree"], capture_output=True, text=True, check=True).stdout
names = {m[1].rstrip("-") for m in re.finditer(r"^\s+-W([\w+-]+)", gcc, re.M)} | set(re.findall(r"-W([#\w+-]+)", clang))
# Those of Fortran, and what's no name of a warning. A few that GCC doesn't list.
names = sorted((n for n in names if not n.startswith("no-")), key=str) + ["everything", "error", "system-headers", "traditional-conversion", "traditional", "synth", "normalized", "larger-than"]
names = sorted(set(names))
rows, row = [], " "
for n in names:
    if len(row) + len(n) > 158:
        rows.append(row)
        row = " "
    row += n + " "
rows.append(row)
with open(ROOT + "/src/driver/warning_names.npk", "w") as f:
    f.write(f"""// Written by scripts/warning_names.py: the names of the warnings that GCC 15 and Clang 20 have. npkcee takes them all, whether it has such a warning or not. Any other
// is a slip, or a question of a configure script's.

mod:warning_names;

fixed string[{len(rows)}]:NAMES = [
""" + ",\n".join(f'    "{r}"' for r in rows) + f""" ];

// Does somebody have a warning called `name`? What comes after a `=` is no part of that.
pub func:is_warning = bool(string:name) never fails {{
    int64:n = 0i64;
    while (n < name.len && name.ptr[n] != 61u8) decreases name.len - n {{ n += 1i64; }}
    if (n == 0i64) {{ pass false; }}
    for (int64:i in 0i64...{len(rows)}i64) {{
        int64:from = 1i64;
        for (int64:k in 1i64...NAMES[i].len) {{
            if (NAMES[i].ptr[k] != 32u8) {{ continue; }}
            if (k - from == n) {{
                bool:same = true;
                for (int64:j in 0i64...n) {{ if (NAMES[i].ptr[from + j] != name.ptr[j]) {{ same = false; break; }} }}
                if (same) {{ pass true; }}
            }}
            from = k + 1i64;
        }}
    }}
    pass false;
}};
""")
print(len(names), "names")
