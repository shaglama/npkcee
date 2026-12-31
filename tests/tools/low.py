"""What the tests need for -m32: `words()` is what npkcee, GCC and Clang have to be told, and `missing()` says why there's nothing to test with, or "".

The C library for 32 bits comes with gcc-multilib and libc6-dev-i386. Where it's somewhere else, as in a folder that these two were unpacked in, the
environment variable NPKCEE_ROOT32 is the path of that folder.
"""
import os, subprocess, tempfile

if os.environ.get("NPKCEE_ROOT32"): os.environ["LD_LIBRARY_PATH"] = os.environ["NPKCEE_ROOT32"] + "/usr/lib32"        # for libatomic; a program for 64 bits takes nothing from there


def words():
    root = os.environ.get("NPKCEE_ROOT32", "")
    if not root: return ["-m32"]
    gcc, lib = root + "/usr/lib/gcc/x86_64-linux-gnu/15/32", root + "/usr/lib32"
    return ["-m32", "-isystem", root + "/usr/include", "-isystem", "/usr/include/x86_64-linux-gnu", "-B" + gcc, "-B" + lib, "-L" + gcc, "-L" + lib]


def missing():
    with tempfile.TemporaryDirectory(prefix="npkcee-low-") as folder:
        with open(folder + "/a.c", "w") as f: f.write("#include <stdio.h>\nint main(void) { puts(\"here\"); }\n")
        for who in ("gcc", "clang-20"):
            r = subprocess.run([who, *words(), "a.c", "-o", "a"], cwd=folder, capture_output=True, text=True)
            if r.returncode: return f"{who} can't make a program with -m32 on this machine: gcc-multilib and libc6-dev-i386 have what's needed"
        try: r = subprocess.run([folder + "/a"], capture_output=True, text=True)
        except OSError: return "programs for 32 bits don't run on this machine"
        return "" if r.stdout == "here\n" else "programs for 32 bits don't run on this machine"
