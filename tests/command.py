#!/usr/bin/env python3
"""The `npkcee` command: which files it makes, what it says to make, and what it links.

The rules for make are compared with Clang's; the rest is what gcc and clang do.
"""
import concurrent.futures, datetime, glob, itertools, time, os, re, shlex, shutil, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NPKCEE = ROOT + "/build/npkcee"
WITH_GNUS = NPKCEE + " --as-path=as"              # and GNU's assembler
bad = []
count = 0
FILES = {
    "a.c": '#include <stdio.h>\n#include "b h.h"\n#include "sub/c.h"\n#include "sub/c.h"\nint other(void);\nint main(void) { return printf("%d\\n", X + other()) < 0; }\n',
    "b h.h": '#include "sub/c.h"\n#define X 1\n', "sub/c.h": "#pragma once\n", "o.c": "int other(void) { return 41; }\n",
    "lib.c": "int other(void) { return 6; }\n", "wrong.c": "int f(void) { return x; }\n",
    "start.S": "#define FORTY 41\n# this isn't a directive\n.globl other\nother: mov $FORTY, %eax\n ret\n.section .note.GNU-stack\n",
    "old.i": "int other(void) { return 3; }\n",
    "threads.c": "#include <pthread.h>\n#include <math.h>\n#include <stdio.h>\nstatic void *f(void *p) { *(double *)p = sqrt(*(double *)p); return p; }\n"
                 "int main(void) { pthread_t t; double d = 16; pthread_create(&t, 0, f, &d); pthread_join(t, 0); printf(\"%g\\n\", d); return 0; }\n"}


def run(folder, *words):
    try:
        r = subprocess.run(words, cwd=folder, stdin=subprocess.DEVNULL, capture_output=True, text=True, timeout=60)
    except FileNotFoundError as e:          # a program that wasn't made, or one that asks for a loader that isn't there
        return 127, "", str(e)
    return r.returncode, r.stdout, r.stderr


def fresh():
    folder = tempfile.mkdtemp(prefix="npkcee-command-")
    os.mkdir(folder + "/sub")
    for name, text in FILES.items():
        with open(folder + "/" + name, "w") as f:
            f.write(text)
    return folder


def files_in(folder):
    return sorted(os.path.relpath(os.path.join(d, f), folder) for d, _, fs in os.walk(folder) for f in fs if os.path.relpath(os.path.join(d, f), folder) not in FILES)


def put(name, text):
    os.makedirs(os.path.dirname(folder + "/" + name), exist_ok=True)
    with open(folder + "/" + name, "w") as f:
        f.write(text)


def check(what, fine, more=""):
    global count
    count += 1
    if not fine:
        bad.append(f"{what}: {more}")


def rules(text):
    """The rules in it, as make sees them; of the system's headers only that there are some."""
    found = {}
    for line in text.replace("\\\n", " ").split("\n"):
        if ":" in line:
            target, rest = line.split(":", 1)
            words = [w for w in re.split(r"(?<!\\)\s+", rest) if w]
            own = [w for w in words if not w.startswith("/")]
            if not target.startswith("/"):
                found[target.strip()] = (own, len(own) != len(words))
    return found


# What it's made from: the same files with the same rules in them.
for options in ("-M", "-MM", "-MM -MP", "-M -MF x.d", "-MD -c", "-MMD -c", "-MMD -MP -c -o sub/a.o", "-MMD -MF z.d -MT foo -MQ a$b -c", "-MM -MT all", "-MMD -c -MT x.o -MT y.o", "-MD -S", "-MM -o list",
                "-MM -c", "-M -S", "-MM -MP -c -o list", "-M -MF x.d -c", "-MM -MF x.d -o list"):
    told = []
    for compiler in (NPKCEE, "clang-20"):
        folder = fresh()
        code, out, err = run(folder, compiler, *options.split(), "a.c")
        told.append((code, rules(out), {f: rules(open(folder + "/" + f).read()) if f.endswith(".d") or f == "list" else "" for f in files_in(folder)}))
        shutil.rmtree(folder)
    check(options, told[0] == told[1], f"\n  npkcee  {told[0]}\n  Clang   {told[1]}")

# Of several that ask for a rule, -MM says which headers are in it, or else -M, then -MMD, then -MD, whatever their order.
# What -Wp, hands on counts more than those with GCC, and the same as those with Clang.
for words in itertools.permutations(("-M", "-MM", "-MD", "-MMD", "-Wp,-MD,w.d", "-Wp,-MMD,w.d"), 2):
    told = []
    for compiler in (NPKCEE, "gcc", "clang-20")[:2 if "-Wp" in "".join(words) else 3]:
        folder = fresh()
        code, out, err = run(folder, compiler, *words, "-c", "a.c")
        told.append((code, rules(out + "".join(open(folder + "/" + f).read() for f in files_in(folder) if f.endswith(".d"))).get("a.o")))
        shutil.rmtree(folder)
    check("the headers for " + " ".join(words), told[0][1] and all(t == told[0] for t in told), str(told))

# -M or -MM together with -MD or -MMD: the rule goes where those put it, or where -MF says. Nothing is printed, and the file
# after -o has nothing in it, unless the rule goes there too: as with GCC.
for options in ("-MM -MMD -c a.c", "-MD -M -S a.c", "-MM -MD -c a.c o.c", "-MM -MD -o out a.c", "-MMD -MM -c -o sub/out.o a.c", "-MM -MMD -c -o same.d a.c", "-MM -MMD -MF x.d -c a.c", "-M -MD -MF x.d -o out a.c",
                "-MM -MMD -MF same -o same a.c", "-MM -MMD -MF - -o out a.c", "-MM -Wp,-MMD,w.d -o out a.c", "-MM -MMD -MT all -MP -c a.c", "-MM -MMD -o out -include nothing.h a.c", "-MM -MMD -o nowhere/out a.c"):
    told = []
    for compiler in (NPKCEE, "gcc"):
        folder = fresh()
        code, out, err = run(folder, compiler, *options.split())
        told.append((code, out == "", rules(out), {f: (text == "", rules(text)) for f in files_in(folder) for text in [open(folder + "/" + f).read()]}))
        shutil.rmtree(folder)
    check(options, told[0] == told[1], f"\n  npkcee  {told[0]}\n  GCC     {told[1]}")
# Without -c GCC calls it a-a.d. For npkcee and Clang it's a.d, as with -MMD alone.
folder = fresh()
code, out, err = run(folder, NPKCEE, "-MM", "-MMD", "a.c")
check("-MM -MMD a.c", (code, out, files_in(folder)) == (0, "", ["a.d"]), f"{code} {out!r} {files_in(folder)}")
for options in "-MM -MMD -o nowhere/x", "-MM -MMD -MF nowhere/x -o out", "-MMD -MF nowhere/x -c", "-MM -o nowhere/x", "-E -o nowhere/x":
    code, out, err = run(folder, NPKCEE, *options.split(), "a.c")
    check(options + " says what can't be written", code == 1 and err.endswith(' can\'t go in "nowhere/x": No such file or directory\n'), f"{code} {err!r}")
shutil.rmtree(folder)

# After the last message that's shown nothing more is read, and so the end of that line never comes.
folder = fresh()
for text in '#include "b h.h" and more\n', '#if __has_c_attribute(gnu::"abc)\n#endif\n':
    with open(folder + "/last.c", "w") as f:
        f.write(text)
    check("the last error, in " + text.split("\n")[0], run(folder, NPKCEE, "-Werror", "-fmax-errors=1", "-c", "last.c")[0] == 1)
shutil.rmtree(folder)

# A file with a mistake in it has its rule all the same, and the headers after the mistake are in it too: as with GCC.
# npkcee stops at the 20th error, and at a header that's in itself. The rule goes on.
WRONG = {"#error": "#error no", "grammar": "int f( { ; ] }", "a name": "int f(void) { return nothing; }", "a condition": "#if 1 +\n#endif", "a call without an end": "#define F(x) x\n#if F(1\n#endif", "no #endif": "#if 1",
         "30 times #error": "#error no\n" * 30, "30 names": "int f(void) { return nothing; }\n" * 30, "itself": '#include "itself.h"'}


def left(compiler, options, text, before=()):
    """How it ended, the rule that's printed, and what's in each file that's there: rules, or the text."""
    folder = fresh()
    for name, content in (("wrong.c", text), *before):
        with open(folder + "/" + name, "w") as f:
            f.write(content)
    code, out, err = run(folder, compiler, *options.split(), "wrong.c")
    headers = lambda t: {target: sorted(set(own)) for target, (own, _) in rules(t).items()}
    files = {f: headers(text) or text for f in files_in(folder) if f != "wrong.c" for text in [open(folder + "/" + f, errors="replace").read()]}
    shutil.rmtree(folder)
    return code, headers(out), files


for what, mistake in WRONG.items():
    for options in "-MM", "-MMD -MP -c", "-MMD -E", "-MMD -S -o out.s", "-MMD -MF x.d -fsyntax-only", "-MM -MMD -MF x.d", "-MMD -MF - -c":
        told = [left(compiler, options, f'#include "sub/c.h"\n{mistake}\n#include "b h.h"\n', [("itself.h", '#include "itself.h"\n')]) for compiler in (NPKCEE, "gcc")]
        # What's wrong in the C itself is only found where it's compiled.
        found = "#" in mistake or not {"-MM", "-E"} & set(options.split())
        check(f"{options} and {what}", told[0] == told[1] and told[0][0] == found and " h.h" in str(told[0]), f"\n  npkcee  {told[0]}\n  GCC     {told[1]}")
# Without one of the files nobody knows what else there is, so there's no rule, and the one from before stays.
for text in '#include "none.h"\n', "#error no\n" * 30 + '#include "none.h"\n':
    for options in "-MM", "-MMD -c", "-MMD -E", "-MM -MF wrong.d":
        told = [left(compiler, options, text, [("wrong.d", "as it was")]) for compiler in (NPKCEE, "gcc")]
        check(f"{options} and no file", told[0] == told[1] == (1, {}, {"wrong.d": "as it was"}), f"\n  npkcee  {told[0]}\n  GCC     {told[1]}")
# npkcee gives up on these brackets, and GCC doesn't. The rule is the same.
told = [left(compiler, "-MMD -c", "int x = " + "(" * 1500 + "1" + ")" * 1500 + ';\n#include "b h.h"\n') for compiler in (NPKCEE, "gcc")]
check("the rule past a limit", told[0][0] == 1 and told[0][2].get("wrong.d") == told[1][2]["wrong.d"], str(told))
# After a mistake there's nothing new where -o says: make would take it for finished.
for options, there in ("-MM", []), ("-M -MF out", []), ("-MM -MMD", ["out.d"]), ("-E", []), ("-E -MMD", ["out.d"]), ("-E -dM", []), ("-MMD -c", ["out.d"]), ("-MMD -S", ["out.d"]):
    told = [left(compiler, options + " -o out", '#error no\n#include "b h.h"\n') for compiler in (NPKCEE, "gcc")]
    check(f"{options} -o out and a mistake", [sorted(t[2]) for t in told] == [there, there], str(told))
    was = left(NPKCEE, options + " -o out", '#error no\n', [("out", "as it was")])[2].get("out")
    check(f"{options} -o out and a mistake, where there was one", was == (None if "-E" in options else "as it was"), str(was))
folder = fresh()
with open(folder + "/wrong.c", "w") as f:
    f.write("#error no\nint x;\n")
os.symlink("real", folder + "/link")
check("a link stays there", run(folder, NPKCEE, "-E", "-o", "link", "wrong.c")[0] == 1 and os.path.islink(folder + "/link"))
# With -M and -MM there are no warnings, so -Werror has nothing to refuse.
with open(folder + "/careful.c", "w") as f:
    f.write('#warning careful\n#include "b h.h"\n')
for options in "-MM", "-Werror -MM", "-M -Wall -Werror", "-Werror -MM -MMD -MF -", "-Werror -MMD -MF - -c":
    told = [(code, bool(err), rules(out)["careful.o"][0]) for code, out, err in (run(folder, compiler, *options.split(), "careful.c") for compiler in (NPKCEE, "gcc"))]
    check(f"{options} and a warning", told[0] == told[1], str(told))
shutil.rmtree(folder)
# What it's all for: a header that's made, and is wrong. When it can be made right, make knows of it from the rule.
for compiler in NPKCEE, "gcc":
    folder = fresh()
    age = 1000
    for name, text in ("made.in", "#error an old one\n"), ("made.h", "#error an old one\n"), ("m.c", '#include "made.h"\nint x = MADE;\n'), \
                      ("Makefile", f"m.o: m.c\n\t{compiler} -MMD -c m.c\nm.i: m.c\n\t{compiler} -E -MMD -o m.i m.c\nmade.h: made.in\n\tcp made.in made.h\n-include m.d\n"):
        with open(folder + "/" + name, "w") as f:
            f.write(text)
        os.utime(folder + "/" + name, (time.time() - age, time.time() - age))
        age -= 100
    codes = [run(folder, "make", what)[0] for what in ("m.i", "m.i", "m.o", "m.o")]
    with open(folder + "/made.in", "w") as f:
        f.write("#define MADE 1\n")
    codes += [run(folder, "make", what)[0] for what in ("m.o", "m.i")]
    check(f"make and a header that was wrong ({os.path.basename(compiler)})", codes == [2, 2, 2, 2, 0, 0], str(codes))
    shutil.rmtree(folder)

# Nothing goes over a file that was given, by whatever name.
folder = fresh()
for words in ["gcc", "-c", "a.c", "o.c"], ["ar", "rc", "libo.a", "o.o"]:
    run(folder, *words)
GIVEN = {name: open(folder + "/" + name, "rb").read() for name in ("a.o", "o.o", "libo.a")}
GIVEN |= {name: b"int odd(void) { return 1; }\n" for name in ("odd.o", "odd.d", "a.out", "-")} | {"o.ll": b"define i32 @other() {\n  ret i32 41\n}\n"}
shutil.rmtree(folder)


def with_given():
    folder = fresh()
    for name, content in GIVEN.items():
        with open(folder + "/" + name, "wb") as f:
            f.write(content)
    os.symlink("o.c", folder + "/link.c")
    os.symlink("sub", folder + "/way")
    os.link(folder + "/o.c", folder + "/hard.c")
    shutil.copy2(folder + "/o.c", folder + "/copy.c")       # another file, as long and as old
    return folder


def beside(compiler, options):
    """How it ended, what it said, and which files aren't as they were or weren't there."""
    folder = with_given()
    read = lambda: {f: open(folder + "/" + f, "rb").read() for f in files_in(folder) + list(FILES)}
    before = read()
    code, out, err = run(folder, compiler, *options.split())
    after = read()
    shutil.rmtree(folder)
    return code, err, sorted(f for f in before.keys() | after.keys() if before.get(f) != after.get(f))


# GCC refuses these too.
for options in ("-c -o o.c o.c", "-S -o o.c o.c", "-E -o o.c o.c", "-fsyntax-only -o o.c o.c", "-MM -o o.c o.c", "-MMD -E -o o.c o.c", "-E -o wrong.c wrong.c", "-o a.c a.c o.c", "-c -o ./o.c o.c", "-c -o link.c o.c",
                "-c -o o.c link.c", "-E -o way/c.h sub/c.h", "-c -o start.S start.S", "-c -o old.i old.i", "-o o.o a.o o.o", "-o libo.a a.o libo.a", "-r -o o.o o.o a.o", "-shared -o o.o o.o", "-c -o o.o o.o", "-### -c -o o.c o.c"):
    told = [beside(compiler, options) for compiler in (NPKCEE, "gcc")]
    check(options + " spares what's given", [(code, changed) for code, _, changed in told] == [(1, [])] * 2 and "one of the files to read" in told[0][1], str(told))
# With most of these it writes over the program, and so does Clang.
for options in ("-c -o hard.c o.c", "-S -o hard.c o.c", "-MMD -MF o.c -c o.c", "-MMD -MF link.c -E o.c", "-MM -MF ./o.c o.c", "-MM -MF sub/c.h sub/c.h", "-Wp,-MMD,o.c -c o.c", "-MMD -MF lib.c -c o.c lib.c", "-MMD -MF libo.a a.c libo.a",
                "-x c -c odd.o", "-x c -MMD -c odd.d", "-x c -MMD -E odd.d", "-x c a.out", "-S -emit-llvm o.ll", "-S -emit-llvm o.c o.ll", "--nikos-verify --sarif o.c o.c"):
    code, err, changed = beside(NPKCEE, options)
    check(options + " spares what's given", code == 1 and "one of the files to read" in err and changed == [], f"{code} {err!r} {changed}")
for options, said in ("-c -o ./o.c o.c", 'the result would go in "./o.c", and that\'s "o.c", one of the files to read'), ("-MMD -MF o.c -c o.c", 'the rule for make would go in "o.c", and that\'s one of the files to read'):
    check(options + " says why", beside(NPKCEE, options)[1] == f"npkcee: {said}\n")
folder = fresh()
for options in "-x c -c -o o.c -", "-E -x c -o ./o.c -", "-x c -MMD -MF o.c -c -o new.o -":
    code, out, err = run(folder, "sh", "-c", f'"{NPKCEE}" {options} < o.c')
    check(options + " < o.c spares it", code == 1 and '"-", one of the files to read' in err and open(folder + "/o.c").read() == FILES["o.c"] and not files_in(folder), f"{code} {err!r} {files_in(folder)}")
shutil.rmtree(folder)
# These are fine: copy.c only looks the same, and - isn't the file of that name.
for options, made in ("-c -o o.o o.c", ["o.o"]), ("-c -o copy.c o.c", ["copy.c"]), ("-o a.out a.o o.o", ["a.out"]), ("-c -x c -o /dev/null /dev/null", []), ("-E -x c -o - -", []), ("-MM -MF - o.c", []), ("-S -emit-llvm -o new.ll o.ll", ["new.ll"]):
    told = beside(NPKCEE, options)
    check(options + " is fine", told == (0, "", made), str(told))


# What's only for the linker isn't used where nothing is linked. It's said of each, and the rest is made as if they weren't there.
def without_linker(compiler, options):
    """How it ended, which files it says aren't used, the rules that it prints, and what's new: the names in an object file, a rule, or something else."""
    folder = with_given()
    written = lambda: {f: os.stat(folder + "/" + f).st_mtime_ns for f in files_in(folder)}         # GCC can make the same o.o again
    before = written()
    code, out, err = run(folder, compiler, *options.split())
    new = {}
    for f, when in written().items():
        if when != before.get(f):
            data = open(folder + "/" + f, "rb").read()
            is_object = data[:4] == b"\x7fELF" and data[16] == 1
            new[f] = run(folder, "nm", "-g", "--format=just-symbols", f)[1].split() if is_object else rules(data.decode()) if re.match(rb"[\w./]+: ", data) else bool(data)
    shutil.rmtree(folder)
    return code, sorted(re.findall(r'warning: "?([^"\s]+?)"?(?:: linker input| isn)', err)), rules(out), new


for options, unused in (("-c -o new.o o.c a.o", 1), ("-c a.o o.c -o new.o", 1), ("-c -o new.o o.c a.o libo.a o.o", 3), ("-c -o new.o o.c a.out", 1), ("-c -o new.o start.S a.o", 1), ("-c -o new.o old.i a.o", 1),
                        ("-c -o new.o -x c odd.o -x none a.o", 1), ("-S -o new.s o.c a.o", 1), ("-E -o new.i o.c a.o", 1), ("-E -o new.i sub/c.h a.o", 1), ("-c o.c a.o", 1), ("-c o.c o.o", 1), ("-c o.c lib.c a.o", 1), ("-c o.o", 1),
                        ("-c -o new.o o.o", 1), ("-MM o.o", 1), ("-MM -o new.d a.c o.o", 1), ("-M -MF new.d a.c libo.a", 1), ("-MM -MMD -o new a.c o.o", 1), ("-MMD -c a.c o.o", 1), ("-MMD -c -o new.o a.c o.o", 1),
                        ("-MD -MP -c -o sub/new.o a.c o.o libo.a", 2), ("-MMD -MF new.d -S -o new.s a.c o.o", 1), ("-MMD -MF o.o -c -o new.o a.c o.o", 1), ("-MMD -fsyntax-only -o new a.c o.o", 1), ("-fsyntax-only -o new a.c o.c o.o", 1),
                        ("-MM -o new.d a.c -x assembler odd.o -x none o.o", 1),
                        ("-Werror -c -o new.o o.c a.o", 1), ("-shared -r -c -o new.o o.c a.o", 1), ("-c -o new.o o.c -L. -lnothing -Wl,--what", 0)):
    told = [without_linker(compiler, options) for compiler in (NPKCEE, "gcc")]
    check(options + " without a linker", told[0] == told[1] and told[0][0] == 0 and len(told[0][1]) == unused, f"\n  npkcee  {told[0]}\n  GCC     {told[1]}")
# Where it's all linked, one program in C has its rule beside what's made and for that, whatever else is linked.
for options in "-MMD -o new a.c o.o", "-MD -MP -o sub/new.out a.c libo.a", "-MMD -MF new.d -o new o.o a.c", "-MMD -MT all -o new a.c o.o", "-MMD -r -o new.o a.c o.o", "-MMD -shared -fPIC -o new.so a.c -L. -lo":
    told = [(code, [what for f, what in sorted(new.items()) if type(what) is dict], sorted(new)) for code, _, _, new in (without_linker(compiler, options) for compiler in (NPKCEE, "gcc"))]
    check(options + ", the rule", told[0] == told[1] and told[0][0] == 0 and len(told[0][1]) == 1, f"\n  npkcee  {told[0]}\n  GCC     {told[1]}")
# These are refused, and nothing is made: there's more than one that something comes of, or -o names one that was given.
for options in "-c -o new.o o.c lib.c", "-c -o new.o o.c lib.c a.o", "-c -o new.o o.c sub/c.h", "-S -o new.s o.c start.S", "-E -o new.i o.c lib.c a.o", "-c -o new.o -x c o.c odd.o", "-c -o a.o o.c a.o", "-c -o ./a.o o.c a.o", "-MM -o a.out o.c a.out":
    told = [beside(compiler, options) for compiler in (NPKCEE, "gcc")]
    check(options + " is refused", [(code, changed) for code, _, changed in told] == [(1, [])] * 2 and "isn't used" not in told[0][1], str(told))
said = "npkcee: warning: \"a.o\" isn't used, since nothing is linked\n"
for options, says in ("", said), ("-Werror", said), ("-w", ""), ("-Qunused-arguments", ""), ("-Wno-unused-command-line-argument", ""):
    told = beside(NPKCEE, f"{options} -c -o new.o o.c a.o")
    check(f"what's said of a.o with {options or 'no option'}", told == (0, says, ["new.o"]), str(told))
# A program in another language isn't for the linker, and npkcee makes nothing of it. Without a compiler for it GCC and Clang refuse it too.
folder = with_given()
for ending in "cc", "cpp", "C", "hh", "m", "f90":
    shutil.copy(folder + "/o.c", f"{folder}/other.{ending}")
    before = files_in(folder)
    for options in "-c", "-c -o new.o o.c", "-MM", "-o new a.o":
        code, out, err = run(folder, NPKCEE, *options.split(), "other." + ending)
        check(f"{options} other.{ending}", code == 1 and not out and ("in another language" in err or "one name" in err) and "isn't used" not in err and files_in(folder) == before, f"{code} {out!r} {err!r}")
    check(f"-x c other.{ending}", run(folder, NPKCEE, "-c", "-o", "/dev/null", "-x", "c", "other." + ending)[0] == 0)
# It's enough that a file is there, whether it can be read or not. A pipe that nobody writes to would be read for ever.
os.mkfifo(folder + "/pipe.o")
os.chmod(folder + "/a.o", 0)
for name, fine in ("a.o", True), ("pipe.o", True), ("sub", True), ("none.o", False):
    for compiler in NPKCEE, "gcc":
        code, out, err = run(folder, "timeout", "-s", "KILL", "20", compiler, "-c", "-o", "new.o", "o.c", name)
        check(f"-c -o new.o o.c {name} ({os.path.basename(compiler)})", (code == 0) == fine and name in err and code in (0, 1), f"{code} {err!r}")
shutil.rmtree(folder)
# What it's all for: a makefile that gives a library to every command. Make also has to know of the header of a program that's made at once.
for compiler in NPKCEE, "gcc":
    folder = fresh()
    for name, text in ("m.c", '#include "m.h"\nint printf(const char *, ...);\nint other(void);\nint main(void) { return printf("%d\\n", M + other()) < 0; }\n'), ("m.h", "#define M 1\n"), \
                      ("Makefile", f"prog: m.c libo.a\n\t{compiler} -MMD -o $@ $(filter-out %.h,$^)\nm.o: m.c libo.a\n\t{compiler} -MMD -c -o $@ $(filter-out %.h,$^)\n"
                                   f"libo.a: o.c\n\t{compiler} -c o.c\n\tar rc $@ o.o\n-include prog.d m.d\n"):
        with open(folder + "/" + name, "w") as f:
            f.write(text)
    codes = [run(folder, "make", "prog", "m.o")[0]]
    old = time.time() - 1000
    for name in os.listdir(folder):
        os.utime(folder + "/" + name, (old, old))
    codes.append(run(folder, "make", "-q", "prog", "m.o")[0])
    with open(folder + "/m.h", "w") as f:
        f.write("#define M 2\n")
    codes += [run(folder, "make", "-q", what)[0] for what in ("prog", "m.o")] + [run(folder, "make", "prog", "m.o")[0]]
    says = run(folder, "./prog")[1] if os.path.exists(folder + "/prog") else ""
    check(f"make and a library for every command ({os.path.basename(compiler)})", (codes, says) == ([0, 0, 1, 1, 0], "43\n"), f"{codes} {says!r}")
    shutil.rmtree(folder)


# -x says what the files after it are, whatever their names.
def read_as(compiler, options):
    """Whether it went well, whether there's a warning, what's printed, and which names are in each file that's made."""
    folder = with_given()
    for name, text in ("c.txt", "int c(void) { return 1; }\n"), ("s.txt", ".globl s\ns: ret\n.section .note.GNU-stack\n"), ("S.txt", "#define T t\n.globl T\nT: ret\n.section .note.GNU-stack\n"), \
                      ("ll.txt", "define i32 @l() {\n  ret i32 1\n}\n"):
        with open(folder + "/" + name, "w") as f:
            f.write(text)
    before = files_in(folder)
    code, out, err = run(folder, "sh", "-c", f'"{compiler}" {options}')
    made = {f: run(folder, "nm", "-g", "--format=just-symbols", "./" + f)[1].split() for f in files_in(folder) if f not in before}
    shutil.rmtree(folder)
    return code == 0, "warning: " in err, [line for line in out.split("\n") if line and line[0] != "#"], made, err


for options, fine in (("-x c -c c.txt", 1), ("-xc -c c.txt", 1), ("--language=c -c c.txt", 1), ("-x cpp-output -c c.txt", 1), ("-x assembler -c s.txt", 1), ("-x assembler-with-cpp -c S.txt", 1), ("-x none -c o.c", 1),
                      ("-x nosuch -x c -c c.txt", 1), ("-x c++ -x none -c o.c", 1), ("-x c -c c.txt -x assembler s.txt -x none o.c", 1), ("-x assembler -S s.txt", 1),
                      ("-x c-header -E c.txt", 1), ("-x c-header -MM c.txt", 1), ("-x c-header -fsyntax-only c.txt", 1),
                      # What's typed goes to the one that reads it, and not only for C.
                      ("-x c -c -o new.o - < c.txt", 1), ("-x cpp-output -c -o new.o - < c.txt", 1), ("-x assembler -c -o new.o - < s.txt", 1), ("-x assembler -c - < s.txt", 1), ("-x assembler-with-cpp -c -o new.o - < S.txt", 1),
                      ("-x c -c c.txt -x assembler - < s.txt", 1), ("-x none -E - < c.txt", 1), ("-x none -c - < c.txt", 0), ("-x c -c o.c -x none - < c.txt", 0),
                      # Another word is refused for each file that it's said of, and the others are made.
                      ("-x nosuch -c o.c", 0), ("-xnosuch -c o.c", 0), ("--language=nosuch -c o.c", 0), ("-x C -c o.c", 0), ("-x '' -c o.c", 0), ("-x nosuch -S o.c", 0), ("-x nosuch -E o.c", 0), ("-x nosuch -MM o.c", 0),
                      ("-x nosuch -MMD -c o.c", 0), ("-x nosuch -fsyntax-only o.c", 0), ("-x nosuch -o new a.c o.c", 0), ("-x nosuch -c -o new.o - < c.txt", 0), ("-c o.c -x nosuch lib.c", 0), ("-x nosuch o.c -x c -c lib.c", 0),
                      ("-o new a.o -x nosuch o.o", 0), ("-w -x nosuch -c o.c", 0),
                      # After the last file it's only told of, and `none` isn't.
                      ("-c o.c -x nosuch", 1), ("-c o.c -x c", 1), ("-c o.c -x none", 1), ("-c o.c -x c -x none", 1), ("-x c -c c.txt -x none -x c", 1), ("-c o.c -x c -o new.o", 1), ("-c o.c -x assembler s.txt", 1)):
    told = [read_as(compiler, options) for compiler in (NPKCEE, "gcc")]
    # Without a word for what's typed in, npkcee makes nothing at all, and GCC makes the others first.
    same = [t[:4] if fine or "-x none" not in options else t[:1] for t in told]
    check(options, same[0] == same[1] and told[0][0] == bool(fine) and (fine or told[0][4]), f"\n  npkcee  {told[0]}\n  GCC     {told[1]}")
check("a word after the last file, with -w", read_as(NPKCEE, "-w -c o.c -x c")[4] == "")
# LLVM's own, as text or not, is Clang's.
for options in "-x ir -c ll.txt", "-x ir -c o.ll", "-x ir -c -o new.o - < ll.txt", "-x ir -S -o new.s ll.txt", "-x ir -c -emit-llvm -o new.bc ll.txt", "-x ir -c o.c":
    told = [read_as(compiler, options) for compiler in (NPKCEE, "clang-20")]
    check(options, told[0][0] == told[1][0] and told[0][3].keys() == told[1][3].keys() and (told[0][3] == told[1][3] or ".bc" in options), f"\n  npkcee  {told[0]}\n  Clang   {told[1]}")
# GCC and Clang can have a compiler for these. npkcee doesn't take them for C, or for nothing.
for word in "c++", "c++-header", "objective-c", "f95", "ada", "lto", "cuda":
    for options in "-c o.c", "-c -o new.o o.c", "-S o.c", "-E o.c", "-MM o.c", "-MMD -c o.c", "-fsyntax-only o.c", "-o new o.c", "-c c.txt", "-c -o new.o - < c.txt":
        fine, warned, out, made, err = read_as(NPKCEE, f"-x {word} {options}")
        check(f"-x {word} {options}", not fine and f'can\'t be read as "{word}"' in err and not warned and not out and not made, f"{out} {made} {err!r}")
# npkcee makes nothing of a header in advance. CMake asks for it, with a name for what comes of it, and does without.
for options, fine in ("-c -o new.gch sub/c.h", True), ("-c -o new.gch c.txt", True), ("-c sub/c.h", False), ("sub/c.h", False), ("-c o.c", False), ("-S -o new.gch sub/c.h", False), ("-o new.gch sub/c.h", False):
    got, warned, out, made, err = read_as(NPKCEE, "-x c-header " + options)
    check("-x c-header " + options, got == fine and list(made) == (["new.gch"] if fine else []) and (fine or "is a header" in err), f"{made} {err!r}")
folder = with_given()
for name, text in ("all.h", "#include <stdio.h>\nint other(void);\n#define SAY(x) printf(\"%d\\n\", x)\n"), ("all.h.c", "/* made by CMake */\n"), ("main.c", "int main(void) { return SAY(other()) < 0; }\n"):
    with open(folder + "/" + name, "w") as f:
        f.write(text)
codes = [run(folder, NPKCEE, *words.split())[0] for words in ("-Winvalid-pch -x c-header -include ./all.h -MD -MT all.h.gch -MF all.h.gch.d -o all.h.gch -c all.h.c", "-Winvalid-pch -include ./all.h -o main.o -c main.c", "main.o o.o -o prog")]
check("a header made in advance, as CMake has it", codes == [0, 0, 0] and run(folder, "./prog")[1] == "41\n" and list(rules(open(folder + "/all.h.gch.d").read())) == ["all.h.gch"], str(codes))
shutil.rmtree(folder)


# An object file is a new one, and what was there keeps its other names. What's in `out` before, and in `copy` if that's the same file:
WAS = {"nothing": ":", "a file": "echo old > out", "another name of a file": "echo old > copy; ln copy out", "a link": "echo old > copy; ln -s copy out", "a link to a link": "echo old > copy; ln -s copy mid; ln -s mid out",
       "a file that's only for reading": "echo old > copy; chmod 444 copy; ln copy out", "a program": "echo old > out; chmod 755 out", "an empty file": "(umask 077; : > out)", "another name of an empty file": ": > copy; ln copy out",
       "a link to an empty file": ": > copy; ln -s copy out", "a link to nothing": "ln -s copy out", "a folder": "mkdir out"}


def in_place_of(compiler, options, was):
    """Whether it went well, what `out` is, and what's in the old file for whoever has it open, in the new one and in `copy`."""
    folder = fresh()
    for name, text in ("asm.c", 'int f(void) { asm("nosuch"); return 1; }\n'), ("s.s", ".globl s\ns: ret\n.section .note.GNU-stack\n"):
        with open(folder + "/" + name, "w") as f:
            f.write(text)
    out, copy = folder + "/out", folder + "/copy"
    seen = lambda f: {b"": "nothing", b"old\n": "old"}.get(f.read(), "new")
    if run(folder, "sh", "-c", WAS[was])[0]:
        return "not tried"
    held = open(out, "rb") if os.path.isfile(out) else None
    code = run(folder, compiler, *options.split())[0]
    mode = os.lstat(out).st_mode if os.path.lexists(out) else 0
    told = code == 0, oct(mode), seen(held) if held else None, *(seen(open(f, "rb")) if os.path.isfile(f) else None for f in (out, copy))
    if held:
        held.close()
    shutil.rmtree(folder)
    return told


# -S, -E and -MF do write over the old file, as with GCC. Clang makes a new one for the first two. Left out, as it's not the same:
APART = {"-S -o out o.c": ["a file that's only for reading"], "-E -o out o.c": ["a file that's only for reading"],         # it fails, and GCC takes the old file away
         "-c -o out asm.c": ["an empty file", "another name of an empty file", "a link to an empty file", "a link to nothing"]}     # GCC leaves an empty file, and npkcee what LLVM had written
for options in "-c -o out o.c", "-O2 -c -o out o.c", "-c -o out start.S", "-c -o out s.s", "-c -o out old.i", "-c -o out wrong.c", "-c -MMD -MF out -o new.o o.c", *APART:
    for was in WAS:
        if was in APART.get(options, []):
            continue
        told = [in_place_of(compiler, options, was) for compiler in (NPKCEE, "gcc")]
        check(f"{options} in place of {was}", told[0] == told[1] != "not tried", f"\n  npkcee  {told[0]}\n  GCC     {told[1]}")
for options in "-c -emit-llvm -o out o.c", "-c -fno-integrated-as --as-path=as -o out o.c", "-c -x c-header -o out sub/c.h":
    told = in_place_of(NPKCEE, options, "another name of a file")
    check(options + " in place of another name of a file", told[0] and told[2:] == ("old", "new", "old"), str(told))
# In a folder that can't be changed there's no new file, and the old one is written to.
told = []
for compiler in NPKCEE, "gcc":
    folder = fresh()
    told.append(run(folder, "sh", "-c", 'mkdir shut; echo old > shut/out; ln shut/out copy; chmod 555 shut; "$0" -c -o shut/out o.c; code=$?; chmod 755 shut; cmp shut/out copy; exit $code', compiler))
    shutil.rmtree(folder)
check("-c in a folder that can't be changed", told[0] == told[1] and told[0][0] == 0, f"\n  npkcee  {told[0]}\n  GCC     {told[1]}")
# After -o a - isn't a file of that name, and a link to standard output isn't one either, also when others write to the same log: as root, GCC would take /dev/stdout away.
folder = fresh()
for line, what, stays in ('"$0" -c -o - o.c > made; cat ./-', "-", "old\n"), \
        ('(while [ ! -e done ]; do echo x; done >> log) & "$0" -c -o out o.c >> log; touch done; wait; cp log made; readlink out', "out", "/proc/self/fd/1\n"):
    code, out, err = run(folder, "sh", "-c", f"echo old > ./-; echo old > log; ln -s /proc/self/fd/1 out; {line}", NPKCEE)
    made = open(folder + "/made", "rb").read()
    check(f"-c -o {what} leaves it there", (code, out) == (0, stays) and b"\x7fELF" in made and (what == "-" or made.startswith(b"old\n")), f"{code} {out!r} {err!r}")
    os.remove(folder + "/out")
shutil.rmtree(folder)
# What it's all for: a copy of a whole folder that shares its files stays as it is, whatever is built after that, and also when that fails.
for compiler in NPKCEE, "gcc":
    folder = fresh()
    os.mkdir(folder + "/work")
    with open(folder + "/work/Makefile", "w") as f:
        f.write(f"prog: a.o o.o start.o\n\t{compiler} -o $@ a.o o.o\na.o o.o: %.o: %.c\n\t{compiler} -c $<\nstart.o: start.S\n\t{compiler} -c $<\n")
    for name in "a.c", "o.c", "start.S", "b h.h", "sub":
        shutil.move(folder + "/" + name, folder + "/work/" + name)
    codes = [run(folder + "/work", "make")[0], run(folder, "cp", "-al", "work", "copy")[0]]
    was = {f: open(folder + "/copy/" + f, "rb").read() for f in ("a.o", "o.o", "start.o", "prog")}
    for name, text in ("o.c", "int other(void) { return 98; }\n"), ("start.S", ".globl more\nmore: ret\n.section .note.GNU-stack\n"):
        os.remove(folder + "/work/" + name)
        with open(folder + "/work/" + name, "w") as f:
            f.write(text)
        os.utime(folder + "/work/" + name, (time.time() + 60,) * 2)
    codes.append(run(folder + "/work", "make")[0])
    says = [run(folder, f"./{which}/prog")[1] for which in ("work", "copy")]
    with open(folder + "/work/a.c", "w") as f:
        f.write('int main(void) { asm("nosuch"); return 0; }\n')
    codes.append(run(folder + "/work", "make", "-B", "a.o")[0])
    now = {f: open(folder + "/copy/" + f, "rb").read() for f in was}
    check(f"make, and a copy by cp -al ({os.path.basename(compiler)})", codes == [0, 0, 0, 2] and says == ["99\n", "42\n"] and [f for f in was if was[f] != now[f]] == [], f"{codes} {says} {[f for f in was if was[f] != now[f]]}")
    shutil.rmtree(folder)


# What only GNU's assembler takes: npkcee says how it gets there.
folder = fresh()
with open(folder + "/wide.c", "w") as f: f.write('int f(void) { asm(".string16 \\"a\\""); return 1; }\n')
with open(folder + "/told.c", "w") as f: f.write('__attribute__((error("never"))) void no(void); void g(void) { no(); }\n')
alone, with_gnu, other = (run(folder, NPKCEE, "-c", *words) for words in (["wide.c"], ["-fno-integrated-as", "wide.c"], ["told.c"]))
check("an asm that only GNU's assembler takes", alone[0] == 1 and "-fno-integrated-as" in alone[2] and with_gnu[0] == 0 and other[0] == 1 and "-fno-integrated-as" not in other[2], f"{alone} {with_gnu} {other}")
shutil.rmtree(folder)


# Who can read and write what's made, as GCC has it: what the umask leaves. With 002, others in the group can write to it.
MADE = "-c -MMD -o a.o a.c", "-c start.S", "-S a.c", "-E -o a.i a.c", "-E -P -o a.txt a.c", "-E -o start.i start.S", "-E -dM -o macros a.c", "-MM -MF rule a.c", "-MM -o rule.2 a.c", "-MM -MMD -o none a.c", "-c -Wp,-MD,rule.3 -o b.o a.c", "-o prog a.c o.c", "-shared -fPIC -o lib.so o.c", "-r -o both.o o.o"
for umask in "000", "002", "022", "027", "077":
    told = []
    for compiler in NPKCEE, "gcc":
        folder = fresh()
        before = files_in(folder)
        codes = run(folder, "sh", "-c", f"umask {umask}; " + " ".join(f'"$0" {options}; echo $?;' for options in ("-c o.c", *MADE)), compiler)[1].split()
        told.append((set(codes), {f: oct(os.stat(folder + "/" + f).st_mode & 0o777) for f in files_in(folder) if f not in before}))
        shutil.rmtree(folder)
    check(f"who can use what's made, with umask {umask}", told[0] == told[1] and told[0][0] == {"0"} and len(told[0][1]) > len(MADE), f"\n  npkcee  {told[0]}\n  GCC     {told[1]}")
# What --keep leaves too, of which npkcee writes a part and LLVM's programs the rest.
folder = fresh()
code = run(folder, "sh", "-c", 'umask 002; mkdir kept; "$0" --keep kept -O1 -o prog a.c start.S && "$0" --keep kept -c -x assembler -o s.o - < start.S && "$0" --keep kept -O1 -c -x c -o c.o - < o.c', NPKCEE)[0]
modes = {f: oct(os.stat(folder + "/kept/" + f).st_mode & 0o777) for f in os.listdir(folder + "/kept")}
check("who can use what --keep leaves", code == 0 and len(modes) == 9 and set(modes.values()) == {"0o664"}, f"{code} {modes}")
shutil.rmtree(folder)

# Where something can't be written, npkcee says why, once and in the system's words, and leaves nothing behind. GCC and Clang have the same reason.
FULL, NONE, FOLDER, LOCKED, LARGE = "No space left on device", "No such file or directory", "Is a directory", "Permission denied", "File too large"
SMALL = {"m.c": "#include <stddef.h>\nint main(void) { return 0; }\n", "careful.c": "#warning careful\nint main(void) { return 0; }\n", "s.s": ".globl g\ng: ret\n.section .note.GNU-stack\n", "S.S": "#define R ret\n.globl g\ng: R\n",
         "big.c": "".join(f"int f_{n}(int a) {{ return a * {n} + {n}; }}\n" for n in range(3000)) + "int main(void) { return 0; }\n", "deep/only.c": "int x;\n",
         "many.c": "".join(f'#include "deep/{n:0200}.h"\n' for n in range(50)), **{f"deep/{n:0200}.h": "" for n in range(50)}}


def said_of(compiler, line, **settings):
    """What comes of a shell's line where $CC is the compiler: how it ends, what it says, what's new, and what it leaves in its folder for what's in between."""
    folder = tempfile.mkdtemp(prefix="npkcee-command-")
    for name, text in SMALL.items():
        os.makedirs(os.path.dirname(folder + "/" + name), exist_ok=True)
        with open(folder + "/" + name, "w") as f:
            f.write(text)
    for name, mode in ("temp", 0o700), ("shut", 0o500):
        os.mkdir(folder + "/" + name)
        os.chmod(folder + "/" + name, mode)
    os.close(os.open(folder + "/hidden.c", os.O_CREAT, 0))
    listed = lambda: {os.path.relpath(d + "/" + f, folder) for d, ds, fs in os.walk(folder) for f in ds + fs}
    before = listed()
    env = {**{k: v for k, v in os.environ.items() if k not in ("TMPDIR", "TMP", "TEMP")}, "CC": compiler, "TMPDIR": folder + "/temp", **{k: v.replace("HERE", folder) for k, v in settings.items()}}
    r = subprocess.run(["bash", "-c", line], cwd=folder, stdin=subprocess.DEVNULL, capture_output=True, text=True, errors="replace", timeout=60, env=env)
    new = sorted(listed() - before)
    os.chmod(folder + "/shut", 0o700)
    shutil.rmtree(folder)
    return r.returncode, r.stderr.replace(folder, "HERE"), new, r.stdout


CANT = [(FULL, "$CC " + w) for w in ("-E m.c > /dev/full", "-E big.c > /dev/full", "-E S.S > /dev/full", "-E -dM m.c > /dev/full", "-M m.c > /dev/full", "-MM m.c > /dev/full", "-S m.c -o - > /dev/full", "-c m.c -o - > /dev/full", "-E m.c -o /dev/full",
                                 "-S m.c -o /dev/full", "-c m.c -o /dev/full", "-c s.s -o /dev/full", "m.c -o /dev/full", "-M m.c -o /dev/full", "-MM -MF /dev/full m.c", "-MMD -MF /dev/full -c m.c", "-MM -MMD -MF - m.c -o none > /dev/full")]
CANT += [(why, f"$CC {w}") for why, to in ((NONE, "no/such/out"), (FOLDER, "temp"), (LOCKED, "shut/out"), ("Not a directory", "m.c/out")) if why != LOCKED or os.geteuid()
         for w in ("-E m.c -o " + to, "-E S.S -o " + to, "-S m.c -o " + to, "-c m.c -o " + to, "-c s.s -o " + to, "m.c -o " + to, "-shared -fPIC m.c -o " + to, "-M m.c -o " + to, "-MM -MF " + to + " m.c", "-c -MMD -MF " + to + " m.c")]
CANT += [(LARGE, "trap '' XFSZ; ulimit -f 8; $CC " + w) for w in ("-E big.c -o out", "-S big.c -o out", "-c big.c -o out", "big.c -o out", "-MM many.c -MF out", "-c -MMD -MF out many.c -o many.o", "-MM many.c -o out")]
CANT += [(why, "$CC " + w) for why, name in ((NONE, "nothing.c"), (LOCKED, "hidden.c")) if why != LOCKED or os.geteuid() for w in ("-E " + name, "-c " + name, "-MM " + name, "-S " + name + " -o out", "-fsyntax-only " + name)]
# What's in a folder for headers isn't a file to compile. (`npkcee -Ideep only.c` did find it there.)
CANT += [(NONE, "$CC " + w) for w in ("-c -Ideep only.c", "-E -Ideep only.c", "-MM -iquote deep only.c")]
with concurrent.futures.ThreadPoolExecutor(8) as pool:
    for (why, line), told in zip(CANT, pool.map(lambda c: [said_of(compiler, c[1]) for compiler in (NPKCEE, "gcc", "clang-20")], CANT)):
        code, err, new, out = told[0]
        check(f"{line} says why it can't", code == 1 and err.count(why) == 1 and new == [], f"{code} {err!r} {new}")
        if " -o - " not in line and " -MF - " not in line:          # GCC never writes an object file there, and doesn't see that the rule isn't written
            check(f"{line} can't be done by GCC and Clang either", all(t[0] != 0 for t in told[1:]) and any(why.lower() in t[1].lower() for t in told[1:]), str(told[1:]))
    # That's before any work, where it shows then.
    for line in ("$CC -v -O2 m.c -o no/such/out", "$CC -v -c m.c -o temp", "$CC -v -S m.c -o m.c/out", "$CC -v -MMD -MF no/such/out -c m.c"):
        code, err, new, out = said_of(NPKCEE, line)
        check(line + " says so at once", code == 1 and "npkcee_core" not in err and err.splitlines()[-1].startswith("npkcee: the r") and new == [], f"{code} {err!r} {new}")
    # Only one of these is a mistake: with -### and -fsyntax-only nothing is written.
    for line in "$CC -### -c m.c -o no/such/out", "$CC -fsyntax-only m.c -o no/such/out":
        code, err, new, out = said_of(NPKCEE, line)
        check(line + " has nothing to write", code == 0 and new == [], f"{code} {err!r} {new}")
    # What npkcee is asked is said, or there's a reason. For GCC and Clang it's as good as said.
    for what in "--version", "--help", "-dumpmachine", "-dumpversion", "-print-search-dirs", "-print-file-name=crt1.o", "-print-programs":
        code, err, new, out = said_of(NPKCEE, f"$CC {what} > /dev/full")
        check(what + " > /dev/full", code == 1 and err == f"npkcee: standard output can't be written to: {FULL}\n", f"{code} {err!r}")
# Where messages can't be written there's nobody to tell. That's no reason not to make what can be made.
for line in "$CC -c careful.c", "$CC -c m.c", "$CC -v -c m.c", "$CC -v -O2 -MMD m.c -o prog", "$CC -c -Wall -nosuch m.c", "$CC -E careful.c -o out", "$CC -c nothing.c":
    told = [said_of(compiler, line + " 2> /dev/full") for compiler in (NPKCEE, "gcc")]
    check(line + " 2> /dev/full", told[0][0] == told[1][0] and (told[0][2] == told[1][2] or "-MMD" in line and len(told[0][2]) == 2), f"\n  npkcee  {told[0]}\n  GCC     {told[1]}")
# A reader that has gone, as with `| head`: that's an error, and nothing to talk about, as with Clang. GCC has it from the signal.
for words in ["-E", "m.c"], ["-E", "big.c"], ["-S", "-o", "-", "m.c"], ["-MM", "m.c"], ["--help"], ["-dumpversion"], ["-print-programs"]:
    folder = tempfile.mkdtemp(prefix="npkcee-command-")
    for name in "m.c", "big.c":
        with open(folder + "/" + name, "w") as f:
            f.write(SMALL[name])
    from_here, to_there = os.pipe()
    os.close(from_here)
    r = subprocess.run([NPKCEE, *words], cwd=folder, stdin=subprocess.DEVNULL, stdout=to_there, stderr=subprocess.PIPE, text=True, timeout=60)
    os.close(to_there)
    check(" ".join(words) + " for a reader that has gone", (r.returncode, r.stderr) == (1, ""), f"{r.returncode} {r.stderr!r}")
    shutil.rmtree(folder)
# The folder for what's in between is the first of these where something can be made, as with GCC: $TMPDIR, $TMP, $TEMP, and then /tmp.
for settings in ({"TMPDIR": "/no/such"}, {"TMPDIR": "temp"}, {"TMPDIR": "./temp"}, {"TMPDIR": "m.c"}, {"TMPDIR": "/dev/full"}, {"TMPDIR": ""}, {"TMPDIR": "", "TMP": "HERE/temp"}, {"TMPDIR": "no", "TMP": "HERE/temp", "TEMP": "/no/such"},
                 {"TMPDIR": "/no", "TMP": "HERE/m.c", "TEMP": "HERE/temp"}, {"TMPDIR": "/no", "TMP": "/no", "TEMP": "/no"}, {"TMPDIR": "HERE/temp/"}) + (({"TMPDIR": "shut"}, {"TMPDIR": "HERE/shut", "TEMP": "HERE/temp"}) if os.geteuid() else ()):
    told = []
    for compiler, name in (NPKCEE, r"npkcee-[-0-9a-f]{36}/"), ("gcc", r"cc\w{6}\.[so]"):
        code, err, new, out = said_of(compiler, "$CC -v m.c -o prog && ./prog", **settings)
        told.append((code, new, {os.path.normpath(f if f.startswith(("/", "HERE")) else "HERE/" + f) for f in re.findall(r"[\s\"']([^\s\"'=]*/)" + name, err)}))
    check(f"where it is with {settings}", told[0] == told[1] and told[0][:2] == (0, ["prog"]) and len(told[0][2]) == 1, f"\n  npkcee  {told[0]}\n  GCC     {told[1]}")
# A disk that's really full, or that gets full: at each step of the way, and with what comes of it still whole when it does fit.
FULL_DISK = """mount -t tmpfs -o size=2m none /mnt && mkdir /mnt/t /mnt/out && cp m.c /mnt/out && cd /mnt/out && export TMPDIR=/mnt/t || exit 9
for room in 0 4 8 12 16 24 48 128 512 1500; do
  rm -f /mnt/fill out*; free=$(df -k --output=avail /mnt | tail -1); head -c $(( (free - room) * 1024 )) /dev/zero > /mnt/fill
  said=$($CC WORDS m.c -o out 2>&1); echo "$room $? $(ls /mnt/t . | tr -d '\\n') $said"
done"""
if subprocess.run(["unshare", "-Urm", "mount", "-t", "tmpfs", "none", "/mnt"], capture_output=True).returncode == 0:
    kinds = ["-g -c", "-g -O2", "-static", "-shared -fPIC", "-r", "-E", "-S", "-MM", "-g -O2 -fuse-ld=bfd", "-c -fno-integrated-as", "-g -gsplit-dwarf -c", "-g -gsplit-dwarf -c --as-path=as -fno-integrated-as"]
    with concurrent.futures.ThreadPoolExecutor(5) as pool:
        for words, (code, err, new, out) in zip(kinds, pool.map(lambda words: said_of(NPKCEE, "unshare -Urm bash -c " + shlex.quote(FULL_DISK.replace("WORDS", words))), kinds)):
            steps = [line.split(" ", 3) for line in re.split(r"\n(?=\d+ \d+ )", out.strip("\n"))]
            all_there = ".:m.cout" + "out.dwo" * ("split" in words) + "/mnt/t:"
            check(f"{words} on a disk with little room", len(steps) == 10 and all(s[1:] == ["0", all_there, ""] or s[1:3] == ["1", ".:m.c/mnt/t:"] and (s[3].count(FULL) == 1 or "Assembler messages" in s[3] and FULL in s[3]) for s in steps) and steps[-1][1] == "0", f"{code} {err!r} {out}")

def comes_of(files, compiler, line):
    """What comes of a shell's line where $CC is the compiler, in a folder with these files: how it ends, what it prints and says, and what's new there or isn't as it was."""
    folder = tempfile.mkdtemp(prefix="npkcee-command-")
    for name, text in files.items():
        os.makedirs(os.path.dirname(folder + "/" + name), exist_ok=True)
        with open(folder + "/" + name, "w") as f:
            f.write(text)
    r = subprocess.run(["bash", "-c", line], cwd=folder, stdin=subprocess.DEVNULL, capture_output=True, text=True, errors="replace", timeout=60, env={**os.environ, "CC": compiler, "SOURCE_DATE_EPOCH": "1700000000"})
    found = {}
    for d, _, fs in os.walk(folder):
        for f in fs:
            with open(d + "/" + f, "rb") as file:
                content = file.read()
            name = os.path.relpath(d + "/" + f, folder)
            if name not in files or content != files[name].encode():
                found[name] = content
    shutil.rmtree(folder)
    return r.returncode, r.stdout.replace(folder, "HERE"), r.stderr.replace(folder, "HERE"), found


def each(files, lines, *compilers):
    """The same of several lines with several compilers, eight at a time."""
    with concurrent.futures.ThreadPoolExecutor(8) as pool:
        told = {(line, compiler): pool.submit(comes_of, files, compiler, line) for line in lines for compiler in compilers}
        for line in lines:
            yield line, *(told[line, compiler].result() for compiler in compilers)


# What GCC's variables name: more folders for headers, after the ones in options, for libraries, after the system's, and for the assembler and the linker, after those of -B.
NAMED = {f"{place}/w.h": f"int from_{place.strip('=')};\n#define TWICE 1\n#define TWICE 2\n" for place in ("given", "system", "last", "one", "two", "=odd")}
NAMED.update({"w.h": "int from_here;\n", "m.c": "#include <w.h>\nint main(void) { return 0; }\n", "u.S": "#include <w.h>\n", "l.c": "int which(void);\nint main(void) { return which(); }\n", "bin/as": '#!/bin/sh\necho "their as" >&2\nexec as "$@"\n', "bin/ld": '#!/bin/sh\necho "their ld" >&2\nexec ld "$@"\n',
              "bin/ld.bfd": '#!/bin/sh\necho "their ld.bfd" >&2\nexec ld.bfd "$@"\n', "none.c": "int main(void) { return 0; }\n"})
FOR_HEADERS = [f"{names} $CC {options}" for names, given in (("CPATH=one:two", ("", "-I given", "-isystem system", "-isystem one", "-I two", "-nostdinc", "-iquote given", "-idirafter last", "--sysroot=/")), ("C_INCLUDE_PATH=one:two", ("", "-I given", "-isystem system", "-isystem two", "-I one", "-nostdinc", "-idirafter last", "-idirafter one")),
               ("CPATH=one C_INCLUDE_PATH=two", ("", "-isystem system", "-I given -isystem system")), ("CPATH=one C_INCLUDE_PATH=one", ("",)), ("CPATH=", ("", "-I given")), ("CPATH=:", ("",)), ("CPATH=:one", ("",)), ("CPATH=one:", ("",)), ("CPATH=no/such:one", ("",)), ("CPATH=no/such:", ("",)), ("C_INCLUDE_PATH=:", ("",)), ("C_INCLUDE_PATH=no:one", ("",)),
               ("CPLUS_INCLUDE_PATH=one OBJC_INCLUDE_PATH=two", ("", "-I given")), ("CPATH==odd", ("", "-isysroot given")), ("CPATH=$PWD/two", ("",)), ("C_INCLUDE_PATH=/usr/include:two", ("",))) for options in given]
for line, *told in each(NAMED, [f"{ways} {what}" for ways in FOR_HEADERS for what in ("-E -P m.c", "-c m.c", "-MM m.c", "-E -P u.S")], NPKCEE, "gcc", "clang-20"):
    nowhere = (line.startswith("CPATH= ") or "CPLUS" in line) and "given" not in line
    told = told[:2 if "-isysroot" in line or nowhere else 3]                          # Clang goes on after it has said that a header isn't there, and takes the "w.h" beside the file
    came = [(t[0], re.findall(r"from_\w+", t[1]), t[2].count(" warning: "), {n: w[0] for n, w in rules(t[1]).items()} if "-MM" in line and t[0] == 0 else None) for t in told]
    check(line, all(c == came[0] for c in came) and (came[0][0] == 0) == (not nowhere or "-MM" in line), f"\n  npkcee  {came[0]} {told[0][2]}\n  others  {came[1:]}")
# A rule has no ./ in front of a file, as with both; GCC has a file twice that's included by two names.
for line, *told in each({"w.h": "", "sub/x.h": "", "r.c": '#include <w.h>\n#include "./sub/x.h"\n#include ".//sub/x.h"\n'}, [f"$CC {options} -MP {name}" for options in ("-I. -MM", "-I ./ -MM", "-I .//. -M", "-I ./sub/.. -MMD -MF - -c") for name in ("r.c", "./r.c", ".//./r.c", "sub/../r.c")], NPKCEE, "clang-20", "gcc"):
    told = [(code, rules(out)) for code, out, *_ in told]
    clang, gcc = ({target: (own, theirs) for target, (own, theirs) in rules.items()} for _, rules in told[1:])
    check(line, [code for code, _ in told] == [0] * 3 and {t: own for t, (own, _) in told[0][1].items()} == {t: own for t, (own, _) in clang.items()} and {t: (set(own), theirs) for t, (own, theirs) in told[0][1].items()} == {t: (set(own), theirs) for t, (own, theirs) in gcc.items()}, f"\n  npkcee  {told[0]}\n  Clang   {told[1]}\n  GCC     {told[2]}")
MAKE = "for n in 1 2 3; do mkdir -p lib$n; echo \"int which(void) { return $n; }\" > w$n.c; gcc -c w$n.c && ar rcs lib$n/libw.a w$n.o; done; gcc -c w3.c && ar rcs lib3/libm.a w3.o; "
FOR_LIBRARIES = ["LIBRARY_PATH=lib1:lib2 $CC l.c -lw", "LIBRARY_PATH=lib1:lib2 $CC l.c -L lib3 -lw", "LIBRARY_PATH=lib1:lib2 $CC l.c -lw -Llib3", "LIBRARY_PATH=$PWD/lib2 $CC l.c -lw", "LIBRARY_PATH=no/such:lib2 $CC l.c -lw", "cd lib2; LIBRARY_PATH=: $CC ../l.c -lw", "cd lib2; LIBRARY_PATH=:../lib1 $CC ../l.c -lw", "cd lib2; LIBRARY_PATH=../lib1: $CC ../l.c -lw",
                 "LIBRARY_PATH=lib1 $CC -static l.c -lw", "LIBRARY_PATH=lib1 $CC l.c", "$CC l.c -lw", "LIBRARY_PATH=lib3 $CC l.c -lm", "LIBRARY_PATH=lib1 $CC -fuse-ld=bfd l.c -lw", "LIBRARY_PATH=lib2 $CC -shared -fPIC l.c -lw -o p.so && gcc -c none.c && ld -r none.o -o p", "LIBRARY_PATH=lib1:lib2 $CC -B lib3 l.c -lw"]
for line, *told in each(NAMED, [MAKE + line + ' -o p > said 2>&1; n=$?; [ $n = 0 ] && { ./p; echo "ends with $?"; }; exit $n' if "-shared" not in line else MAKE + line + " > said 2>&1; nm p.so | grep -c ' T which'" for line in FOR_LIBRARIES], NPKCEE, "gcc", "clang-20"):
    check(line[len(MAKE):], told[0][:2] == told[1][:2] and (told[0][:2] == told[2][:2] or "-B lib3" in line), f"\n  npkcee  {told[0][:3]} {told[0][3].get('said')}\n  others  {told[1][:3]} {told[2][:3]}")
for line, *told in each(NAMED, [f"chmod +x bin/*; COMPILER_PATH={where} $CC {options}none.c -o p" for where in ("bin", "$PWD/bin", "no/such:bin", "no/such", "") for options in ("", "-fuse-ld=bfd ", "-B no/such ", "-c ")] + ["chmod +x bin/*; mkdir other; cp bin/ld other; sed -i s/their/own/ other/ld; COMPILER_PATH=bin $CC -B other none.c -o p"], NPKCEE, "clang-20"):
    check(line, told[0][0] == told[1][0] == 0 and told[0][2] == told[1][2] and ("their" in told[0][2] or "no/such " in line or "PATH= " in line or "-c" in line or "own ld" in told[0][2]), f"\n  npkcee  {told[0][:3]}\n  Clang   {told[1][:3]}")
for line, *told in each(NAMED, ["chmod +x bin/*; COMPILER_PATH=bin $CC " + options + "none.c -o p" for options in ("", "-c ", "-fuse-ld=bfd ")], NPKCEE + " -fno-integrated-as", "gcc"):
    check("with an assembler: " + line, told[0][0] == told[1][0] == 0 and told[0][2] == told[1][2] and "their as" in told[0][2], f"\n  npkcee  {told[0][:3]}\n  GCC     {told[1][:3]}")
for line, *told in each(NAMED, [MAKE + line for line in ("LIBRARY_PATH=lib1:lib2 $CC -print-file-name=libw.a", "LIBRARY_PATH=no/such:$PWD/lib2 $CC -print-file-name=libw.a", "chmod +x bin/*; COMPILER_PATH=$PWD/bin $CC -print-prog-name=ld", "chmod +x bin/*; COMPILER_PATH=$PWD/bin $CC -print-prog-name=as")], NPKCEE, "gcc"):
    check(line[len(MAKE):], told[0][:2] == told[1][:2] and told[0][0] == 0, f"\n  npkcee  {told[0][:3]}\n  GCC     {told[1][:3]}")

# Two more variables ask for a rule where no option does. It goes after what's in the file already, as with GCC. (Clang doesn't have them.)
RULED = {**{n: FILES[n] for n in ("a.c", "b h.h", "sub/c.h", "o.c", "wrong.c", "start.S")}, "sub/d.c": '#include "c.h"\nint d;\n', "miss.c": '#include "sub/c.h"\n#include "nothing.h"\nint x;\n', "old.i": '# 1 "old.c"\n# 1 "h.h" 1\n# 2 "old.c" 2\nint x;\n', "s.s": "s: ret\n", "x.d": "was: here\n",
         **{f"j{n}.c": f'#include "sub/c.h"\nint j{n};\n' for n in range(40)}}
FOR_RULES = [f"{name}{where} $CC {words}" for name in ("DEPENDENCIES_OUTPUT=", "SUNPRO_DEPENDENCIES=") for where, given in (
    ("x.d", ("-c a.c", "-c a.c -o sub/z.o", "-c a.c o.c sub/d.c", "a.c o.c -o prog", "-c ./a.c", "-E a.c -o e.i", "-S a.c", "-S a.c -o -", "-fsyntax-only a.c", "-c a.c -MP", "-c a.c -MF y.d", "-c a.c -MT z", "-c a.c -MF y.d -MT z -MP", "-c a.c -include o.c", "-c start.S", "-E start.S", "-c s.s", "-c old.i",
             "-c wrong.c", "-c miss.c", "-c a.c -save-temps=obj -w -o b.o", "-MM a.c", "-MMD -c a.c", "-MM -MMD a.c -o b.o", "-MD -MF y.d -c a.c", "-c a.c -Wp,-MMD,y.d", "-c -MG miss.c", "-dumpmachine")), ("y.d", ("-c a.c", "-c a.c o.c", "a.c start.S -o prog")), ("'x.d all'", ("-c a.c", "-c a.c o.c", "-c a.c -MT z -MQ 'q$'", "-MMD -c a.c")),
    ("'x.d a b$c'", ("-c a.c",)), ("-", ("-c a.c", "-c a.c o.c")), ("'- all'", ("-c a.c",)), ("no/such/x.d", ("-c a.c", "-fsyntax-only a.c")), ("' all'", ("-c a.c",)), ("sub", ("-c a.c",)), ("/dev/full", ("-c a.c",)), ("/dev/null", ("-c a.c",)), ("$PWD/sub/x.d", ("-c a.c",)))
    for words in given] + ["export DEPENDENCIES_OUTPUT=y.d; $CC -c a.c && $CC -c a.c && $CC -c o.c", "DEPENDENCIES_OUTPUT=y.d SUNPRO_DEPENDENCIES=x.d $CC -c a.c", "DEPENDENCIES_OUTPUT=y.d CPATH=sub $CC -c -include c.h a.c", "umask 027; DEPENDENCIES_OUTPUT=y.d $CC -c a.c; stat -c %a y.d"]
def rules_in_order(text):
    """Which of the program's own files each rule is about. GCC always has a header of the system's, <stdc-predef.h>, and so it has rules with nothing else."""
    return [(sorted(target.split()), own) for line in text.replace("\\\n", " ").split("\n") for target, (own, _) in rules(line).items() if own]


for line, mine, gcc in each(RULED, FOR_RULES, NPKCEE, "gcc"):
    # GCC reads what -save-temps left once more, and has a second rule for that.
    told = [(t[0] == 0, rules_in_order(t[1]) if "=- " in line or "- all" in line else t[1][-4:] if "stat" in line else "", [n for n in t[3] if not n.endswith(".d")],
             {n: made for n, w in t[3].items() if n.endswith(".d") for made in [[r for r in rules_in_order(w.decode()) if r not in ((["was"], ["here"]), (["b.o"], ["b.i"]))]] if made}) for t in (mine, gcc)]
    check(line, told[0] == told[1] and mine[3].get("x.d", b"was: here\n").startswith(b"was: here\n"), f"\n  npkcee  {told[0]} {mine[2]}\n  GCC     {told[1]} {gcc[2]}")
for line, wanted in ("DEPENDENCIES_OUTPUT= $CC -c a.c", ["a.o"]), ("DEPENDENCIES_OUTPUT= SUNPRO_DEPENDENCIES=y.d $CC -c a.c", ["a.o", "y.d"]), ("DEPENDENCIES_OUTPUT='y.d ' $CC -c a.c", ["a.o", "y.d"]), ("DEPENDENCIES_OUTPUT=y.d $CC -### -c a.c", []), ("DEPENDENCIES_OUTPUT=a.c $CC -c a.c", None):
    code, out, err, new = comes_of(RULED, NPKCEE, line)
    check(line, code == (wanted is None) and sorted(new) == (wanted or []) and ("y.d" not in new or new["y.d"].startswith(b"a.o: ")) and (code == 0 or 'the rule for make would go in "a.c"' in err), f"{code} {err!r} {new}")
for name in "DEPENDENCIES_OUTPUT", "SUNPRO_DEPENDENCIES":
    told = [comes_of(RULED, k, name + "=y.d $CC -c a.c")[3].get("y.d", b"").decode() for k in (NPKCEE, "gcc")]
    check("the system's headers with " + name, all(("/stdio.h" in t) == ("SUNPRO" in name) and "b\\ h.h" in t for t in told), str(told))
# Many at once, as with `make -j`: no rule gets into another one.
code, out, err, new = comes_of(RULED, NPKCEE, "export DEPENDENCIES_OUTPUT=x.d; ls j*.c | xargs -P 8 -n 1 $CC -c")
check("rules from many at once", code == 0 and sorted(new.get("x.d", b"").decode().split("\n")) == sorted(["", "was: here"] + [f"j{n}.o: j{n}.c sub/c.h" for n in range(40)]), f"{code} {err!r} {new.get('x.d')}")

# Folders for headers that come after the system's own, and those of another system: the same headers are found as with GCC and Clang.
PLACES = {f"{place}/{name}.h": f"int {place.split('/')[0]}_{name};\n" for place, names in
          (("first", ("which", "next")), ("after", ("which", "next", "alone", "string")), ("other/usr/include", ("which",)), ("root/usr/include", ("which", "string", "stdio")), ("root/usr/local/include", ("local", "which")),
           ("root/usr/include/x86_64-linux-gnu", ("machine", "string")), ("root/opt/include", ("odd", "which")), ("here", ("which", "alone"))) for name in names}
PLACES["first/next.h"] += "#if __has_include_next(<next.h>)\n#include_next <next.h>\n#endif\n"
PLACES["all.c"] = "".join(f"#if __has_include({name})\n#include {name}\n#endif\n" for name in ("<which.h>", '"which.h"', "<next.h>", "<alone.h>", "<string.h>", "<local.h>", "<machine.h>", "<odd.h>"))
PLACES.update({"one.c": "#include <alone.h>\n#include <which.h>\nint main(void) { return 0; }\n", "after/twice.h": "#define TWICE 1\n#define TWICE 2\n", "twice.c": "#include <twice.h>\nint x;\n", "none.c": "#include <stddef.h>\nint x;\n"})
WAYS = ["-idirafter after", "-idirafterafter", "-I first -idirafter after", "-idirafter after -I first", "-idirafter after -isystem first", "-isystem first -idirafter after", "-idirafter after -I after", "-isystem after -idirafter after", "-idirafter after -idirafter first",
        "-idirafter first -idirafter after", "-idirafter after -idirafter after", "-idirafter after -idirafter ./after/ -I first", "-nostdinc -idirafter after", "-iquote here -idirafter after", "-iquote after -idirafter after", "-idirafter no/such -idirafter after",
        "--sysroot=root", "--sysroot root", "--sysroot=root/", "-isysroot root", "-isysrootroot", "--sysroot=other -isysroot root", "-isysroot root --sysroot=other", "--sysroot=root --sysroot=other", "-isysroot other -isysroot root", "--sysroot=/", "--sysroot=no/such", "--sysroot=root -nostdinc",
        "--sysroot=root -I first -idirafter after", "--sysroot=root -I=/opt/include", "--sysroot=root '-I$SYSROOT/opt/include'", "--sysroot=root -isystem =/opt/include", "--sysroot=root -idirafter =/opt/include", "--sysroot=root -iquote =/opt/include", "-isysroot root -I=/opt/include",
        "-isysroot root -idirafter '$SYSROOT/opt/include'", "--sysroot=root -Iopt/include", "--sysroot=root -I/opt/include"]
for line, *told in each(PLACES, [f"$CC -E -P {ways} all.c" for ways in WAYS], NPKCEE, "gcc", "clang-20"):
    told = told[:2 if "-isysroot" in line or "$SYSROOT" in line else 3]                # Clang only knows these for a Mac
    names = [re.findall(r"\bint ((?:first|after|other|root|here)_\w+);", t[1]) for t in told]
    check(line, all((t[0], n) == (0, names[0]) for t, n in zip(told, names)) and (names[0] or "no/such" in line or "=/ " in line or line.split()[3:5] == ["--sysroot=root", "-nostdinc"]), str(names))
check("--include-directory-after", comes_of(PLACES, NPKCEE, "$CC -E -P --include-directory-after=after all.c")[1] == comes_of(PLACES, NPKCEE, "$CC -E -P -idirafter after all.c")[1])
# What's in those counts as the system's: -MMD leaves it out, and there are no warnings about it. As GCC, and unlike Clang, npkcee reads
# <stdc-predef.h> before the file, where there's one.
for line, *told in each(PLACES, [f"$CC {how} {ways} one.c" for how in ("-MM", "-M", "-MMD -MF rule -c", "-MD -MF rule -c") for ways in ("-I after", "-idirafter after", "--sysroot=root -idirafter after", "--sysroot=root/ -isystem =/opt/include -I after")], NPKCEE, "clang-20", "gcc"):
    texts = [t[1] + t[3].get("rule", b"").decode() for t in told]
    found = [(t[0], {target: own for target, (own, _) in rules(text).items()}, "/stdc-predef.h" in text) for t, text in zip(told, texts)]
    check(line, found[0] == (*found[1][:2], found[2][2]) and found[0][0] == 0 and len(found[0][1]) == 1, str(found))
for line, *told in each(PLACES, [f"$CC -c {ways} twice.c" for ways in ("-I after", "-isystem after", "-idirafter after", "-idirafter after -Werror")], NPKCEE, "gcc", "clang-20"):
    said = [(t[0], "TWICE" in t[2]) for t in told]
    check(line, said[0] == said[1] == said[2] and said[0] == (0, "-I" in line), str(said))
check("npkcee's own headers with --sysroot", [t[0] for t in (comes_of(PLACES, NPKCEE, f"$CC -c --sysroot={root} none.c") for root in ("root", "no/such"))] == [0, 0])

# What's linked with is another system's too, and nothing of this one's but GCC's own files. These are laid out as Debian's and Fedora's are.
SYSTEMS = tempfile.mkdtemp(prefix="npkcee-command-")
FROM = "/usr/lib/x86_64-linux-gnu/"
for name, libs in ("debian", FROM[1:]), ("fedora", "usr/lib64/"):
    root = SYSTEMS + "/" + name + "/"
    for place in "usr/lib", "usr/lib64", "usr/include", "opt", libs:
        os.makedirs(root + place, exist_ok=True)
    os.symlink("usr/lib", root + "lib")
    os.symlink("usr/lib64", root + "lib64")
    for f in "crt1.o", "Scrt1.o", "rcrt1.o", "crti.o", "crtn.o", "libc.a", "libc_nonshared.a", "libc.so.6", "libgcc_s.so.1":
        shutil.copy(FROM + f, root + libs + f)
    shutil.copy(FROM + "ld-linux-x86-64.so.2", root + "usr/lib64/")
    with open(FROM + "libc.so") as script, open(root + libs + "libc.so", "w") as f:
        f.write(script.read().replace(FROM, "/" + libs))
    with open(root + "usr/include/only.h", "w") as f:
        f.write("int printf(const char *, ...);\nint only(void);\n")
    with open(root + "only.c", "w") as f:
        f.write("int only(void) { return 42; }\n")
    for library in libs + "libonly.a", "opt/libodd.a":
        run(root, "gcc", "-c", "only.c")
        run(root, "ar", "rc", library, "only.o")
ONLY = {"p.c": '#include <only.h>\nint main(void) { return printf("%d\\n", only()) < 0; }\n', "l.c": "#include <only.h>\nint all(void) { return only(); }\n"}
GCCS = os.path.dirname(run("/", NPKCEE, "-print-libgcc-file-name")[1].strip()) + "/"
LINES = [f"$CC --sysroot={SYSTEMS}/{name} {ld} {how} -Wl,-t -o out && {{ [ ! -s out ] || echo RUNS; ./out; }}" for name in ("debian", "fedora") for ld in ("", "-fuse-ld=bfd")
         for how in ("p.c -lonly", "-O2 -g p.c -lonly", "-static p.c -lonly", "-static-pie p.c -lonly", "-no-pie p.c -lonly", "-static-libgcc p.c -lonly", "p.c -L=/opt -lodd", "'-L$SYSROOT/opt' p.c -lodd", f"-L{SYSTEMS}/{name}/opt p.c -lodd")]
LINES += [f"$CC --sysroot {SYSTEMS}/{name}/ {ld} {how} -Wl,-t -o out" for name in ("debian", "fedora") for ld in ("", "-fuse-ld=bfd") for how in ("-shared -fPIC l.c -lonly", "-r l.c", "-nostdlib -shared l.c")]
for line, (code, out, err, found) in each(ONLY, LINES, NPKCEE):
    read = {re.sub(r"\(.*", "", word) for word in out.replace("RUNS", " ").split() if "/" in word}
    outside = [p for p in read if not p.lstrip("(").startswith((SYSTEMS, GCCS, tempfile.gettempdir() + "/npkcee-"))]
    fine = code == 0 and "out" in found and outside == [] and len(read) > (0 if "-r " in line or "-nostdlib" in line else 6) and (out.endswith("RUNS\n42\n") or "./out" not in line)
    check(line.replace(SYSTEMS, "HERE"), fine, f"{code} {outside} {out[-300:]!r} {err[:300]!r}")
# One where the C library is musl, laid out as Alpine's. There's nothing in these files, so this is only what the linker is told.
ALPINE = {"p.c": "int main(void) { return 0; }\n", **{"musl/usr/lib/" + f: "" for f in ("crt1.o", "Scrt1.o", "rcrt1.o", "crti.o", "crtn.o", "libc.a", "libc.so")}, "musl/usr/include/stdio.h": ""}
for how, start in ("", "Scrt1.o"), ("-static", "crt1.o"), ("-static-pie", "rcrt1.o"):
    code, out, err, found = comes_of(ALPINE, NPKCEE, f"$CC --target=x86_64-linux-musl --sysroot=musl {how} -### p.c -o p")
    words = shlex.split(" ".join(err.splitlines()[3:])) if code == 0 else []
    fine = words and all(f"musl/usr/lib/{f}" in words for f in (start, "crti.o", "crtn.o")) and "-Lmusl/usr/lib" in words and "musl/usr/include" in words and [w for w in words if re.match(r"(-L)?/usr/(lib|include)/(x86_64|std)", w)] == []
    check(f"musl's own system {how}", fine and ("/lib/ld-musl-x86_64.so.1" in words) == (how == ""), err)
# Where there's no C library that's said, and only when a program needs one.
NOWHERE = 'npkcee: there\'s no C library to link with in "{}": none of its usual folders has a crti.o\n'
for line, says_so in ("$CC --sysroot=root none.c -o p", "root"), ("$CC --sysroot=no/such none.c -o p", "no/such"), ("$CC --sysroot=root -c none.c", ""), ("$CC -isysroot root one.c -idirafter after -o p", ""), ("$CC --sysroot=root -nostdlib -shared none.c -o p", ""):
    code, out, err, found = comes_of(PLACES, NPKCEE, line)
    check(line, (code, err) == ((1, NOWHERE.format(says_so)) if says_so else (0, "")) and bool(found) == (says_so == ""), f"{code} {err!r} {list(found)}")
for option in "--sysroot", "-isysroot", "-idirafter":
    code, out, err, found = comes_of(PLACES, NPKCEE, "$CC -c none.c " + option)
    check(option + " and nothing after it", code == 2 and err == f'npkcee: "{option}" needs something after it\n' and found == {}, f"{code} {err!r}")
# What it answers is about that system too.
for words, wanted in (("-print-sysroot", f"{SYSTEMS}/fedora"), ("-print-file-name=libc.a", f"{SYSTEMS}/fedora/usr/lib64/libc.a"), ("-print-file-name=crti.o", f"{SYSTEMS}/fedora/usr/lib64/crti.o"), ("-print-file-name=libonly.a", f"{SYSTEMS}/fedora/usr/lib64/libonly.a"),
                      ("-print-file-name=nothing.a", "nothing.a"), ("-print-libgcc-file-name", GCCS + "libgcc.a")):
    told = run(SYSTEMS, NPKCEE, f"--sysroot={SYSTEMS}/fedora", *words.split())
    check(words + " with --sysroot", told[:2] == (0, wanted + "\n"), str(told))
check("-print-search-dirs with --sysroot", f":{SYSTEMS}/fedora/usr/lib64/:" in run(SYSTEMS, NPKCEE, f"--sysroot={SYSTEMS}/fedora", "-print-search-dirs")[1])
shutil.rmtree(SYSTEMS)

# What a #warning says is told of the system's headers too, where glibc has it for macros that no longer do anything. -Wno-cpp keeps it away.
# As with GCC, but for one thing: there it takes -Werror=cpp to make it an error, since glibc has some of it for compilers as old as npkcee says it is.
CAREFUL = {"own.c": "#warning careful\nint x;\n", "in.c": "#include <careful.h>\nint x;\n", "sys/careful.h": "#warning careful\n", "old.c": "#define _BSD_SOURCE 1\n#include <features.h>\nint x;\n"}
for line, *told in each(CAREFUL, [f"$CC {options} -c {what}" for what in ("own.c", "-I sys in.c", "-isystem sys in.c", "-idirafter sys in.c", "old.c") for options in ("", "-w", "-Wall -Wextra", "-Wno-cpp", "-Wno-cpp -Wall", "-Wno-cpp -Wcpp", "-Werror", "-Werror -Wno-cpp", "-Wno-error=cpp -Werror",
                                                                         "-Werror=cpp", "-Werror=cpp -Wno-error", "-Werror=cpp -Wno-error=cpp", "-Werror=cpp -Wno-cpp", "-Wno-cpp -Werror=cpp", "-Werror=cpp -w")], NPKCEE, "gcc"):
    said = [(t[0], re.findall(r"(warning|error): #warning", t[2])) for t in told]
    check(line, said[0] == ((0, ["warning"]) if line.startswith("$CC -Werror -c") and "own.c" not in line and "-I sys" not in line else said[1]) and len(said[1][1]) < 2, str(said))
for line, *told in each({"x.c": "#include <string.h>\nvoid f(char *to) { strcpy(to, \"x\"); }\n"}, [f"$CC -O2 -Werror -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE={level} -c x.c" for level in (2, 3)], NPKCEE, "gcc"):
    check(line, [t[0] for t in told] == [0, 0], str(told[0][:3]))

# What the -W options and #pragma GCC diagnostic say of a warning, of a mistake that C had room for once, and of a #warning: on each line the same as with GCC. X is its
# name there, W a line that has it, and each other word a #pragma. tests/diagnostics.py has many more, at random.
def kinds(name, err):
    """What's said of which lines of a file: E is an error, and w a warning."""
    found = {}
    for m in re.finditer(r"^(?:\./)?%s:(\d+):\d+: (?:fatal )?(warning|error): " % re.escape(name), err, re.M):
        found.setdefault(int(m[1]), []).append("w" if m[2] == "warning" else "E")
    return found
MISTAKE = {"shift-count-overflow": "int f%d(void) { return 1 << 40; }", "int-conversion": "int *v%d = 5;", "cpp": "#warning %d"}
SAID = [("", "W ignored W warning W error W"), ("", "W push ignored W pop W"), ("", "push error W push ignored W pop W pop W pop W"), ("", "ignored W pop W"), ("-Werror", "W push warning W pop W ignored W"), ("-Werror=X", "W push warning W pop W ignored W"),
        ("-Wno-X", "W push warning W pop W push error W pop W"), ("-Wno-error=X", "W error W ignored W pop W"), ("-w", "W warning W error W"), ("-Werror", "push pop W")]
SAID += [(options, "W") for options in ("-w -Werror=X", "-w -Werror", "-Werror -Wno-error=X", "-Wno-error=X -Werror", "-Wno-X -Werror=X", "-Werror=X -Wno-X", "-Werror=X -Wno-error=X", "-Wno-error=X -Werror=X", "-Werror=X -WX", "-Wno-X -Wno-error=X",
                                        "-Wno-error=X -Wno-X", "-Wno-X -WX", "-Wno-error=X -WX", "-Werror=X -Wno-X -WX", "-Werror=X -Wno-error", "-Werror -Wno-error", "-Wno-error -Werror", "-Wno-X -Wall", "-Wno-X -Werror", "-WX", "-Wall")]
sayings = {}
for name, line in MISTAKE.items():
    for i, (options, words) in enumerate(SAID):
        text = "\n".join(line % n if w == "W" else "#pragma GCC diagnostic " + w + ("" if w in ("push", "pop") else f' "-W{name}"') for n, w in enumerate(words.split())) + "\n"
        sayings[f"{name}.{i}.c"] = (options.replace("X", name), text)
# A name counts for more than a group that it's in. To ignore a group with a #pragma does nothing to what's in it.
CALL = "void f(void) { nosuch(); }\n"
for i, options in enumerate(("-Wno-implicit-function-declaration -Wall", "-Wall -Wno-implicit-function-declaration", "-Wno-implicit -Wall", "-Wno-implicit-function-declaration -Wimplicit", "-Wno-all", "-Wno-all -Wimplicit", "-Wno-implicit -Wimplicit-function-declaration")):
    sayings[f"group.{i}.c"] = (options, CALL)
for i, says in enumerate(('ignored "-Wimplicit"', 'ignored "-Wall"', 'warning "-Wimplicit"', 'warning "-Wall"')):
    sayings[f"group.p.{i}.c"] = ("", f"#pragma GCC diagnostic {says}\n" + CALL)
# How it's written, and what's no way to: that's told, and has no effect.
SHIFT = "int f(void) { return 1 << 40; }\n"
QUOTED = '"-Wshift-count-overflow"'
for i, says in enumerate(("", " silence", f" fatal {QUOTED}", " ignored", " ignored -Wshift-count-overflow", ' ignored "Wshift-count-overflow"', ' ignored "shift-count-overflow"', ' ignored "-Wno-shift-count-overflow"', ' warning "-Wno-shift-count-overflow"', ' ignored "-O2"',
                          ' ignored "-w"', ' warning "-Werror=shift-count-overflow"', ' error "-Werror"', ' ignored ""', f" ignored ({QUOTED})", f" ignored L{QUOTED}", " ignored NAME", f" ignored {QUOTED} more", ' ignored "-Wshift-count" "-overflow"', " push more", " pop more",
                          f"\n#pragma clang diagnostic ignored {QUOTED}", f' push\n_Pragma("GCC diagnostic ignored \\"-Wshift-count-overflow\\"")', f" push\n#define ignored error\n#pragma GCC diagnostic ignored {QUOTED}", f' ignored {QUOTED}\n#include "again.h"')):
    sayings[f"way.{i}.c"] = ("", f"#define NAME {QUOTED}\n#pragma GCC diagnostic{says}\n{SHIFT}#pragma GCC diagnostic pop\nint g(void) {{ return 1 << 40; }}\n")
HUSH = '#define HUSH(x) _Pragma("GCC diagnostic push") _Pragma("GCC diagnostic ignored \\"-Wshift-count-overflow\\"") x _Pragma("GCC diagnostic pop")\n'
sayings["macro.c"] = ("", HUSH + "int f(void) { int a = 1 << 40;\nHUSH(int b = 1 << 40;)\nint c = 1 << 40;\nHUSH(return a + b + c + (1 << 40);)\nreturn 1 << 40; }\n")
sayings["vendor.c"] = ("", '#pragma GCC diagnostic ignored_attributes "vendor::x,other::"\n[[vendor::x]] int a;\n[[vendor::y(1, 2)]] int b;\n[[other::x]] int c;\n[[nosuch]] int d;\nint e __attribute__((nosuch));\n#pragma GCC diagnostic ignored_attributes\n'
                       '#pragma GCC diagnostic ignored_attributes "vendor"\n#pragma GCC diagnostic ignored_attributes "vendor::x other::y"\n#pragma GCC diagnostic ignored_attributes ":::"\n')
for i, options in enumerate(("-Wno-attributes", "-Wno-attributes=vendor::x", "-Wno-attributes=vendor::", "-Wno-attributes=vendor::x,gnu::nosuch", "-Wno-attributes=__vendor__::y,gnu::", "-Wno-attributes=__gnu__::__nosuch__", "-Werror=attributes")):
    sayings[f"vendor.{i}.c"] = (options, "[[vendor::x]] int a;\n[[vendor::y(1, 2)]] int b;\n[[gnu::nosuch]] int c;\n[[nosuch]] int d;\nint e __attribute__((nosuch));\n[[__vendor__::__x__]] int f;\nint g __attribute__((__nosuch__, other));\n")
said_in = {name: text for name, (_, text) in sayings.items()} | {"again.h": '#warning\n#pragma GCC diagnostic push\n#pragma GCC diagnostic ignored "-Wcpp"\n#warning\n#pragma GCC diagnostic pop\n#warning\n'}
line_of = {f"$CC {options} -c {name}": name for name, (options, _) in sayings.items()}
for line, *told in each(said_in, line_of, NPKCEE, "gcc"):
    came = [(t[0], kinds(line_of[line], t[2]), kinds("again.h", t[2])) for t in told]
    check(line + " " + repr(said_in[line_of[line]]), came[0] == came[1], f"\n  npkcee  {came[0]} {told[0][2]}\n  GCC     {came[1]}")
# -E follows them for what the preprocessor finds, and passes them on, so that what's preprocessed says the same again.
PASSED = '#warning a\n#pragma GCC diagnostic push\n#pragma   GCC diagnostic ignored "-Wcpp"\n#warning b\n_Pragma("GCC diagnostic error \\"-Wcpp\\"") int a;\n#warning c\n#pragma GCC diagnostic pop\n#pragma GCC diagnostic ignored "-Wshift-count-overflow"\nint f(void) { return 1 << 40; }\n#pragma GCC diagnostic pop\nint g(void) { return 1 << 40; }\n'
for line, *told in each({"e.c": PASSED, "saved/e.c": PASSED.replace("diagnostic error", "diagnostic warning")}, ["$CC -E e.c", "$CC -E -P e.c", "$CC -E e.c -o e.i 2> no; $CC -c e.i", "cd saved; $CC -save-temps -Wno-cpp -c e.c", "$CC -MM e.c"], NPKCEE, "gcc"):
    came = [(t[0], kinds("e.c", t[2]), [m.split() for m in re.findall(r"#pragma.*", t[1])]) for t in told]
    check(line, came[0] == came[1], f"\n  npkcee  {came[0]} {told[0][2]}\n  GCC     {came[1]}")
# What's only found when the file has ended goes by its line all the same. This one has a name with Clang alone.
for line, *told in each({"last.c": 'int a[];\n#pragma GCC diagnostic push\nint b[];\n#pragma GCC diagnostic ignored "-Wtentative-definition-array"\nint c[];\n#pragma GCC diagnostic error "-Wtentative-definition-array"\nint d[], e[];\n#pragma GCC diagnostic pop\nint g[];\n'}, ["$CC -c last.c", "$CC -Werror -c last.c", "$CC -Wno-tentative-definition-array -c last.c"], NPKCEE, "clang-20"):
    came = [(t[0], {n: sorted(k) for n, k in kinds("last.c", t[2]).items()}) for t in told]
    check(line, came[0] == came[1], str(came))
# Every name that GCC or Clang has for one of these is a name for npkcee's warning too.
CASES = ["#if 0\n#endif x", "#if 0\n#else x\n#endif", "#undef A b", "#include <stddef.h> x", "#define A 1\n#define A 2", '#define __FILE__ "x"', "int a = 'ab';", "int a = 'abcd';", 'const char *p = "\\q";', "unsigned long a = 9999999999999999999;", "#if 0\n#endif\nint a; ' x;", "int f(void) { return 1 << -1; }",
         "int f(int x) { return x << -1; }", "int f(int x) { return x >> 40; }", "int f(void) { return 1 / 0; }", "int f(void) { return 2147483647 + 1; }", "int a = 1e10;", "struct { int b : 2; } s = { 9 };", "int f(int *p, char *q) { return p < q; }", "int f(int *p) { return p == 5; }",
         "void *f(int c, int *p, char *q) { return c ? p : q; }", "int *f(int c, int *p) { return c ? p : 5; }", "void f(char *); void g(const char *p) { f(p); }", "const int x[2]; int (*q)[2] = &x;", "void f(int *); void g(char *p) { f(p); }", "void f(int *); void (*p)(char) = f;", "int a[1] = { 1, 2 };", "int a = { 1, 2 };",
         "struct { int x; } a = { 1, 2 };", 'char a[2] = "abcd";', "const char *p = __func__;", "int a __attribute__((nosuch));", "[[nosuch]] int a;", "[[vendor::x]] int a;", "void *f(int) __attribute__((alloc_size(0)));", "int a[];", "void f(void) { nosuch(); }", "void f(void) { return 1; }", "int f(void) { return; }", "#warning x",
         'void f(void) __asm__("g");\n#pragma redefine_extname f h', "#pragma pack(3)", "#pragma pack(nonsense)", "#pragma pack(pop)", "#pragma pack(1) more", "#pragma GCC visibility pop", '#pragma GCC warning "x"', "#pragma message", "#pragma GCC system_header", "#pragma GCC diagnostic nosuch"]
cases = {f"c{i}.c": text + "\n" for i, text in enumerate(CASES)}
names = {}
for line, *told in each(cases, [f"$CC -std=gnu17 -fsyntax-only {c}" for c in cases], "gcc", "clang-20"):
    names[line.split()[-1]] = sorted({n for t in told for n in re.findall(r"\[-W([^\],]*)(?:,-W[^\]]*)?\]$", t[2], re.M)} - {"implicit-int", "unknown-pragmas"})
check("the names of warnings", all(names.values()) and len({n for ns in names.values() for n in ns}) > 30, str([cases[c] for c in names if not names[c]]))
for line, told in each(cases, [f"$CC -std=gnu17 -fsyntax-only {way}{n} {c}" for c in cases for n in names[c] for way in ("-W", "-Wno-", "-Werror=")], NPKCEE):
    count_of = len(re.findall(r" (?:warning|error): ", told[2]))
    mine = "' x" in cases[line.split()[-1]]                                 # there the rest of the line is wrong too
    check(f"{line} {cases[line.split()[-1]]!r}", (told[0] == 1 and "error: " in told[2]) if "-Werror=" in line else count_of == (2 if mine else 0) if "-Wno-" in line else count_of == (3 if mine else 1), str(told))
# #pragma GCC dependency "file": is that one newer than this?
OLD_AND_NEW = {"a.c": '#pragma GCC dependency "newer.h"\n#pragma GCC dependency "newer.h" run make "again"\n#pragma GCC dependency "older.h" not said\n#pragma GCC dependency <newer.h>\n#include "sub/h.h"\nint x;\n', "newer.h": "", "older.h": "", "sub/near.h": "", "sub/h.h": '_Pragma("GCC dependency \\"near.h\\"")\n',
               "none.c": '#pragma GCC dependency "none.h"\nint x;\n', "bad.c": '#pragma GCC dependency\n#pragma GCC dependency newer.h\n#define N "newer.h"\n#pragma GCC dependency N\nint x;\n'}
for line, *told in each(OLD_AND_NEW, ["touch -d 2001-01-01 older.h; touch -d 2040-01-01 newer.h sub/near.h; $CC -I. " + options for options in ("-c a.c", "-Werror -c a.c", "-w -c a.c", "-E a.c", "-MM a.c", "-c bad.c", "-w -c bad.c", "-c none.c", "-MM none.c")], NPKCEE, "clang-20", "gcc"):
    came = [(t[0], kinds("a.c" if "a.c" in line else "bad.c" if "bad.c" in line else "none.c", t[2]), kinds("sub/h.h", t[2]), "dependency" in t[1]) for t in told]
    if came[2][1].get(2) == ["w", "w"] or came[2][1].get(2) == ["E", "E"]:       # GCC says the text by itself, and so does npkcee
        came[1][1][2] = came[2][1][2]
    check(line, came[0] == came[1] and (came[0] == came[2] or "none.c" in line), f"\n  npkcee  {came[0]} {told[0][2]}\n  others  {came[1:]}")

# -MG: a header that isn't there yet is in the rule, by the name that it's asked for by, since make can make it. As with GCC. With -MM one in <>
# counts as the system's, and it doesn't matter whether that's there.
MISSING = {"quote.c": '#include "made.h"\nint x;\n', "angle.c": "#include <made.h>\nint x;\n", "deep.c": '#include "sub/made.h"\n#include "sub/there.h"\nint x;\n', "sub/there.h": '#include "also.h"\n#include "./near.h"\n', "sub/near.h": "",
           "next.c": '#include "sub/n.h"\nint x;\n', "sub/n.h": '#include_next "n.h"\n#include_next <m.h>\n', "macro.c": '#define H "of_macro.h"\n#include H\n#define A <angle.h>\n#include A\nint x;\n', "error.c": '#include "made.h"\n#error no\nint x;\n',
           "has.c": '#if __has_include("made.h")\n#include "one.h"\n#else\n#include "other.h"\n#endif\n#if defined MADE\n#error made\n#endif\nint x;\n', "embed.c": 'int a[] = {\n#embed "made.bin"\n};\n', "twice.c": '#include "made.h"\n#include "made.h"\n#include "b.h"\nint x;\n',
           "path.c": '#include "/no/such.h"\n#include "../up.h"\n#include "a b.h"\n#include "$d.h"\nint x;\n', "use.c": '#include "made.h"\nMADE_TYPE x = 1;\n#if MADE_VALUE > 3\n#include "big.h"\n#endif\n', "uses.c": '#include <stddef.h>\n#include "made.h"\nmade_t f(void) { return 0; }\n',
           "start.S": '#include "made.h"\n.globl x\nx: ret\n', "plain.c": "int x;\n", "import.c": '#import "made.h"\nint x;\n', "bad.c": '#include "made.h"\n#include nothing\n#if 1 +\n#endif\nint x;\n', "in_sys.c": "#include <sys_there.h>\nint x;\n",
           "sys/sys_there.h": '#include "gone.h"\n#include <gone2.h>\n', "macros.h": "#define THERE 1\n#include \"sub/near.h\"\n", "windows.c": "#ifdef _WIN32\n#include <windows.h>\n#endif\n#include <windows.h>\nint x;\n"}
LINES = [f"$CC {how} {name}" for name in MISSING if name.endswith((".c", ".S")) for how in ("-MM -MG", "-M -MG", "-MM", "-M")]
# With -MD or -MMD as well it has to be there.
LINES += [f"$CC {how} -c -isystem sys {name}" for name in MISSING if name.endswith((".c", ".S")) for how in ("-MM -MMD", "-M -MD", "-MM -MMD -MG", "-M -MD -MG")]
LINES += ["$CC " + words for words in ("-MG -MM quote.c", "-MM -MG -MP quote.c", "-MM -MG -MP deep.c", "-MM -MG -MF rule quote.c", "-MM -MG -o rule quote.c", "-MM -MG -MT all quote.c", "-MM -MG -c quote.c", "-MM -MG -include made.h plain.c", "-M -MG -include made.h plain.c", "-MM -MG -imacros made.h plain.c",
          "-MM -MG quote.c plain.c", "-MM -MG -isystem sys in_sys.c", "-M -MG -isystem sys in_sys.c", "-MM -isystem sys in_sys.c", "-M -isystem sys in_sys.c", "-MM -MG -idirafter sys in_sys.c", "-MM -MG -I sub quote.c", "-M -MG -E quote.c", "-MM -MG -Werror quote.c", "-MM -MG -Wall -Wextra quote.c",
          "--user-dependencies --print-missing-file-dependencies quote.c", "--dependencies --print-missing-file-dependencies quote.c", "--write-user-dependencies -c plain.c", "--write-dependencies -c plain.c",
          # What -imacros names is what the program is made from too.
          "-MM -imacros macros.h plain.c", "-M -imacros macros.h plain.c", "-MMD -imacros macros.h -c plain.c", "-MMD -MP -imacros macros.h -include sub/near.h -c plain.c", "-MM -imacros sub/there.h plain.c")]
for line, *told in each(MISSING, LINES, NPKCEE, "gcc"):
    # With -M GCC has a header of the C library's in every rule.
    rule = [(t[0] == 0, {target: own for target, (own, _) in rules(t[1] + "".join(text.decode() for name, text in t[3].items() if name == "rule" or name.endswith(".d"))).items()}) for t in told]
    check(line, rule[0] == rule[1] and (rule[0][1] or not rule[0][0]) and (rule[0][0] or told[0][2]), f"\n  npkcee  {rule[0]} {told[0][2][:200]!r}\n  GCC     {rule[1]}")
# A program can't be made of what isn't there.
for line, *told in each(MISSING, [f"$CC {words}" for words in ("-MG -c quote.c", "-MG -c plain.c", "-MMD -MG -c quote.c", "-MG -E plain.c", "-MG plain.c -o p", "-Wp,-MD,x.d,-MG -c quote.c", "-MG -c start.S")], NPKCEE, "gcc"):
    check(line, told[1][0] != 0 and told[0][0] == 2 and told[0][2:] == ("npkcee: -MG is only for -M and -MM\n", {}), str(told))
# What it's for: make finds out what a program needs before that has ever been made.
MADE_FIRST = {"m.c": '#include "made.h"\nint main(void) { return MADE; }\n', "Makefile": "p: m.o\n\t$(CC) $^ -o $@\nm.o:\n\t$(CC) -c m.c\nmade.h:\n\techo '#define MADE 0' > $@\nrule: m.c\n\t$(CC) -MM -MG m.c > $@\ninclude rule\n"}
for compiler in NPKCEE, "gcc":
    code, out, err, found = comes_of(MADE_FIRST, compiler, 'make CC="$CC" && ./p && sed -i s/0/3/ made.h && touch -d "+2 seconds" made.h && make CC="$CC" && { ./p; [ $? = 3 ]; }')
    check(f"make makes a header, and what needs it ({os.path.basename(compiler)})", code == 0 and set(found) == {"made.h", "rule", "m.o", "p"}, f"{code} {out!r} {err!r}")

# -save-temps leaves what's between the source and what's made of it: the same files as with GCC since version 11, wherever they go.
SAVED = {"m.c": "#include <stddef.h>\nint other(void);\nint main(void) { return other(); }\n", "o.c": "int other(void) { return 0; }\n", "one.c": "#include <stddef.h>\n#define ZERO 0\nstatic const char all[] = \"all\";\nint main(void) { return all[0] == 'a' ? ZERO : 1; }\n",
         "start.S": "#define R ret\n.globl other\nother: xor %eax, %eax\nR\n.section .note.GNU-stack\n", "s.s": ".globl other\nother: xor %eax, %eax\nret\n.section .note.GNU-stack\n", "done.i": "int other(void) { return 0; }\n", "sub/one.c": "int main(void) { return 0; }\n", "sub/o.c": "int other(void) { return 0; }\n",
         "sub/s.s": ".globl g\ng: ret\n.section .note.GNU-stack\n", "a.b.c": "int main(void) { return 0; }\n", "a.c": "int main(void) { return 0; }\n", ".hid.c": "int main(void) { return 0; }\n", "one.out.c": "int main(void) { return 0; }\n", "s.p.s": ".globl z\nz: ret\n.section .note.GNU-stack\n",
         "noend": "int main(void) { return 0; }\n", "d/there": "", "err.c": "#include <stddef.h>\nint before;\n#error no\nint after;\n", "w.c": "#warning careful\nint main(void) { return 0; }\n", "e.c": "int main(void) { return x; }\n", "in.c": 'int main(void) { asm("nop"); return 0; }\n',
         "bad.c": 'int main(void) { asm("nosuch"); return 0; }\n'}
LINES = ["$CC -save-temps " + words for words in (
    "one.c", "one.c -o prog", "one.c -o prog.out", "one.c -o prog.exe", "one.c -o prog.x", "one.c -o d/prog", "one.c -o ./prog", "one.c -o d/../prog", "one.c -o a.out", "one.c -o d/a.out", "one.c -o one", "one.c -o one.exe", "one.c -o one.out", "one.c -o d/one", "one.c -lm -o one", "a.c", "a.c -o a", "a.c -o d/a",
    "one.out.c -o one.out", ".hid.c -o p", "a.b.c", "sub/one.c -o one", "sub/one.c -o d/one", "m.c o.c", "m.c o.c -o prog", "m.c o.c -o d/prog", "m.c o.c -o m", "o.c m.c -o m", "m.c start.S -o prog", "m.c s.s -o prog", "m.c done.i -o m", "m.c sub/o.c -o p", "one.c s.p.s -o p", "-x c noend -o p", "o.c -shared -fPIC -o libo.so",
    "-r o.c -o j.o", "-c one.c", "-c one.c -o x.o", "-c one.c -o ./x.o", "-c one.c -o d/x.o", "-c one.c -o d/x.tar.o", "-c one.c -o x", "-c one.c -o d/x", "-c one.c -o x.", "-c one.c -o .hidden", "-c one.c -o x.i", "-c one.c -o prog.exe", "-c .hid.c", "-c a.b.c", "-c sub/one.c", "-c sub/one.c -o d/one.o", "-c m.c o.c", "-c m.c sub/o.c o.c",
    "-c start.S", "-c start.S -o d/x.o", "-c s.s", "-c s.s -o x.o", "-c done.i", "-c done.i -o d/x.o", "-c one.c done.i s.s start.S", "-c -x cpp-output a.c", "-c -O2 -g one.c -o x.o", "-S one.c", "-S one.c -o x.s", "-S one.c -o d/x.asm", "-S one.c -o one.i", "-S done.i", "-E one.c", "-E one.c -o x.i", "-M one.c", "-MM -MF r one.c",
    "-MMD -MP -c one.c -o d/x.o", "-MD -MF y.d one.c -o prog", "-c one.c -o /dev/null", "one.c -o /dev/null", "-S one.c -o -", "-E one.c -o -", "-pipe -c one.c", "-c w.c", "-c err.c", "one.c -o prog -###", "-c one.c -o no/such/x.o")]
LINES += [f"$CC -save-temps={where} {words}" for where in ("obj", "cwd") for words in ("one.c", "one.c -o prog", "one.c -o d/prog", "one.c -o d/a.out", "one.c -o d/one", "sub/one.c -o d/one", "m.c o.c -o d/prog", "m.c start.S -o d/p", "-c one.c", "-c one.c -o d/x.o", "-c sub/one.c -o d/x", "-c m.c sub/o.c", "-c start.S -o d/x.o",
                                                                                     "-S one.c -o d/x.s", "-E one.c -o d/x.i", "-MMD -c one.c -o d/x.o", "one.c -o /dev/null", "-shared -fPIC o.c -o d/libo.so")]
LINES += ["$CC " + words for words in ("--save-temps -c one.c", "-save-temps=object -c one.c -o d/x.o", "-save-temps -save-temps=obj -c one.c -o d/x.o", "-save-temps=obj -save-temps -c one.c -o d/x.o", "-save-temps=obj -save-temps=cwd -c one.c -o d/x.o", "-save-temps=cwd -save-temps -c one.c -o d/x.o", "-save-temps=cwd -save-temps=obj one.c -o d/p",
          "-save-temps -x c -c -o x.o - < one.c", "-save-temps -x c -o p - < one.c", "-save-temps -x assembler-with-cpp -c s.s -o x.o")]
for line, *told in each(SAVED, LINES, NPKCEE, "gcc"):
    check(line, (told[0][0] == 0) == (told[1][0] == 0) and set(told[0][3]) == set(told[1][3]), f"\n  npkcee  {told[0][0]} {sorted(told[0][3])} {told[0][2][:200]!r}\n  GCC     {told[1][0]} {sorted(told[1][3])}")
# Where npkcee goes its own way: GCC can't do these, or it has a file with nothing in it too, or half a one.
for words, ends, wanted in (("-save-temps -fsyntax-only one.c", 0, "one.i"), ("-save-temps -x c -c - < one.c", 0, "-.i -.o -.s"), ("--save-temps=obj -c one.c -o d/x.o", 0, "d/x.i d/x.o d/x.s"), ("-save-temps -c one.c -o x.s", 0, "x.i x.s"), ("-save-temps=cwd -c one.c -o ./x.s", 0, "x.i x.s"),
                            ("-save-temps -c start.S -o start.s", 0, "start.s"), ("-save-temps -c e.c", 1, "e.i"), ("-save-temps e.c -o p", 1, "p-e.i"), ("-save-temps -c bad.c", 1, "bad.i bad.s"), ("-save-temps -S -emit-llvm one.c", 0, "one.i one.ll")):
    code, out, err, found = comes_of(SAVED, NPKCEE, "$CC " + words)
    check(words, (code, sorted(found)) == (ends, wanted.split()), f"{code} {sorted(found)} {err!r}")
code, out, err, found = comes_of(SAVED, NPKCEE, "$CC -save-temps=nosuch -c one.c")
check("-save-temps=nosuch", (code, err, found) == (2, 'npkcee: after -save-temps= there can be cwd or obj, and not "nosuch"\n', {}), f"{code} {err!r}")
# It changes nothing: what's made is the same, byte for byte, and so is what's said, which is said once. And what it leaves is what -E and -S give, and can be compiled again.
for words in ("-c one.c", "-c -O2 -g one.c", "-c -gdwarf-4 -gz one.c", "one.c", "m.c o.c", "-O2 m.c sub/o.c", "-static m.c start.S", "-shared -fPIC o.c -o libo.so", "-c start.S", "-c -g start.S", "-c -g s.s", "-c done.i", "-c -O2 w.c", "-c e.c", "-c err.c", "-c bad.c", "-c in.c", "-c -fno-integrated-as in.c", "-c -fno-integrated-as bad.c", "-c -Wa,-L one.c",
              "-S -O2 one.c", "-c -emit-llvm one.c -o x.bc", "-MMD -c one.c", "-c --nosuch one.c", "-c nothing.c", "-c -DE=__TIME__ -include stddef.h one.c", "-fsyntax-only w.c", "-r m.c o.c -o both.o", "one.c -Wl,--nosuch"):
    plain, saves = (comes_of(SAVED, NPKCEE, f"$CC {more} -fdebug-compilation-dir=/here {words}") for more in ("", "-save-temps"))
    said = [re.sub(r"^\S+/(?=\S*bad\.s:)", "", re.sub(r"\d+-\d+-bad\.s", "bad.s", t[2]), flags=re.M) for t in (plain, saves)]          # an assembler's messages have its name
    check(words + " with -save-temps and without", plain[:2] == saves[:2] and said[0] == said[1] and all(saves[3].get(name) == plain[3][name] for name in plain[3]), f"\n  without {plain[0]} {plain[2][:300]!r} {sorted(plain[3])}\n  with    {saves[0]} {saves[2][:300]!r} {sorted(saves[3])}")
for level in "-O0", "-O2 -g":
    code, out, err, found = comes_of(SAVED, NPKCEE, f"$CC {level} -save-temps -c one.c && $CC {level} -E one.c -o e.i && $CC {level} -c one.i -o of_i.o && $CC -c one.s -o of_s.o && $CC of_s.o -o p && ./p && as one.s -o gnus.o && $CC gnus.o -o q && ./q")
    check(f"what -save-temps leaves, at {level}", code == 0 and found["one.i"] == found["e.i"] and found["of_i.o"] == found["one.o"] and b"main:" in found["one.s"], f"{code} {err!r} {sorted(found)}")
# What it was made from stays, and so does what's still needed for the program. GCC writes over it, and then goes on with that.
OVER = "npkcee: warning: -save-temps doesn't write over \"{}\", since that's {}\n"
READ, OTHERS = "one of the files to read", "from another file of that name"
for line, said, new in (("$CC -save-temps -c -x c done.i", OVER.format("done.i", READ), "done.o done.s"), ("$CC -save-temps -c one.c one.s", OVER.format("one.s", READ), "one.i one.o"), ("$CC -save-temps -w -c one.c one.s", "", "one.i one.o"),
                        ("$CC -save-temps -c -x assembler-with-cpp s.s", OVER.format("s.s", READ), "s.o"), ("ln one.s d/x.s; $CC -save-temps -c one.c one.s -o d/x.s", None, "d/x.s"),
                        ("$CC -save-temps=cwd one.c one.s sub/one.c -c", OVER.format("one.s", READ) * 2, "one.i one.o"),
                        ("$CC -save-temps m.c sub/m.c -o prog && { ./prog; [ $? = 7 ]; }", "".join(OVER.format("prog-m." + e, OTHERS) for e in "iso"), "prog prog-m.i prog-m.o prog-m.s")):
    code, out, err, found = comes_of({**SAVED, "one.s": SAVED["s.s"], "sub/m.c": "int other(void) { return 7; }\n"}, NPKCEE, line)
    check(line, (code == 0 and err == said if said is not None else code != 0 and "there's one name" in err) and sorted(found) == new.split(), f"{code} {err!r} {sorted(found)}")
# What was there by such a name is another file from then on, whatever else it's called.
for old in "ln -s kept one.{}", "ln kept one.{}", "cp kept one.{}; chmod 444 one.{}":
    code, out, err, found = comes_of({**SAVED, "kept": "as it was\n"}, NPKCEE, "; ".join(old.format(e, e) for e in "is") + "; $CC -save-temps -c one.c")
    check(old.format("i", "i") + "; npkcee -save-temps -c one.c", (code, err, sorted(found)) == (0, "", ["one.i", "one.o", "one.s"]), f"{code} {err!r} {sorted(found)}")
# On a disk that gets full there's none that's only half there, and it's said once.
SAVED_THERE = """mount -t tmpfs -o size=2m none /mnt && mkdir /mnt/good /mnt/out && cp one.c /mnt/good && cp one.c /mnt/out && cd /mnt/good && $CC -save-temps one.c || exit 9
cd /mnt/out; for room in 0 4 8 12 16 20 24 28 32 36 40 64 128; do
  rm -f /mnt/fill a-* a.out; free=$(df -k --output=avail /mnt | tail -1); head -c $(( (free - room) * 1024 )) /dev/zero > /mnt/fill
  said=$($CC -save-temps one.c 2>&1); echo "$room $? $(for f in *; do cmp -s $f ../good/$f || echo BROKEN; done | tr -d '\\n')$(ls | wc -l) $said"
done"""
if subprocess.run(["unshare", "-Urm", "mount", "-t", "tmpfs", "none", "/mnt"], capture_output=True).returncode == 0:
    code, out, err, found = comes_of(SAVED, NPKCEE, "unshare -Urm bash -c " + shlex.quote(SAVED_THERE))
    steps = [line.split(" ", 3) for line in out.splitlines()]
    check("-save-temps on a disk with little room", len(steps) == 13 and all(s[1:] == ["0", "5", ""] or s[1] == "1" and s[2] in "1234" and s[3].count("No space left on device") == 1 for s in steps) and [steps[0][1], steps[-1][1]] == ["1", "0"] and len({s[2] for s in steps}) > 2, f"{code} {err!r} {out}")

# What's preprocessed has had its macros and its headers: it's taken as it is, as with GCC, and its source is what its first line says.
AGAIN = {"linux.c": "#undef linux\nint linux = 3;\nint main(void) { return linux != 3; }\n", "undone.c": "#undef N\nenum { N = 5 };\nint main(void) { return N != 5; }\n", "with.h": "int with = 1;\n#define M 5\n", "plain.c": "int main(void) { return 0; }\n", "m.i": "int M = 3;\nint main(void) { return M != 3; }\n", "sub/m.c": "int m(void) { return 0; }\n"}
for line, *told in each(AGAIN, ["$CC -E linux.c -o x.i && $CC x.i -o p && ./p", "$CC -DN=9 -E undone.c -o x.i && $CC -DN=9 x.i -o p && ./p", "$CC -include with.h -E plain.c -o x.i && $CC -include with.h x.i -o p && ./p", "$CC -imacros with.h m.i -o p && ./p", "$CC -DM=7 -UN m.i -o p && ./p", "$CC -DM=7 -x cpp-output m.i -o p && ./p",
                                "cp m.i x.c && $CC -DM=7 -fpreprocessed x.c -o p && ./p", "$CC -DM=7 -x c m.i -o p", "cp m.i x.c && $CC -DM=7 x.c -o p"], NPKCEE, "gcc"):
    check(line, [t[0] == 0 for t in told] == ["-x c m.i" not in line and "7 x.c" not in line] * 2, str([t[:3] for t in told]))
for first in '# 1 "sub/m.c"', '# 0 "sub/m.c"', '# 5 "sub/m.c"', '\n# 1 "sub/m.c"', '# 1 "/else/where/m.c"\n# 1 "/else/where/m.c"', '# 1 "a\\\\b\\"c.c"', '# 1 "<stdin>"', "int first;", '# 1 "m.c" 1':
    lines = [f"$CC {words} -o x.o && nm -a x.o | grep ' a ' && {{ readelf --debug-dump=info x.o | grep -m1 DW_AT_name; true; }}" for words in ("-c x.i", "-g -c x.i", "-c x.c", "-g -c x.c", "-g -c -x cpp-output x.c", "-g -c -x c x.i")]
    for line, *told in each({"x.i": first + "\nint a = 1;\n", "x.c": first + "\nint a = 1;\n"}, lines, NPKCEE, "gcc"):
        names = [[w.split()[-1] for w in t[1].splitlines()] for t in told]
        check(f"{line.split(' -o')[0]} that begins with {first!r}", told[0][0] == told[1][0] == 0 and names[0] == names[1] and len(names[0]) == 1 + ("-g" in line), str(names))

# -gsplit-dwarf: most of what's only for a debugger is in a .dwo beside what's made, by the name that it has with GCC, and what's made says where. It's the same by way of another assembler.
APART = {"a.c": "#include <stdio.h>\nstruct pair { int x, y; };\nint twice(int n);\nint counter = 3;\nint main(void) { struct pair p = { 1, 2 }; return p.x + p.y + twice(counter) - 9; }\n", "b.c": "int twice(int n) { int m = n * 2; return m; }\n",
         "sub/c.c": "int main(void) { int n = 3; return n - 3; }\n", "sub/b.c": "int thrice(int n) { int m = n * 3; return m; }\n", "a.b.c": "int main(void) { int n = 4; return n - 4; }\n", "no-ending": "int x = 1;\n", "a.i": "# 1 \"a.c\"\nint x = 2;\n", "t.s": ".globl t\nt:\n\tret\n", "u.S": ".globl u\nu:\n\tret\n",
         "wrong.c": "int f(void) { return x; }\n"}
def apart(told):
    """The files, and which .dwo each of them says that the rest is in, or if there's something in it."""
    return told[0], {name: b".debug_info.dwo" in data if name.endswith(".dwo") else sorted({re.sub(rb".*/npkcee-command-\w+/", b"HERE/", x) for x in re.findall(rb"[\w./-]+\.dwo(?=[\0\"])", data)}) for name, data in told[3].items()}
WITH_AS = " --as-path=as -fno-integrated-as"
SPLIT = "-c a.c|-c a.c -o x.o|-c a.c -o sub/x.o|-c sub/c.c|-c sub/c.c -o x.o|-c a.c -o x|-c a.c -o x.y.z|-c a.c b.c|a.c b.c|a.c b.c -o prog|a.c b.c -o prog.exe|a.c b.c -o prog.out|a.c b.c -o sub/prog|sub/c.c -o prog|sub/c.c|sub/c.c -o c|sub/c.c -o c.exe|-shared -fPIC b.c -o libb.so|-r a.c b.c -o r.o|" \
        "-S a.c|-S a.c -o x.s|-S a.c -o sub/x.s|-E a.c -o x.i|-fsyntax-only a.c|-MM a.c|-MMD -c a.c|-gno-split-dwarf -c a.c|-gno-split-dwarf -gsplit-dwarf -c a.c|-gdwarf-4 -c a.c|-gdwarf-3 -c a.c|-gdwarf-2 -c a.c|-ggdb3 -c a.c|-gz -c a.c|-gz=zstd a.c b.c|-O2 -c a.c|-O2 -ffunction-sections -c a.c|" \
        "-save-temps -c a.c|-save-temps a.c b.c -o prog|-save-temps=cwd a.c b.c -o sub/prog|-save-temps=obj a.c b.c -o sub/prog|-save-temps=cwd -c a.c -o sub/x.o|-c t.s|-c u.S|-c t.s u.S|t.s u.S sub/c.c -o prog|-c -x c no-ending|-c -x c - -o y.o < a.c|-c a.i|sub/b.c a.c -c|-c a.b.c|a.b.c b.c -o p.q|-c $PWD/a.c -o $PWD/z.o|" \
        "-ffile-prefix-map=$PWD=/map -c $PWD/a.c -o $PWD/z.o|a.c -o prog|-c a.c -c -o x.o wrong.c|-c wrong.c|-gsplit-dwarf -c b.c -o b.o -gdwarf-5".split("|")
for line, *told in each(APART, [f"$CC -g -gsplit-dwarf {words}" for words in SPLIT], NPKCEE, NPKCEE + WITH_AS, "gcc"):
    found = [apart(t) for t in told]
    check(line, found[0] == found[1] == found[2], f"\n  npkcee   {found[0]} {told[0][2][:200]}\n  with as  {found[1]} {told[1][2][:200]}\n  GCC      {found[2]}")
# Without anything for a debugger there's no .dwo, and with only the lines there's nothing in it, as with Clang. GCC has one with nothing in it for the first, and has something to say of the second.
for line, *told in each(APART, [f"$CC {words} a.c" for words in ("-gsplit-dwarf -c", "-g0 -gsplit-dwarf -c", "-gsplit-dwarf -g -g0 -c", "-g1 -gsplit-dwarf -c", "-gsplit-dwarf -g1 -c", "-g -gsplit-dwarf=split -c", "-g -gsplit-dwarf=split b.c -o prog")], NPKCEE, NPKCEE + WITH_AS, "clang-20"):
    found = [apart(t) for t in told]
    check(line, found[0] == found[1] == found[2] and found[0][0] == 0, str(found))
# What goes nowhere has none, which GCC and Clang fail at. Two files of one name have one each, where those have the second one's twice.
for how in "", WITH_AS:
    check("to /dev/null" + how, apart(comes_of(APART, NPKCEE + how, "$CC -g -gsplit-dwarf -c a.c -o /dev/null")) == (0, {}))
    told = apart(comes_of(APART, NPKCEE + how, "$CC -g -gsplit-dwarf sub/b.c a.c b.c -o prog"))
    check("two files of one name" + how, told == (0, {"prog": [b"prog-a.dwo", b"prog-b-2.dwo", b"prog-b.dwo"], "prog-a.dwo": True, "prog-b.dwo": True, "prog-b-2.dwo": True}), str(told))
    # Nothing goes over a file that was given, or over the object file itself.
    for line, said in ("-c a.c -o x.dwo", 'the result and what a debugger needs would both go in "x.dwo"'), ("-c -x c b.dwo", 'what a debugger needs would go in "b.dwo", and that\'s one of the files to read'), ("-c -x c b.dwo -o ./b.o", 'what a debugger needs would go in "./b.dwo", and that\'s "b.dwo", one of the files to read'), \
                      ("-c a.c -o no/such/x.o", 'the result can\'t go in "no/such/x.o": No such file or directory'):
        told = comes_of({**APART, "b.dwo": APART["b.c"]}, NPKCEE + how, f"$CC -g -gsplit-dwarf {line}")
        check(line + how, (told[0], told[2], told[3]) == (1, f"npkcee: {said}\n", {}), str(told[:3]))
    # It's a new one each time, and what shares the old one keeps that. After a mistake in the program the old ones are still there.
    told = comes_of(APART, NPKCEE + how, "$CC -g -gsplit-dwarf -c a.c && cp -al a.dwo copy && cp a.dwo as.it.was && sed -i s/pair/couple/ a.c && $CC -g -gsplit-dwarf -c a.c && cmp copy as.it.was && ! cmp -s copy a.dwo && cp a.dwo is.now && echo 'int f(void) { return x; }' > a.c; $CC -g -gsplit-dwarf -c a.c; cmp a.dwo is.now && ls a.o")
    check("a new one each time" + how, told[:2] == (0, "a.o\n"), str(told[:3]))
    # By way of -S it's the same, and -save-temps changes nothing.
    told = comes_of(APART, NPKCEE + how, "mkdir 1 2 3; O='-g -gsplit-dwarf -O2 -fdebug-compilation-dir=/x'; cd 1; $CC $O -c ../a.c; cd ../2; $CC $O -S ../a.c && $CC -gsplit-dwarf -c a.s; cd ../3; $CC $O -c ../a.c -save-temps; cd ..; cmp 1/a.dwo 2/a.dwo && cmp 1/a.dwo 3/a.dwo && cmp 1/a.o 3/a.o && ls 3")
    check("by way of -S, and with -save-temps" + how, told[:2] == (0, "a.dwo\na.i\na.o\na.s\n"), str(told[:3]))
told = comes_of(APART, NPKCEE, "$CC -print-programs; $CC -print-programs -gsplit-dwarf; $CC -print-programs -gsplit-dwarf --as-path=as")
check("-print-programs with -gsplit-dwarf", told[0] == 0 and [line.split(":")[0] for line in told[1].splitlines()] == ["npkcee_core", "opt", "llc", "assembler", "linker"] * 3 + ["objcopy"] and "llvm-objcopy" in told[1].splitlines()[-1], str(told[:3]))

# Some of what a #pragma says is for the preprocessor. So it counts with -E, for a rule and in assembly too, as with GCC and Clang. There it was only passed on, and the macros were wrong after it.
PUSHED = {
    "m.c": '#define N 1\n#pragma push_macro("N")\n#undef N\n#define N 2\nint a = N;\n#pragma pop_macro("N")\nint b = N;\n_Pragma("push_macro(\\"N\\")")\n#undef N\nint N = 3;\n_Pragma("pop_macro(\\"N\\")") int c = N;\nint main(void) { return a * 100 + b * 10 + c != 211; }\n',
    "s.S": '#define R ret\n#pragma push_macro("R")\n#undef R\n#define R nop\n.globl f\nf: R\n#pragma pop_macro("R")\n R\n.section .note.GNU-stack\n',
    "asks.c": '#define USED\n#pragma push_macro("USED")\n#undef USED\n#pragma pop_macro("USED")\n#ifdef USED\n#include "used.h"\n#else\n#include "unused.h"\n#endif\nint x;\n', "used.h": "", "unused.h": "",
    "once.c": '#include "once.h"\n#include "once.h"\nint main(void) { return once; }\n', "once.h": '_Pragma("once")\nstatic int once = 0;\n',
    "self.c": "int f(int n) { return n; }\n#define f(n) f(n + 1)\nint main(void) { return f(1) != 2; }\n"}
for line, *told in each(PUSHED, ["$CC -E -P m.c", "$CC -E -P s.S", "$CC -E -P once.c", "$CC -c s.S && objdump -d --no-show-raw-insn s.o | tail -2", "$CC -MM asks.c", "$CC -MMD -c asks.c && cat asks.d", "$CC -MMD -MF asks.d -E asks.c -o x.i && cat asks.d",
                                *(f"$CC {name}.c -o p && ./p && $CC -E {more}{name}.c -o x.i && $CC x.i -o q && ./q && $CC -save-temps {name}.c -o r && ./r" for name in ("m", "once", "self") for more in ("", "-dD ", "-dD -P "))], NPKCEE, "gcc", "clang-20"):
    told = told[:2 if "self.c" in line else 3]                          # Clang has the macros count once more
    came = [[own for own, _ in rules(t[1]).values()] if "asks" in line else t[1].split() for t in told]
    check(line, all(t[0] == 0 and c == came[0] for t, c in zip(told, came)) and (came[0] or "./p" in line), str([(t[0], c, t[2]) for t, c in zip(told, came)]))

# What counts as the system's: the rest of a header after #pragma GCC system_header, and what the system's headers ask for, wherever that is. There are no warnings about it, it isn't in the rules of
# -MM and -MMD, and what's preprocessed says that it's the system's. A program's own file can't ask for that.
WHOSE = {
    "m.c": '#include "own.h"\n#include <sys.h>\n#include "op.h"\nint m[1] = {1, 2};\n', "op.h": '_Pragma("GCC system_header") int op[1] = {1, 2};\n',
    "own.h": '#define TWICE 1\n#define TWICE 2\nint before[1] = {1, 2};\n#pragma GCC system_header\n#define TWICE 3\nint after[1] = {1, 2};\n#include "asked.h"\n', "asked.h": "#define ASKED 1\n#define ASKED 2\nint asked[1] = {1, 2};\n",
    "sys/sys.h": "#line 5\n#include <far.h>\nint sys[1] = {1, 2};\n", "inc/far.h": '#define FAR 1\n#define FAR 2\nint far[1] = {1, 2};\n#include "next.h"\n', "inc/next.h": "int next[1] = {1, 2};\n",
    "alone.c": "#pragma GCC system_header\n#define M 1\n#define M 2\nint alone[1] = {1, 2};\n",
    "both.c": "#define NAME(x) own_##x\n#include <list.h>\n#include <both.h>\n#undef NAME\n#define NAME(x) again_##x\n#include <list.h>\n", "sys/both.h": "#undef NAME\n#define NAME(x) sys_##x\n#include <list.h>\n#include <list.h>\n", "inc/list.h": "extern int NAME(a)[];\nint NAME(a)[1] = {1, 2};\n",
    "late.c": '#include <guards.h>\n#include "guarded.h"\n', "sys/guards.h": "#include <guarded.h>\n", "inc/guarded.h": "#ifndef GUARDED\n#define GUARDED\nint guarded[1] = {1, 2};\n#endif\n",
    "hand.i": '# 1 "a.c"\n# 1 "/usr/include/x.h" 1 3 4\nint x[1] = {1, 2};\n# 2 "a.c" 2\nint y[1] = {1, 2};\n# 9 "z.h" 1 3\n#line 5 "w.h"\nint w[1] = {1, 2};\n# 3 "a.c" 2\nint z[1] = {1, 2};\n'}
WHERE = "-I inc -isystem sys"
for line, *told in each(WHOSE, [f"$CC {WHERE} {words}" for words in ("-c m.c", "-c alone.c", "-c both.c", "-c late.c", "-c hand.i", "-E m.c -o m.i", "-E alone.c -o alone.i", "-E m.c -o m.i 2> no; $CC -c m.i", "-E alone.c -o alone.i 2> no; $CC -c alone.i", "-E both.c -o both.i; $CC -c both.i",
                                                                     "-E -dD m.c -o m.i 2> no; $CC -c m.i", "-save-temps -c m.c", "-S m.c", "-Werror -c late.c")], NPKCEE, "gcc", "clang-20"):
    places = [(t[0], sorted(re.findall(r"^(?:\./)?([^\n:]+:\d+):\d+: warning", t[2], re.M))) for t in told]
    check(line, places[0] in places[1:] and (places[0][1] or "late" in line), f"{places} {told[0][2]}")
for line, *told in each(WHOSE, [f"$CC {WHERE} {ask} {name}.c -o x -MF r && cat r" for ask in ("-MM", "-M", "-c -MMD", "-E -MMD") for name in ("m", "both", "late")], NPKCEE, "gcc", "clang-20"):
    came = [{os.path.normpath(w) for w in t[1].replace("\\\n", " ").partition(":")[2].split() if not w.startswith("/")} for t in told]
    # Where the system asks first for what the program asks for too, GCC leaves it out.
    check(line, came[0] == came[2] and (came[0] == came[1]) != ("late" in line and " -M " not in line), str(came))
# In the text each thing has the name of its file, the line, and if it's the system's.
for line, *told in each(WHOSE, [f"$CC {WHERE} -E {more}{name}.c" for more in ("", "-dD ") for name in ("m", "alone", "both", "late")], NPKCEE, "gcc", "clang-20"):
    whose = []
    for t in told:
        whose.append([])
        for l in t[1].split("\n"):
            mark = re.match(r'# (\d+) "(.*)"([ \d]*)$', l)
            if mark:
                at, name, system = int(mark[1]) - 1, os.path.normpath(mark[2]), " 3" in mark[3]
            elif "int " in l:
                whose[-1].append((l.split("int ")[1].split("[")[0], name, at, system))
            at += 1
    check(line, whose[0] == whose[1] == whose[2] and len(whose[0]) > 0, f"\n  npkcee  {whose[0]}\n  GCC     {whose[1]}\n  Clang   {whose[2]}")

# What a #pragma says to whoever compiles: a message, which is no warning, a warning or an error, and names that nobody can use from there on. They're as GCC's: which come, where, and what they say.
SAYING = {
    "say.c": '#pragma message "hello"\n#pragma message("one" " two")\n#define TEXT "from a macro"\n#pragma message(TEXT " and " "more")\n#define STR2(x) #x\n#define STR(x) STR2(x)\n#pragma message("line " STR(__LINE__))\n#pragma message "a\\tb\\\\c\\"d\\x41 %s"\n#pragma message "\\u00e9 é \\xc3\\xa9 \\U0001F600"\n'
             '#pragma message("")\n_Pragma("message(\\"from _Pragma\\")") int a;\nint f(void) {\n#pragma message "inside"\n  return 1;\n}\n#if 0\n#pragma message "no"\n#pragma GCC error "no"\n#pragma GCC poison a\n#endif\n',
    "warn.c": '#pragma GCC warning "careful"\nint a;\n#pragma GCC warning "a\\tb\\\\c\\"d\\x41 %s"\n#include <s.h>\n#include "own.h"\n', "sys/s.h": '#pragma message "the system\'s"\n#pragma GCC warning "nobody hears it"\n#pragma GCC poison zap\n',
    "own.h": '#pragma once\n#pragma GCC warning "in a header"\n_Pragma("GCC warning \\"from _Pragma\\"") int b;\n', "err.c": '#pragma GCC error "no"\nint a;\n_Pragma("GCC error \\"nor this\\"") int b = 1;\n', "syserr.c": "#include <e.h>\nint a;\n", "sys/e.h": '#pragma GCC error "the system\'s"\n',
    "say.S": '#pragma message "in assembly"\n#pragma GCC warning "careful"\n#pragma GCC poison gets\n#pragma weak f\n#pragma redefine_extname f g\n.globl f\nf: ret\n.section .note.GNU-stack\n', "err.S": '#pragma GCC error "no"\nf: ret\n', "names.S": "#pragma GCC poison gets\ngets: ret\n#ifdef gets\n#endif\n",
    "more.c": '#define TEXT "from a macro"\n#pragma GCC warning "one" " two"\n#pragma GCC warning("brackets")\n#pragma GCC warning TEXT\nint a;\n', "worse.c": '#pragma GCC error "one" " two"\n#pragma GCC error("brackets")\nint a;\n',
    "form.c": '#pragma message\n#pragma message hello\n#pragma message()\n#pragma message("a"\n#pragma message "a" "b" x\n#pragma message ("a") x\n#pragma message(L"wide")\n#pragma message 5\nint a;\n', "form2.c": "#pragma GCC warning\n#pragma GCC warning hello\n#pragma GCC error\n#pragma GCC error hello\nint a;\n",
    "used.c": "#pragma GCC poison gets never goto\nint a;\nint gets;\nint b = sizeof(never);\nstruct s { int gets; };\nint f(struct s *p) { goto x; x: return p->gets; }\n#define gets 1\n#undef gets\n#ifdef gets\n#endif\n#ifndef never\n#endif\n#if defined(gets) || defined never\n#endif\n#if gets\n#endif\n",
    "was.c": "int bad;\n#define OLD 1\n#define USES bad\n#pragma GCC poison OLD bad\nint f(void) { return USES; }\nint b = OLD;\n#define AFTER bad\n", "twice.c": "#pragma GCC poison a b\n#pragma GCC poison a\n#pragma GCC poison\n#pragma GCC poison 5\n#pragma GCC poison c, d\nint e;\nint d;\nint a;\n",
    "fine.c": '#pragma GCC poison bad pack\n#if 0\nint bad;\n#define bad\n#endif\n#ifdef X\nbad\n#endif\n#define S(x) #x\nchar *s = "bad";\n#pragma pack(1)\nstruct s { char c; int i; };\n_Static_assert(sizeof(struct s) == 5, "packed");\n/* bad */ // bad\n',
    "made.c": "#pragma GCC poison bad\n#define P(x, y) x##y\nint P(b, ad);\n#define S(x) #x\nchar *t = S(bad);\n", "sysuse.c": "#pragma GCC poison zap\n#include <z.h>\nint a;\n", "sys/z.h": "int zap;\n", "after.c": "#include <s.h>\nint zap;\n",
    "pack.c": "#define N 1\n" + "".join(f"#pragma pack{p}\n" for p in ("(N)", "", " 1", "(", "(1", "(1) x", "(1, 2)", "(1, push)", "(,1)", "(2,)", "(3)", "(32)", "(-1)", "(push, a, b)", "(push, 1, 2)", "(push 1)", "(push,)", "(push, 3)", "(show)", "(push, N)", "(pop, none)", "(pop)")) + "int a;\n",
    "own.c": '#define M 1\n#pragma push_macro("M")\n#undef M\n#pragma GCC poison M\n#pragma pop_macro("M")\n_Pragma("GCC poison worse") int a;\nint worse;\n'}


def said_by(told):
    """The messages: where each is, what kind it is, and the text where that's the program's own."""
    found = []
    for name, line, kind, text in re.findall(r"^(?:\./)?([^\s:]+):(\d+):\d+: (?:fatal )?(note|warning|error): (.*)$", told[2], re.M):
        text = re.sub(r" \[(NPKCEE-|-W).*\]$", "", re.sub("[‘’']", "", text))
        if "in expansion of macro" not in text:
            found.append((name, int(line), kind, text))
    return found


SAYS = [f"$CC {options}{name}" for options in ("-c ", "-E -o x.i ", "-MM ", "-fsyntax-only ") for name in ("say.c", "-isystem sys warn.c", "-isystem sys err.c", "say.S", "err.S") if options != "-MM " or "err.c" not in name]
SAYS += [f"$CC {options} -isystem sys -c {name}" for options in ("-w", "-Werror", "-Wno-cpp", "-Werror -Wno-error=cpp") for name in ("say.c", "warn.c", "syserr.c", "say.S")] + ["$CC -isystem sys -c syserr.c", "$CC -E say.c -o x.i 2> /dev/null; $CC -c x.i", "$CC -isystem sys -E warn.c -o x.i 2> /dev/null; $CC -c x.i"]
for line, *told in each(SAYING, SAYS, NPKCEE, "gcc"):
    mine, theirs = map(said_by, told)
    check(line, mine == theirs and told[0][0] == told[1][0] and sorted(told[0][3]) == sorted(told[1][3]) and (mine or "-MM" in line or "x.i" in line or "-w " in line), f"\n  npkcee  {told[0][0]} {mine}\n  GCC     {told[1][0]} {theirs}")
# Clang takes these for a warning and an error too. For GCC they're wrong ones.
for line, *told in each(SAYING, ["$CC -c more.c", "$CC -c worse.c", "$CC -E more.c -o x.i", "$CC -E worse.c -o x.i"], NPKCEE, "clang-20"):
    check(line, said_by(told[0]) == said_by(told[1]) != [] and told[0][0] == told[1][0], f"\n  npkcee  {told[0][:3]}\n  Clang   {told[1][:3]}")
# What's wrong with one, and names that can't be used. The words are npkcee's own, and the places are GCC's.
for line, *told in each(SAYING, [f"$CC {options}{name}" for options in ("-c -isystem sys ", "-E -o x.i -isystem sys ") for name in ("form.c", "form2.c", "pack.c", "used.c", "was.c", "twice.c", "fine.c", "made.c", "sysuse.c", "after.c", "own.c", "names.S")], NPKCEE, "gcc"):
    mine, theirs = ([(name, line, kind) for name, line, kind, _ in said_by(t)] for t in told)
    check(line, sorted(mine) == sorted(theirs) and told[0][0] == told[1][0] and (mine or "fine" in line or "-E" in line), f"\n  npkcee  {told[0]}\n  GCC     {told[1]}")
# What's passed on with -E: the macros in it are gone, as with GCC, since nobody who reads it has them.
for line, *told in each({**SAYING, "names.c": "#define OLD old\n#define NEW(x) new_##x\n#define NONE\n#pragma redefine_extname OLD NEW(1)\n#pragma\tredefine_extname  a\tOLD\n#pragma message(NONE \"a\"OLD)\n#pragma message ( NONE\"a\"/**/OLD )\n#pragma weak OLD\n#pragma weak f = OLD\n#pragma GCC poison bad\n#pragma other OLD\nint old(void);\n"}, [f"$CC -E {more}{name}.c 2> /dev/null" for more in ("", "-P ") for name in ("say", "form", "names")], NPKCEE, "gcc"):
    mine, theirs = ([" ".join(l.split()) for l in t[1].split("\n") if l.startswith("#pragma")] for t in told)
    check(line, mine == theirs != [], f"\n  npkcee  {mine}\n  GCC     {theirs}")

# What's said to the linker: other names, and what may be missing or be another file's. It's the same whether it comes before the name is used or after, and by way of a .i or a .s. (With -O2 GCC uses
# a constant's value even when it's weak. npkcee doesn't.)
LINKED = {
    "names.c": '#include <stdio.h>\nextern int shared;\nextern int early(int);\nstatic int use(void) { return early(1) + shared; }\nint (*table[])(int) = { early };\nint *where = &shared;\n#pragma redefine_extname early late_early\nextern int shared __asm__("late_shared");\n#pragma weak maybe\n'
               'extern int maybe(void);\nextern int later(void);\n#pragma weak later\n__attribute__((noinline)) int again(void) { return early(2) + shared + (maybe ? maybe() : 100) + (later ? later() : 1000); }\nint main(void) { printf("%d %d %d %d\\n", use(), again(), table[0](3), *where); return 0; }\n',
    "other.c": "int late_early(int n) { return n * 10; }\nint late_shared = 5;\n", "later.c": "int later(void) { return 7; }\n",
    "const.c": "const int c = 5; extern const int c __attribute__((weak));\nint f(void) { return c; }\nconst int d = 6;\n#pragma weak d\nint g(void) { return d; }\n#pragma weak h\nint h(void) { return 7; }\nint i(void) { return h(); }\n#pragma weak e = d\nextern const int e;\nint j(void) { return e; }\n",
    "main.c": '#include <stdio.h>\nint f(void), g(void), i(void), j(void);\nint main(void) { printf("%d %d %d %d\\n", f(), g(), i(), j()); return 0; }\n', "strong.c": "const int c = 1, d = 2, e = 3;\nint h(void) { return 4; }\n",
    "inline.c": '#include <stdio.h>\n#pragma weak a\ninline int a(void) { return 1; }\ninline int b(void) __attribute__((weak));\ninline int b(void) { return 2; }\nint main(void) { printf("%d %d\\n", a(), b()); return 0; }\n', "ab.c": "int a(void) { return 3; }\nint b(void) { return 4; }\n"}
WAYS_TO = ["$CC {0}{1} -o p", "$CC -E {1} -o x.i && $CC {0}x.i {2} -o p", "$CC -S {0}{1} && $CC *.s {2} -o p", "$CC -save-temps {0}{1} {2} -o p"]
for line, *told in each(LINKED, [way.format(options, name, others) + " && ./p" for options in ("", "-O2 ", "-g ", "-O2 -g -fPIC ") for way, name, others in [(WAYS_TO[0], files, "") for files in ("names.c other.c", "names.c later.c other.c", "const.c main.c", "const.c strong.c main.c") if "strong" not in files or "-O2" not in options] + [(way, "names.c", "other.c") for way in WAYS_TO[1:]]], NPKCEE, "gcc"):
    check(line, told[0][:2] == told[1][:2] and told[0][0] == 0 and told[0][1], f"\n  npkcee  {told[0][:3]}\n  GCC     {told[1][:3]}")
# An inline function that's weak is there unless another file has it, as with Clang. At -O0 npkcee had none, and called nothing.
for line, *told in each(LINKED, [f"$CC {options} inline.c {more}-o p && ./p" for options in ("-O0", "-O2") for more in ("", "ab.c ")], NPKCEE, "clang-20"):
    check(line, told[0][:2] == told[1][:2] and told[0][:2] == (0, "3 4\n" if "ab.c" in line else "1 2\n"), f"\n  npkcee  {told[0][:3]}\n  Clang   {told[1][:3]}")

# What's said of a function of the library that only a __builtin_ name has asked for waits until it's declared, as with GCC.
USES, DECLARES = "int g(char *s) { return __builtin_puts(s); }\n", "extern int puts(const char *);\nint h(char *s) { return puts(s); }\n"
WAITING = ["#pragma weak puts\n" + USES, "#pragma redefine_extname puts my_puts\n" + USES, USES + "#pragma weak puts\n", USES + "#pragma redefine_extname puts my_puts\n", USES + "#pragma weak puts\n" + DECLARES, USES + DECLARES.replace(";", ' __asm__("my_puts");', 1)]
for line, *told in each({f"{n}.c": text for n, text in enumerate(WAITING)}, [f"$CC -c {n}.c && nm {n}.o | cut -c18-" for n in range(len(WAITING))], NPKCEE, "gcc"):
    check(WAITING[int(line.split()[2][0])] + line, told[0][:2] == told[1][:2] and "puts" in told[0][1], f"\n  npkcee  {told[0][:3]}\n  GCC     {told[1][:3]}")

# Assembly, when no object file is wanted. -S has its text, and with -fsyntax-only an assembler looks for the mistakes.
ASSEMBLY = {
    "t.S": '#include "t.inc"\n#define G g\n.globl G\nG: ret\n', "t.inc": ".set k, 1\n", "u.S": "u: ret\n", "s.s": "s: ret\n", "bad.S": '#include "t.inc"\n#define N nosuch\n\nf: N\n', "bad.s": "f:\n nosuch\n",
    "err.S": "u: ret\n#error no\n", "warn.S": "#warning yes\nw: ret\n", "open.S": "#if 1\nw: ret\n", "gone.S": '#include "none.h"\n',
    "good.ll": "define i32 @l() {\n  ret i32 1\n}\n", "bad.ll": "define i32 @l() {\n  ret i32 nosuch\n}\n",
    # After a mistake LLVM's assembler misses the line that says what comes next is from another file, and Clang has these places wrong.
    "far.S": 'nosuch1\n#include "far.inc"\nnosuch3\n#line 70 "other y.y"\nnosuch4\n/* on\n two lines */ nosuch5\n#define M(a, b) a; b\nM(nosuch6,\n nosuch7)\nnosuch8\n' + "\n" * 20 + "nosuch9\n#if 0\nnosuch\n#endif\n.macro m\n nosuch\n.endm\nnosuch10\n",
    "far.inc": "\nnosuch2\n"}


def with_assembly(compiler, options):
    """Whether it went well, the text that's printed, what's in the files that are made, and where the mistakes are."""
    folder = fresh()
    for name, text in ASSEMBLY.items():
        with open(folder + "/" + name, "w") as f:
            f.write(text)
    before = files_in(folder)
    code, out, err = run(folder, "sh", "-c", f"{compiler} {options}")
    text = lambda t: [" ".join(line.split()) for line in t.split("\n") if line.strip() and line[0] != "#"]
    made = {}
    for f in files_in(folder):
        if f not in before:
            with open(folder + "/" + f, errors="replace") as opened:
                # What comes of C isn't the same, and neither are object files.
                made[f] = rules(opened.read()) if f.endswith(".d") else text(opened.read()) if f.startswith("new") else "there"
    shutil.rmtree(folder)
    return code == 0, text(out), made, re.findall(r"^(?:\./)?(\S[^:\n]*):(\d+):(?:\d+:)? (?:fatal )?(error|warning)", err.replace(": Error", ": error"), re.M), err


# As with GCC.
for options in ("-S t.S", "-S -P t.S", "-S t.S u.S", "-S s.s", "-S -o new s.s", "-S o.c t.S", "-S bad.S", "-S err.S", "-S warn.S", "-S -w warn.S", "-S -Werror warn.S", "-S open.S", "-S gone.S", "-S missing.S", "-S -MMD t.S",
                "-S -MMD -MF new.d t.S", "-S -c t.S", "-S -x assembler-with-cpp - < t.S", "-S -x assembler - < s.s", "-S -o new t.S u.S", "-S -o t.S t.S",
                "-fsyntax-only t.S", "-fsyntax-only s.s", "-fsyntax-only -o new t.S", "-fsyntax-only -o new s.s", "-fsyntax-only bad.S", "-fsyntax-only bad.s", "-fsyntax-only err.S", "-fsyntax-only warn.S", "-fsyntax-only -w warn.S",
                "-fsyntax-only -Werror warn.S", "-fsyntax-only open.S", "-fsyntax-only gone.S", "-fsyntax-only missing.S", "-fsyntax-only missing.s", "-fsyntax-only -MMD -MF new.d t.S", "-fsyntax-only -MMD -MF new.d bad.S",
                "-fsyntax-only o.c t.S u.S s.s", "-fsyntax-only bad.S bad.s err.S", "-fsyntax-only -x assembler-with-cpp - < t.S", "-fsyntax-only -x assembler - < s.s", "-fsyntax-only far.S", "-fsyntax-only -include far.inc far.S",
                "-c bad.S", "-c bad.s", "-c far.S", "-c -MMD bad.S", "bad.S",
                # What's wrong with one file doesn't matter to the next.
                "-c err.S o.c", "-c bad.S o.c t.S", "-S err.S o.c", "-c wrong.c t.S o.c", "-fsyntax-only err.S o.c"):
    for words in ("", "--as-path=as ") if "bad" in options or "far" in options else ("",):
        told = [with_assembly(compiler, options) for compiler in (f"{NPKCEE} {words}", "gcc")]
        check(words + options, told[0][:4] == told[1][:4] and (told[0][0] or told[0][4]), f"\n  npkcee  {told[0]}\n  GCC     {told[1]}")
# What's typed isn't called what npkcee's own file is, but <stdin>, as with Clang. That makes no difference to what comes of it.
for options in "-c -x assembler - < bad.s", "-fsyntax-only -x assembler - < bad.s", "-c -x assembler-with-cpp - < bad.S":
    for words in "", "--as-path=as ":
        good, out, made, places, err = with_assembly(NPKCEE, words + options)
        check(words + options, not good and made == {} and places == [("<stdin>", "4" if "cpp" in options else "2", "error")], err)
for words in "", "--as-path=as ":
    made = with_assembly(NPKCEE, f"{words}-c -o new.1 s.s && {NPKCEE} {words}-c -o new.2 -x assembler - < s.s")[2]
    check(words + "typed and not typed", len(made) == 2 and made["new.1"] == made["new.2"] != [], str(made))
# LLVM is asked about its own files.
for options in "good.ll", "bad.ll", "-x ir - < good.ll", "-x ir - < bad.ll", "o.c bad.ll s.s":
    good, out, made, places, err = with_assembly(NPKCEE, "-fsyntax-only " + options)
    check("-fsyntax-only " + options, good == ("good" in options) and made == {} and good != (":2:11: error: " in err), err)
# As with Clang: after -o NAME it's there that the text goes, where GCC prints it, and a file that isn't there is always a mistake.
for options in "-S -o new t.S", "-S -MMD -o new t.S", "-S -o new err.S", "-S -o new -x assembler-with-cpp - < t.S", "-S missing.s", "-S -o new missing.s", "-E missing.s", "-E o.c missing.s", "-MM missing.s", "-E missing.ll", "-fsyntax-only missing.ll", "-S s.s":
    told = [with_assembly(compiler, options) for compiler in (NPKCEE, "clang-20")]
    check(options, told[0][0] == told[1][0] and told[0][2] == told[1][2] and (told[0][1] == told[1][1] or "o.c" in options) and (told[0][0] or told[0][4]), f"\n  npkcee  {told[0]}\n  Clang   {told[1]}")

# An option that nobody knows is an error before anything is made, whatever the files are. For what's no C it was passed over.
folder = fresh()
put("main.c", "int main(void) { return 0; }\n")
put("two.c", "int two(void) { return 2; }\n")
put("a.s", '.globl g\ng: ret\n.section .note.GNU-stack,"",@progbits\n')
put("t.S", '#define G h\n.globl G\nG: ret\n.section .note.GNU-stack,"",@progbits\n')
put("starts.c", "void exit(int); void other(void) { exit(0); } int main(void) { return 1; }\n")
put("p.c", "X\n")
for name in "main.c", "starts.c":
    run(folder, "gcc", "-c", name)
before = files_in(folder)


def made_by(compiler, options):
    """What comes of a command in a folder of its own: how it went, which files are new, and what it said."""
    at = fresh()
    shutil.copytree(folder, at, dirs_exist_ok=True)
    code, out, err = run(at, compiler, *options.split())
    new = sorted(set(files_in(at)) - set(before))
    shutil.rmtree(at)
    return code == 0, new, out, err


WRONG = """--nosuch main.o -o x\n-c --nosuch a.s\n-c --nosuch t.S\n-c a.s --nosuch main.c\n-c --nosuch main.c a.s\n-c --nosuch main.c two.c\n-S --nosuch a.s\n-E --nosuch a.s\n-fsyntax-only --nosuch a.s\n-w --nosuch main.o -o x
-fnosuch main.o -o x\n-fno-nosuch main.o -o x\n-mnosuch main.o -o x\n-nosuch main.o -o x\n-Xnosuch main.o -o x\n-std=nosuch main.o -o x\n-std=nosuch -c a.s\n-fmax-errors=x -c a.s\n-fvisibility=nosuch main.o -o x\n--nosuch
-### --nosuch main.c\n-### --nosuch main.o\n-### -c --nosuch a.s""".splitlines()
RIGHT = """-std=c99 -Wall -Wextra -O2 -g -DX=1 -I. -include nosuch.h -c a.s\n-std=c99 -Wall -Wextra -O2 -g -DX=1 -I. -include nosuch.h main.o -o x\n-Wp,-nosuch main.o -o x\n-Xpreprocessor -nosuch main.o -o x\n-Wp,-nosuch -c a.s
-no-canonical-prefixes -no-integrated-cpp main.c -o x\n-no-canonical-prefixes -no-integrated-cpp main.o -o x\n-static-libstdc++ -static-libasan -static-libtsan -static-liblsan -static-libubsan -nostdinc++ main.o -o x
-static-libstdc++ -nostdinc++ main.c -o x\n-export-dynamic main.o -o x\n-t main.o -o x\n-nostdlib -no-pie -n -e main main.o -o x\n-nostdlib -no-pie -N -e main main.o -o x\n-e main main.o -o x\n-funroll-loops main.o -o x\n-enosuch -t -N -c main.c""".splitlines()
with concurrent.futures.ThreadPoolExecutor(8) as pool:
    for options, mine, theirs in zip(WRONG + RIGHT, *(pool.map(lambda o, c=c: made_by(c, o), WRONG + RIGHT) for c in (NPKCEE, "gcc"))):
        check(options, mine[:2] == theirs[:2] == ((False, []) if options in WRONG else (True, mine[1])) and mine[3].count("error:") == (options in WRONG), f"\n  npkcee  {mine}\n  GCC     {theirs}")
    # What npkcee knows and can't do is refused too. When only a program was put together it was passed over.
    for options, (fine, new, out, err) in zip(LACKS := ["-fgnu-tm main.o -o x", "-mx32 -c a.s"], pool.map(lambda o: made_by(NPKCEE, o), LACKS)):
        check(options, not fine and not new and f'"{options.split()[0]}" asks for' in err, err)
    # Clang's. To GCC it's -d with some letters after it.
    check("-dynamic", all(made_by(NPKCEE, f"-dynamic {name} -o x")[:2] == (True, ["x"]) for name in ("main.c", "main.o")))
check("-t says what's linked", "main.o" in run(folder, NPKCEE, "-t", "main.o", "-o", "x")[1].split())
check("-v doesn't show how it's found out", "only-options" not in run(folder, NPKCEE, "-v", "-O2", "main.o", "-o", "x")[2] and "only-options" not in run(folder, NPKCEE, "-###", "-O2", "main.c")[2])
# Where a program starts, which GCC has more words for than Clang. Two of them were passed over, and it started where it always does.
for options in "-e other", "-eother", "--entry=other", "--entry other", "-Wl,-e,other":
    for name in "starts.o", "starts.c":
        code, out, err = run(folder, NPKCEE, *options.split(), name, "-o", "x")
        start = re.search(r"Entry point address: +0x([0-9a-f]+)", run(folder, "readelf", "-hW", "x")[1])
        check(f"{options} {name}", code == 0 and re.search(rf"^0*{start[1]} T other$", run(folder, "nm", "x")[1], re.M), err)
run(folder, NPKCEE, "-export-dynamic", "main.o", "-o", "x")
check("-export-dynamic", " main" in run(folder, "readelf", "--dyn-syms", "-W", "x")[1])
# What's for the preprocessor comes after everything else, as with GCC and Clang.
for options in "-Wp,-DX=1 -UX", "-UX -Wp,-DX=1", "-DX=2 -Wp,-UX", "-Wp,-UX -DX=2", "-Xpreprocessor -DX=3 -UX", "-Wp,-DX=1 -DX=2", "-DX=2 -Wp,-DX=1":
    mine, theirs = (run(folder, c, "-E", "-P", *options.split(), "p.c")[1].split() for c in (NPKCEE, "gcc"))
    check(options, mine == theirs and mine, f"{mine} {theirs}")
shutil.rmtree(folder)

# What the assembler is asked for, with -Wa, and -Xassembler. The words are GNU's. LLVM's programs have others, and the same has to come of them.
ASKED = {
    "all.s": ".globl f, own\n.type f, @function\nf:\n.ifdef N\n mov $N, %eax\n.else\n mov $0, %eax\n.endif\n addps %xmm1, %xmm0\n mov away@GOTPCREL(%rip), %rcx\n.Lhere:\n dec %eax\n jne .Lhere\n call own\n ret\nown: ret\n",
    "all.c": 'extern int away;\nint g(void) { return away; }\nfloat add(float a, float b) { asm("addps %%xmm1, %%xmm0" : : : "xmm0"); return a + b; }\n'
             'int f(void) { int r; asm(".ifdef N\\n mov $N, %0\\n.else\\n mov $0, %0\\n.endif\\n.Lhere: nop" : "=a"(r)); return r; }\n',
    "jumps.s": ".globl f\nf:\n" + "".join(f" cmp ${n}, %edi\n je .Lout\n" for n in range(40)) + ".Lout: ret\n",
    "jumps.c": "int f(int n) {\n" + "".join(f"if (n == {n * n + 5}) return {n * 7 % 11};\n" for n in range(40)) + "return 0; }\n",
    "names.c": "".join(f"struct a_long_name_for_a_struct_{n} {{ int a_long_name_for_a_member_{n}; }} a_long_name_for_a_variable_{n};\n" for n in range(40)),
    "care.s": '.warning "careful"\ng: ret\n', "care.c": 'void g(void) { asm(".warning \\"careful\\""); }\n',
    "in.s": '.include "k.inc"\n.incbin "k.bin"\n mov $K, %eax\n', "in.c": 'asm(".include \\"k.inc\\"\\n.data\\n.incbin \\"k.bin\\"\\n.text"); int f(void) { int r; asm("mov $K, %0" : "=a"(r)); return r; }\n',
    "when.c": 'asm(".data\\n.globl v\\nv:\\n.if N == 1\\n.long 5\\n.else\\n.long 6\\n.endif\\n.text"); extern int v; int f(void) { return v; }\n',
    "k/k.inc": ".set K, 7\n", "k/k.bin": "bytes", "o ther/k.inc": ".set K, 9\n", "o ther/k.bin": "other",
    "lines.S": '#include "start.inc"\nf: START\n\n nop\n#include "more.inc"\n ret\n.section .text.two, "ax", @progbits\n nop\n', "start.inc": "#define START mov $1, %eax\n", "more.inc": " nop\n\n nop\n", "a=b/s.S": " nop\n",
    "main.c": "int f(void); int main(void) { return f(); }\n", "more": "-Wa,--noexecstack -Xassembler -L\n"}
ASKED["all.S"], ASKED["care.S"], ASKED["in.S"] = ASKED["all.s"], ASKED["care.s"], ASKED["in.s"]


def asked_for(compiler, options, *files):
    """For each file, whether an object file came of it, what's in that, and what was said."""
    folder = fresh()
    for name, text in ASKED.items():
        os.makedirs(os.path.dirname(folder + "/" + name), exist_ok=True)
        with open(folder + "/" + name, "w") as f:
            f.write(text)
    told = []
    for name in files:
        code, out, err = run(folder, "sh", "-c", f"{compiler} {options} -c {name} -o out.o".replace("HERE", folder))
        read = lambda *words: run(folder, *words, "out.o")[1].replace(folder, "HERE")
        found = None
        if os.path.exists(folder + "/out.o"):
            code_in, elf, about = read("objdump", "-dw"), read("readelf", "-SsrW"), read("readelf", "--debug-dump=info")
            jumps = [(int(at, 16), len(got.split())) for at, got in re.findall(r"^ *([0-9a-f]+):\t((?:[0-9a-f]{2} )+) *\tj", code_in, re.M)]
            found = {"N": re.findall(r"mov +\$0x([0-9a-f]+),%eax", code_in), "for its stack": ".note.GNU-stack" in elf, "labels": ".Lhere" in elf, "own": bool(re.search(r"R_X86_64_\w+ .* own ", elf)),
                     "relocations": sorted(set(re.findall(r"R_X86_64_\w*GOTPCREL\w*", elf))), "adds": sorted(set(re.findall(r"\t(v?add[ps]s)", code_in))), "bytes": re.findall(r"bytes|other", read("strings", "-a", "-n4")), "data": re.findall(r"^ 0000 (\S+)", read("objdump", "-sj.data"), re.M),
                     "pressed": bool(re.search(r" \.debug_str +PROGBITS .* [A-Z]*C +\d+ +\d+ +\d+$", elf, re.M)) and sorted(set(re.findall("ZLIB|ZSTD", read("readelf", "-tW")))), "across": sum(at // 32 != (at + n) // 32 for at, n in jumps),
                     "lines": re.findall(r"^(\S+) +(\d+) +(?:0x)?[0-9a-f]+", read("readelf", "--debug-dump=decodedline"), re.M), "version": re.findall(r"Version: +(\d)", about), "folder": re.findall(r"DW_AT_comp_dir.*: (\S+)$", about, re.M), "name": re.findall(r"DW_AT_name.*: (\S+)$", about, re.M)}
        told.append((code == 0, found, "error" if code else "warning" if "arning: careful" in err else "", err))
        if found:
            os.remove(folder + "/out.o")
    shutil.rmtree(folder)
    return told


def same_as_gccs(options, files, which=lambda found: found, clang=False, gnus=True):
    """With LLVM's assembler, and with GNU's, it's as with GCC, or Clang. (Some builds of GCC are for a newer processor if nothing is said.)"""
    told = [[(good, found and which(found), said) for good, found, said, err in asked_for(compiler, options, *files)] for compiler in [NPKCEE, "clang-20" if clang else "gcc -march=x86-64"] + [WITH_GNUS] * gnus]
    return [(f"{options} {name}" + " with GNU's" * n, told[2 * n][k] == told[1][k], f"\n  npkcee  {told[2 * n][k]}\n  {'Clang' if clang else 'GCC'}     {told[1][k]}") for n in range(1 + gnus) for k, name in enumerate(files)]


def in_code(found):
    return {k: found[k] for k in ("N", "for its stack", "labels", "own", "relocations", "adds", "bytes")}


def in_lines(found):
    return {k: found[k] for k in ("lines", "version", "folder")}


ALL = "all.s", "all.S", "all.c"
wanted = [(options, ALL, in_code) for options in
          ("-fPIC", "-fPIC -Wa,", "-fPIC -Wa,--noexecstack", "-fPIC -Wa,-noexecstack", "-fPIC -Xassembler --noexecstack", "-fPIC -Wa,--defsym,N=7", "-fPIC -Wa,--defsym=N=0x10", "-fPIC -Wa,-defsym,N=010", "-fPIC -Wa,--defsym,N=-1",
           "-fPIC -Wa,--defsym -Wa,N=9", "-fPIC -Xassembler --defsym -Xassembler N=9", "-fPIC -Wa,--defsym,N=1,--defsym,N=2", "-fPIC -Wa,--defsym,N=1,--defsym,NN=2", "-fPIC -Wa,--defsym,NN=1,--defsym,N=2", "-fPIC -Wa,-L",
           "-fPIC -Wa,--keep-locals", "-fPIC -Wa,-mrelax-relocations=no", "-fPIC -Wa,-mrelax-relocations=yes", "-fPIC -Wa,-mrelax-relocations=no,-mrelax-relocations=yes", "-fPIC -Wa,-msse2avx",
           "-fPIC -O2 -Wa,-msse2avx,-L,--noexecstack,--defsym,N=3 -g", "-fPIC -Wa,--defsym,N=5 @more", "-Wa,--defsym", "-Wa,--defsym,N")]
wanted += [(options, ("jumps.s", "jumps.c"), lambda found: found["across"] == 0) for options in ("", "-Wa,-mbranches-within-32B-boundaries", "-O1 -Wa,-mbranches-within-32B-boundaries")]
wanted += [(options, ("names.c",), lambda found: found["pressed"]) for options in ("-g", "-g -Wa,--compress-debug-sections", "-g -Wa,--compress-debug-sections=zlib", "-g -Wa,--compress-debug-sections=zstd", "-g -Wa,--compress-debug-sections,--nocompress-debug-sections",
           "-g -Wa,--compress-debug-sections=none")]
wanted += [(options, ("care.s", "care.S", "care.c"), bool) for options in ("", "-w", "-Wa,-W", "-Wa,--no-warn", "-Wa,--warn", "-Wa,--fatal-warnings", "-w -Wa,--fatal-warnings", "-Wa,--fatal-warnings,-W", "-Wa,--fatal-warnings,--warn", "-w -Wa,--warn", "-Xassembler --fatal-warnings")]
wanted += [(options, ("in.s", "in.S", "in.c"), in_code) for options in ("", "-Ik", "-I k", "-Wa,-Ik", "-Wa,-I,k", "-Xassembler -I -Xassembler k", "-iquote k", "-isystem k", "-Ik -I'o ther'", "-I'o ther' -Ik", "-Ik -Wa,-I,'o ther'", "-Wa,-I,'o ther' -Ik")]
wanted += [(options, ("lines.S",), in_lines) for options in ("", "-g", "-g0", "-g -g0", "-g0 -g", "-g1", "-g3", "-ggdb", "-ggdb0", "-gdwarf", "-gdwarf-3", "-gdwarf-4", "-gdwarf-4 -g", "-gdwarf-4 -g0 -g", "-gdwarf-5", "-g -ffile-prefix-map=HERE=/src", "-g -fdebug-prefix-map=HERE=/src",
           "-g -fmacro-prefix-map=HERE=/src", "-g -ffile-prefix-map=/=/a/ -ffile-prefix-map=HERE=/src", "-Wa,--gdwarf-4", "-Wa,-gdwarf-3", "-Wa,--gdwarf-5", "-Wa,--gdwarf-5,--debug-prefix-map,HERE=/src", "-g -Wa,--debug-prefix-map=HERE=/src")]
wanted += [(f"-g -ffile-prefix-map={old}=/src", ("HERE/a=b/s.S",), lambda found: found["name"]) for old in ("HERE", "HERE/a=b")]
wanted += [(options, ("when.c",), lambda found: found["data"]) for options in ("-Wa,--defsym,N=1", "-O2 -Wa,--defsym,N=2")]
wanted += [("-Wa,-g", ("lines.S",), lambda found: found["lines"]), ("-Wa,--gen-debug", ("lines.S",), lambda found: found["lines"])]
wanted += [(options, ("lines.S",), in_lines, True, False) for options in ("-g -fdebug-compilation-dir=/src", "-gdwarf-4 -fdebug-compilation-dir=/src", "-gline-tables-only")]
wanted += [("-g -fdebug-compilation-dir=/src", ("main.c",), lambda found: found["folder"], True, False)]
with concurrent.futures.ThreadPoolExecutor(8) as pool:
    for one in pool.map(lambda w: same_as_gccs(*w), wanted):
        for what, fine, more in one:
            check(what, fine, more)

# With these the object file is the same, byte for byte: what they ask for is how LLVM does it anyway, or it's nothing that shows.
folder = fresh()
for name in "all.s", "all.c", "main.c":
    put(name, ASKED[name])
plain = [run(folder, NPKCEE, "-g0", "-c", name, "-o", "plain.o")[0] == 0 and open(folder + "/plain.o", "rb").read() for name in ("all.s", "all.c")]
SAME = """--64 --warn --info --no-info -w -q -J -X -k -n -D -f -Qy -Qn -O -O0 -O1 -O2 -Os -nocpp --divide --traditional-format --reduce-memory-overheads --no-pad-sections --size-check=error --size-check=warning --hash-size=100
    --multibyte-handling=allow -mshared -mamd64 -msyntax=att -mmnemonic=att -msse-check=none -moperand-check=none -moperand-check=warning -mtls-check=yes -mtls-check=no --elf-stt-common=no --gsframe=no --generate-missing-build-notes=no
    -mx86-used-note=no -momit-lock-prefix=no -mfence-as-lock-add=no -mlfence-after-load=no -mlfence-before-indirect-branch=none -mlfence-before-ret=none -march=generic64 -mtune=generic64 -mrelax-relocations=yes
    --compress-debug-sections=none --nocompress-debug-sections""".split()
for word in SAME:
    code, out, err = run(folder, NPKCEE, "-c", "-Wa," + word, "all.s", "-o", "same.o")
    check(f"-Wa,{word} changes nothing", code == 0 and not err and open(folder + "/same.o", "rb").read() == plain[0], err)
code, out, err = run(folder, NPKCEE, "-v", "-c", "-Wa," + ",".join(SAME) + ",--noexecstack,-g,--gdwarf-4", "all.c", "-o", "same.o")
check("nor do all of them for C", code == 0 and open(folder + "/same.o", "rb").read() == plain[1] and "llvm-mc" not in err, err)
# What npkcee has nothing for in LLVM's words is said once, before anything is made. GNU's assembler is given it, for C too.
before = files_in(folder)
for word in """-adhln=x.lst -a -al --MD=x.d --execstack -R -Z --32 --x32 --mri -M --alternate -msyntax=intel -mmnemonic=intel -mnaked-reg --gstabs --statistics -v --help -o other.s @more --nosuch -nosuch --noexec --L -gdwarf-6
        --defsyms=N=1 -mrelax-relocations=maybe -march -O9 --compress-debug-sections=lzma -malign-branch=jcc""".split():
    code, out, err = run(folder, NPKCEE, "-c", "-Wa,-L," + word, "main.c", "all.s", "all.c")
    check(f"-Wa,{word} is refused", code == 1 and files_in(folder) == before and err.count("\n") == 1 and f'"{word}"' in err and "--as-path=as" in err, err)
for words, wanted in (["-Wa,--defsym"], '"--defsym"'), (["-Wa,-I"], '"-I"'), (["-Xassembler", "--debug-prefix-map"], '"--debug-prefix-map"'), (["-Wa,--defsym,N=x"], "N=x"), (["-Xassembler", "a,b"], '"a,b"'):
    code, out, err = run(folder, NPKCEE, "-c", *words, "all.s")
    check(" ".join(words) + " is refused", code == 1 and files_in(folder) == before and (wanted in err or "not an integer: x" in err), err)
check("-Xassembler at the end", (lambda r: r[0] != 0 and '"-Xassembler" needs something' in r[2])(run(folder, NPKCEE, "-c", "all.s", "-Xassembler")))
code, out, err = run(folder, NPKCEE, "-c", "--as-path=as", "-Wa,-adhln=list", "all.c")
check("a list by GNU's assembler", code == 0 and set(files_in(folder)) - set(before) == {"all.o", "list"} and "%eax" in open(folder + "/list").read(), err)
for word, name in ("--nosuch", "main.c"), ("--nosuch", "all.s"), ("-march=nosuch", "all.s"):
    check(f"GNU's assembler is asked for {word}: {name}", (lambda r: r[0] == 1 and word.split("=")[-1] in r[2])(run(folder, NPKCEE, "-c", "--as-path=as", "-Wa," + word, name)))
# Where nothing is assembled it doesn't matter, as with GCC. Only an assembler can say what's wrong with all.s.
for options in "-S all.c", "-S all.S", "-E all.c", "-MM all.c", "-fsyntax-only all.c", "-S all.s", "-o prog main.o all.o -Wl,--defsym=away=0", "-fsyntax-only all.s", "-c all.s":
    told = []
    for compiler in NPKCEE, "gcc":
        put("all.S", ASKED["all.S"])
        run(folder, compiler, "-c", "main.c", "all.c")
        told.append(run(folder, compiler, "-Wa,--nosuch", *options.split()))
    check(f"-Wa,--nosuch {options}", (told[0][0] == 0) == (told[1][0] == 0) == ("all.s" not in options or "-S" in options) and ("nosuch" in told[0][2]) == (told[0][0] != 0), str(told))
code, out, err = run(folder, NPKCEE, "-Wa,--nosuch", "-c", "-emit-llvm", "all.c")
check("-Wa,--nosuch -c -emit-llvm all.c", code == 0 and not err, err)
check("-S writes the same whatever the assembler is asked for", len({run(folder, NPKCEE, "-S", *words, "all.c", "-o", "-")[1] for words in ([], ["-Wa,--defsym,N=1"], ["-Wa,-L,-msse2avx"], ["-w", "-Isub"])}) == 1)
# LLVM reads what stands in an `asm` then too, so it has to know of -I and -w.
for name in "in.c", "care.c", "k/k.inc", "k/k.bin":
    put(name, ASKED[name])
for options in "-S -Ik in.c", "-S -O2 -Wa,--nosuch -I k in.c", "-S -Ik -fno-integrated-as in.c", "-S -w care.c":
    code, out, err = run(folder, NPKCEE, *options.split(), "-o", "-")
    check(options, code == 0 and out and not err, err)
# C only goes by way of the assembler when it's needed.
for words, wanted in ([], False), (["-Wa,-L"], False), (["-Wa,--fatal-warnings,--noexecstack,-march=generic64"], False), (["-Isub", "-w", "-g"], False), (["-gdwarf-4", "-gz=none"], False), (["-g", "-gz"], True), (["-Wa,--defsym,N=1"], True), (["-Wa,-msse2avx"], True), (["-g", "-Wa,--compress-debug-sections"], True):
    for own in [], ["--as-path=as"]:
        err = run(folder, NPKCEE, "-v", *own, *words, "-c", "all.c")[2]
        check(f"{' '.join(own + words)}: does C need the assembler?", any(os.path.basename(line.split(" ")[0]).startswith("as" if own else "llvm-mc") for line in err.splitlines() if line[0] == "/") == wanted, err)
# Which assembler it is, as with GCC: that's all then, and nothing is made.
for words, wanted in ([], "LLVM version"), (["--as-path=as"], "GNU assembler"):
    for name in "all.s", "all.c", "all.S":
        code, out, err = run(folder, NPKCEE, *words, "-Wa,--version", "-c", name, "-o", "none.o")
        check(f"{' '.join(words)} -Wa,--version {name}", code == 0 and wanted in out and not os.path.exists(folder + "/none.o"), out + err)
# What it's mostly for: assembly that doesn't say so has GNU's linker give the whole program a stack that can be run.
put("all.s", ASKED["all.s"])
for words in [], ["-Wa,--noexecstack"], ["-Xassembler", "--noexecstack"]:
    told = []
    for compiler in [NPKCEE, "--ld-path=ld"], ["gcc"]:
        code, out, err = run(folder, *compiler, *words, "main.c", "all.s", "-Wl,--defsym=away=0", "-o", "prog")
        told.append((code, re.findall(r"GNU_STACK.* (R\w+) ", run(folder, "readelf", "-lW", "prog")[1])))
    check(f"can the stack be run? {' '.join(words)}", told[0] == told[1] and (not words or told[0] == (0, ["RW"])), str(told))
shutil.rmtree(folder)

# What -g and its like ask for: in C, in assembly, and of the linker. Of all these words only -g0 did what it says, and any other one gave all there is, in version 5.
folder = fresh()
put("m.c", "".join(f"struct a_long_name_for_a_struct_{n} {{ int a_long_name_for_a_member_{n}; }} a_long_name_for_a_variable_{n};\n" for n in range(40)) + "static int twice(int n) { return n + n; }\nint main(void) { return twice(4) != 8; }\n")
put("a.s", '.globl g\ng: nop\n ret\n.section .debug_str,"MS",@progbits,1\n' + "".join(f'.string "a long name for a variable {n}"\n' for n in range(40)) + '.section .note.GNU-stack,"",@progbits\n')
run(folder, "gcc", "-g", "-c", "m.c", "-o", "g.o")
before = files_in(folder)


def debug_in(compiler, options, name):
    """How it goes, which files come of it, what a debugger finds there, and what was said."""
    at = fresh()
    shutil.copytree(folder, at, dirs_exist_ok=True)
    out = "x" if name == "g.o" else "x.o"
    code, said, err = run(at, *compiler.split(), *options.split(), *["-c"] * (name != "g.o"), name, "-o", out)
    new, read = sorted(set(files_in(at)) - set(before)), lambda *words: run(at, "readelf", *words, out)[1]
    found = None
    if code == 0:
        info, sections = read("--debug-dump=info"), read("-tW")
        unit = re.search(r"Length: .*\((\d+)-bit\)\n +Version: +(\d)", info)
        found = {"version": unit and unit[2], "bits": unit and unit[1], "types": "(DW_TAG_base_type)" in info and "(DW_TAG_variable)" in info, "lines": bool(re.search(r"^\S+ +\d+ +(?:0x)?[0-9a-f]+", read("--debug-dump=decodedline"), re.M)),
                 "pressed": sorted(set(re.findall("ZLIB|ZSTD", sections))), "names": sorted(set(re.findall(r"\.debug_(?:gnu_)?(?:pub)?names", sections)))}
    shutil.rmtree(at)
    return code == 0, new, found, err


AS_GCC = """-g|-g0|-g2|-g3|-ggdb|-ggdb0|-ggdb2|-ggdb3|-gdwarf|-gdwarf-2|-gdwarf-3|-gdwarf-4|-gdwarf-5|-gdwarf-4 -g|-g -gdwarf-4|-gdwarf-4 -gdwarf|-gdwarf-4 -g0 -g|-g0 -gdwarf-4|-gdwarf-4 -g0|-gdwarf-4 -gdwarf-3|-g1 -g|-g1 -gdwarf-4|-g3 -g0|-g0 -g3|-O2 -g|-O2 -gdwarf-3
-gz|-g -gz|-gz -g|-g -gz=zlib|-g -gz=zstd|-g -gz=none|-gz=zlib -g -gz=none|-gz=zstd|-gz=none|-gdwarf-4 -gz|-O2 -g -gz|-g -gz=zlib-gnu|-g0 -gz|-g -gz -Wa,--nocompress-debug-sections -Wl,--compress-debug-sections=none|-gdwarf32|-gdwarf64|-g -gdwarf32
-gstrict-dwarf|-gno-strict-dwarf|-g -gstrict-dwarf|-gdwarf-2 -gstrict-dwarf|-gcolumn-info|-gno-column-info|-g -gno-column-info|-grecord-gcc-switches|-gno-record-gcc-switches|-gpubnames|-ggnu-pubnames|-gno-pubnames|-gno-gnu-pubnames|-gtoggle|-g -gtoggle|-gtoggle -g|-g0 -gtoggle|-gtoggle -gtoggle|-gno-toggle
-gvariable-location-views|-gno-variable-location-views|-gvariable-location-views=incompat5|-gas-loc-support|-gno-as-loc-support|-gas-locview-support|-gstatement-frontiers|-gno-statement-frontiers|-ginline-points|-gno-inline-points|-gdescribe-dies|-gno-describe-dies|-ginternal-reset-location-views|-gno-split-dwarf
-gstabs|-gstabs+|-gcoff|-gxcoff|-gxcoff+|-gstabs -g""".replace("\n", "|").split("|")
ONLY_LLVMS = "-g -gdwarf64|-gdwarf-4 -gdwarf64|-gdwarf-3 -gdwarf64|-g -gdwarf64 -gdwarf32".split("|")
AS_CLANG = """-g1|-ggdb1|-g -g1|-g3 -g1|-gdwarf-4 -g1|-O2 -g1|-gline-tables-only|-gmlt|-gdwarf-4 -gmlt|-gfull|-gused|-gmodules|-gno-modules|-gsimple-template-names|-gno-simple-template-names|-gtemplate-alias|-gno-template-alias|-gno-embed-source|-g -gz=none -gz=zlib|-gz=zstd -g -gz=zlib
-fno-integrated-as -g|-fno-integrated-as -gdwarf-4|-fno-integrated-as -gdwarf-2 -gz|-g -gpubnames|-g -ggnu-pubnames|-gdwarf-4 -gpubnames|-gdwarf-4 -ggnu-pubnames|-g -gpubnames -gno-pubnames""".replace("\n", "|").split("|")
REFUSED = "-g4|-g10|-ggdb4|-ggdbx|-gdwarf-1|-gdwarf-6|-gdwarf4|-gdwarf-|-gdwarf-44|-gnosuch|-gg|-g=3|-g-|-gno|-gno-|-gno-nosuch|-gomit-frame-pointer|-gzlib|-gz=|-g -gz=nosuch|-gembed-source|-gkey-instructions|-gstabs2".split("|")
wanted = [(o, name, mine, theirs) for options, mine, theirs, names in ((AS_GCC, NPKCEE, "gcc", ("m.c", "a.s", "g.o")), (AS_GCC, WITH_GNUS, "gcc", ("m.c", "a.s")), (ONLY_LLVMS, NPKCEE, "gcc", ("m.c", "a.s")), (AS_CLANG, NPKCEE, "clang-20", ("m.c", "a.s", "g.o")),
          (REFUSED, NPKCEE, "gcc", ("m.c", "a.s", "g.o")), (REFUSED, NPKCEE, "clang-20", ("m.c",))) for o in options for name in names]
with concurrent.futures.ThreadPoolExecutor(8) as pool:
    for (options, name, mine, theirs), got, right in zip(wanted, pool.map(lambda w: debug_in(w[2], w[0], w[1]), wanted), pool.map(lambda w: debug_in(w[3], w[0], w[1]), wanted)):
        check(f"{options} {name}" + " with GNU's" * (mine == WITH_GNUS), got[:3] == right[:3] and got[0] == (options not in REFUSED) and (got[0] or got[3].count("error:") == 1), f"\n  npkcee  {got}\n  {theirs:7} {right}")
        if "stabs" in options and got[0] or "coff" in options:
            check(f"{options} {name} has a warning", got[3].count("warning:") == right[3].count("warning:") == 1 and options.split()[0] in got[3], got[3])
    # Formats that npkcee has nothing for. Clang refuses them, and to GCC they are what's made in place of DWARF.
    for name in "m.c", "a.s", "g.o":
        for options, got in zip(("-gbtf", "-gctf", "-gctf2"), pool.map(lambda o: debug_in(NPKCEE, o, name), ("-gbtf", "-gctf", "-gctf2"))):
            check(f"{options} {name}", not got[0] and not got[1] and f'"{options}" asks for' in got[3], str(got))
# GNU's assembler reads what -S writes, in every version.
for version in "2345":
    for level in "-O0", "-O2":
        code, out, err = run(folder, "sh", "-c", f"{NPKCEE} -gdwarf-{version} {level} -S m.c -o m.s && as --64 m.s -o m.o")
        check(f"-S -gdwarf-{version} {level}", code == 0 and re.findall(r"^ +Version: +(\d)", run(folder, "readelf", "--debug-dump=info", "m.o")[1], re.M) == [version], err)
check("-S and -gz", len({run(folder, NPKCEE, "-S", "-g", *words, "m.c", "-o", "-")[1] for words in ([], ["-gz"], ["-gz=zstd"], ["-Wa,-L"])}) == 1)
check("-gstrict-dwarf is for llc", all(("--strict-dwarf" in run(folder, NPKCEE, "-###", "-g", "-c", *words, "m.c")[2]) == bool(words) for words in ([], ["-gstrict-dwarf"])))
# NIKOS has the types from there, whatever is said.
for options in "", "-g0", "-g1":
    for words in ["--nikos-verify", *options.split()], [*options.split(), "--nikos-verify"]:
        told = [w for line in run(folder, NPKCEE, "-###", *words, "m.c")[2].splitlines() if "npkcee_core" in line for w in re.findall(r'"([^"]*)"', line) if w.startswith("-g")]
        check(" ".join(words), told[-1:] == ["-g"], str(told))
shutil.rmtree(folder)

# What -E says of where each line is from: after a #line too, and whatever the file is called. Both ways, with GCC.
folder = fresh()
for name in "plain.c", "a b.c", "a\\b.c", "\\\\a\\.c", 'a"b.c', "a\\n\\x.c", "a\nb.c", "\u00e9.c", "a\\101.c":
    with open(folder + "/" + name, "w") as f:
        f.write('const char *f = __FILE__;\nint a = nosuch1;\n#line 70\nint b = nosuch2;\n#line 7 "p\\\\q\\"\\162.y"\nconst char *g = __FILE__;\n#pragma x\nint c = nosuch3;\n')
    texts = [run(folder, compiler, "-E", name)[1] for compiler in (NPKCEE, "gcc")]
    told = [[line for line in text.split("\n") if line and not re.match(r'# 0 |# \d+ "(<|/usr/)', line)] for text in texts]
    check(f"-E of {name!r}", told[0] == told[1] and '# 70 ' in texts[0], f"\n  npkcee  {told[0]}\n  GCC     {told[1]}")
    for text in texts:
        with open(folder + "/text.i", "w") as f:
            f.write(text)
        for compiler in NPKCEE, "gcc":
            err = run(folder, compiler, "-c", "text.i")[2]
            check(f"where {name!r} has mistakes, after -E ({os.path.basename(compiler)})", all(f"{where}: error: " in err for where in (name + ":2:9", name + ":70:9", 'p\\q"r.y:9:9')), err[:600])
shutil.rmtree(folder)

# Names with backslashes in them, which Clang takes for slashes: as GCC writes them, and as make reads them.
HARD = ["a b", "a\\b", "a\\ b", "a\\\\ b", "a\\\tb", "a\\\\\\ x\\y b", "a\\#b", "a\\$b", "a\\"]
folder = fresh()
with open(folder + "/hard.c", "w") as f:
    f.write("".join(f'#include "{name}.h"\n' for name in HARD))
for name in HARD:
    open(f"{folder}/{name}.h", "w").close()
told = [run(folder, compiler, "-MM", "-MP", "hard.c") for compiler in (NPKCEE, "gcc")]
told = [(code, rules(out)) for code, out, err in told]
check("backslashes in names", told[0] == told[1] and len(told[0][1]) == len(HARD) + 1, f"\n  npkcee  {told[0]}\n  GCC     {told[1]}")
for name in HARD:
    told = [run(folder, compiler, "-MM", "-MQ", name, "o.c")[:2] for compiler in (NPKCEE, "gcc")]
    check(f"-MQ {name!r}", told[0] == told[1], str(told))
with open(folder + "/two.c", "w") as f:
    f.write('#include "a\\ b.h"\n')
rule = run(folder, NPKCEE, "-MM", "two.c")[1]
with open(folder + "/Makefile", "w") as f:
    f.write(rule + "\t@echo made\n")
code, out, err = run(folder, "make", "-s", "two.o")
check("make finds a header with a backslash and a space", (code, out) == (0, "made\n"), f"{rule!r} {out!r} {err!r}")
shutil.rmtree(folder)

# What the options say of an old mistake: E is refused, w is told of, and . is neither. The last one counts.
OLD = [("", "E"), ("-w", "E"), ("-Wno-error", "E"), ("-Wall", "E"), ("-Wno-int-conversion", "."), ("-Wno-error=int-conversion", "w"), ("-Wno-int-conversion -Wint-conversion", "E"),
       ("-Wno-error=int-conversion -Werror=int-conversion", "E"), ("-Werror=int-conversion -Wno-error=int-conversion", "w"), ("-Wno-error=int-conversion -Wint-conversion", "w"),
       ("-Wno-error=int-conversion -Werror", "w"), ("-Wno-int-conversion -Werror", "."), ("-Wno-error=int-conversion -w", "."), ("-Wno-implicit", "E"), ("-fpermissive", "w"),
       ("-fpermissive -w", "."), ("-fpermissive -Werror", "E"), ("-fpermissive -fno-permissive", "E"), ("-fpermissive -Werror=int-conversion", "E"), ("-std=c89", "w"), ("-ansi", "w"),
       ("-std=gnu89 -Werror=int-conversion", "E"), ("-std=gnu23", "E")]
folder = fresh()
with open(folder + "/five.c", "w") as f:
    f.write("int *five = 5;\n")
gcc = int(run(folder, "gcc", "-dumpversion")[1].split(".")[0])
for options, says in OLD:
    for compiler in (NPKCEE, "gcc")[:2 if gcc >= 14 else 1]:
        code, out, err = run(folder, compiler, *options.split(), "-c", "five.c")
        got = "E" if code else "w" if "warning:" in err else "."
        check(f"{os.path.basename(compiler)} {options} with an old mistake", got == says, f"{got} and not {says}: {err[:200]}")
shutil.rmtree(folder)

# What's made, what it's called, and what the program says.
MADE = [
    ("-c a.c o.c", 0, ["a.o", "o.o"], None), ("-S a.c", 0, ["a.s"], None), ("a.c o.c", 0, ["a.out"], "42"), ("a.c o.c -o p", 0, ["p"], "42"),
    ("-S -emit-llvm o.c", 0, ["o.ll"], None), ("-c -emit-llvm o.c", 0, ["o.bc"], None), ("-c a.c o.c -o x.o", 1, [], None), ("-c wrong.c o.c", 1, ["o.o"], None),
    ("a.c wrong.c", 1, [], None), ("a.c start.S -o p", 0, ["p"], "42"), ("a.c old.i -o p", 0, ["p"], "4"), ("nothing.c", 1, [], None), ("a.c", 1, [], None),
    ("-fsyntax-only a.c", 0, [], None), ("-fsyntax-only wrong.c", 1, [], None), ("-static a.c o.c -o p", 0, ["p"], "42"), ("-no-pie -O2 a.c o.c -o p", 0, ["p"], "42"),
    ("-pthread threads.c -lm -o p", 0, ["p"], "4"), ("-xc old.i a.c -o p", 0, ["p"], "4"), ("--what a.c", 1, [], None), ("-nostdinc -c a.c", 1, [], None),
]
if os.path.exists("/usr/lib/x86_64-linux-musl/crti.o"):
    MADE += [("--target=x86_64-linux-musl a.c o.c -o p", 0, ["p"], "42"), ("--target=x86_64-linux-musl -static -O2 threads.c -lm -o p", 0, ["p"], "4")]
for options, code, files, says in MADE:
    folder = fresh()
    got, out, err = run(folder, NPKCEE, *options.split())
    made = files_in(folder)
    check(options, bool(got) == bool(code) and made == files and (not got or err), f"status {got}, made {made}: {err[:200]}")
    if says is not None and made == files:
        got, out, err = run(folder, "./" + files[0])
        check(options + ", run", (got, out.strip()) == (0, says), f"{got} {out!r}")
    shutil.rmtree(folder)

# Of two options that say how far to go, the one that stops first counts, whichever comes first.
def made_by(compiler, *words):
    folder = fresh()
    code, out, err = run(folder, compiler, *words, "o.c")
    got = code, "a rule" if rules(out).get("o.o") else "the text" if "int other" in out else out, files_in(folder)
    shutil.rmtree(folder)
    return got


for words in itertools.permutations(("-c", "-S", "-fsyntax-only", "-E", "-M", "-MM"), 2):
    told = [made_by(compiler, *words) for compiler in (NPKCEE, "gcc", "clang-20")]
    check(" ".join(words), told[0] == told[1] == told[2] and told[0][0] == 0, f"\n  npkcee  {told[0]}\n  GCC     {told[1]}\n  Clang   {told[2]}")
# NIKOS isn't needed where there's nothing for it to read.
for stop in "-fsyntax-only", "-E", "-MM":
    told = [made_by(NPKCEE, *words) for words in ([stop], [stop, "--nikos-verify"], ["--nikos-verify", stop])]
    check(stop + " and --nikos-verify", told[0] == told[1] == told[2] and told[0][0] == 0, str(told))

# What -D gives a macro, and what each -std= and -f takes for granted.
SHOWN = [
    ("-DX", "X", "1"), ("-DX=", "X", ""), ("-DX=a=b", "X", "a=b"), ("-DX(y)=y+y", "X(3)", "3 +3"), ("-DX=1 -UX", "X", "X"), ("-std=c17", "??(", "["), ("-std=gnu17", "??(", "??("),
    ("-std=c23", "??(", "??("), ("-std=c99", "__STDC_VERSION__", "199901L"), ("-std=iso9899:199409", "__STDC_VERSION__", "199409L"), ("-std=c89", "__STDC_VERSION__", "__STDC_VERSION__"),
    ("-std=c23", "__STDC_VERSION__", "202311L"), ("-fPIC", "__PIC__ __pic__ __PIE__", "2 2 __PIE__"), ("-fPIE", "__PIC__ __PIE__", "2 2"),
    ("-fno-pic", "__PIC__ __PIE__", "__PIC__ __PIE__"), ("-fno-PIE", "__PIC__ __PIE__", "__PIC__ __PIE__"), ("-O2", "__OPTIMIZE__ __NO_INLINE__", "1 __NO_INLINE__"), ("-O0", "__OPTIMIZE__", "__OPTIMIZE__"),
]
folder = fresh()
for options, line, says in SHOWN:
    with open(folder + "/shown.c", "w") as f:
        f.write(line + "\n")
    code, out, err = run(folder, NPKCEE, "-E", "-P", *options.split(), "shown.c")
    check(f"{options}: {line}", code == 0 and out.strip() == says, f"{out!r} {err[:200]}")
shutil.rmtree(folder)

# A library, and a program that needs it.
folder = fresh()
for words in ([NPKCEE, "-shared", "-fPIC", "lib.c", "-o", "libother.so"], [NPKCEE, "a.c", "-L.", "-lother", "-Wl,-rpath," + folder, "-o", "p"]):
    code, out, err = run(folder, *words)
    check(" ".join(words[1:]), code == 0, err[:300])
check("a program with a library", run(folder, "./p")[1] == "7\n")
with open(folder + "/fabs.c", "w") as f:
    f.write('#include <math.h>\n#include <stdio.h>\nint main(int c, char **v) { double d = -1.5 * c; float f = -2.5f * c; long double l = -3.5L * c; printf("%g %g %Lg\\n", fabs(d), fabsf(f), fabsl(l)); }\n')
code, out, err = run(folder, NPKCEE, "-O0", "fabs.c", "-o", "p")
check("fabs without -lm", code == 0 and run(folder, "./p")[1] == "1.5 2.5 3.5\n", err[:300])
code, out, err = run(folder, NPKCEE, "-E", "-P", "b h.h", "a.c")
check("-E", code == 0 and "printf" in out and "#" not in out, err[:200])
with open(folder + "/s.S", "w") as f:
    f.write('.section .note.GNU-stack,"",@progbits\n a.b.c x..y 1.2 .5.e a.1\n#define M .foo\n#define N(x) -x+x 1.x x.x\n M.x -M N(+) N(-)\n'
            '#define E(...) __VA_ARGS__\nE(.size a,\n   .-a;) x\ny E(1\n) z\n')
code, out, err = run(folder, NPKCEE, "-E", "-P", "s.S")
theirs = run(folder, "clang-20", "-E", "-P", "s.S")[1]
check("-E of assembly", out.split() == theirs.split(), f"{out!r}, and Clang {theirs!r}")
check("an argument on two lines, in assembly", " a, .-a; x\n" in out, f"{out!r}")
# What -E writes has to be read as the same tokens again, whatever a macro has put beside what.
marks = "+ - & | < > = # / % : * ! ^ . , ; ( ) [ ] { } ~ ? ... -> ++ -- << >> <= >= == != && || += -= *= /= %= &= ^= |= <<= >>= ## <: :> <% %> %: 1 .5 a 0x1p 2e 'c' \"s\" L u8".split()
with open(folder + "/t.c", "w") as f:
    f.write("#define I(x) x\n#define N\n#define C(a, ...) a, ## __VA_ARGS__;a,__VA_ARGS__\nC(1,2) C( 1 , 2 ) C(1) C(1, )\n")
    f.write("".join(f"x I({a}){b} {a}N {b}\n" for a in marks for b in marks if a not in "()," and b not in "(),"))
code, out, err = run(folder, NPKCEE, "-E", "-P", "t.c")
with open(folder + "/t2.c", "w") as f:
    f.write(out)
tokens = [[l.split("\t")[0].replace("unknown", "hashhash") for l in run(folder, "clang-20", "-fsyntax-only", "-Xclang", "-dump-tokens", x)[2].split("\n") if "\t" in l] for x in ("t.c", "t2.c")]
check("-E of marks side by side", code == 0 and len(tokens[0]) > 5000 and tokens[0] == tokens[1], str([(x, y) for x, y in zip(*tokens) if x != y][:3]) + err[:200])
spaced = run(folder, NPKCEE, "-E", "-P", "t.c")[1].split("\n")[0].strip(), run(folder, "clang-20", "-E", "-P", "t.c")[1].split("\n")[0].strip()
check("the spaces of -E", spaced[0] == spaced[1], str(spaced))
# A file whose last line doesn't end, and a line longer than what's shown of it.
with open(folder + "/cut.h", "w") as f:
    f.write("int cut;\n#define CUT 3")
with open(folder + "/long.c", "w") as f:
    f.write('#include "cut.h"\nint x = CUT;' + " " * 200 + "int y = z;" + " " * 200)
code, out, err = run(folder, NPKCEE, "-c", "long.c")
lines = err.split("\n")
check("a long line", lines[0].startswith("long.c:2:221: error: ") and lines[1][lines[2].index("^")] == "z" and len(lines[1]) < 220 and len(lines) == 4, err[:900])
# A program from standard input, and the macros that -dM lists.
def typed(text, *words, cwd=folder):
    r = subprocess.run(words, cwd=cwd, input=text, capture_output=True, text=True, timeout=60)
    return r.returncode, r.stdout, r.stderr


code, out, err = typed('#include "sub/c.h"\nint main(void) { return __LINE__ + 5; }\n', NPKCEE, "-x", "c", "-", "-o", "from-stdin")
check("-x c -", code == 0 and run(folder, "./from-stdin")[0] == 7, err[:200])
code, out, err = typed("int x = y;\n", NPKCEE, "-c", "-xc", "-", "-o", "no.o")
check("a mistake in -", code == 1 and err.startswith("<stdin>:1:9: error: ") and not os.path.exists(folder + "/no.o"), err[:200])
code, out, err = typed("int x;\n", NPKCEE, "-c", "-")
check("- alone", code == 2 and "-x c" in err, err[:200])
check("-MM -", typed('#include "b h.h"\n', NPKCEE, "-E", "-MM", "-")[1] == typed('#include "b h.h"\n', "clang-20", "-E", "-MM", "-")[1])
macros = """#define a(x, y...) #x y ## x  #y
#define b( x , ... ) __VA_OPT__( (x) , ) x+ +x ## __VA_ARGS__ ## 3 "a  b" /* c */ z
#define c() (1)
#define d -1
#define e
#define f(x) f (x)
#define f2(...) , ## __VA_ARGS__
#define g 1
#undef g
#define A B
"""
told = [sorted(line.rstrip() for line in typed(macros, c, "-E", "-dM", "-")[1].split("\n") if re.match(r"#define ([a-z]\d?|A)\b", line)) for c in (NPKCEE, "clang-20")]
check("-dM", told[0] == told[1] and len(told[0]) == 8, f"\n  npkcee  {told[0]}\n  Clang   {told[1]}")
# When it is: now, by the clock where this is, or when $SOURCE_DATE_EPOCH says, in Greenwich. (tests/clock.py has all the time zones.)
def dated(epoch):
    env = {k: v for k, v in os.environ.items() if k != "SOURCE_DATE_EPOCH"}
    if epoch is not None:
        env["SOURCE_DATE_EPOCH"] = str(epoch)
    out = subprocess.run([NPKCEE, "-E", "-P", "-"], input="__DATE__ __TIME__", cwd=folder, env=env, capture_output=True, text=True).stdout.replace('"', "")
    when = datetime.datetime.strptime(out.strip(), "%b %d %Y %H:%M:%S")
    return (when.replace(tzinfo=datetime.timezone.utc) if epoch is not None else when).timestamp(), out


for epoch in 0, 951782399, 951782400, 951868800, 1735689599, 1735689600, 4107542399, 4107542400, 13574563199, 253402300799:
    check(f"the date at {epoch}", dated(epoch)[0] == epoch, dated(epoch)[1])
check("the date's room", dated(951868800)[1].startswith("Mar  1 2000 00:00:00"), dated(951868800)[1])
check("the date now", abs(dated(None)[0] - time.time()) < 60, dated(None)[1])
# When the file was written to that it's in, or that the macro is used in. What's typed is as old as the file that it's from.
DATED = {"m.c": '#include "h.h"\nmain __TIMESTAMP__ WHEN OF(1) OF(\n2)\n#line 7 "other.c"\nline __TIMESTAMP__\n', "h.h": "#define WHEN __TIMESTAMP__\n#define OF(x) x __TIMESTAMP__\nheader __TIMESTAMP__ WHEN\n", "t.c": "typed __TIMESTAMP__ WHEN\n",
         "run.c": "#include <stdio.h>\nint main(void) { puts(__TIMESTAMP__); return 0; }\n", "old.c": "old __TIMESTAMP__\n", "now.c": "char a[] = __DATE__ __TIME__;\nchar b[] = __TIME__ __DATE__;\n", "none.c": "int x;\n"}
WRITTEN = "touch -d '2021-07-04 12:34:56 UTC' m.c run.c; touch -d '1999-01-02 03:04:05 UTC' h.h; touch -d '2005-05-05 05:05:05 UTC' t.c; touch -d '1960-02-29 01:02:03 UTC' old.c; "
for line, *told in each(DATED, [WRITTEN + "unset SOURCE_DATE_EPOCH; " + line for line in ("$CC -E -P m.c", "TZ=Asia/Kolkata $CC -E -P m.c", "TZ= $CC -E -P m.c", "TZ=:Europe/Berlin $CC -E -P m.c old.c", "TZ=EST5EDT,M3.2.0,M11.1.0 $CC -E -P m.c", "TZ='<+0545>-5:45' $CC -E -P m.c", "TZ=garbage $CC -E -P m.c",
                 "TZDIR=/usr/share/zoneinfo/America TZ=New_York $CC -E -P m.c", "$CC -E -P old.c", "$CC -E -P -include h.h t.c", "$CC -E -P -imacros h.h t.c", "$CC -E -P -DWHEN=__TIMESTAMP__ t.c", "$CC -E -P -x c - < t.c", "$CC -E -P -x assembler-with-cpp t.c", "$CC run.c -o run && ./run", "$CC run.c -save-temps -o run && ./run", "$CC -E run.c -o run.i && $CC run.i -o run && ./run")], NPKCEE, "gcc"):
    words = [re.findall(r'"[^"]*"|\w+', t[1]) for t in told]
    check(line[len(WRITTEN):], told[0][0] == told[1][0] == 0 and words[0] == words[1] and re.search(r"[A-Z]\w\w [A-Z]\w\w [ \d]\d \d\d:\d\d:\d\d \d{4}", told[0][1]) is not None, f"\n  npkcee  {told[0][:3]}\n  GCC     {told[1][:3]}")
# With $SOURCE_DATE_EPOCH a file is from then too, so that what's made is the same whenever it was unpacked: as with Clang. What's no such number is an error, once, and only where the time is asked for, as with GCC.
for line, *told in each(DATED, [WRITTEN + f"SOURCE_DATE_EPOCH={epoch} TZ=Asia/Tokyo $CC -E -P m.c" for epoch in (0, 1000000000, 253402300799)], NPKCEE, "clang-20"):
    check(line[len(WRITTEN):], told[0][0] == told[1][0] == 0 and told[0][1].split() == told[1][1].split(), f"\n  npkcee  {told[0][:3]}\n  Clang   {told[1][:3]}")
for line, *told in each(DATED, [f"SOURCE_DATE_EPOCH='{epoch}' $CC -c {name}" for epoch in ("", "abc", "-1", "5 ", "0x10", "253402300800", "99999999999999999999999") for name in ("now.c", "none.c")], NPKCEE, "gcc"):
    said = [(t[0], t[2].count("error: "), sorted(t[3])) for t in told]
    check(line, said[0] == said[1] and said[0][:2] == ((1, 1) if "now" in line else (0, 0)), f"\n  npkcee  {told[0][:3]}\n  GCC     {told[1][:3]}")
# -dD keeps the lines that make and forget macros where they were.
kept = [[re.sub(r"/\*.*?\*/|\s", "", line) for line in typed("int before;\n" + macros + "int A = g;\n#define f3(q) \\\n q\nint f3(z);\n", c, "-E", "-dD", "-P", "-")[1].split("\n") if re.match(r"int |#undef g|#define ([a-z]\d?|A)\b", line)] for c in (NPKCEE, "clang-20")]
check("-dD", kept[0] == kept[1] and len(kept[0]) == 14, f"\n  npkcee  {kept[0]}\n  Clang   {kept[1]}")
# A file's first line can make a macro, and it's that file's, and not of what came before it.
first = typed("#define A A\nint a;\n", NPKCEE, "-E", "-dD", "-")[1].split("\n")
check("-dD on the first line", first[-4:] == ['# 1 "<stdin>"', "#define A A", "int a;", ""], f"{first[-6:]}")
# The macros that npkcee's own headers make are GCC's, and no others: the other names are the program's.
def names(compiler, header, words): return {l.split()[1].split("(")[0] for l in typed(f"#include <{header}.h>\n", compiler, *words.split(), "-E", "-dM", "-")[1].splitlines() if not l.split()[1].startswith("_")}
for header in "limits", "stdarg", "stddef", "stdbool", "stdint", "iso646", "stdalign", "stdnoreturn", "stdatomic", "float":
    for words in "-ansi", "-std=gnu89", "-std=c99", "-std=gnu99", "-std=c11", "-std=gnu17", "-ansi -D_GNU_SOURCE", "-std=gnu89 -ffreestanding":
        ours, theirs = (names(c, header, words) for c in (NPKCEE, "gcc"))
        check(f"the macros of <{header}.h> {words}", ours == theirs, f"only npkcee {sorted(ours - theirs)}, only GCC {sorted(theirs - ours)}")
# They're written in one form, whatever blanks and comments there are: scripts read them, such as the one that tests glibc's headers.
SPREAD = '#define\tA\t\t1\t+  2 /* x */  3\n#  define B( x,y )  x  ## y   # x\n#undef\tA\n#define C\n#define E   \\\n  "a\tb"  @\n#define V(x, ...)f(x,##__VA_ARGS__)\n#define G( r ... ) __VA_OPT__ ( r )\nint B;\n'
def form(compiler, *words): return [l for l in typed(SPREAD, compiler, "-E", "-dD", *words, "-")[1].split("\n") if re.match(r"#(define [ABCEVG]\b|undef)|int", l)]
for words in (), ("-P",):
    check(f"the form of what -dD writes {words}", form(NPKCEE, *words) == form("gcc", *words) and len(form("gcc", *words)) == 8, f"\n  npkcee  {form(NPKCEE, *words)}\n  GCC     {form('gcc', *words)}")
# -dN keeps their names, and -dI the lines with #include. Letters go together.
PARTS = '#include "sub/c.h"\n#define ONE 1\n#define TWO(x) (x + \\\n ONE)\n#undef ONE\n#  include   <stddef.h>   /* and more */\n#define HEAD "sub/c.h"\n#include HEAD\nint a = TWO(3);\n'
def parts(compiler, letters): return [re.sub(r"/\*.*?\*/", "", l).split() for l in typed(PARTS, compiler, "-E", "-P", "-d" + letters, "-")[1].split("\n") if re.search(r"include|ONE|TWO|int a", l)]
for letters in "D", "N", "I", "DI", "NI":
    check("-d" + letters, parts(NPKCEE, letters) == parts("gcc", letters), f"\n  npkcee  {parts(NPKCEE, letters)}\n  GCC     {parts('gcc', letters)}")
# A call of a function with warning("...") asks the linker for that function. And nobody's asked for a name that C leaves to the program.
TOLD = '__attribute__((warning("no"))) int odd(int, ...);\nint f(void) { return odd(1) + odd(2, 3); }\n'
def asked(text, *words):
    code, out, err = typed(text, NPKCEE, *words, "-x", "c", "-c", "-", "-o", "asked.o")
    return {l.split()[-1] for l in subprocess.run(["nm", "-u", "asked.o"], cwd=folder, capture_output=True, text=True).stdout.splitlines()} - {"_GLOBAL_OFFSET_TABLE_"}, err.count("warning:")
for words in ["-O0"], ["-O2"], ["-O2", "-m32"], ["-O2", "-fno-pic", "-g"]: check("a function to warn of, " + " ".join(words), asked(TOLD, *words) == ({"odd"}, 2), f"{asked(TOLD, *words)}")
NAMES = "#include <stdio.h>\n#include <string.h>\nint same(const void *a, const void *b, size_t n) { return memcmp(a, b, n) == 0; }\nsize_t both(char *d, const char *a) { strcpy(d, a); return strlen(d); }\nint put(char *d, const char *a) { return sprintf(d, \"%s\", a); }\n"
for words, more in (["-std=c17"], set()), (["-std=c17", "-D_GNU_SOURCE"], {"stpcpy"}): check("names that C leaves alone, " + " ".join(words), asked(NAMES, "-O2", *words)[0] - {"strlen", "strcpy", "memcpy", "sprintf"} == {"memcmp"} | more, f"{asked(NAMES, '-O2', *words)}")
check("-dM of nothing", "#define __x86_64__ 1\n" in typed("", NPKCEE, "-E", "-dM", "-")[1])
for limit, fine in (("999999999", True), ("1000000000", False), ("", False), ("1x", False), ("0", True)):
    code, out, err = run(folder, NPKCEE, "-c", "o.c", "-ferror-limit=" + limit)
    check("-ferror-limit=" + limit, (code == 0) == fine and (fine or "needs a number" in err), err[:200])
# Every word of a message, a note and where they're from.
for name, text in (("in.h", "int twice;\n"), ("say.h", '#include "in.h"\n#define TWO(x) twice x\nextern char TWO(;)\n'), ("say.c", 'int z;\n#include "say.h"\n')):
    open(folder + "/" + name, "w").write(text)
said = run(folder, NPKCEE, "-c", "say.c")[2]
want = """in a file included from say.c:2:
say.h:3:13: error: "twice" was a "int", and here it's a "char" [NPKCEE-TYP-043]
     3 | extern char TWO(;)
       |             ^
  in what the macro "TWO" stands for
in.h:1:5: note: it was first declared here
     1 | int twice;
       |     ^
"""
check("the words of a message", said == want, "\n" + said)
# How a type is spelled in a message: as Clang spells it, but for what's given here.
types = """int *|const char *const **|int (*)[3]|void (*)(int, char *, ...)|int (*(*)(void))[5]|unsigned long|anon|enum e|_Complex float|int (*)()|const volatile long double *
const int (*const *)[2][3]|struct no_way *|__int128|int *restrict *|_Bool|union u *|int (**)(struct s, float)|int (*)[]|void (*(*)(int))(void)|unsigned char *const *volatile *|const anon *
unsigned short (*(*(*)(int (*)(char)))[2])(long, ...)|signed char|unsigned __int128 *|long long|unsigned long long (*)(unsigned int)|union u|double *restrict volatile *""".replace("\n", "|").split("|")
with open(folder + "/types.c", "w") as f:
    f.write("struct s { int a; }; typedef struct { int z; } anon; enum e { Q }; union u { int x; };\nvoid f(void) {\nstruct s v; struct no_way *n;\n")
    f.write("".join(f"v = *({t} *)0;\n" if "(" not in t else f"v = ({t})0;\n" for t in types) + "}\n")
told = [re.findall(p, run(folder, *c, "-std=gnu17", "-ferror-limit=0", "-c", "types.c", "-o", "no.o")[2]) for c, p in (((NPKCEE,), r' from "(.*?)" to'), (("clang-20",), r"incompatible type '(.*?)'\n"))]
check("types in messages", len(told[0]) == len(types) and told[0] == told[1], str([x for x in zip(types, *told) if x[1] != x[2]]) + str([len(t) for t in told]))
# Which names other libraries can see, as Clang has it.
SEEN = """#pragma GCC visibility push(hidden)
int a = 1; int f(void) { return a; } extern int g(void); __attribute__((visibility("default"))) int shown = 2;
#pragma GCC visibility push(default)
int b = 1; void h(void) { g(); }
#pragma GCC visibility pop
static __attribute__((visibility("hidden"))) int s = 5; int *t = &s;
#pragma GCC visibility pop
int c = 3; __attribute__((visibility("protected"))) int p = 3; extern int e; int n(void) { return e; }
"""
for more in [], ["-fvisibility=hidden"], ["-fvisibility=default"]:
    told = []
    for compiler in NPKCEE, "clang-20":
        typed(SEEN, compiler, "-w", "-fPIC", *more, "-x", "c", "-c", "-", "-o", "seen.o")
        rows = [line.split() for line in run(folder, "readelf", "-sW", "seen.o")[1].splitlines()]
        told.append(sorted((r[7], r[5]) for r in rows if len(r) == 8 and r[4] == "GLOBAL"))
    check("who sees what " + " ".join(more), len(told[0]) >= 11 and told[0] == told[1], str(told))
# What npkcee can't do is refused, and not left out without a word.
for option in ("-fexec-charset=EBCDIC", "-fgnu-tm", "-fsplit-stack -m32", "-fsplit-stack -fcf-protection", "-fsanitize=hwaddress", "-fsanitize-trap=nothing", "-fsanitize-coverage=some", "-fprofile-instr-generate", "-fgnuc-version=x", "-mx32", "-ftrivial-auto-var-init=one", "-fzero-call-used-regs=some", "-march=pentium", "-mtune=foo", "-mcmodel=tiny", "-fpack-struct=3"):
    code, _, err = typed("int x;\n", NPKCEE, *option.split(), "-x", "c", "-c", "-", "-o", "no.o")
    check(option + " is refused", code != 0 and option.split()[0] in err and not os.path.exists(folder + "/no.o"), err)
for option in ("-fexec-charset=UTF-8", "-mlong-double-64", "-mlong-double-128", "-mabi=ms", "-mms-bitfields", "-masm=intel", "-fgnuc-version=15.2.0", "-ftrampoline-impl=heap", "-fexec-charset=latin1", "-mno-sse", "-fno-rtti", "-mcmodel=small", "-mcmodel=large", "-march=native", "-mtune=znver4", "-fstack-protector-strong", "-ffunction-sections", "-O9", "-fshort-enums", "-fpack-struct=4", "-pg", "-fsanitize=undefined", "-fsanitize=address,undefined", "-fno-sanitize=all", "-fsanitize-recover=all", "-finstrument-functions", "-fprofile-update=atomic"):
    check(option + " is taken", typed("int x;\n", NPKCEE, option, "-x", "c", "-c", "-", "-o", "yes.o")[0] == 0)
TOP = "int f(int x) { volatile int a[4]; a[x] = 1; return a[0]; }\n"
check("-mno-red-zone", ["sub" in typed(TOP, NPKCEE, "-O2", *o, "-x", "c", "-S", "-", "-o", "-")[1] for o in ([], ["-mno-red-zone"])] == [False, True])
LIKELY = """int g(int);
int a(int x) { if (__builtin_expect_with_probability(x > 3, 1, 0.9)) return g(x); return g(-x) + 1; }
int b(int x) { if (__builtin_expect_with_probability(x > 3, 0, 1)) return g(x); return g(-x) + 1; }
int c(int x) { if (__builtin_expect(x > 3, 0)) return g(x); return g(-x) + 1; }
int d(int x) { switch (__builtin_expect_with_probability(x, 7, 0.75f)) { case 1: return g(2); case 7: return g(3); case 100: return g(4); } return x; }
"""
told = [[line.split(" = ")[1] for line in typed(LIKELY, k, "-O1", "-S", "-emit-llvm", "-x", "c", "-", "-o", "-")[1].splitlines() if '!"branch_weights"' in line] for k in (NPKCEE, "clang-20")]
check("how likely each way is", len(told[0]) == 4 and told[0] == told[1], str(told))
check("--version", run(folder, NPKCEE, "--version")[1].startswith("npkcee"))
check("-dumpmachine", run(folder, NPKCEE, "-dumpmachine")[1] == "x86_64-linux-gnu\n")
# What makefiles and configure scripts ask, wherever it stands among the other options.
for words, wanted in ((["-w", "-dumpmachine", "-O2"], "x86_64-linux-gnu"), (["-O2", "-dumpversion"], "15"), (["-print-multiarch"], "x86_64-linux-gnu"), (["-print-multi-os-directory"], "../lib"),
                      (["-print-file-name=libc.a"], "/usr/lib/x86_64-linux-gnu/libc.a"), (["-print-file-name=nothing.a"], "nothing.a"), (["-print-prog-name=nothing"], "nothing")):
    check(" ".join(words), run(folder, NPKCEE, *words)[:2] == (0, wanted + "\n"), str(run(folder, NPKCEE, *words)))
check("-print-libgcc-file-name", os.path.exists(run(folder, NPKCEE, "-print-libgcc-file-name")[1].strip()))
for words in (["-print-sysroot"], ["-m32", "-print-sysroot"]):
    check(" ".join(words) + " without one", run(folder, NPKCEE, *words)[:2] == (0, ""))
narrow = run(folder, NPKCEE, "-m32", "-print-libgcc-file-name")[1].strip()
check("-m32 -print-libgcc-file-name", narrow == "libgcc.a" or os.path.exists(narrow), narrow)
check("-print-prog-name=ld", "LLD 20" in run(folder, run(folder, NPKCEE, "-print-prog-name=ld")[1].strip(), "--version")[1])
check("-print-anything", run(folder, NPKCEE, "-print-anything")[0] != 0)
check("-v and no file", (lambda r: r[0] == 0 and "Target: x86_64-linux-gnu\nThread model: posix\n" in r[2])(run(folder, NPKCEE, "-v")))


def says(what, wanted, *words):
    """That npkcee builds a program from these words, and what it prints. GCC has to agree."""
    for compiler in "gcc", NPKCEE:
        code, _, err = run(folder, compiler, *words, "-o", "said")
        got = run(folder, "./said")[1] if code == 0 else err
        check(f"{what} ({os.path.basename(compiler)})", code == 0 and got == wanted, got[:300])


# -include looks in the folder npkcee is started in first, and -imacros takes only the macros. `@file` has more options.
put("deep/er/first.h", "#define FIRST 6\n")
put("first.h", "#define FIRST 5\n")
put("only.h", "int nothing; int nothing(void);\n#define ONLY \"a b\"\n")
put("deep/er/u.c", """int printf(const char *, ...);
int main(void) { char c = (char)200; printf("%d %d %d %d\\n", c, FIRST, (int)sizeof ONLY, ("\\xff"[0] == 255) + ('\\xff' == 255) + (c == '\\xc8')
#if '\\377' > 0 && defined __CHAR_UNSIGNED__
+ 10
#endif
); return 0; }
""")
put("options", "-O2 -imacros only.h '-include' first.h\n -DNEVER=\"\\\"\" -funsigned-char")
says("-include, -imacros, @file, -funsigned-char", "200 5 4 13\n", "@options", "deep/er/u.c")
says("-fsigned-char", "-56 5 4 1\n", "-imacros", "only.h", "-include", "first.h", "-funsigned-char", "-fsigned-char", "deep/er/u.c")
# A header that's compiled as a program finds itself, and as a header it asks for the next one.
ITSELF = {"one/z.h": "#include_next <z.h>\n#ifndef ONE\n#define ONE\nint one;\n#endif\n", "two/z.h": "int two;\n"}
for line, mine, theirs in each(ITSELF, [f"$CC -w -Ione -Itwo {how} one/z.h" for how in ("-E -P", "-P -E -x c", "-x c -MM")] + ["cd one && $CC -w -I. -I../two -E -P z.h"], NPKCEE, "gcc"):
    check("a header by itself: " + line, (mine[0], set(mine[1].split())) == (theirs[0], set(theirs[1].split())) and mine[0] == 0, str((mine, theirs)))
# A folder that's named twice is looked in once, or #include_next would find the same file again.
put("one/z.h", "int one;\n#include_next <z.h>\n")
put("two/z.h", "int two;\n#include_next <z.h>\n")
put("three/z.h", "int three;\n")
for words in ["-Ione", "-Ione", "-Itwo", "-Ithree"], ["-Itwo", "-Ione", "-I./two/", "-Ithree"], ["-Itwo", "-I" + folder + "/two", "-Ione", "-isystem", "two", "-Ithree"], ["-Ione", "-isystem", "one", "-isystem", "one//", "-isystem", "three"]:
    told = [re.findall("int (\\w+);", typed("#include <z.h>\n", k, *words, "-E", "-P", "-x", "c", "-", "-o", "-")[1]) for k in (NPKCEE, "clang-20")]
    check("folders named twice " + " ".join(words), len(told[0]) > 1 and told[0] == told[1], str(told))
# Where the text is from: each file that's gone into, even if none of its text is written, and where it goes on after it.
def places(cc, *words):
    found = [m.groups()[:3] for m in re.finditer(r'^# (\d+) "(.*?)"( [12])?', run(folder, cc, "-E", *words)[1], re.M)]
    return [(name, line if which == " 2" else "", which) for line, name, which in found if which and not re.search("stdc-predef|features.h|lib/gcc|npkcee", name) and name[0] != "<"]


for name in ("a.c", "b h.h"):
    check(f"-E's lines for {name}", places(NPKCEE, name) == places("gcc", name) != [], str(list(zip(places(NPKCEE, name), places("gcc", name)))[:8]))
with open(folder + "/twice.c", "w") as f:
    f.write('#import "first.h"\n#import "first.h"\n#include "first.h"\nint x = 1\\u00c0;\n')
said = run(folder, NPKCEE, "-E", "-P", "twice.c")
check("#import", said[0] == 0 and said[1].count("before") <= 1 and "1\\u00c0" in said[1], said[2])
check("## in assembly", typed("#define T(n) .text.##n\nT(a)\n", NPKCEE, "-E", "-P", "-x", "assembler-with-cpp", "-")[1].strip() == ".text.a")
said = [typed("extern inline int f(void) { return 1; }\nint g(void) { return f(); }\nint f(void) { return 2; }\n", NPKCEE, *words, "-c", "-x", "c", "-", "-o", "g.o")[0] for words in (["-fgnu89-inline", "-std=gnu99"], ["-std=gnu99", "-fgnu89-inline"], ["-std=gnu99"])]
check("-fgnu89-inline", said == [0, 0, 1], str(said))
with open(folder + "/versions.c", "w") as f:
    f.write('__attribute__((symver("f@V_1"))) int old(void) { return 1; }\n__attribute__((__symver__("f@@V_2"))) int new(void) { return 2; }\n')
with open(folder + "/versions.map", "w") as f:
    f.write("V_1 { global: f; g; local: *; };\nV_2 { } V_1;\n")
said = run(folder, NPKCEE, "-shared", "-fPIC", "versions.c", "-Wl,--version-script=versions.map", "-o", "versions.so")
check("symver, and a version for what isn't there", said[0] == 0 and {"f@V_1", "f@@V_2"} <= set(run(folder, "nm", "-D", "versions.so")[1].split()), said[2])
# What a name stands for when it's said more than once, or in a function, where GCC and Clang don't take it. GCC refuses some of these, where the same is only said again, and Clang others.
REAL = "int real(void) { return 1; }\nint other(void) { return 2; }\nstatic void *choose(void) { return other; }\nint printf(const char *, ...);\n"
for text, wanted in (('int f(void) __attribute__((alias("real")));\nint f(void) __attribute__((alias("real")));\n', "1"), ('int f(void) __attribute__((alias("real")));\n#pragma weak f = real\n', "1"), ('int f(void) __attribute__((ifunc("choose")));\nint f(void) __attribute__((ifunc("choose")));\n', "2"),
                     ("#pragma weak f = real\n#pragma weak f = other\nint f(void);\n", "2"), ("#pragma weak f = real\nint f(void);\n#pragma weak f = real\n", "1"), ('int f(void);\nint f(void) __attribute__((alias("other")));\nint f(void);\n', "2"),
                     ('static int f(void) __attribute__((weakref("other")));\nstatic int f(void);\n', "2"), ('static int f(void) __attribute__((weakref("other")));\nstatic int f(void) __attribute__((weakref("other")));\n', "2")):
    text = REAL + text + "int main(void) { return printf(\"%d\", f()) < 0; }\n"
    told = [typed(text, k, level, "-x", "c", "-", "-o", "stands")[0] or run(folder, "./stands")[1] for k in (NPKCEE, "gcc", "clang-20") for level in ("-O0", "-O2")]
    check(f"{text!r}", told[:2] == [wanted] * 2 and (wanted in told[2:4] or wanted in told[4:] or told[2:].count(1) == 4), str(told))
for text in ('int g(void) { extern int f(void) __attribute__((alias("real"))); return f(); }\n', 'int v = 5;\nint g(void) { extern int f __attribute__((alias("v"))); return f; }\n', 'int g(void) { extern int f(void) __attribute__((ifunc("choose"))); return f(); }\n',
             'int f(void);\nint g(void) { extern int f(void) __attribute__((alias("real"))); return f(); }\n'):
    told = [(r[0], "attribute" in r[2], sorted(line[17:] for line in run(folder, "nm", "inside.o")[1].splitlines() if line[-1] in "fg")) for k in (NPKCEE, "gcc") for r in [typed(REAL + text, k, "-c", "-x", "c", "-", "-o", "inside.o")]]
    check(f"in a function: {text!r}", told[0] == told[1] and told[0][:2] == (0, True), str(told))
# As many versions as are asked for, wherever that's said.
version = lambda *names: f"__attribute__(({', '.join(f'symver({chr(34)}{n}{chr(34)})' for n in names)})) "
for text in (version("f@V1") + version("f@V2") + "int f_new(void) { return 2; }", version("f@V1", "f@@V2") + "int f_new(void) { return 2; }", version("f@V1", "f@@V2") + "int f(void) { return 2; }\nint g(void) { return f(); }",
             version("f@V1") + "int f_new(void);\n" + version("f@V2") + "int f_new(void) { return 2; }\n" + version("f@@V3") + "int f_new(void);", version("f@V1") + "int f_new(void);\n" + version("f@V1") + "int f_new(void) { return 2; }",
             "int real(void) { return 1; }\n" + version("f@V1", "f@@V2") + '__attribute__((alias("real"))) int f_new(void);', version("v@V1", "v@@V2") + "int v_new = 5;", version("v@", "v@@V2") + "int v_new;",
             version("f@V1", "f@V2") + "__attribute__((weak)) int f_new(void) { return 2; }", version("f@V1", "f@V2") + 'int f_new(void) __asm__("its_name");\nint f_new(void) { return 2; }', version("\u00e9@V1") + "int \u00e9(void) { return 2; }",
             "inline " + version("f@V1") + "int f_new(void) { return 2; }\nint g(void) { return f_new(); }", version("f@V1") + "int f_new(void);\nint g(void) { return 1; }", version("f@V1") + "int a(void), b(void);\nint a(void) { return 1; }"):
    for level in "-O0", "-O2":
        told = [(typed(text + "\n", k, level, "-fPIC", "-c", "-x", "c", "-", "-o", k + ".v.o" if k == "gcc" else "v.o")[::2], sorted(line[17:] for line in run(folder, "nm", k + ".v.o" if k == "gcc" else "v.o")[1].split("\n"))) for k in (NPKCEE, "gcc")]
        check(f"the versions in {text!r} with {level}", told[0] == told[1] and told[0][0] == (0, ""), str(told))
check("a version, with -fcommon", typed(version("v@V1") + "int v;\n", NPKCEE, "-fcommon", "-c", "-x", "c", "-", "-o", "v.o")[0] == 0 and " B v@V1\n" in run(folder, "nm", "v.o")[1])
# A function that's an error to call is one only if a call is left when the optimizer is done.
marked = 'void bad(void) __attribute__((error("no such size"))), meh(void) __attribute__((__warning__("rather not")));\nvoid f(int n) { if (sizeof n != %d) bad(); if (n) meh(); }\n'
said = [typed(marked % n, NPKCEE, *words, "-c", "-x", "c", "-", "-o", "marked.o") for n, *words in ((4, "-O2"), (4, "-O2", "-w"), (8, "-O2"), (4, "-O0"))]
check('error("...")', [x[0] for x in said] == [0, 0, 1, 0] and ["rather not" in x[2] for x in said] == [True, False, True, True] and "no such size" in said[2][2], str(said))
check("-E and a header", "#define FIRST 5\n" in run(folder, NPKCEE, "-E", "-dM", "first.h")[1] and run(folder, NPKCEE, "-c", "first.h")[0] != 0)
# Started by its name from here, whatever $PWD says.
os.symlink(NPKCEE + "_core", folder + "/npkcee_core"); shutil.copy(NPKCEE, folder + "/npkcee"); put("bare.c", "int bare;\n")
check("./npkcee", run(folder, "env", "PWD=/", "./npkcee", "-c", "bare.c")[0] == 0)
# GCC's long names.
put("long.c", "int printf(const char *, ...); int main(void) { return printf(\"%ld %d %d\\n\", __STDC_VERSION__, N, __OPTIMIZE__) < 0; }\n")
says("long names", "199901 4 1\n", "--std=gnu99", "--define-macro=N=4", "--optimize=2", "--include-directory=.", "--all-warnings", "--no-warnings", "--static", "long.c", "--debug")
check("--compile --output=", run(folder, NPKCEE, "--compile", "-DN=1", "--optimize", "long.c", "--output=long-out.o")[0] == 0 and os.path.exists(folder + "/long-out.o"))
check("--compiles", run(folder, NPKCEE, "--compiles", "long.c")[0] != 0)
check("-w --version", "npkcee" in run(folder, NPKCEE, "-w", "--version")[1])
# Ways to link, and what's for the linker.
put("g.c", "int g(void) { return 7; }\n")
put("m.c", "int printf(const char *, ...); int g(void);\nint main(void) { return printf(\"%d\\n\", g()) < 0; }\n")
for c in "g", "m":
    check(f"-c {c}.c", run(folder, NPKCEE, "-c", c + ".c")[0] == 0)
check("-r", run(folder, NPKCEE, "-r", "g.o", "m.o", "-o", "both.o")[0] == 0)
for words in ["-static-pie"], ["-static"], ["-static-libgcc", "-z", "now", "-u", "main"]:
    says("both, with " + " ".join(words), "7\n", *words, "both.o")
check("a static program that can be anywhere", run(folder, NPKCEE, "-static-pie", "both.o", "-o", "sp")[0] == 0 and "DYN" in run(folder, "readelf", "-h", "sp")[1] and "INTERP" not in run(folder, "readelf", "-l", "sp")[1])
# A library of the program's own goes before the system's of the same name.
check("a library called libm", run(folder, "ar", "rcs", "libm.a", "g.o")[0] == 0)
says("-L. -lm", "7\n", "m.o", "-L.", "-lm")
run(folder, NPKCEE, "-Wp,-MMD,rule.d,-DX=1", "-c", "g.c")
check("-Wp,-MMD,FILE", rules(open(folder + "/rule.d").read()).get("g.o") == (["g.c"], False))
# What makes a program harder to misuse: the same as in Clang's code, wherever Clang puts it.
HARD = """#include <string.h>
int g(char *); int f(int n) { char a[64]; g(a); return a[n & 63]; } int h(int x) { return x + 1; } int big(void) { char a[40000]; return g(a); }
int at_nothing(int *p) { int v = *p; return p ? v : 9; }
int (*fp)(int) = h; int nothing(const char *s) { return strlen("abc") + (s != 0); }
"""
for words in ["-fstack-protector"], ["-fstack-protector-strong"], ["-fstack-protector-all"], ["-fcf-protection"], ["-fcf-protection=branch"], ["-fcf-protection=none"], ["-fstack-clash-protection"], ["-fno-delete-null-pointer-checks"], \
        ["-fstack-protector-all", "-fno-stack-protector"], ["-fno-builtin-strlen"]:
    told = []
    for k in NPKCEE, "clang-20":
        text = typed(HARD, k, "-O2", "-fno-stack-protector", *words, "-x", "c", "-S", "-", "-o", "-")[1].replace(".addrsig_sym __stack_chk_fail", "")
        told.append([text.count(w) for w in ("endbr64", "__stack_chk_fail", "$4096", "testq", "strlen")])
    check("protection " + " ".join(words), told[0] == told[1], str(told))
# -fhardened turns them all on, but for what the command says itself. Ubuntu's GCC has most of them without being asked, so what's right is written here.
put("hard.c", """#include <stdio.h>
#ifndef _FORTIFY_SOURCE
#define _FORTIFY_SOURCE 0
#endif
#ifndef _GLIBCXX_ASSERTIONS
#define _GLIBCXX_ASSERTIONS 0
#endif
#ifndef __SSP_STRONG__
#define __SSP_STRONG__ 0
#endif
#ifndef __CET__
#define __CET__ 0
#endif
static __attribute__((noinline)) void dirty(void) { volatile char a[900]; for (int i = 0; i < 900; i++) a[i] = 0x11; }
static __attribute__((noinline)) unsigned left(int n) { volatile unsigned x[99]; return x[n + 50]; }     // in the middle, away from the other's canary
int main(int c, char **v) { dirty(); printf("%d %d %d %d %x\\n", _FORTIFY_SOURCE, _GLIBCXX_ASSERTIONS, __SSP_STRONG__, __CET__, left(c) == 0x11111111 ? 1 : left(c)); }
""")
for words, wanted, at_once, told in (("-O2", "0 0 0 0 1", False, 0), ("-fhardened -O2", "3 1 3 3 0", True, 0), ("-fhardened", "0 1 3 3 0", True, 1), ("-fhardened -O2 -D_FORTIFY_SOURCE=1", "1 1 3 3 0", True, 1),
                                     ("-D_FORTIFY_SOURCE=3 -fhardened -O2", "3 1 3 3 0", True, 0), ("-fhardened -O2 -U_FORTIFY_SOURCE -U_GLIBCXX_ASSERTIONS", "0 0 3 3 0", True, 1), ("-fhardened -O2 -no-pie", "3 1 3 3 0", False, 1),
                                     ("-fhardened -O2 -static", "3 1 3 3 0", False, 1), ("-fhardened -O2 -Wl,-z,lazy", "3 1 3 3 0", False, 1), ("-fhardened -O2 -zlazy -w", "3 1 3 3 0", False, 0),
                                     ("-fno-stack-protector -fhardened -O2 -fcf-protection=none -ftrivial-auto-var-init=pattern", "3 1 0 0 fefefefe", True, 3), ("-fhardened -O2 -fstack-protector-all -no-pie -Wno-hardened", "3 1 0 3 0", False, 0),
                                     ("-fhardened -O2 -fno-stack-clash-protection -ftrivial-auto-var-init=uninitialized", "3 1 3 3 1", True, 1), ("-fhardened -O2 -fno-hardened", "0 0 0 0 1", False, 0), ("-static-pie -fhardened -O2", "3 1 3 3 0", True, 0)):
    code, _, err = run(folder, NPKCEE, *words.split(), "hard.c", "-o", "hard")
    is_at_once = "BIND_NOW" in run(folder, "readelf", "-d", "hard")[1]
    check("hard.c with " + words, code == 0 and run(folder, "./hard")[1] == wanted + "\n" and is_at_once == at_once and err.count("warning: -fhardened") == told and err.count("\n") == told, run(folder, "./hard")[1] + str(is_at_once) + err)
code, _, err = run(folder, NPKCEE, "-fhardened", "-Werror", "hard.c", "-o", "harder")
check("-fhardened -Werror", code != 0 and "error: -fhardened" in err and not os.path.exists(folder + "/harder"), err)
check("-fhardened and nothing to compile", run(folder, NPKCEE, "-O2", "-c", "hard.c")[0] == 0 and run(folder, NPKCEE, "-fhardened", "hard.o", "-o", "harder") == (0, "", ""))
# A program can ask which of them there are, and assembly does: <cet.h> has the landing place for jumps, and the note without which nothing comes of the linker's part.
for option in "-fstack-protector", "-fstack-protector-strong", "-fstack-protector-all", "-fcf-protection", "-fcf-protection=branch", "-fcf-protection=return", "-fcf-protection=none", "-fzero-call-used-regs=all", "-ftrapv":
    told = [sorted(line for line in run(folder, k, "-fno-stack-protector", "-fcf-protection=none", option, "-dM", "-E", "-x", "c", "/dev/null")[1].splitlines() if "__SSP" in line or "__CET" in line) for k in (NPKCEE, "gcc")]
    check("the macros of " + option, told[0] == told[1], str(told))
put("lands.S", "#include <cet.h>\n.text\n.globl add\nadd: _CET_ENDBR\n lea (%rdi,%rsi), %eax\n ret\n.section .note.GNU-stack,\"\"\n")
put("jumps.c", '#include <stdio.h>\nint add(int, int); int main(void) { int (*volatile f)(int, int) = add; printf("%d\\n", f(3, 4)); }\n')
for option in "-fcf-protection", "-fcf-protection=branch", "-fcf-protection=return", "-fcf-protection=none":
    told = []
    for k in NPKCEE, "gcc":
        code, _, err = run(folder, k, option, "lands.S", "jumps.c", "-o", "lands")
        told.append((code, run(folder, "./lands")[1], re.findall("x86 feature: .*", run(folder, "readelf", "-n", "lands")[1]), run(folder, "objdump", "-d", "--disassemble=add", "lands")[1].count("endbr64")))
    check("<cet.h> with " + option, told[0] == told[1] and told[0][1] == "7\n", str(told))
# A sum that doesn't fit: of -fwrapv and -ftrapv the last one counts. tests/safer.py has more of them.
put("fits.c", '#include <stdio.h>\nint main(int n, char **a) { int x = 2147483646 + n; printf("%d\\n", x + 1 < x); }\n')
for words, wanted in (["-ftrapv"], None), (["-fwrapv", "-ftrapv"], None), (["-ftrapv", "-fwrapv"], "1\n"), (["-fno-strict-overflow", "-ftrapv", "-O2"], None), (["-ftrapv", "-fno-trapv", "-fwrapv", "-O2"], "1\n"):
    code, _, err = run(folder, NPKCEE, *words, "fits.c", "-o", "fits")
    said = run(folder, "./fits")
    check("a sum that doesn't fit with " + " ".join(words), code == 0 and (said[:2] == (0, wanted) if wanted else said[0] == -6), str(said) + err)
# Signed numbers go round when they're asked to, whichever way that's said.
ROUND = "int f(int x) { return x + 1 > x; }\n"
for words, goes in (["-fwrapv"], True), (["-fno-strict-overflow"], True), (["-fwrapv", "-fno-wrapv"], False), ([], False):
    check("overflow " + " ".join(words), ("$1, %eax" not in typed(ROUND, NPKCEE, "-O2", *words, "-x", "c", "-S", "-", "-o", "-")[1]) == goes)
# At -O0 a few bytes are cleared with no call, and what isn't optimized is still quick.
few = "struct s { int a[9]; } g; void f(void) { struct s v = {{1}}; g = v; }\n"
check("a few bytes cleared", [typed(few.replace("9", n), NPKCEE, "-O0", "-x", "c", "-S", "-", "-o", "-")[1].count("memset") for n in ("9", "16", "17")] == [0, 0, 1])
def made(text, *words):
    """The instructions of a file's only function, with no directives and no labels."""
    return re.findall(r"^\s+([a-z]\w*)", typed(text, NPKCEE, *words, "-x", "c", "-S", "-", "-o", "-")[1], re.M)
# Code that isn't optimized has no jumps to what follows anyway, and compares once.
MACRO = "#define TWICE(x) do { x; x; } while (0)\nvoid f(int *p) { TWICE(*p += 1); TWICE(*p ^= 7); if (*p < 3) { TWICE(*p -= 2); } }\n"
check("do { } while (0) leaves no jump", sorted(w for w in made(MACRO, "-O0") if w.startswith("j")) == ["jge"], str(made(MACRO, "-O0")))
check("a comparison is made once", not [w for w in made("int f(int a, long b) { if (a < b) return 2; if (!!(a == 7)) return 3; if (!a) return 4; return 5; }\n", "-O0") if w.startswith(("set", "test", "movzb"))])
CHOICE = "int f(int c) { return c ? 4 : 5; }\n"
for words, jumps in ([], False), (["--coverage"], True), (["-fprofile-arcs"], True):
    check("a choice of two numbers " + " ".join(words), any(w.startswith("j") and w != "jmp" for w in made(CHOICE, "-O0", *words)) == jumps, str(made(CHOICE, "-O0", *words)))
# The kernel's 32-bit vDSO is built with -mno-fp-ret-in-387, though no function there has such a number.
for ty, whole in ("float", 1), ("double", 2):
    for words, x87 in ([], True), (["-mno-fp-ret-in-387"], False), (["-mno-fp-ret-in-387", "-mfp-ret-in-387"], True):
        code = made("%s f(%s *p) { return *p; }\n" % (ty, ty), "-O2", "-m32", *words)
        check("%s comes back %s" % (ty, " ".join(words)), any(w.startswith("fld") for w in code) == x87 and (x87 or code.count("movl") == 1 + whole), str(code))
for before in "", "__attribute__((sseregparm)) ":
    code = made(before + "long double f(long double *p) { return *p; }\n", "-O2", "-m32", "-mno-fp-ret-in-387")
    check("%slong double comes back in whole registers" % before, not any(w.startswith("f") for w in code) and len(code) == 5, str(code))
# An inline function of a header, such as <stdlib.h>'s atoi, comes from a library where it isn't put in: it isn't this file's, nor hidden.
ATOI = "int h(int); extern inline __attribute__((gnu_inline)) int g(int a) { return h(a) + 1; } int f(int *p) { return g(*p) + g(p[1]); }\n"
for words in ["-m32", "-fPIE"], ["-m32", "-fPIC"], ["-fPIC", "-fvisibility=hidden"], ["-fPIC", "-fvisibility=protected"]:
    out = typed(ATOI, NPKCEE, "-O1", "-fno-inline", *words, "-x", "c", "-S", "-", "-o", "-")[1]
    check("a header's inline function " + " ".join(words), not re.search(r"\.(hidden|protected)\s+g\b", out) and ("-m32" not in words or "g@PLT" in out), out)
check("a header's inline function -fno-plt", "GOTPCREL" in typed(ATOI, NPKCEE, "-O1", "-fno-inline", "-fPIC", "-fno-plt", "-x", "c", "-S", "-", "-o", "-")[1])
# SeaBIOS has -S write lines in an `asm` that no assembler reads, for a script.
ODD = 'void f(void) { __asm__ __volatile__("\\n->here %0 x" : : "i"(4)); }\n'
for words in [], ["-O2"], ["-O2", "-masm=intel"]:
    code, out, err = typed(ODD, NPKCEE, *words, "-x", "c", "-S", "-", "-o", "-")
    check("what an asm says with -S " + " ".join(words), code == 0 and re.search(r"^->here \$?4 x$", out, re.M) and out.count("f:\n") + out.count("f:  ") == 1 and not err, out + err)
check("what an asm says with -c", typed(ODD, NPKCEE, "-x", "c", "-c", "-", "-o", os.devnull)[0] == 1)
# A C library whose <limits.h> comes first, and asks for the compiler's, doesn't get another one's.
os.makedirs(os.path.join(folder, "libc"), exist_ok=True)
with open(os.path.join(folder, "libc", "limits.h"), "w") as f: f.write("#define _LIBC_LIMITS_H_\n#include_next <limits.h>\n")
for compiler in NPKCEE, "gcc":
    code, out, err = typed("#include <limits.h>\n#ifdef _FEATURES_H\n#error another\n#endif\nint a[INT_MAX == 2147483647 ? 1 : -1];\n", compiler, "-Ilibc", "-x", "c", "-c", "-", "-o", os.devnull)
    check("a <limits.h> before the compiler's: " + compiler, code == 0, err)
# -fstrict-aliasing: writing a double changes no int and no pointer, so a loop over m->d reads `m` once. Without the option nobody counts on that.
SCALE = "struct m { int n; double *d; }; void f(struct m *m, double k) { for (int i = 0; i < m->n; i++) m->d[i] *= k; }\n"
for words, counts in ([], False), (["-fstrict-aliasing"], True), (["-fstrict-aliasing", "-fno-strict-aliasing"], False), (["-fno-strict-aliasing", "-fstrict-aliasing"], True):
    check("aliasing " + " ".join(words), ("mulpd" in made(SCALE, "-O2", *words)) == counts)
for before in '__attribute__((optimize("no-strict-aliasing"))) ', '#pragma GCC optimize("no-strict-aliasing")\n':
    check("aliasing after " + before, "mulpd" not in made(before + SCALE if "#" in before else SCALE.replace("void f", before + "void f"), "-O2", "-fstrict-aliasing"))
for text in ("union u { int i; float f; }; int f(union u *a, union u *b) { a->i = 1; b->f = 2; return a->i; }", "union u { int i[2]; float f[2]; }; int f(union u *a, union u *b, int j) { a->i[j] = 1; b->f[j] = 2; return a->i[j]; }",
             "typedef int any __attribute__((may_alias)); int f(any *a, float *b) { *a = 1; *b = 2; return *a; }", "struct __attribute__((may_alias)) s { int i; }; int f(struct s *a, float *b) { a->i = 1; *b = 2; return a->i; }",
             "int f(int *a, char *b) { *a = 1; *b = 2; return *a; }", "int f(int *a, unsigned *b) { *a = 1; *b = 2; return *a; }"):
    check("what can be in the same place: " + text, "$1, %eax" not in typed(text, NPKCEE, "-O2", "-fstrict-aliasing", "-x", "c", "-S", "-", "-o", "-")[1])
# An option that only begins like one that there is. GCC has the first one for Windows alone.
for o in "-fno-keep-inline-dllexport", "-ftree-nothing", "-fsched-nothing", "-finline-nothing", "-fipa-nothing", "-funroll-nothing", "-falign-nothing=8":
    check("no such option " + o, "DRV-001" in typed("int a;\n", NPKCEE, o, "-x", "c", "-c", "-", "-o", "/dev/null")[2])
# Two pointers into one array are a whole number of items apart.
for o, n in ("-O0", 2), ("-O2", 2), ("-O2", 3):
    apart = made("struct s { long a[%d]; }; long f(struct s *p, struct s *q) { return p - q; }\n" % n, o)
    check(f"pointers apart {o} {n}", "sarq" in apart and not [w for w in apart if w.startswith(("idiv", "cmov", "div"))], str(apart))
# tests/steps.py has more about pointers that don't go round.
ROUNDS = "int f(char *p, int n) { return p + n >= p; }\n"
for words, goes in ([], False), (["-fwrapv"], False), (["-fwrapv-pointer"], True), (["-fno-strict-overflow"], True), (["-fno-strict-overflow", "-fstrict-overflow"], False), (["-fwrapv-pointer", "-fno-wrapv-pointer"], False):
    check("a pointer that goes round " + " ".join(words), bool({"cmpq", "testl", "testq", "addq"} & set(made(ROUNDS, "-O2", *words))) == goes, str(made(ROUNDS, "-O2", *words)))
sizes = [len(re.findall(r"\n\s+(?!\.)\w", typed("int f(int *a, int n) { int s = 0; for (int i = 0; i < n; i++) s += a[i] * 7; return s; }\n", NPKCEE, o, "-x", "c", "-S", "-", "-o", "-")[1])) for o in ("-O2", "-Os", "-Oz")]
check("-Os and -Oz are smaller", sizes[0] > sizes[1] >= sizes[2], str(sizes))
check("__OPTIMIZE_SIZE__", ["1" in typed("__OPTIMIZE_SIZE__\n", NPKCEE, o, "-E", "-P", "-x", "c", "-", "-o", "-")[1] for o in ("-O2", "-Os", "-Oz")] == [False, True, True])
# The C library's checks of lengths stop a program that would write past the end, where they do with GCC. What's told here is the first length that's stopped.
# Level 2 also minds members of structs, and level 3 lengths that only the running program knows.
WRITES = ["char a[8]; strcpy(a, from); SEEN(a);", "char a[8]; memcpy(a, from, n); SEEN(a);", "char a[8]; memmove(a + 1, from, n); SEEN(a);", "char a[8]; memset(a, 1, n); SEEN(a);", "char a[8]; snprintf(a, n, \"x\"); SEEN(a);", "char a[8]; fgets(a, n, stdin); SEEN(a);",
          "wchar_t a[8]; wmemcpy(a, (wchar_t *)from, n / 4); SEEN(a);", "struct two s; strcpy(s.a, from); SEEN(&s);", "struct two s; memcpy(s.a, from, n); SEEN(&s);", "struct two *p = unknown(); strcpy(p->a, from);", "struct deep d; strcpy(d.x[0].b, from); SEEN(&d);",
          "struct deep *p = unknown(); strcpy(p->end + 1, from);", "struct deep *p = unknown(); strcpy(p->x[eight / 5].a, from);", "char *p = malloc(8); strcpy(p, from); SEEN(p);", "char *p = malloc(eight); strcpy(p, from); SEEN(p);", "char *p = malloc(eight); memset(p + 2, 1, n); SEEN(p);",
          "char a[eight]; strcpy(a, from); SEEN(a);", "char *p = alloca(eight); strcpy(p, from); SEEN(p);", "char *p = calloc(eight, 2); memcpy(p, from, n); SEEN(p);", "char *p = realloc(malloc(4), eight); strcpy(p, from); SEEN(p);", "char *p = eight > 9 ? malloc(4) : malloc(eight); strcpy(p, from); SEEN(p);",
          "struct tail *p = malloc(sizeof *p + eight); strcpy(p->t, from); SEEN(p);", "struct old *p = malloc(sizeof *p + eight); strcpy(p->t, from); SEEN(p);", "struct old *p = unknown(); strcpy(p->t, from);", "char *p = own(0, 2, eight / 2); strcpy(p, from);", "char *p = own(0, 3, 4); strcpy(p, from);",
          "char *p = late(0, eight); strcpy(p, from);", "char *p = malloc(8); __builtin_strcpy(p, from); SEEN(p);", "char *p = malloc(8); __builtin_memcpy(p, from, n); SEEN(p);", "char *p = malloc(8); (strcpy)(p, from); SEEN(p);", "char *p = malloc(8), *(*volatile f)(char *, const char *) = strcpy; f(p, from); SEEN(p);"]
PAST = {"past.c": """#include <sys/cdefs.h>
#include <alloca.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include <wchar.h>
#define SEEN(p) __asm__ volatile("" : : "r"(p) : "memory")
struct two { char a[8], b[8]; };
struct deep { struct two x[2]; char end[4]; int last; };
struct tail { int n; char t[]; };
struct old { int n; char t[8]; };
static char room[1000];
static __attribute__((noinline)) void *unknown(void) { void *p = room; __asm__ volatile("" : "+r"(p)); return p; }
static __attribute__((noinline, alloc_size(3, 2))) void *own(char c, unsigned n, short m) { return unknown(); }
static void *late(char c, int n) __attribute__((__alloc_size__(2), __noinline__));
static void *late(char c, int n) { return unknown(); }
static void stopped(int n) { _exit(1); }
static void writes(int k, size_t n, int eight, const char *from)
{
    switch (k) {
""" + "".join(f"    case {k}: {{ {w} break; }}\n" for k, w in enumerate(WRITES)) + """    }
    _exit(0);
}
int main(int argc, char **argv)
{
    static char text[100];
    signal(SIGABRT, stopped);
    freopen("/dev/null", "w", stderr);
    for (int k = 0; k < """ + str(len(WRITES)) + """; k++) {
        int fits = -1, stops = 48, how;
        while (stops - fits > 1) {
            int n = (fits + stops) / 2;
            memset(text, 'x', 99); text[n] = 0;
            if (!fork()) writes(k, n, argc + 7, text);
            wait(&how);
            if (WIFEXITED(how) && WEXITSTATUS(how)) stops = n; else fits = n;
        }
        printf("%d\\n", stops);
    }
    return 0;
}
"""}
stops = {}
for line, *told in each(PAST, [f"$CC -w {options} -fno-stack-protector -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE={level} past.c -o p && ./p < /dev/null" for level, ways in ((0, ("-O2",)), (1, ("-O2",)), (2, ("-O2", "-O1", "-O3", "-Os", "-O2 -std=c99 -D_GNU_SOURCE", "-O2 -fstrict-flex-arrays=2", "-O2 -fstrict-flex-arrays", "-O2 -g", "-O0")), (3, ("-O2", "-O1", "-O3", "-O2 -fstrict-flex-arrays", "-O2 -fPIC -g")), (4, ("-O2",))) for options in ways], NPKCEE, "gcc"):
    npkcees, gccs = (dict(zip(WRITES, t[1].split())) for t in told)
    check(line, [t[0] for t in told] == [0, 0] and len(gccs) == len(WRITES) and npkcees == gccs, str(told[0][2]) + str({w: (npkcees.get(w), n) for w, n in gccs.items() if npkcees.get(w) != n}))
    stops[line] = sum(n != "48" for n in npkcees.values())
check("the levels of _FORTIFY_SOURCE", [n for line, n in stops.items() if " -O2 -fno-stack" in line] == [0, 12, 15, 26, 26], str(stops))
# Only what has to be checked goes to a function that checks. Where a length is sure to fit, or nobody knows how much room there is, it's the plain one, as with GCC or Clang. (`made` is as long as the running program says.)
CALLS = ("memcpy(D, f, N)|memmove(D, f, N)|mempcpy(D, f, N)|memset(D, 0, N)|explicit_bzero(D, N)|strcpy(D, f)|strcpy(D, \"abc\")|stpcpy(D, f)|strcat(D, f)|strncpy(D, f, N)|strncat(D, f, N)|strlcpy(D, f, N)|strlcat(D, f, N)|bzero(D, N)|sprintf(D, \"%d\", k)|snprintf(D, N, \"%d\", k)|vsprintf(D, f, ap)|"
         "vsnprintf(D, N, f, ap)|fgets(D, N, st)|fgets_unlocked(D, N, st)|fread(D, 1, N, st)|fread(D, n, N, st)|fread_unlocked(D, 2, N, st)|read(0, D, N)|pread(0, D, N, 0)|readlink(f, D, N)|readlinkat(0, f, D, N)|getcwd(D, N)|confstr(0, D, N)|ttyname_r(0, D, N)|getlogin_r(D, N)|gethostname(D, N)|"
         "getdomainname(D, N)|getgroups(N, D)|realpath(f, D)|ptsname_r(0, D, N)|wctomb(D, k)|wcstombs(D, ws, N)|mbstowcs(D, f, N)|recv(0, D, N, 0)|recvfrom(0, D, N, 0, 0, 0)|poll(D, N, 0)|ppoll(D, N, 0, 0)|wmemcpy(D, ws, N)|wmemmove(D, ws, N)|wmempcpy(D, ws, N)|wmemset(D, 0, N)|wcscpy(D, ws)|wcpcpy(D, ws)|"
         "wcsncpy(D, ws, N)|wcpncpy(D, ws, N)|wcscat(D, ws)|wcsncat(D, ws, N)|wcslcpy(D, ws, N)|wcslcat(D, ws, N)|swprintf(D, N, L\"%d\", k)|fgetws(D, N, st)|wcrtomb(D, k, 0)|mbsrtowcs(D, &f, N, 0)|wcsrtombs(D, &ws, N, 0)|inet_ntop(AF_INET, f, D, N)|inet_pton(AF_INET, f, D)|printf(\"%d\", k)|syslog(0, f)").split("|")
CALLS = [re.sub(r"\bN\b", n, call.replace("D", f"(void *){room}")) for call in CALLS for room in (("d", "p->a", "to", "made") if "D" in call else ("",)) for n in (("2", "65", "n") if re.search(r"\bN\b", call) else ("",))]
CALLER = {"calls.c": "#define _GNU_SOURCE\n" + "".join(f"#include <{h}.h>\n" for h in ("arpa/inet", "poll", "stdarg", "stdio", "stdlib", "string", "strings", "sys/socket", "syslog", "unistd", "wchar")) + "char d[64]; struct { char a[64]; int last; } *p;\n"
          + "".join(f"void f{i}(char *to, const char *f, const wchar_t *ws, FILE *st, int k, size_t n, size_t m, va_list ap) {{ char *made = malloc(m); {call}; free(made); }}\n" for i, call in enumerate(CALLS))}
checked = []
for level in 1, 2, 3:
    called = []
    for compiler in NPKCEE, "gcc", "clang-20":
        out = comes_of(CALLER, compiler, f"$CC -w -O2 -fno-stack-protector -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE={level} -c calls.c && objdump -dr --no-show-raw-insn calls.o")[1]
        called.append([sorted(set(re.findall(r"R_X86_64_PLT32\s+(\w+)", part)) - {"malloc", "free"}) for part in re.split(r"\n[0-9a-f]+ <f\d+>:", out)[1:]])
    check(f"what's called at level {level}", [len(c) for c in called] == [len(CALLS)] * 3 and all(mine in theirs for mine, *theirs in zip(*called)), str([(call, *c) for call, *c in zip(CALLS, *called) if c[0] not in c[1:]][:10]))
    checked.append(sum("_chk" in name for names in called[0] for name in names))
check("how much is checked at each level", checked[0] < checked[1] < checked[2], str(checked))
# Of a level that there isn't, the header says that it's 3. Nothing else is said, and what a program has under such a name is its own.
for line, *told in each({"x.c": "#include <stdio.h>\nint main(void) { char a[4]; return !fgets(a, sizeof a, stdin); }\n", "own/features.h": "#ifndef MINE\n#define MINE 1\n#include_next <features.h>\n#endif\n", "alone/features.h": "#define MINE 2\n",
                         "y.c": "#include <features.h>\n#include <limits.h>\nint x[] = { MINE, __USE_FORTIFY_LEVEL + 0 };\n", "z.c": "#include <features.h>\nint x[] = { MINE };\n"},
                        [f"$CC -O2 {ways} -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE={level} {what}" for level in (2, 3, 4) for ways, what in (("-Wall", "-c x.c"), ("-Wall -Wno-cpp -Werror", "-c x.c"), ("-Iown", "-E -P y.c"), ("-isystem own", "-E -P y.c"), ("-Ialone", "-E -P z.c"), ("-Ialone", "-MM z.c"))], NPKCEE, "gcc"):
    told = [(t[0], t[1].splitlines()[-1:], re.findall("warning: (.*)", re.sub(r" \[[-\w=]+\]", "", t[2])), sorted(t[3])) for t in told]
    check(line, told[0] == told[1] and told[0][0] == 0 and len(told[0][2]) == ("=4" in line and "-Wno" not in line and "alone" not in line), str(told))
# It's one of npkcee's headers, beside the system's. A folder with no C library has none, by whatever header it's asked for. Where only the system's own is there, it's level 2.
HEADER = {"f.c": "#include <features.h>\nint level = __USE_FORTIFY_LEVEL;\n", "s.c": "#include <sys/cdefs.h>\n#include <stddef.h>\n#include <stdio.h>\nint level = __USE_FORTIFY_LEVEL;\nunsigned long f(char *p) { return __glibc_objsize(p); }\n", "h.c": "#if __has_include(<features.h>)\nint yes;\n#endif\n", "n.c": '#include "features.h"\n', "root/usr/include/x.h": "", "with/usr/include/features.h": "#define __USE_FORTIFY_LEVEL 7\n"}
for line, wanted in (("-E -P f.c", "int level = 3;"), ("-E -P s.c", "int level = 3;\nunsigned long f(char *p) { return __builtin_dynamic_object_size (p, 1); }"), ("-E -P h.c", "int yes;"), ("--sysroot=root -E -P h.c", ""), ("--sysroot=with -E -P h.c", "int yes;"),
                     ("--sysroot=with -E -P f.c", "int level = 7;"), ("--sysroot=root -c f.c", None), ("--sysroot=root -c n.c", None), ("-nostdinc -E -P h.c", ""), ("-nostdinc -c f.c", None), ("-nostdinc -isystem /usr/include/x86_64-linux-gnu -isystem /usr/include -w -E -P f.c", "int level = 3;")):
    code, out, err, found = comes_of(HEADER, NPKCEE, f"$CC -O2 -D_FORTIFY_SOURCE=3 {line}")
    check(line, (code, "\n".join(l for l in out.splitlines() if l.startswith(("int", "unsigned"))), err.count("there's no file \"features.h\"")) == ((0, wanted, 0) if wanted is not None else (1, "", 1)), f"{code} {out[-300:]!r} {err!r}")
check("features.h in a rule", [len(re.findall(r"\S*/features\.h", comes_of(HEADER, NPKCEE, f"$CC {how} f.c")[1])) for how in ("-M", "-MM", "-M -nostdinc -isystem /usr/include/x86_64-linux-gnu -isystem /usr/include")] == [2, 0, 1])
# A new file needs its mode, and the C library's functions that look for that pass on their "...". Where the flags are known it's an error at the call, and otherwise the program stops.
OPENS = [f"{name}({first}, {flags}{mode})" for name, first in (("open", '"f"'), ("open64", '"f"'), ("openat", 'AT_FDCWD, "f"'), ("openat64", 'AT_FDCWD, "f"'))
         for flags in ("O_RDONLY", "O_CREAT | O_WRONLY", "O_TMPFILE | O_RDWR", "O_DIRECTORY", "how", "how | O_CREAT") for mode in ("", ", 0600", ", 0600, 1")]
OPENS += [f'mq_open("/f", {flags}{mode})' for flags in ("O_RDONLY", "O_CREAT | O_RDWR", "how") for mode in ("", ", 0600", ", 0600, 0", ", 0600, 0, 1")]
OPENED = {"o.c": "#define _GNU_SOURCE\n#include <fcntl.h>\n#include <mqueue.h>\n" + "".join(f"int f{i}(int how) {{ return {call}; }}\n" for i, call in enumerate(OPENS))
          + "static int nobody_calls(void) { return open(\"f\", O_CREAT); }\nstatic inline int called(const char *name, int how) { return open(name, how); }\nint calls(int how) { const int new = O_CREAT; if (sizeof how == 2) return open(\"f\", O_CREAT); return called(\"f\", how) + open(\"f\", new, 0600); }\n"}
refused = {}
for line, mine, theirs in each(OPENED, [f"$CC -w {options} -fmax-errors=0 -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE={level} {how} o.c" for level, ways in ((0, ("-O2",)), (1, ("-O2",)), (2, ("-O0", "-O1", "-O2", "-Os", "-O2 -std=c99", "-O2 -std=gnu23", "-O2 -fgnu89-inline", "-O2 -g")), (3, ("-O2",))) for options in ways for how in ("-c", "-S")], NPKCEE, "gcc"):
    refused[line] = {int(n): words for n, words in re.findall(r"^o\.c:(\d+):\d+: error: (.*?) \[NPKCEE-TYP-192\]", mine[2], re.M)}
    wanted = {int(n): words for n, words in re.findall(r"inlined from \S+ at o\.c:(\d+):\d+:\n\S+ error: call to \S+ declared with attribute error: (.*)", theirs[2])}
    check(line, refused[line] == wanted and mine[0] == theirs[0] == bool(wanted) and mine[2].count("error:") == len(wanted), str((mine[0], theirs[0], sorted(set(refused[line].items()) ^ set(wanted.items()))[:4], mine[2][-300:])))
check("how many calls of open are refused at each level", [len(found) for line, found in refused.items() if " -O2 -fmax" in line and "-c" in line] == [0, 39, 39, 39] and {len(found) for line, found in refused.items() if " -O0" in line} == {0}, str({line: len(found) for line, found in refused.items()}))
told = comes_of({"o.c": "#include <fcntl.h>\n\nint f(void)\n{\n    return open(\"f\",\n                O_CREAT);\n}\n"}, NPKCEE, "$CC -O2 -D_FORTIFY_SOURCE=1 -c o.c")
check("where a mode is missing", told[0] == 1 and told[2].startswith("o.c:5:16: error: open with O_CREAT or O_TMPFILE in second argument needs 3 arguments") and told[2].count("error") == 1, str(told))
# What only the running program knows, and all else that takes "..." and is checked. A struct's own printf has nothing to do with that.
RUNNING = {"r.c": """#define _GNU_SOURCE
#include <errno.h>
#include <error.h>
#include <fcntl.h>
#include <mqueue.h>
#include <obstack.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <syslog.h>
#include <unistd.h>
#include <wchar.h>
#define obstack_chunk_alloc malloc
#define obstack_chunk_free free
struct printer { int (*printf)(const char *, ...), (*sprintf)(char *, const char *, ...), (*fprintf)(FILE *, const char *, ...), (*open)(const char *, int, ...); int snprintf, error; };
static int own(const char *how, ...) { return printf("[%s]", how); }
static int own_open(const char *name, int how, ...) { return how; }
#define TRY(call) do { fflush(stdout); if (!fork()) { close(2); int fd = call; _exit(fd < 0 ? 1 : 2); } int how; wait(&how); printf("%d %d ", WIFSIGNALED(how) ? WTERMSIG(how) : 0, WIFEXITED(how) ? WEXITSTATUS(how) : 0); } while (0)
int main(int argc, char **argv)
{
    int create = argc > 5 ? O_RDONLY : O_CREAT | O_WRONLY, plain = argc > 5 ? O_CREAT : O_RDONLY;
    char text[40]; wchar_t wide[40]; char *made = 0; struct obstack heap; struct { char a[8], b[32]; } two;
    TRY(open("new", create)); TRY(open("new", create, 0600)); TRY(open("new", plain)); TRY(open64("new", create)); TRY(open64("new", plain)); TRY(openat(AT_FDCWD, "new", create)); TRY(openat(AT_FDCWD, "new", plain, 0600));
    TRY(openat64(AT_FDCWD, "new", create)); TRY(mq_open("/npkcee-no-such-queue", create)); TRY(mq_open("/npkcee-no-such-queue", plain)); TRY(open(".", (argc > 5 ? 0 : O_TMPFILE) | O_RDWR));
    puts(""); unlink("new");
    struct printer p = { own, sprintf, fprintf, own_open, 3, 4 }, *q = &p;
    printf("%d %d %d\\n", p.printf("%d", 1), q->open("x", O_CREAT), p.snprintf + q->error);
    printf("%d %s\\n", p.sprintf(text, "%d+%d", 1, 2), text);
    p.fprintf(stdout, "%s\\n", "by a pointer");
    (printf)("%s\\n", "as it is"); (&printf)("%s\\n", "its address"); int (*volatile f)(const char *, ...) = printf; f("%d\\n", 5);
    printf("%d ", sprintf(text, "%s-%d-%g-%c", "a", 1, 2.5, 'z')); puts(text);
    printf("%d ", snprintf(text, 4, "%s", "longer")); puts(text);
    printf("%d ", swprintf(wide, 40, L"%ls %d", L"wide", 3)); printf("%ls\\n", wide);
    printf("%d ", asprintf(&made, "%s/%Lf", "made", 1.5L)); puts(made);
    fprintf(stdout, "%d %d %d %d %d %d %d %d\\n", 1, 2, 3, 4, 5, 6, 7, 8); fflush(stdout);
    dprintf(1, "%s %d\\n", "straight", 1);
    obstack_init(&heap); obstack_printf(&heap, "%d|%s", 5, "heap"); obstack_1grow(&heap, 0); puts(obstack_finish(&heap));
    if (argc > 5) syslog(LOG_DEBUG, "%d", 1);
    fflush(stdout); dup2(1, 2); error_print_progname = (void (*)(void))abs;
    error(0, ENOENT, "%d", 7); error_at_line(0, 0, "f", 5, "%s", "there");
    TRY(sprintf(two.a, "%s", argc > 5 ? "" : "more than eight")); TRY(snprintf(two.a, argc + 8, "%s", "")); TRY(printf("%d", argc)); puts("");
    if (argc < 5) error(3, 0, "the end");
    return 0;
}
""", "w.c": "#include <stdio.h>\n#include <wchar.h>\nint main(void) { wprintf(L\"%d %ls\\n\", 5, L\"wide\"); fwprintf(stdout, L\"%s\\n\", \"x\"); return 0; }\n"}
stops = []
for line, mine, theirs in each(RUNNING, [f"$CC -w {options} -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE={level} {name}.c -o p && ./p" for name in "rw" for level, ways in ((0, ("-O2",)), (1, ("-O2",)), (2, ("-O0", "-O1", "-O2", "-Os", "-O2 -std=c99 -D_GNU_SOURCE", "-O2 -std=gnu23", "-O2 -g -fPIC")), (3, ("-O1", "-O2"))) for options in ways], NPKCEE, "gcc"):
    check(line, mine[:3] == theirs[:3] and (mine[0], mine[1].count("\n")) == ((3, 18) if " r.c" in line else (0, 2)), str((mine[:3], theirs[:3]))[:1500])
    stops.append(mine[1].split("\n")[0].count("6 0 "))
check("how many calls of open stop at each level", stops[:10] == [0, 6, 0, 6, 6, 6, 6, 6, 6, 6], str(stops))
# So it is with a program's own error("..."): each call that's left when the optimizer is done is named once, however often it was copied, and no other.
GONE = {"e.c": """extern int gone(int) __attribute__((error("this is gone")));
extern int old(void) __attribute__((warning("this is old")));
static const int off = 0;
static inline int by(int x) { return x > 5 ? gone(x) : 0; }
int a(int x) { return gone(x); }
int b(int x) { return off ? gone(x) : old(); }
int c(int x) { return by(1) + by(2); }
int d(int x) { return by(7) + by(8) + by(9); }
int e(int x) { int n = 0; for (int i = 0; i < 3; i++) n += gone(i); return n; }
static int nobody(int x) { return gone(x); }
void f(int x) { if (x > 3 && x < 3) gone(x); }
int g(int x) { return gone(x) + gone(x + 1); }
""", "n.c": "extern int gone(int) __attribute__((error(\"this is gone\")));\nint a(int x) { return sizeof x == 2 ? gone(x) : x; }\n", "l.c": "void late(void);\nvoid f(void) { late(); }\nvoid late(void) __attribute__((error(\"too late\")));\n",
        "m.c": "extern int gone(int) __attribute__((error(\"this is\\n\\x01gone\")));\n#define TWICE(x) gone(x)\nint a(int x) { return TWICE(x); }\n"}
for line, mine, theirs in each(GONE, [f"$CC {how} {what} {name}.c" for name in "enl" for how in ("-O1", "-O2", "-Os", "-O3 -g") for what in ("-c", "-S")], NPKCEE, "gcc"):
    lines = [sorted(set(re.findall(r"^e\.c:(\d+):\d+: error: ", t[2], re.M)), key=int) for t in (mine, theirs)]
    fine = mine[0] == theirs[0] and lines[0] == lines[1] and sorted(mine[3]) == sorted(theirs[3])
    check(line, fine and mine[2].count("this is gone") == 5 * ("e.c" in line) and mine[2].count("this is old") == ("e.c" in line) and mine[2].count("too late") == ("l.c" in line), str((mine, theirs[:3])))
told = comes_of(GONE, NPKCEE, "$CC -O2 -c m.c")
check("odd words of a program", told[0] == 1 and told[2] == "m.c:3:23: error: this is\n\x01gone [NPKCEE-TYP-192]\n     3 | int a(int x) { return TWICE(x); }\n       |                       ^\n  in what the macro \"TWICE\" stands for\n", str(told))
# With whatever header comes first, and only once.
for line, mine, theirs in each({f"{name}.c": "".join(f"#include <{h}.h>\n" for h in headers) + "int f(void) { return open(\"f\", O_CREAT); }\n" for name, headers in (("a", ("fcntl",)), ("b", ("sys/cdefs", "fcntl")), ("c", ("features", "fcntl")), ("d", ("stddef", "limits", "stdio", "fcntl", "sys/cdefs")), ("e", ("fcntl", "features", "sys/cdefs", "fcntl", "stdio")))},
                               [f"$CC -O2 -std={std} -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE={level} -c {name}.c" for name in "abcde" for level in (1, 2, 3, 4) for std in ("gnu89", "gnu23")], NPKCEE, "gcc"):
    words = [(len(re.findall("needs 3 arguments", t[2])), len(re.findall("warning: .*treated like 3 on this platform", t[2])), t[0]) for t in (mine, theirs)]
    check(line, words[0] == words[1] == (1, "=4" in line, 1), str((words, mine[2], theirs[2])))

# Calls that write past the end of a variable: what the -W options and #pragma GCC diagnostic say of them, line by line as with GCC. tests/errors/overflows.c has the calls.
PAST = "#include <stdio.h>\n#include <string.h>\n#include <unistd.h>\nextern char d[8];\nvoid a(const char *f) { memcpy(d, f, 9); }\nvoid b(void) { sprintf(d, \"12345678\"); }\nvoid c(int k) { sprintf(d, \"%08x\", k); }\nvoid e(void) { read(0, d, 9); }\n"
AROUND = "#include <stdio.h>\n#include <string.h>\nextern char d[8];\n" + "".join(f'#pragma GCC diagnostic {how}\nvoid a{i}(const char *f) {{ memcpy(d, f, 9); }}\nvoid b{i}(void) {{ sprintf(d, "12345678"); }}\n' for i, how in enumerate(
    ('push', 'ignored "-Wstringop-overflow"', 'ignored "-Wformat-overflow"', 'pop', 'push', 'ignored "-Wstringop-overflow="', 'ignored "-Wformat-overflow="', 'pop', 'error "-Wstringop-overflow"', 'error "-Wformat-overflow=1"', 'ignored "-Wall"', 'ignored "-Wformat"', 'warning "-Wformat-overflow"')))
HOWS = ["", "-w", "-Wall", "-Wextra", "-Wno-stringop-overflow", "-Wstringop-overflow=0", "-Wstringop-overflow=1", "-Wstringop-overflow=4", "-Wno-format-overflow", "-Wformat-overflow=0", "-Wformat-overflow=1", "-Wno-format", "-Wno-format -Wformat-overflow",
        "-Wno-stringop-overflow -Wno-format-overflow", "-Werror", "-Werror=stringop-overflow", "-Werror=stringop-overflow=2", "-Werror=format-overflow", "-Werror=format-overflow=1", "-Werror -Wno-error=stringop-overflow", "-Werror -Wno-error=format-overflow=", "-Werror -Wno-error=stringop-overflow=0",
        "-Werror -Wno-stringop-overflow", "-Werror -Wstringop-overflow=0", "-Werror -w", "-Wno-format-overflow -Wall"]
for line, mine, theirs in each({"w.c": PAST, "p.c": AROUND}, [f"$CC {how} -c {name}.c" for name in "wp" for how in HOWS] + ["$CC -Werror=stringop-overflow -Wno-stringop-overflow -c w.c"], NPKCEE, "gcc"):
    came = [(t[0], kinds("w.c" if " w.c" in line else "p.c", t[2])) for t in (mine, theirs)]
    check(line, came[0] == came[1], f"\n  npkcee  {came[0]} {mine[2]}\n  GCC     {came[1]}")
# Clang has one name for both, and none of the levels.
for line, mine, theirs in each({"w.c": PAST}, [f"$CC {how} -c w.c" for how in ("-Wno-fortify-source", "-Werror=fortify-source", "-Werror -Wno-error=fortify-source")], NPKCEE, "clang-20"):
    came = [(t[0], sorted(set(kinds("w.c", t[2])) - {8}), "error: " in t[2]) for t in (mine, theirs)]          # it says nothing of read
    check(line, came[0] == came[1], str(came))
told = comes_of({"m.c": """#include <stdio.h>
#include <string.h>
struct two { char a[8], b[8]; };
void f(struct two *p, char *to, int k, double x) {
char d[8];
memset(d, 0, 9);
memset(d + 7, 0, 2);
memset(d + 8, 0, 1);
memset(to, 0, -1);
fgets(p->b, 80, stdin);
strcpy(d, "a longer text");
strncat(d, to, 8);
sprintf(d, "%08x", k);
sprintf(d, "%f", x);
fread(d, 2, 5, stdin);
}
"""}, NPKCEE, "$CC -O2 -U_FORTIFY_SOURCE -c m.c")
WORDS = ['"memset" writes 9 bytes here, and there\'s room for 8 [-Wstringop-overflow] [NPKCEE-TYP-195]', '"memset" writes 2 bytes here, and there\'s room for 1 [-Wstringop-overflow] [NPKCEE-TYP-195]', '"memset" writes 1 byte here, and there\'s no room for it [-Wstringop-overflow] [NPKCEE-TYP-195]',
         '"memset" writes 18446744073709551615 bytes here, and there\'s nothing that large [-Wstringop-overflow] [NPKCEE-TYP-195]', '"fgets" may write 80 bytes here, and there\'s room for 8 [-Wstringop-overflow] [NPKCEE-TYP-195]', '"strcpy" writes 14 bytes here, with the 0 at the end, and there\'s room for 8 [-Wstringop-overflow] [NPKCEE-TYP-195]',
         '"strncat" may write 9 bytes here, with the 0 at the end, and there\'s room for 8 [-Wstringop-overflow] [NPKCEE-TYP-195]', '"sprintf" writes at least 9 bytes here, with the 0 at the end, and there\'s room for 8 [-Wformat-overflow] [NPKCEE-TYP-196]',
         '"sprintf" may write 9 bytes or more here, with the 0 at the end, and there\'s room for 8 [-Wformat-overflow] [NPKCEE-TYP-196]', '"fread" may write 10 bytes here, and there\'s room for 8 [-Wstringop-overflow] [NPKCEE-TYP-195]']
check("what's said of an overflow", (told[0], re.findall(r"^m\.c:(\d+):\d+: warning: (.*)", told[2], re.M)) == (0, [(str(n), words) for n, words in enumerate(WORDS, 6)]), told[2])
# Whose function it is. C's own are known by their names, whoever declares them, unless -fno-builtin says that they aren't, and the system's if its header has them. One that's "static" is the program's.
WHOSE = {"hand.c": 'typedef unsigned long size_t;\nvoid *memcpy(void *, const void *, size_t);\nint sprintf(char *, const char *, ...);\nextern long read(int, void *, size_t);\nextern char d[8];\nvoid a(const char *f) { memcpy(d, f, 9); }\nvoid b(void) { sprintf(d, "12345678"); }\nvoid c(void) { read(0, d, 9); }\nvoid e(const char *f) { __builtin_memcpy(d, f, 9); }\n',
         "own.c": 'extern char d[8];\nstatic void *memcpy(void *to, const void *from, unsigned long n) { return to; }\nstatic int sprintf(char *to, const char *how, ...) { return 0; }\nstatic long read(int n, void *to, unsigned long m) { return n; }\nvoid a(const char *f) { memcpy(d, f, 9); }\nvoid b(void) { sprintf(d, "12345678"); }\nvoid c(void) { read(0, d, 9); }\n'
                  'void e(const char *f) { __builtin_memcpy(d, f, 9); }\nvoid g(void (*memset)(char *, int, int)) { memset(d, 0, 9); }\n',
         "body.c": '#include <string.h>\n#include <unistd.h>\nextern char d[8];\nvoid *memcpy(void *to, const void *from, size_t n) { char *t = to; const char *f = from; while (n--) *t++ = *f++; return to; }\nvoid a(const char *f) { memcpy(d, f, 9); }\nextern ssize_t read(int, void *, size_t);\nvoid c(void) { read(0, d, 9); }\nvoid e(void *(*g)(void *, const void *, size_t)) { g(d, d, 9); }\n',
         "sys/there.h": '#pragma GCC system_header\n#define COPY(to, from) memcpy(to, from, 9)\n#define NINE 9\nstatic inline void in_it(const char *f) { extern char its[8]; memcpy(its, f, 9); }\n', "here.h": '#define COPY_TOO(to, from) memcpy(to, from, 9)\nstatic inline void in_here(const char *f) { extern char own[8]; memcpy(own, f, 9); }\n',
         "macro.c": '#include <string.h>\n#include "there.h"\n#include "here.h"\nextern char d[8];\nvoid a(const char *f) { COPY(d, f); }\nvoid b(const char *f) { memcpy(d, f, NINE); }\nvoid c(const char *f) { COPY_TOO(d, f); }\n'}
for line, *told in each(WHOSE, [f"$CC -Isys {how} -c {name}.c" for name in ("hand", "own", "body", "macro") for how in ("-O0", "-O2 -U_FORTIFY_SOURCE", "-fno-builtin", "-fno-builtin-memcpy", "-fno-builtin-sprintf", "-ffreestanding")], NPKCEE, "clang-20", "gcc"):
    name = line.split()[-1]
    came = [(t[0], sorted(kinds(name, t[2])), sorted(kinds("here.h", t[2]))) for t in told]
    # For Clang `read` is only its own where nothing of the program's says it once more. To GCC a macro's place is where it was made, and it says nothing of what isn't called.
    check(line, came[0] == came[2 if name == "body.c" else 1] or name == "body.c" and "-O2" in line and came[0] == (0, [5, 7], []), str(came))
    check(line + ", and the system's header", "there.h:" not in told[0][2], told[0][2])
# Each call is told of once, however often npkcee goes over it.
ONCE = """#include <stdio.h>
#include <string.h>
extern char d[8], *f; extern int k;
void a(void) { while (strcpy(d, "12345678")[0]) k++; }
void b(void) { for (memset(d, 0, 9); memcmp(memcpy(d, f, 9), f, 9); memset(d, 1, 9)) k++; }
void c(void) { do k++; while (memcpy(d, f, 9) == f && k); }
void e(void) { k = (memcpy(d, f, 9) ? strlen(strcpy(d, "12345678")) : 0) || memset(d, 0, 9); }
void g(void) { memcpy(d, memset(d, 0, 9), 9); }
void h(void) { switch (((char *)memset(d, 0, 9))[0]) { case 1: k++; } }
void i(void) { char *p = memcpy(d, f, 9) ?: f; p[0] = 1; ({ memset(d, 0, 9); }); }
static inline __attribute__((always_inline)) int pass_on(const char *how, ...) { memset(d, 0, 9); return printf(how, __builtin_va_arg_pack()); }
void j(void) { pass_on("%d", 1); pass_on("%s", "a"); pass_on("%d", 2); pass_on("%g", 1.0); }
void l(void) { d[memset(d, 0, 9) != 0]++; d[memset(d, 0, 9) != 0] += 2; }
void m(void) { static int once = 1; if (once) memset(d, 0, 9); _Static_assert(sizeof(memset(d, 0, 9)) == 8, ""); int v[k + (memset(d, 0, 9) != 0)]; (void)sizeof v; }
"""
for line, told in each({"once.c": ONCE}, [f"$CC {how} -c once.c" for how in ("-O0", "-O2 -U_FORTIFY_SOURCE", "-O2 -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=3", "-g", "-fPIC -O1 -U_FORTIFY_SOURCE")], NPKCEE):
    check(line, {n: len(k) for n, k in kinds("once.c", told[2]).items()} == {4: 1, 5: 4, 6: 1, 7: 3, 8: 3, 9: 1, 10: 2, 11: 1, 13: 2, 14: 2}, told[2])
# What an initializer gives a member `char a[];` is beyond the variable's type, and the initializer can be in another file, or further on. Then nobody knows how much room there is, and a
# program that keeps to it goes on. One that has no initializer has only what its type says.
MORE = {"f.h": "#include <stdio.h>\n#include <string.h>\nstruct f { int n; char a[]; };\nstruct o { int m; struct f in; };\nextern struct f there;\n#define SIZES(e) printf(\"%zd %zd %zd %zd\\n\", __builtin_object_size(e, 0), __builtin_object_size(e, 1), __builtin_object_size(e, 2), __builtin_object_size(e, 3))\n",
        "f.c": """#include "f.h"
extern struct f late;
static struct f hidden;
struct f here = { 3, "abc" }, none;
extern struct o deep;
__attribute__((noinline)) void fill(void) { strcpy(late.a, "xyz"); strcpy(hidden.a, "pqr"); strcpy(there.a, "7654321"); strcpy(here.a, "cba"); }
int main(void)
{
    static struct f own, set = { 3, "abc" };
    fill();
    SIZES(there.a); SIZES(&there); SIZES(here.a); SIZES(&here); SIZES(own.a); SIZES(&own); SIZES(set.a); SIZES(&set); SIZES(deep.in.a); SIZES(&deep.m); SIZES(none.a); SIZES(&none);
    printf("%zd %zd %zd\\n%zd %zd %zd\\n", __builtin_object_size(late.a, 0), __builtin_object_size(late.a, 1), __builtin_object_size(&late, 0), __builtin_object_size(hidden.a, 0), __builtin_object_size(hidden.a, 1), __builtin_object_size(&hidden, 0));
    printf("%s %s %s %s %d\\n", late.a, hidden.a, there.a, here.a, own.n);
    return 0;
}
struct f late = { 3, "123" };
static struct f hidden = { 3, "456" };
""", "g.c": '#include "f.h"\nstruct f there = { 7, "1234567" };\nstruct o deep;\n',
        "no.c": '#include "f.h"\nstruct f none;\nstatic struct f mine;\nint main(int argc, char **argv) { strcpy(argc > 1 ? mine.a : none.a, argv[0]); return mine.n + none.n; }\n'}
for line, mine, theirs in each(MORE, [f"$CC -w {how} f.c g.c -o p && ./p" for how in ["-O0", "-O0 -g -fPIE", "-O2 -U_FORTIFY_SOURCE"] + [f"{o} -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE={n}" for o in ("-O1", "-O2", "-O2 -fPIE", "-O2 -g") for n in "123"]], NPKCEE, "gcc"):
    lines = [t[1].split("\n") for t in (mine, theirs)]
    check(line, mine[0] == theirs[0] == 0 and len(lines[0]) == 16 and lines[0] == lines[1] and lines[0][-2] == "xyz pqr 7654321 cba 0", str((mine[:3], theirs[:3])))
for line, *told in each(MORE, [f"$CC -w -O2 -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE={n} no.c -o p && ./p" for n in "123"], NPKCEE, "gcc"):
    check(line, [t[2].count("buffer overflow detected") for t in told] == [1, 1], str([t[:3] for t in told]))
# A switch on a number that's known leads one way, at -O0 too: there's no warning about the others, and they need no function that isn't there.
ONE_WAY = {"s.c": """#include <stdio.h>
#include <string.h>
extern void nobody(void);
static void a(void) { putchar('a'); }
static void b(void) { putchar('b'); }
#define PUT(x) switch (sizeof(x)) { case 1: a(); break; case 4: b(); memcpy(&x, "1234", 4); break; case 16: nobody(); memcpy(&x, "1234567890123456", 16); break; default: a(); b(); }
int main(void)
{
    char x = 0; int y = 0; long z = 0;
    PUT(x) PUT(y) PUT(z)
    switch (3) { case 1 ... 2: nobody(); break; case 3 ... 5: a(); break; default: nobody(); }
    switch (7) { case 1: nobody(); }
    switch (1) { nobody(); case 1: break; nobody(); }
    enum { k = 2 };
    switch (k) { case 1: nobody(); break; case 2: b(); }
    switch (-1) { case -3 ... -1: a(); break; case 0 ... 9: nobody(); }
    switch (-1) { case 4294967295U: a(); break; default: nobody(); }
    switch (0x100000001LL) { case 1: nobody(); break; case 0x100000001LL: b(); }
    switch ((unsigned char)300) { case 300: nobody(); break; case 44: a(); }
    switch (5) { default: b(); case 6: a(); break; case 7: nobody(); }
    return 0;
}
"""}
for line, mine, theirs in each(ONE_WAY, [f"$CC {how} s.c -o p && ./p" for how in ("-O0", "-O0 -g", "-O1", "-O2")], NPKCEE, "gcc"):
    check(line, mine[:2] == theirs[:2] == (0, "abababaababa") and "TYP-19" not in mine[2], str((mine[:3], theirs[:3])))
# After a warning that's an error npkcee goes on with the other functions, and finds what's wrong there. After a mistake it doesn't, and GCC doesn't even begin.
AFTER = {"two.c": "#include <string.h>\nextern char d[8];\nvoid a(void) { memset(d, 0, 9); }\nvoid b(void) { memset(d, 0, 10); }\nint c(void) { return 1 << 40; }\nvoid e(void) { memset(d, 0, 11); }\n",
         "bad.c": "#include <string.h>\nextern char d[8];\nvoid a(void) { memset(d, 0, 9); }\nvoid b(void) { nosuch(); }\nvoid c(void) { memset(d, 0, 9); }\n",
         "says.c": "#include <string.h>\nextern char d[8];\n#pragma GCC diagnostic error \"-Wstringop-overflow\"\nvoid a(void) { memset(d, 0, 9); }\nvoid b(void) { memset(d, 0, 10); }\n"}
for line, mine, theirs in each(AFTER, [f"$CC {how} -c {name}.c" for name in ("two", "bad", "says") for how in ("-Werror", "-Werror=stringop-overflow", "-Werror -Wno-error=stringop-overflow", "")], NPKCEE, "gcc"):
    name = line.split()[-1]
    came = [(t[0], kinds(name, t[2]), sorted(t[3])) for t in (mine, theirs)]
    if name == "bad.c":
        check(line, came[0][1].pop(3, None) == (["E"] if "-Werror" in line and "-Wno-error" not in line else ["w"]), mine[2])
    check(line, came[0] == came[1], str(came))

# How much room there is for an array at the end of a struct: -fstrict-flex-arrays says which ones can be longer than they say. It's what GCC or Clang says, and at -O0 too.
ENDS = ["none, a", "zero, a", "one, a", "four, a", "mid, a", "in, o.a", "in2, i.o.a", "ends, o[1].a", "ends, o[i].a", "before, f.a", "rows, a[1]", "rows, a[2]", "rows, a[i]", "in_rows, r.a[1]", "in_rows, r.a[2]", "last, u.a", "four, a + 1", "rows, a[1] + 2",
        "&rows, a[1][2]", "&rows, a[2][2]", "&rows, a[i][i]", "&rows, a[1][0]", "&rows, a[1]", "&in_rows, r.a[1][2]", "&four, a[4]", "&four, a[i]", "&before, n", "&in, o", "in_rows, r.a[0] - 4", "before, f.a - 4"]
ROOM = {"e.c": """#include <stdio.h>
struct none { int n; char a[]; }; struct zero { int n; char a[0]; }; struct one { int n; char a[1]; }; struct four { int n; char a[4]; }; struct mid { char a[1]; int n; }; union u { long l; char a[3]; };
struct in { int n; struct one o; }; struct in2 { struct in i; }; struct ends { struct one o[2]; }; struct before { struct four f; int n; }; struct rows { int n; char a[3][4]; }; struct in_rows { int n; struct rows r; }; struct last { int n; union u u; };
struct two { char a[8], b[8]; } s[3]; char v[3][5];
#define P(p, n) (long)__builtin_object_size(p, n)
#define ALL(p) printf("%ld %ld\\n", P(p, 0), P(p, 1))
""" + "".join("__attribute__((noinline)) void f{}(struct {} *p, int i) {{ ALL({}p->{}); }}\n".format(k, e.split(", ")[0].strip("&"), "&" * (e[0] == "&"), e.split(", ")[1]) for k, e in enumerate(ENDS)) + """
__attribute__((noinline)) void known(int i) { ALL(s); ALL(s[1].a); ALL(s[1].a + 2); ALL(&s[1].a[2]); ALL(&s[2]); ALL(&s[2].b[8]); ALL(s[1].b - 3); ALL((char *)&s[2] - 1); ALL(v[1]); ALL(v[1] + 2); ALL(&v[1][2]); ALL(&v[1]); ALL("abc"); }
int main(int argc, char **argv) { static long q[30]; """ + " ".join(f"f{k}((void *)q, argc);" for k in range(len(ENDS))) + """ known(argc); return 0; }
"""}
WAYS = {"": "", "-fno-strict-flex-arrays": "=0", "-fstrict-flex-arrays=0": "=0", "-fstrict-flex-arrays=1": "=1", "-fstrict-flex-arrays=2": "=2", "-fstrict-flex-arrays=3": "=3", "-fstrict-flex-arrays": "=3", "-fstrict-flex-arrays -fstrict-flex-arrays=1": "=1", "-fstrict-flex-arrays=2 -fno-strict-flex-arrays": "=0"}
sizes = {}
for (how, clangs), (line, (code, out, err, _)) in zip(WAYS.items(), each(ROOM, [f"$CC -w -O2 {how} e.c -o e && ./e && $CC -w -O0 {how} e.c -o e && ./e" for how in WAYS], NPKCEE)):
    # Clang only has it with a number.
    others = [comes_of(ROOM, k, f"$CC -w -O2 {o} e.c -o e && ./e")[1].splitlines() for k, o in (("gcc", how), ("clang-20", clangs and "-fstrict-flex-arrays" + clangs))]
    sizes[how] = out.splitlines()
    odd = [(e, n, g, c) for e, n, g, c in zip((ENDS + ["one that's known"] * 13) * 2, sizes[how], *(o * 2 for o in others)) if any(a not in b for a, *b in zip(n.split(), g.split(), c.split()))]
    check(line, code == 0 and [len(sizes[how]), *(2 * len(o) for o in others)] == [2 * len(ENDS) + 26] * 3 and odd == [], str(odd) + err)
check("-fstrict-flex-arrays changes something", len({tuple(s) for s in sizes.values()}) == 4)
for how in "=4", "=-1", "=", "=x":
    told = comes_of({"x.c": "int x;\n"}, NPKCEE, f"$CC -fstrict-flex-arrays{how} -c x.c")
    check("-fstrict-flex-arrays" + how, (told[0], told[2].count(f"-fstrict-flex-arrays{how}\""), told[3]) == (1, 1, {}), str(told[:3]))

# alloc_size is about whole numbers that a function is given, and a pointer that it returns. For anything else it does nothing, and that's said, as with GCC.
OWN = ["void *f(size_t) A(1);", "void *f(size_t) A(2);", "void *f(size_t) A(0);", "void *f(char *) A(1);", "int f(size_t) A(1);", "void *f(size_t, int) A(1, 2);", "void *f(size_t, int) A(1, 3);", "void *f(size_t, int) A(0, 1);", "void *f() A(1);", "void *f(size_t) A();", "void *f(size_t) A(-1);",
       "void *f(double) A(1);", "void *f(size_t, size_t, size_t) A(1, 2, 3);", "void *f(char, ...) A(2);", "void *f(char, ...) A(1);", "typedef void *f(size_t) A(1);", "void *f(unsigned __int128) A(1);", "void *f(_Bool) A(1);", "enum e { E }; void *f(enum e) A(1);", "void *f(void) A(1);", "char *f(short) A(1);", "__typeof__(sizeof 1) f(int) A(1);", "void A(1) *f(int);", "A(1) void *f(int);"]
for text in OWN:
    for line, *told in each({"a.c": "#include <stddef.h>\n" + re.sub(r"A(\(.*?\))(?=;| \*f| void)", r"__attribute__((alloc_size\1))", text) + "\n"}, ["$CC -c a.c", "$CC -Werror -c a.c", "$CC -w -c a.c"], NPKCEE, "gcc"):
        said = [(t[0], len(re.findall(r"(?:warning|error): (?!all warnings)", t[2])), sorted(t[3])) for t in told]
        check(f"{text} {line}", said[0] == said[1], f"{told[0][2]} {told[1][2]}")
# Which size is meant has to be said, with one of four numbers.
for which in "0", "1", "2", "3", "4", "-1", "n", "1 + 1", "'\\3'", "sizeof(int)", "0, 1":
    for name in "__builtin_object_size", "__builtin_dynamic_object_size":
        told = [comes_of({"a.c": f"unsigned long f(char *p, int n) {{ return {name}(p, {which}); }}\n"}, k, "$CC -c a.c") for k in (NPKCEE, "gcc")]
        check(f"{name}(p, {which})", (told[0][0] == 0) == (told[1][0] == 0) == (which in ("0", "1", "2", "3", "1 + 1", "'\\3'")), told[0][2] + told[1][2])
# An inline function that asks how large the member is that it was given: a call in this file says so, and other files call it with nothing more than C has.
SHARED = {"a.c": """#include <stddef.h>
struct big { long a, b, c; }; struct small { int a; char *p; }; struct two { char a[8], b[8]; } pair;
#define ROOM inline __attribute__((always_inline))
ROOM size_t room(char *p, int k) { return k ? __builtin_object_size(p, 1) : 0; }
ROOM struct big large(struct big b, char *p, struct small s, char *q, double d, signed char c) { b.a = __builtin_object_size(p, 1); b.b = __builtin_object_size(q, 1) + s.a; b.c = d + c; return b; }
ROOM signed char narrow(signed char c, char *p) { return c + (signed char)__builtin_object_size(p, 1); }
ROOM void none(char *p, size_t *r) { *r = __builtin_object_size(p, 1); }
ROOM struct small pieces(struct small s, char *p) { s.a += (int)__builtin_object_size(p, 1); return s; }
ROOM size_t stays(char *p) { return __builtin_object_size(p, 1); }
struct big b; struct small s; size_t r;
void here(size_t *to) { to[0] = room(pair.a + 1, 1); to[1] = stays(pair.a + 3); to[2] = large(b, pair.a, s, pair.a + 2, 1, 1).b; to[3] = narrow(1, pair.a); none(pair.a + 4, &r); to[4] = r; to[5] = pieces(s, pair.b).a; }
extern size_t room(char *, int); extern struct big large(struct big, char *, struct small, char *, double, signed char); extern signed char narrow(signed char, char *); extern void none(char *, size_t *); extern struct small pieces(struct small, char *);
/* This body is only for this file, and there's another for the rest. */
extern inline __attribute__((gnu_inline, always_inline)) size_t twice(char *p) { return __builtin_object_size(p, 1); }
size_t first(void) { return twice(pair.a + 2); }
size_t twice(char *p) { return 77; }
size_t (*by_pointer)(char *) = twice;
ROOM int weak1(void) { return 1; } extern int weak1(void) __attribute__((weak));
ROOM int weak2(char *p) { return 1 + (int)__builtin_object_size(p, 1); } extern int weak2(char *) __attribute__((weak));
ROOM int hidden(char *p) { return 1 + (int)__builtin_object_size(p, 1); } extern int hidden(char *) __attribute__((visibility("hidden")));
""", "b.c": """#include <stdio.h>
struct big { long a, b, c; }; struct small { int a; char *p; };
extern size_t room(char *, int), first(void), twice(char *), (*by_pointer)(char *); extern struct big large(struct big, char *, struct small, char *, double, signed char); extern signed char narrow(signed char, char *);
extern void none(char *, size_t *), here(size_t *); extern struct small pieces(struct small, char *); extern int weak1(void), weak2(char *), hidden(char *);
int main(void)
{
    char x[5]; size_t r, all[6]; struct small s = { 3, x }; struct big b = { 1, 2, 3 };
    here(all); for (int i = 0; i < 6; i++) printf("%zd ", all[i]);
    printf("%zd %zd %zd\\n", first(), twice(x), by_pointer(x));
    __asm__ volatile("mov $1, %%rdx; mov $1, %%rcx; mov $1, %%r8; mov $1, %%r9" : : : "rdx", "rcx", "r8", "r9");
    printf("%zd %d ", room(x, 1), narrow(5, x)); none(x, &r); b = large(b, x, s, x, 2.5, -1); s = pieces(s, x);
    printf("%zd %ld %ld %ld %d %d %d %d %d\\n", r, b.a, b.b, b.c, s.a, s.p == x, weak1(), weak2(x), hidden(x));
    return 0;
}
""", "w.c": "int weak1(void) { return 10; }\nint weak2(char *p) { return 20; }\n"}
for line, *told in each(SHARED, [f"$CC -w {options} a.c b.c {more} -o p && ./p" for options in ("-O2", "-O1", "-O3", "-Os", "-O2 -g", "-O2 -fPIC", "-O2 -fno-pie -no-pie", "-O2 -ffunction-sections -Wl,--gc-sections", "-O2 -fvisibility=hidden") for more in ("", "w.c")], NPKCEE, "gcc"):
    check(line, told[0][0] == 0 and told[0][1] == told[1][1] and told[0][1].endswith("10 20 0\n" if "w.c" in line else "1 0 0\n"), str(told[0][:3]) + str(told[1][:3]))
wanted = [comes_of(SHARED, k, "$CC -w -O2 -c a.c && nm a.o && $CC -w -O0 a.c b.c w.c -o p && ./p") for k in (NPKCEE, "gcc")]
names = [sorted(re.findall(r"(?m)^\S+ ([A-Z]) (\w+)$", t[1])) for t in wanted]
check("what other files see of inline functions", names[0] == names[1] != [] and wanted[0][1].splitlines()[-1] == wanted[1][1].splitlines()[-1], str(wanted))

# What #embed puts in belongs to what a file is made from. GCC only looks for <these> where --embed-dir says.
put("em/e.c", """#include "h.h"
const unsigned char a[] = {
#embed "data.bin"
}, b[] = {
#embed "sub/more data.bin" limit(2)
}, c[] = {
#embed <far.bin>
}, d[] = { 0,
#embed "none.bin" if_empty(7)
};
#if __has_embed("asked.bin") && 0
#embed "skipped.bin"
#endif
#include "h2.h"
""")
put("em/h.h", 'static const unsigned char h[] = {\n#embed "data.bin"\n};\n')
put("em/h2.h", "")
for name in "data.bin", "sub/more data.bin", "far/far.bin", "asked.bin", "skipped.bin":
    put("em/" + name, "bytes")
put("em/none.bin", "")
gcc_embeds = gcc >= 15
for options in "-MM", "-M", "-MM -MP", "-MMD -MP -c -o e.o", "-MD -c -o e.o", "-MMD -MF r.d -MT all -S -o e.s", "-MM -include far/far.h":
    told = []
    put("em/far/far.h", "")
    for compiler in (NPKCEE, "gcc") if gcc_embeds else (NPKCEE,):
        code, out, err = run(folder + "/em", compiler, "-std=c23", *options.split(), "--embed-dir=far", "e.c")
        for name in "e.d", "r.d":
            if os.path.exists(folder + "/em/" + name):
                out += open(folder + "/em/" + name).read()
                os.remove(folder + "/em/" + name)
        told.append((code, {t: own for t, (own, _) in rules(out).items()}))
    first = list(told[0][1].values())[0] if told[0][1] else []
    check("#embed and " + options, told[0] == told[-1] and [w for w in first if w != "far/far.h"] == ["e.c", "h.h", "data.bin", "sub/more\\ data.bin", "far/far.bin", "none.bin", "h2.h"], f"\n  npkcee  {told[0]}\n  GCC     {told[-1]}")
rule = run(folder + "/em", NPKCEE, "-std=c23", "-MM", "-isystem", "far", "e.c")[1]
put("em/Makefile", rule + "\t@echo made; touch e.o\n")
made = []
os.remove(folder + "/em/e.o")
for touched in None, None, "data.bin", "sub/more data.bin", "asked.bin":
    if touched:
        os.utime(folder + "/em/" + touched, (time.time() + 60 + len(made),) * 2)
    made.append(run(folder + "/em", "make", "-s", "e.o")[1])
    os.path.exists(folder + "/em/e.o") and os.utime(folder + "/em/e.o", (time.time() + 60 + len(made) - 0.5,) * 2)
check("make builds again when what's embedded changes", made[0] == "made\n" and made[1] == "" and made[2] == "made\n" and made[3] == "made\n" and made[4] == "", str(made))


# Other names for the folders: the same in macros and for a debugger as with GCC 15, which cuts at the last `=`.
def names_in(compiler, where, *words):
    """What the macros say, and what a debugger is told the file and the folder are."""
    code, out, err = run(where, compiler, "-g", "-c", *words, "-o", folder + "/names.o")
    if code:
        return "refused"
    data = open(folder + "/names.o", "rb").read()
    info = run(folder, "readelf", "--debug-dump=info", "names.o")[1]
    return (sorted(set(m.decode() for m in re.findall(rb"@([ -~]+)\0", data))),
            [m.split(": ")[-1] for m in re.findall(r"DW_AT_(?:name|comp_dir) *: (.*)", info)[:20] if ".c" in m or "/" in m][:2])


put("map/s=1/n.c", '#include "n.h"\nconst char *a = "@" __FILE__, *b = "@" __BASE_FILE__;\n#line 7 "/else/where.c"\nconst char *c = "@" __FILE__;\n#line 5 "n.c"\nint f(void) { return 0; }\n')
put("map/s=1/n.h", 'static const char *h __attribute__((used)) = "@" __FILE__;\n')
os.makedirs(folder + "/map/out")
whole = folder + "/map/s=1/n.c"
for options in (["-ffile-prefix-map={0}=/M"], ["-fdebug-prefix-map={0}=/M"], ["-fmacro-prefix-map={0}=/M"], ["-ffile-prefix-map={0}/="], ["-ffile-prefix-map={0}/s=1=."], ["-ffile-prefix-map={0}/s=/cut"],
                ["-ffile-prefix-map={0}=/one", "-ffile-prefix-map={0}/s=1=/two"], ["-ffile-prefix-map={0}/s=1=/two", "-ffile-prefix-map={0}=/one"], ["-fdebug-prefix-map={0}=/D", "-ffile-prefix-map={0}=/F"],
                ["-ffile-prefix-map={0}=/F", "-fmacro-prefix-map={0}=/C"], ["-fmacro-prefix-map={0}=/C", "-fmacro-prefix-map={0}/s=/B"], ["-ffile-prefix-map={0}=/F", "-fdebug-prefix-map={0}=/D"], ["-ffile-prefix-map=/else=/E", "-ffile-prefix-map=/no/such=/x"], ["-ffile-prefix-map=nothing"], ["-fdebug-prefix-map="], ["-fmacro-prefix-map==/all"]):
    words = [w.replace("{0}", folder + "/map") for w in options]
    told = [names_in(compiler, folder + "/map/out", *words, whole) for compiler in (NPKCEE, "gcc")]
    check(" ".join(options), told[0] == told[1] if gcc >= 15 else told[0] == "refused" or len(told[0][0]) == 3, f"\n  npkcee  {told[0]}\n  GCC     {told[1]}")
# A name that's in a directive is one to look for, and not one to tell.
put("again.c", "#ifndef AGAIN\n#define AGAIN\n#include __FILE__\nconst char *n = __FILE__;\n#else\nint twice;\n#endif\n")
code, out, err = run(folder, NPKCEE, "-E", "-P", "-ffile-prefix-map=again=/other", "again.c")
check("#include __FILE__ with another name", code == 0 and "int twice;" in out and '"/other.c"' in out, out + err)
put("built.c", "const char *f(void) { return __builtin_FILE(); }\n")
code, out, err = run(folder, NPKCEE, "-S", "-ffile-prefix-map=built=/other", "built.c", "-o", "-")
check("__builtin_FILE with another name", '"/other.c"' in out, out + err)
# The same source in two folders gives the same files, byte for byte.
same = []
for where in "here", "a longer/place=2":
    put(f"{where}/p.c", '#include <assert.h>\nint printf(const char *, ...);\nint main(int n, char **v) { assert(n); return printf("%s\\n", __FILE__) < 0; }\n')
    at = folder + "/" + where
    for words in (["-O0"], ["-O2"], ["-O2", "-fno-integrated-as", "--as-path=as"]):
        for goal, name in ((["-c"], "p.o"), ([], "p")):
            code, _, err = run(at, NPKCEE, "-g", *words, *goal, f"-ffile-prefix-map={at}=/src", at + "/p.c", "-o", name)
            check(f"in {where}: {' '.join(words + goal)}", code == 0, err[:200])
            same.append((where, *words, *goal, open(at + "/" + name, "rb").read() if code == 0 else b""))
    # To an assembler the first `=` is the one between the two names, so there's none in these.
    where = where.replace("=", " ")
    at = folder + "/" + where
    put(f"{where}/s.S", '#include "s.h"\n nop\n')
    put(f"{where}/s.h", " ret\n")
    for words in [], ["--as-path=as"]:
        code, _, err = run(at, NPKCEE, "-g", *words, "-c", f"-ffile-prefix-map={at}=/src", at + "/s.S", "-o", "s.o")
        check(f"in {where}: {' '.join(words)} s.S", code == 0, err[:200])
        same.append((where, *words, "s.S", open(at + "/s.o", "rb").read() if code == 0 else b""))
half = len(same) // 2
check("the same files in two folders", all(a[1:] == b[1:] and folder.encode() not in a[-1] for a, b in zip(same[:half], same[half:])), str([a[1:-1] for a, b in zip(same[:half], same[half:]) if a[-1] != b[-1] or folder.encode() in a[-1]]))

# Another linker, another assembler, and which programs npkcee says that it runs. TOOLS.md promises the words.
put("told", "#!/bin/sh\nfor w; do printf '%s\\n' \"$w\"; done > \"$TOLD\"\nexec \"$REAL\" \"$@\"\n")
put("both.c", 'int printf(const char *, ...); int other(void);\nint main(void) { return printf("%d\\n", other()) < 0; }\n')
put("other.s", ".globl other\nother: mov $42, %eax\n ret\n.section .note.GNU-stack,\"\",@progbits\n")
os.makedirs(folder + "/places")
for name, real in (("places/ld", "ld"), ("places/as", "as"), ("places/ld.mine", "ld"), ("places/own-as", "as")):
    os.symlink(shutil.which(real), folder + "/" + name)
os.chmod(folder + "/told", 0o755)
LLD = run(folder, NPKCEE, "-print-prog-name=ld.lld")[1].strip()
MC = run(folder, NPKCEE, "-print-prog-name=llvm-mc")[1].strip()
gnu = {k: shutil.which(k) for k in ("ld", "as")}
for words, ld, assembler in (([], LLD, MC), (["-fuse-ld=lld"], LLD, MC), (["-fuse-ld=ld"], gnu["ld"], MC), (["-fuse-ld=bfd"], shutil.which("ld.bfd"), MC), (["--ld-path=ld"], gnu["ld"], MC), (["--ld-path=places/ld"], folder + "/places/ld", MC),
                             (["--ld-path=" + gnu["ld"], "-fuse-ld=lld"], gnu["ld"], MC), (["--as-path=as"], LLD, gnu["as"]), (["-B", "places"], folder + "/places/ld", folder + "/places/as"),
                             (["-Bplaces/"], folder + "/places/ld", folder + "/places/as"), (["-Bplaces/own-"], LLD, folder + "/places/own-as"), (["-Bplaces", "-fuse-ld=mine"], folder + "/places/ld.mine", folder + "/places/as"),
                             (["-Bnowhere"], LLD, MC), (["--as-path=" + MC, "-fno-integrated-as"], LLD, MC), (["--as-path=as", "-fno-integrated-as", "-g", "-O2", "-fuse-ld=ld"], gnu["ld"], gnu["as"])):
    what = " ".join(words) or "no other programs"
    listed = dict(line.split(": ", 1) for line in run(folder, NPKCEE, *words, "-print-programs")[1].splitlines())
    check("-print-programs, " + what, list(listed) == ["npkcee_core", "opt", "llc", "assembler", "linker"] and (listed["linker"], listed["assembler"]) == (ld, assembler) and all(os.access(p, os.X_OK) and p[0] == "/" for p in listed.values()), str(listed))
    check("-print-prog-name, " + what, [run(folder, NPKCEE, f"-print-prog-name={n}", *words)[1].strip() for n in ("ld", "as", "npkcee_core", "opt", "llc")] == [listed.get(n) for n in ("linker", "assembler", "npkcee_core", "opt", "llc")])
    code, out, err = run(folder, NPKCEE, "-O1", "-v", *words, "both.c", "other.s", "-o", "both")
    ran = [line.split(" ")[0] for line in err.splitlines() if line.startswith("/")]
    # At -O0 opt runs only if something has to become a part of something else.
    check("with " + what, code == 0 and run(folder, "./both")[1] == "42\n" and set(ran) == set(listed.values()), f"{ran} {listed} {err[-300:]}")
    if code == 0:
        os.remove(folder + "/both")
for words in ["--ld-path=./no-such"], ["--ld-path=no-such"], ["-fuse-ld=no-such"], ["--as-path=no-such"], ["--ld-path=" + folder]:
    code, out, err = run(folder, NPKCEE, *words, "both.c", "other.s", "-o", "both")
    check(" ".join(words) + " is refused", code != 0 and (words[0].split("=")[1] in err) and not os.path.exists(folder + "/both"), err)
check("-print-programs without one of them", (lambda r: r[0] != 0 and "linker" in r[2] and r[1].count(": ") == 4)(run(folder, NPKCEE, "-print-programs", "--ld-path=no-such")))
check("-c doesn't need a linker", run(folder, NPKCEE, "--ld-path=no-such", "-c", "both.c")[0] == 0)


def heard(which, *words):
    """The words that npkcee gives a program of the user's."""
    env = dict(os.environ, TOLD=folder + "/heard", REAL=gnu[which])
    if os.path.exists(folder + "/heard"):
        os.remove(folder + "/heard")
    code = subprocess.run([NPKCEE, *words], cwd=folder, env=env, capture_output=True).returncode
    return open(folder + "/heard").read().splitlines() if code == 0 and os.path.exists(folder + "/heard") else []


check("what an assembler is told", heard("as", "--as-path=./told", "-Wa,--noexecstack,-g", "-c", "other.s", "-o", "x.o") == ["--64", "--noexecstack", "-g", "-o", "x.o", "other.s"])
WORDS = ["--as-path=./told", "-Isub", "-Wa,--noexecstack,,-L", "-I", "places", "-iquote", "start", "-g", "-w", "-ffile-prefix-map=/a=/b", "-Xassembler", "--defsym", "-Xassembler", "N=1", "-fdebug-prefix-map=/c=/d", "-c", "-o", "x.o"]
told = heard("as", *WORDS, "other.s")
check("and with more options", told == ["--64", "-W", "-I", "sub", "-I", "places", "--gdwarf-5", "--debug-prefix-map", "/a=/b", "--debug-prefix-map", "/c=/d", "--noexecstack", "-L", "--defsym", "N=1", "-o", "x.o", "other.s"], str(told))
told = heard("as", *WORDS, "both.c")
check("and for C", told[:-1] == ["--64", "-W", "-I", "sub", "-I", "places", "--noexecstack", "-L", "--defsym", "N=1", "-o", "x.o"], str(told))
told = heard("as", "--as-path=./told", "-Wa,-L", "-gz=zstd", "-gdwarf-4", "-c", "both.c", "-o", "x.o")
check("and of debug information in C", told[:-1] == ["--64", "--gdwarf-4", "--compress-debug-sections=zstd", "-L", "-o", "x.o"], str(told))
told = heard("ld", "--ld-path=./told", "-Wl,--compress-debug-sections=none", "-gz", "both.c", "other.s", "-o", "both")
check("what -gz tells a linker", told.index("--compress-debug-sections=zlib") < told.index("-o") < told.index("--compress-debug-sections=none"), str(told))
told = heard("ld", "--ld-path=./told", "both.c", "other.s", "-o", "both")
check("what a linker is told", told[:4] == ["--hash-style=gnu", "--eh-frame-hdr", "-m", "elf_x86_64"] and "--undefined-version" not in told and told[told.index("-o") + 1] == "both", str(told))
check("a number for what's linked", "--build-id=sha1" in told and "--build-id=sha1" not in heard("ld", "--ld-path=./told", "-r", "both.c", "other.s", "-o", "both"), str(told))
# -B is for the C library's files too.
put("start/crt1.o", "")
shutil.copy(run(folder, NPKCEE, "-print-file-name=Scrt1.o")[1].strip(), folder + "/start/Scrt1.o")
check("-B and where a program starts", run(folder, NPKCEE, "-B", "start", "-print-file-name=Scrt1.o")[1].strip() == folder + "/start/Scrt1.o" and folder + "/start/Scrt1.o" in run(folder, NPKCEE, "-B", "start", "-v", "both.c", "other.s", "-o", "both")[2])
# At -O0 opt runs only if something has to become a part of something else.
for text, runs in ("int main(void) { return 0; }", False), ("static inline __attribute__((always_inline)) int f(void) { return 0; }\nint main(void) { return f(); }", True):
    code, out, err = typed(text, NPKCEE, "-v", "-x", "c", "-c", "-", "-o", "with_opt.o")
    check(f"opt at -O0 for {text!r}", code == 0 and any("opt" in os.path.basename(line.split(" ")[0]) for line in err.splitlines() if line.startswith("/")) == runs, err)
# -### shows the commands, as a shell reads them, and does nothing.
put("odd $name.c", "int main(void) { return 0; }\n")
before = files_in(folder)
code, out, err = run(folder, NPKCEE, "-###", "-DX=a \"b\"", "odd $name.c", "-o", "odd")
lines = [subprocess.run(["sh", "-c", "printf '%s\\n'" + line], capture_output=True, text=True).stdout.splitlines() for line in err.splitlines() if line.startswith(" ")]
check("-###", code == 0 and not out and [os.path.basename(w[0]) for w in lines] == [os.path.basename(run(folder, NPKCEE, "-print-prog-name=" + n)[1].strip()) for n in ("npkcee_core", "opt", "llc", "ld")]
      and "-DX=a \"b\"" in lines[0] and lines[0][-1] == "odd $name.c" and files_in(folder) == before, err)
check("-### and -c", len([line for line in run(folder, NPKCEE, "-###", "-c", "both.c")[2].splitlines() if line.startswith(" ")]) == 3)
check("-### of a program from standard input", run(folder, NPKCEE, "-###", "-xc", "-")[0] == 0 and files_in(folder) == before)
check("-v says who it's like", "gcc version 15.2.0" in run(folder, NPKCEE, "-v")[2] and run(folder, NPKCEE, "-dumpfullversion")[1] == "15.2.0\n")
# What the -W options ask for: a warning's own name counts for more than a group that it's in, and of a parameter that nobody uses it takes two groups.
ASK = r"""#include <stdio.h>
static int never(void) { return 1; }
static int unread;
int one(int p, int spare) { int v, w; w = 1; if (p = 1) return 1; return p == 1 & 1; }
enum e { A, B };
int two(unsigned u, int i, enum e e) { if (u < i) return 1; switch (e) { case A: i++; case 3: return i; } return 2; }
int three(int n) { if (n) return 1; }
void four(long l, char *s) { printf("%d", l); printf("%s\n", s, 1); int l2 = l; { int l2 = 1; l2++; } l2 + 1; s[0] = l; }
struct pair { int a, b; } half = { 1 };
#if NOWHERE
#endif
"""
put("ask.c", ASK)
SETS = ["", "-Wall", "-Wextra", "-W", "-Wall -Wextra", "-Wall -Wno-unused", "-Wno-unused -Wall", "-Wunused", "-Wunused -Wextra", "-Wextra -Wunused -Wno-unused-parameter", "-Wunused-parameter", "-Wall -Wno-parentheses", "-Wparentheses", "-Wsign-compare", "-Wextra -Wno-sign-compare",
        "-Wswitch", "-Wswitch-enum", "-Wall -Wno-switch", "-Wimplicit-fallthrough", "-Wimplicit-fallthrough=0 -Wextra", "-Wextra -Wno-implicit-fallthrough", "-Wformat -Wno-format-extra-args", "-Wall -Wno-format", "-Wshadow", "-Wshadow=local", "-Wshadow=compatible-local", "-Wconversion",
        "-Wsign-conversion", "-Wconversion -Wno-sign-conversion", "-Wundef", "-Wreturn-type", "-Wall -Wno-return-type", "-Wmissing-prototypes", "-Wunused-variable", "-Wmissing-field-initializers", "-w -Wall -Wextra", "-Wall -Wextra -Werror", "-Wall -Werror=unused-variable", "-Wall -Werror -Wno-error=unused-variable",
        "-Werror=shadow", "-Wuninitialized"]


def asked(text):
    found = set()
    for line, kind, name in re.findall(r"^ask\.c:(\d+):\d+: (warning|error): .*?\[-W(?:error=)?([a-z-]+)", text, re.M):
        found.add((int(line), kind, name))
    return found


# GCC's own on this machine can have -Wformat and -Wformat-security from the start, and npkcee has them too.
for line, mine, theirs in each({"ask.c": ASK}, [f"$CC -std=gnu17 {how} -c ask.c" for how in SETS], NPKCEE, "gcc"):
    check(line, mine[0] == theirs[0] and asked(mine[2]) == asked(theirs[2]), f"{sorted(asked(mine[2]) - asked(theirs[2]))} are only npkcee's, and {sorted(asked(theirs[2]) - asked(mine[2]))} only GCC's")

# The name that somebody may have meant is mostly GCC's idea too. Where a header is missing npkcee says which, and GCC does so for some.
MEANT = """#include <stdio.h>
#include <string.h>
#include <stdint.h>
struct point { int length, width; struct { int inner_value; }; };
enum colour { COLOUR_RED, COLOUR_GREEN };
static int counter;
#define MAX_SIZE 10
struct point p;
int a1(void) { return p.lenght; }
int a2(void) { return p.widht; }
int a3(void) { return p.iner_value; }
int a4(void) { return COLOR_RED; }
int a5(void) { return countre; }
int a6(void) { return MAX_SZIE; }
void a7(void) { printff("x"); }
void a8(void) { srtlen("x"); }
void a9(void) { unit32_t x; }
void b1(void) { cahr *x; }
void b2(void) { size_tt x; }
void b3(void) { zork = 1; }
void b4(void) { p.abc = 1; }
"""
with open(folder + "/meant.c", "w") as f: f.write(MEANT)
mine = subprocess.run([NPKCEE, "-std=gnu17", "-c", "meant.c", "-o", "x.o"], cwd=folder, capture_output=True, text=True).stderr
theirs = subprocess.run(["gcc", "-std=gnu17", "-c", "meant.c", "-o", "x.o"], cwd=folder, capture_output=True, text=True, env={**os.environ, "LC_ALL": "C"}).stderr
mine = {int(n): (re.findall(r'Is it "(\w+)"\?', line) + [None])[0] for n, line in re.findall(r"^meant\.c:(\d+):\d+: error: (.*)", mine, re.M)}
theirs = {int(n): (re.findall(r"did you mean '(\w+)'\?", line) + [None])[0] for n, line in re.findall(r"^meant\.c:(\d+):\d+: error: (.*)", theirs, re.M)}
for n in range(9, 22): check(f"the name that's meant in line {n} of meant.c", mine.get(n, "no error") == theirs.get(n, "no error"), f"npkcee has {mine.get(n, 'no error')}, and GCC {theirs.get(n, 'no error')}")
says = subprocess.run([NPKCEE, "-std=c99", "-fsyntax-only", "-xc", "-"], input="int f(void) { return INT_MAX; }\nint g(void) { return strlen(NULL); }\n", capture_output=True, text=True).stderr
for words in ("it's in <limits.h>", "it's in <string.h>", "it's in <stddef.h>"): check("a header that's missing", words in says, says)

# Parameters of GCC's optimizer: those that it has, and one that means something here too.
with open(folder + "/room.c", "w") as f: f.write("void g(char *);\nvoid f(void) { char a[6]; g(a); }\nvoid h(void) { char a[12]; g(a); }\n")
for size, many in (("4", 2), ("8", 1), ("16", 0)):
    code, out, said = run(folder, NPKCEE, "-O2", "-fstack-protector", "--param", "ssp-buffer-size=" + size, "-S", "room.c", "-o", "-")
    check("--param ssp-buffer-size=" + size, code == 0 and len(re.findall(r"call.*__stack_chk_fail", out)) == many, said)
for words, fine in ((["--param=align-loop-iterations=3"], True), (["--param", "parloops-schedule=static"], True), (["--param=allow-store-data-races=0"], False), (["--param=foo=1"], False),
                    (["--param", "ssp-buffer-size"], False), (["--param=max-inline-insns-single=x"], False)):
    check(" ".join(words), (run(folder, NPKCEE, *words, "-c", "room.c", "-o", "x.o")[0] == 0) == fine)

# Checks of addresses for a kernel, and what they leave out.
with open(folder + "/kasan.c", "w") as f: f.write("void g(char *);\nint z[4];\nint f(int *p, int n) { char a[33]; g(a); z[n & 3] = *p; return a[n]; }\n")
for words, wanted, unwanted in ((["-fsanitize=kernel-address"], "__asan_load4_noabort __asan_store4_noabort", "__asan_register_globals __asan_init"),
                                (["-fsanitize=kernel-address", "-fasan-shadow-offset=0xdffffc0000000000", "--param", "asan-globals=1", "--param", "asan-instrumentation-with-call-threshold=10000"], "__asan_report_load4_noabort __asan_register_globals", "__asan_load4_noabort"),
                                (["-fsanitize=address", "--param=asan-globals=0"], "__asan_init __asan_report_load4", "__asan_register_elf_globals"),
                                (["-fsanitize-coverage=trace-pc,trace-cmp"], "__sanitizer_cov_trace_pc __sanitizer_cov_trace_const_cmp4", "__asan_init")):
    code, _, said = run(folder, NPKCEE, "-O2", *words, "-c", "kasan.c", "-o", "kasan.o")
    names = run(folder, "nm", "kasan.o")[1].split()
    if "trace-cmp" in words[0]: wanted = wanted.split()[0]
    check(" ".join(words), code == 0 and all(n in names for n in wanted.split()) and not any(n in names for n in unwanted.split()), said + " ".join(names))
for word in "trace-pc-guard trace-pc trace-cmp trace-div trace-gep trace-loads trace-stores inline-8bit-counters inline-bool-flag pc-table no-prune stack-depth func bb edge".split():
    check("-fsanitize-coverage=" + word, run(folder, NPKCEE, "-O2", "-fsanitize-coverage=" + word, "-c", "kasan.c", "-o", "kasan.o")[0] == 0)
# Several options add up.
with open(folder + "/watched.c", "w") as f: f.write("int f(int n) { return n == 77 ? 3 : n; }\n")
for words, wanted in (("-fsanitize-coverage=trace-pc -fsanitize-coverage=trace-cmp", "cmp pc"), ("-fsanitize-coverage=trace-cmp -fsanitize-coverage=trace-pc", "cmp pc"),
                      ("-fsanitize-coverage=trace-pc,trace-cmp -fno-sanitize-coverage=trace-cmp", "pc")):
    run(folder, NPKCEE, "-O2", *words.split(), "-c", "watched.c", "-o", "kasan.o")
    names = set(re.findall(r"__sanitizer_cov_trace_(?:const_)?([a-z]+)", run(folder, "nm", "kasan.o")[1]))
    check(words, " ".join(sorted(names)) == wanted, str(names))
check("pairs of pointers need the rest", run(folder, NPKCEE, "-fsanitize=pointer-compare", "-c", "kasan.c")[0] != 0 and run(folder, NPKCEE, "-fsanitize=address,pointer-compare,pointer-subtract", "-c", "kasan.c", "-o", "kasan.o")[0] == 0)

# What Meson and CMake look at to know what a compiler is, how it links and where its headers are.
os.makedirs(folder + "/heads", exist_ok=True)
code, out, _ = run(folder, NPKCEE, "--version")
check("--version names GCC's publisher", code == 0 and out.startswith("npkcee ") and "Free Software Foundation" in out and "clang" not in out)
code, out, _ = run(folder, NPKCEE, "-Wl,--version")
check("-Wl,--version with no file", code == 0 and "LLD" in out)
check("-c -Wl,--version", run(folder, NPKCEE, "-c", "-Wl,--version")[0] != 0)
for cc in (NPKCEE, "gcc"):
    said = run(folder, cc, "-v", "-Iheads", "-iquote", ".", "-Inothere", "-fsyntax-only", "room.c")[2]
    shown = re.search(r'ignoring nonexistent directory "nothere"\n(?:.*\n)*?#include "\.\.\." search starts here:\n (\.)\n#include <\.\.\.> search starts here:\n heads\n((?: /.*\n)+)End of search list\.\n', said)
    check("the folders that -v shows, with " + os.path.basename(cc), bool(shown) and " /usr/include\n" in shown[2], said)

# Of these the last one counts, too, and each kind of processor has a version of its own.
with open(folder + "/ways.c", "w") as f: f.write("void (*g)(void);\nvoid f(void) { g(); }\nint h(void) { g(); return 1; }\n")
for words, many in (("-mindirect-branch=thunk-extern -mfunction-return=thunk-extern", 2), ("-mindirect-branch=thunk-extern -mfunction-return=thunk-extern -mindirect-branch=keep -mfunction-return=keep", 0)):
    run(folder, NPKCEE, "-O2", *words.split(), "-c", "ways.c", "-o", "ways.o")
    check(words, run(folder, "nm", "ways.o")[1].count("thunk") == many)
# A function that jumps in the usual way still gets what small ones make of its constants.
with open(folder + "/keeps.c", "w") as f: f.write("""extern void wrong(void) __attribute__((error("not a constant")));
static inline __attribute__((const)) _Bool is_power(unsigned long n) { return n != 0 && (n & (n - 1)) == 0; }
static inline _Bool is_small(unsigned long n) { return is_power(n) && n < 64; }
static inline int of_kind(int n) { switch (n) { case 0: return 5; case 1: return 9; case 2: return 1; case 3: return 77; case 4: return 3; case 5: return 31; } return 0; }
__attribute__((indirect_branch("keep"), cold)) void f(void (*g)(void)) { if (!is_power(1 << 3) || !is_small(8) || of_kind(3) != 77) wrong(); g(); }
void h(void (*g)(void)) { if (!is_small(8)) wrong(); g(); }
""")
code, _, said = run(folder, NPKCEE, "-O2", "-mindirect-branch=thunk-extern", "-c", "keeps.c", "-o", "keeps.o")
check("constants in a function with indirect_branch(keep)", code == 0 and run(folder, "objdump", "-dr", "keeps.o")[1].count("__x86_indirect_thunk") == 1, said)
# The address of a function that's chosen at the start is the same for all who ask, with GNU's linker as well.
with open(folder + "/chosen.c", "w") as f: f.write("""extern int foo(void);
static int one(void) { return 30; }
static void *choose(void) __asm__("foo");
__asm__(".type foo, %gnu_indirect_function");
static void *__attribute__((used)) choose(void) { return one; }
int (*there)(void) = foo;
__attribute__((noinline)) int (*asked(void))(void) { return foo; }
int main(void) { return !(asked() == there && there == foo && foo() == 30 && there() == 30 && asked()() == 30); }
""")
with open(folder + "/chosen.c") as f: text = f.read()
with open(folder + "/chosen2.c", "w") as f: f.write(text.replace("static void *", "void *"))
for words in ("-O2 -pie -fPIE", "-O0", "-O2 -no-pie", "-O2 -static"):
    for name in ("chosen", "chosen2"):
        code, _, said = run(folder, NPKCEE, *words.split(), "-fuse-ld=bfd", name + ".c", "-o", name)
        check(name + ", a function with a type from an asm, " + words, code == 0 and run(folder, "./" + name)[0] == 0, said)
# A file that includes itself doesn't get what -include names again.
with open(folder + "/once.h", "w") as f: f.write("#ifdef SEEN\n#error twice\n#endif\n#define SEEN\n")
with open(folder + "/itself.c", "w") as f: f.write("""#ifndef AGAIN
#define AGAIN
int n = __LINE__;
#include "itself.c"
int main(void) { return n != 3 || m != 7; }
#else
int m = __LINE__;
#endif
""")
code, _, said = run(folder, NPKCEE, "-include", "once.h", "itself.c", "-o", "itself")
check("a file that includes itself, with -include", code == 0 and run(folder, "./itself")[0] == 0, said)
with open(folder + "/clones.c", "w") as f: f.write('__attribute__((target_clones("default", "sse4.2", "arch=haswell"))) int sum(int *p, int n) { int s = 0; for (int i = 0; i < n; i++) s += p[i]; return s; }\n')
run(folder, NPKCEE, "-O2", "-c", "clones.c", "-o", "clones.o")
names = re.findall(r" (\w) (sum\S*)", run(folder, "nm", "clones.o")[1])
check("target_clones", sorted(names) == [("i", "sum"), ("t", "sum.arch_haswell"), ("t", "sum.default"), ("t", "sum.resolver"), ("t", "sum.sse4_2")], str(names))
check("one of them is for AVX2", "ymm" in run(folder, "objdump", "-d", "--disassemble=sum.arch_haswell", "clones.o")[1] and "ymm" not in run(folder, "objdump", "-d", "--disassemble=sum.default", "clones.o")[1])
# A division that nobody needs isn't done in advance where that could stop the program.
with open(folder + "/trap.c", "w") as f: f.write("""#define _GNU_SOURCE
#include <fenv.h>
__attribute__((noinline)) void f(float *restrict r, const float *restrict a, const float *restrict b, int n) { for (int i = 0; i < n; i++) { float x = a[i], y = b[i]; r[i] = y == 0.0f ? 1.0f : (1.0f - x) / y; } }
int main(void) { float a[64], b[64], r[64]; for (int i = 0; i < 64; i++) { a[i] = i; b[i] = i % 4; } feenableexcept(FE_DIVBYZERO | FE_INVALID); f(r, a, b, 64); return r[4] != 1.0f; }
""")
check("-ftrapping-math", run(folder, NPKCEE, "-O3", "-ftrapping-math", "trap.c", "-o", "trap", "-lm")[0] == 0 and run(folder, "./trap")[0] == 0)

# -E -fdirectives-only leaves the text's macros for whoever compiles that, GCC as well.
with open(folder + "/later.c", "w") as f: f.write("""#include <stdio.h>
#define TWICE(x) ((x) + (x))
#define SHOW(x) #x
#if TWICE(2) == 4
#define GOOD "good"
#endif
int main(void) {
    printf("%s %d %s %d %s", GOOD, TWICE(21), SHOW(a   b), __LINE__, __FILE__);   // here
#undef TWICE
#ifdef TWICE
    return 1;
#endif
    return __COUNTER__;
}
""")
code, _, said = run(folder, NPKCEE, "-E", "-fdirectives-only", "later.c", "-o", "later.i")
text = open(folder + "/later.i").read()
check("-E -fdirectives-only", code == 0 and "TWICE(21)" in text and "#define TWICE(x)" in text and "#undef TWICE" in text and "#if TWICE" not in text, said)
for cc in (NPKCEE, "gcc"):
    code, _, said = run(folder, cc, "-fpreprocessed", "-fdirectives-only", "later.i", "-o", "later")
    check("-fpreprocessed -fdirectives-only with " + os.path.basename(cc), code == 0 and run(folder, "./later")[1] == "good 42 a b 8 later.c", said)
check("-fdirectives-only alone", run(folder, NPKCEE, "-fdirectives-only", "-c", "room.c", "-o", "x.o")[0] == 0)

# -traditional-cpp works on text. What comes out is GCC's, but for the marks and empty lines.
def lines_of(text):
    name, line, out = "", 0, []
    for l in text.split("\n"):
        m = re.match(r'# (\d+) "(.*?)"', l)
        if m: line, name = int(m[1]), os.path.basename(m[2]); continue
        if l.strip() and not name.startswith("<") and "stdc-predef" not in name: out.append((name, line, l.rstrip()))
        line += 1
    return out
for path in sorted(glob.glob(ROOT + "/tests/traditional/*")):
    if path.endswith(".h"): continue
    texts = [lines_of(run(folder, cc, "-E", "-traditional-cpp", "-x", "c", path)[1]) for cc in (NPKCEE, "gcc")]
    check("-traditional-cpp: " + os.path.basename(path), len(texts[0]) > 5 and texts[0] == texts[1], str([x for x in zip(*texts) if x[0] != x[1]][:3]))
with open(folder + "/pasted.c", "w") as f: f.write('#define CAT(a,b) a/**/b\n#define SAY(x) "x"\nint puts(const char *);\nint main() { int CAT(one,two) = 0; puts(SAY(hello)); return onetwo; }\n')
code, _, said = run(folder, NPKCEE, "-traditional-cpp", "pasted.c", "-o", "pasted")
check("-traditional-cpp and all the rest", code == 0 and run(folder, "./pasted")[:2] == (0, "hello\n"), said)

# Folders: -iprefix goes in front of others, and #embed has its own.
os.makedirs(folder + "/pre/fix/one", exist_ok=True)
with open(folder + "/pre/fix/one/prefixed.h", "w") as f: f.write("#define PREFIXED 1\n")
with open(folder + "/pre/fix/one/two.bin", "w") as f: f.write("ab")
with open(folder + "/fixes.c", "w") as f: f.write("#include <prefixed.h>\nint a[PREFIXED];\n")
with open(folder + "/bytes.c", "w") as f: f.write("char a[] = {\n#embed <two.bin>\n};\n_Static_assert(sizeof a == 2);\n")
for words in ("-iprefix pre/fix/ -iwithprefix one", "-iprefix pre/fix/ -iwithprefixbefore one", "--include-prefix=pre/ --include-with-prefix-after=fix/one"):
    check(words, run(folder, NPKCEE, *words.split(), "-fsyntax-only", "fixes.c")[0] == 0)
for words, code in (("--embed-dir=pre/fix/one", 0), ("--embed-directory pre/fix/one", 0), ("-Ipre/fix/one", 1)):
    check(words, all(run(folder, cc, "-std=gnu23", *words.split(), "-fsyntax-only", "bytes.c")[0] == code for cc in (NPKCEE, "gcc")))

# What's declared, and which function calls which.
with open(folder + "/calls.c", "w") as f: f.write("""int put(const char *, ...);
static int f(int a, char *b[3]);
int old(a, b) int a; char *b; { return a; }
static int f(int a, char *b[3]) { char d[a]; put("%d", a); d[0] = 1; return d[0] + old(1, 0); }
int main(void) { int (*p)(int, char **) = f; return p(1, 0) + f(2, 0); }
""")
told = []
for cc in (NPKCEE, "gcc"):
    run(folder, cc, "-std=gnu17", "-w", "-fcf-protection=none", "-fno-stack-protector", "-c", "-aux-info", "calls.X", "-fcallgraph-info=su,da", "calls.c", "-o", "calls.o")
    graph = open(folder + "/calls.ci").read()
    told.append((open(folder + "/calls.X").read(), sorted(re.findall(r'edge: { sourcename: "(.*?)" targetname: "(.*?)"', graph)), sorted(re.findall(r'node: { title: "(.*?)" label: "([^\\"]*)', graph)), len(re.findall(r" bytes \(", graph)), "1 dynamic objects" in graph))
check("-aux-info", told[0][0] == told[1][0], told[0][0])
check("-fcallgraph-info=su,da", told[0][1:] == told[1][1:], str(told))

# Everything is asked twice, and the first time of each function is told.
with open(folder + "/asked.c", "w") as f: f.write("""#include <stdio.h>
int less(int a, int b) { return a < b; }
int which(int a, double b, char *p) { if (a > 3) return 1; if (b != 2.5) return 2; return p == 0 ? 3 : *p == 'a' ? 4 : 5; }
__attribute__((no_instrument_function)) void __cyg_profile_func_enter(void *f, void *from) { printf("enter %d\\n", f == (void *)less); }
__attribute__((no_instrument_function)) void __cyg_profile_func_exit(void *f, void *from) { printf("exit %d\\n", f == (void *)less); }
__attribute__((no_instrument_function)) int main(void) { printf("%d %d\\n", less(1, 2), less(2, 1)); printf("%d %d %d\\n", which(4, 0, 0), which(1, 2.5, "a"), which(1, 2.5, "b")); return 0; }
""")
for words in ("-O0", "-O2", "-O0 -fharden-compares -fharden-conditional-branches", "-O2 -fharden-compares -fharden-conditional-branches", "-O0 -finstrument-functions-once", "-O2 -finstrument-functions-once"):
    said = []
    for cc in (NPKCEE, "gcc"):
        run(folder, cc, *words.split(), "asked.c", "-o", "asked")
        said.append(run(folder, "./asked")[:2])
    traps = run(folder, NPKCEE, *words.split(), "-S", "asked.c", "-o", "-")[1].count("ud2")
    check("asked twice, or told once: " + words, said[0] == said[1] and (traps > 0) == ("harden" in words), str(said))

# The last of these counts, whichever it is.
with open(folder + "/pic.c", "w") as f: f.write("#ifdef __PIE__\npie __PIE__\n#elif defined(__PIC__)\npic __PIC__\n#else\nneither\n#endif\n")
for words in ("-fno-PIE -fPIC", "-fno-pic -fpic", "-fPIC -fno-PIE", "-fPIE -fPIC", "-fPIC -fPIE", "-fpie -fno-pie", "-fPIC -fno-pic", "-fno-pie", "-fpie -fno-pic -fPIE"):
    mine, theirs = (run(folder, cc, *words.split(), "-E", "-P", "pic.c")[1].strip() for cc in (NPKCEE, "gcc"))
    check(words, mine == theirs, f"npkcee has {mine}, and GCC {theirs}")

# A variable that somebody wants to have is only there if its function is.
with open(folder + "/inner.c", "w") as f: f.write("""extern int a, b, c;
static inline void f1(void) { static void *x __attribute__((used)) = &a; }
static inline void f2(void) { static void *x __attribute__((used)) = &b; }
static void *f3 __attribute__((used)) = &c;
int g(void) { f2(); return 1; }
""")
for level in ("-O0", "-O2"):
    run(folder, NPKCEE, "-w", level, "-c", "inner.c", "-o", "inner.o")
    check("variables of functions " + level, re.findall(r" U (\w+)", run(folder, "nm", "inner.o")[1]) == ["b", "c"])

# What's left of a file when nothing else has to do with it, and where its strings go, by nm and readelf.
WHOLE = """#include <stddef.h>
__attribute__((used)) int kept(int a) { return a * 77; }
__attribute__((externally_visible)) int seen_v = 5;
__attribute__((noipa)) int alone(int a) { return a; }
void *memcpy(void *a, const void *b, size_t n) { char *p = a; const char *q = b; while (n--) *p++ = *q++; return a; }
int nobodys(int a) { return a; }
__attribute__((weak)) int weakly(int a) { return a; }
__attribute__((section("x"))) int apart(int a) { return a; }
static int still = 4; static const int fixed_one = 5;
int tent, outside(int);
int asked_for(int a) { return a + 9; }
int (*tab[])(int) = { asked_for };
int (**volatile use)(int);
int main(int c, char **v) { use = tab; return outside(c) + tent++; }
"""
def symbols(compiler, options):
    code, out, err = typed(WHOLE, compiler, "-w", *options, "-x", "c", "-c", "-", "-o", "whole.o")
    table = subprocess.run(["nm", "whole.o"], cwd=folder, capture_output=True, text=True).stdout
    return sorted(" ".join(l.split()[-2:]) for l in table.splitlines() if "GLOBAL_OFFSET" not in l and not ("-O0" in options and l.endswith((" still", " fixed_one")))) if code == 0 else err         # only GCC keeps those two then
for words in ["-O2"], ["-O2", "-fwhole-program"], ["-O0", "-fwhole-program"], ["-O2", "-fwhole-program", "-fPIC", "-g"], ["-O2", "-fwhole-program", "-fno-whole-program"], ["-O2", "-fwhole-program", "-flto", "-ffat-lto-objects"], \
             ["-O2", "-fno-toplevel-reorder"], ["-O1", "-fno-toplevel-reorder", "-fwhole-program"]:
    check("what's left with " + " ".join(words), symbols(NPKCEE, words) == symbols("gcc", words), f"{symbols(NPKCEE, words)}\n    {symbols('gcc', words)}")
def string_places(compiler, options):
    typed('const char *a(void) { return "one"; }\nconst __WCHAR_TYPE__ *b(void) { return L"two"; }\nconst char *const c = "three";\n', compiler, "-w", "-fno-pic", *options, "-x", "c", "-c", "-", "-o", "strings.o")
    table = subprocess.run(["readelf", "-SW", "strings.o"], cwd=folder, capture_output=True, text=True).stdout
    return sorted({(m[1], m[2]) for m in re.finditer(r"\] (\.rodata\S*) +PROGBITS +\S+ \S+ (?!0+ )\S+ \S+ +(\w+)", table) if "str1" in m[1] or m[1] == ".rodata"})
for words in ["-O2"], ["-O2", "-fno-merge-constants"], ["-Os", "-fno-merge-constants", "-fdata-sections"], ["-O2", "-fno-merge-constants", "-fmerge-constants"]:
    mine, gccs = string_places(NPKCEE, words), string_places("gcc", words)
    check("where strings are with " + " ".join(words), any("str1" in n for n, _ in mine) == any("str1" in n for n, _ in gccs) and mine, f"{mine}\n    {gccs}")

# Which functions of <math.h> there are calls of: none that GCC hasn't, but for one that LLVM has no instructions for.
MATHS = "".join(f"{t} {f}({', '.join([a] * n)}); {t} call_{f}({', '.join(f'{a} {x}' for x in 'xyz'[:n])}) {{ return {f}({', '.join('xyz'[:n])}); }}\n" for t, a, n, fs in [
    ("double", "double", 1, "fabs floor ceil trunc rint nearbyint roundeven sqrt"), ("float", "float", 1, "fabsf floorf ceilf truncf rintf nearbyintf roundevenf sqrtf"), ("double", "double", 2, "copysign"),
    ("float", "float", 2, "copysignf"), ("double", "double", 3, "fma"), ("float", "float", 3, "fmaf"), ("long double", "long double", 1, "fabsl"), ("long double", "long double", 2, "copysignl"),
    ("_Float128", "_Float128", 1, "fabsf128"), ("_Float128", "_Float128", 2, "copysignf128"), ("long", "double", 1, "lrint"), ("long long", "double", 1, "llrint")] for f in fs.split())
def calls_left(compiler, options):
    code, out, err = typed(MATHS, compiler, "-w", *options, "-x", "c", "-c", "-", "-o", "maths.o")
    return {l.split()[-1] for l in subprocess.run(["nm", "-u", "maths.o"], cwd=folder, capture_output=True, text=True).stdout.splitlines()} - {"_GLOBAL_OFFSET_TABLE_"} if code == 0 else {err}
for words, more in [(["-O2"], {"rint", "rintf"}), (["-O2", "-msse4.1", "-mfma"], set()), (["-O2", "-msse4.1", "-frounding-math"], set()), (["-O2", "-msse4.1", "-mfma", "-frounding-math", "-fno-math-errno"], {"lrint", "llrint"}),
                    (["-O1", "-fno-math-errno", "-msse4.1"], set()), (["-O2", "-fno-builtin", "-msse4.1"], set()), (["-O2", "-fno-builtin-floor", "-msse4.1"], set()), (["-O2", "-frounding-math"], {"rint", "rintf"})]:
    mine, gccs = calls_left(NPKCEE, words), calls_left("gcc", ["-march=x86-64", *words])         # some GCCs make code for x86-64-v3 if nobody says
    check("calls of <math.h> with " + " ".join(words), mine <= gccs | more, f"{sorted(mine - gccs)}")
check("no call for a[i] - a[j] with -m32", "div" not in typed("struct s { char a[20]; }; int f(struct s *a, struct s *b) { return a - b; }", NPKCEE, "-m32", "-Os", "-x", "c", "-S", "-", "-o", "-")[1])

# GNU's tools read the lines, and LLVM's assembler reads GCC's text with the same file twice.
with open(os.path.join(folder, "alone.c"), "w") as f: f.write("int main(void)\n{\n    return 0;\n}\n")
for words in ["-g"], ["-g", "-O2"], ["-gdwarf-4"], ["-g", "-gz=zlib"], ["-g", os.path.join(folder, "alone.c")], ["-g", "-fno-integrated-as"]:
    subprocess.run([NPKCEE, *words, *([] if words[-1].endswith(".c") else ["alone.c"]), "-o", "alone"], cwd=folder)
    at = next((l.split()[0] for l in subprocess.run(["nm", "alone"], cwd=folder, capture_output=True, text=True).stdout.splitlines() if l.endswith(" main")), "0")
    r = subprocess.run(["addr2line", "-e", "alone", at], cwd=folder, capture_output=True, text=True)
    check("addr2line after " + " ".join(words), re.search(r"/alone\.c:[123]\b", r.stdout) and not r.stderr, r.stdout + r.stderr)
for compiler in "gcc", NPKCEE:
    subprocess.run([compiler, "-g", "-gdwarf-5", "-S", "alone.c", "-o", "alone.s"], cwd=folder)
    r = subprocess.run([NPKCEE, "-c", "alone.s", "-o", "alone.o"], cwd=folder, capture_output=True, text=True)
    files = subprocess.run(["llvm-dwarfdump-20", "--debug-line", "alone.o"], cwd=folder, capture_output=True, text=True).stdout
    check("assembly with lines, by " + compiler, r.returncode == 0 and not r.stderr and files.count('name: "alone.c"') == 2, r.stderr + files[:300])
with open(os.path.join(folder, "alone.s"), "a") as f: f.write("nonsense here\n")
r = subprocess.run([NPKCEE, "-c", "alone.s", "-o", "alone.o"], cwd=folder, capture_output=True, text=True)
check("where a mistake in such assembly is", re.match(rf"alone\.s:{open(os.path.join(folder, 'alone.s')).read().count(chr(10))}:", r.stderr), r.stderr)

# Options about what the optimizer makes of calls and loops.
UNUSED = "#include <stdlib.h>\nint f(void) { void *p = malloc(10); free(p); return 1; }\n"
COPIES = "void *my_set(void *p, int c, unsigned long n) { char *q = p; while (n--) *q++ = c; return p; }\n"
SUMS = "int a[1024]; int f(void) { int n = 0; for (int i = 0; i < 1024; i++) n += a[i]; return n; }\n"
def calls(source, word, *options):
    return len(re.findall(r"^\s*(?:call|j\w+?)q?\s+" + word + r"\b", typed(source, NPKCEE, "-O2", *options, "-x", "c", "-S", "-", "-o", "-")[1], re.M))
for words, kept in [([], 0), (["-fno-builtin"], 1), (["-ffreestanding"], 1), (["-fno-builtin-malloc"], 1), (["-fno-malloc-dce"], 1), (["-fmalloc-dce=0"], 1), (["-fno-malloc-dce", "-fmalloc-dce"], 0)]:
    check("malloc that nobody uses with " + " ".join(words), calls(UNUSED, "malloc", *words) == kept)
check("a loop like memset", calls(COPIES, "memset") == 1)
check("a loop like memset, left alone", calls(COPIES, "memset", "-fno-tree-loop-distribute-patterns") == 0)
check("a loop like memset, left alone by an attribute", calls('__attribute__((optimize("no-tree-loop-distribute-patterns"))) ' + COPIES, "memset") == 0)
check("a loop like memset, left alone by a #pragma", calls('#pragma GCC optimize ("no-tree-loop-distribute-patterns")\n' + COPIES, "memset") == 0)
for words, wide in [([], True), (["-fno-tree-vectorize"], False), (["-fno-tree-loop-vectorize"], False), (["-fno-vectorize"], False), (["-fno-tree-vectorize", "-ftree-vectorize"], True), (["-fno-tree-slp-vectorize"], True)]:
    check("vectors with " + " ".join(words), ("paddd" in typed(SUMS, NPKCEE, "-O2", *words, "-x", "c", "-S", "-", "-o", "-")[1]) == wide)
check("-falign-loops=", re.search(r"\.p2align\s+6", typed(SUMS, NPKCEE, "-O2", "-falign-loops=50:3", "-x", "c", "-S", "-", "-o", "-")[1]))
def text_of(source, *options, by=NPKCEE):
    return typed(source, by, "-O2", *options, "-x", "c", "-S", "-", "-o", "-")[1]
CALLS = 'int printf(const char *, ...); int f(int x) { return printf("%d", x); }\n'
check("-mskip-rax-setup", "%eax" in text_of(CALLS, "-mno-sse") and "%eax" not in text_of(CALLS, "-mno-sse", "-mskip-rax-setup") and "%eax" in text_of(CALLS, "-mskip-rax-setup"))
check("-mtls-dialect=gnu2", "tlsdesc" in text_of("extern _Thread_local int x; int f(void) { return x; }\n", "-fPIC", "-mtls-dialect=gnu2").lower())
check("-mno-implicit-float", "xmm" in text_of("struct s { long a[4]; } x, y; void f(void) { x = y; }\n") and "xmm" not in text_of("struct s { long a[4]; } x, y; void f(void) { x = y; }\n", "-mno-implicit-float"))
ROOTS = "float sqrtf(float); float f(float a, float b) { return a / b; }\nfloat g(float a) { return 1 / sqrtf(a); }\n"
for words, quick in [([], ["rsqrtss"]), (["-mrecip"], ["rcpss", "rsqrtss"]), (["-mrecip=none"], []), (["-mrecip=none,div"], ["rcpss"]), (["-mrecip=all,!sqrt"], ["rcpss"]), (["-mrecip=all,!div"], ["rsqrtss"])]:
    check("estimates with " + " ".join(words), sorted(set(re.findall(r"rcpss|rsqrtss", text_of(ROOTS, "-ffast-math", *words)))) == quick, f"{re.findall(r'rcpss|rsqrtss', text_of(ROOTS, '-ffast-math', *words))}")
check("-mrecip= with something else", "-mrecip=" in typed(ROOTS, NPKCEE, "-mrecip=rsqrt", "-x", "c", "-c", "-", "-o", "roots.o")[2])
BLOCKS = "void g(char *); void f(int x) { if (x) { char a[4096]; g(a); } else { char b[4096]; g(b); } { char c[4096]; g(c); } }\n"
def frame(*options):
    return max(int(n) for n in re.findall(r"subq\s+\$(\d+), %rsp", typed(BLOCKS, NPKCEE, "-O2", *options, "-x", "c", "-S", "-", "-o", "-")[1]))
check("-fstack-reuse=", frame() < 5000 < 12000 < frame("-fstack-reuse=none") and frame("-fstack-reuse=all") < 5000, f"{frame()} and {frame('-fstack-reuse=none')}")

ENDS = "int g(int); int k(int a) { return g(a); }\nint r(int n, int a) { if (!n) return a; return r(n - 1, a * n); }\n"
for words in ["-O1"], ["-Og"], ["-O2"], ["-Os"], ["-O1", "-foptimize-sibling-calls"], ["-O2", "-fno-optimize-sibling-calls"], ["-O2", "-fno-optimize-sibling-calls", "-foptimize-sibling-calls"]:
    check("calls at the end with " + " ".join(words), "callq" not in text_of(ENDS, *words) if "call" not in text_of(ENDS, *words, by="gcc") else "call" in text_of(ENDS, *words))

# An `asm` is in what -S writes as the program has it: others look for what they wrote there.
SAYS = '__attribute__((retain, used)) int kept = 1; void f(void) { __asm__ volatile ("\\n#define OFFSET xyzzy%0\\n  here  #  as it is" : : "i" (8)); }\n'
check("an asm in -S", "\n#define OFFSET xyzzy$8\n  here  #  as it is\n" in text_of(SAYS) and "R" in re.search(r"\.section\s+\.data[^,]*,\"(\w+)\"", text_of(SAYS))[1], text_of(SAYS)[:600])

# Vectors of other types, and the sides of a ?:.
LAX = """typedef int i4 __attribute__((vector_size(16))); typedef float f4 __attribute__((vector_size(16)));
typedef short s8 __attribute__((vector_size(16))); typedef unsigned u4 __attribute__((vector_size(16)));
i4 a(f4 x) { return x; }
s8 b(i4 x) { return x; }
u4 c(i4 x) { return x; }
i4 d(i4 x, s8 y) { return x + y; }
i4 e(i4 x, u4 y) { return x + y; }
"""
def refused(source, compiler, *options):
    return [int(n) for n in re.findall(r"^<stdin>:(\d+):\d+: error", typed(source, compiler, *options, "-x", "c", "-c", "-", "-o", "lax.o")[2], re.M)]
check("vectors of other types", refused(LAX, NPKCEE) == [] and refused(LAX, NPKCEE, "-flax-vector-conversions") == [3])
check("vectors of other types, refused", refused(LAX, NPKCEE, "-fno-lax-vector-conversions") == refused(LAX, "gcc", "-fno-lax-vector-conversions") == [3, 4, 5, 6])
ODD = "struct s { int a; } v;\nvoid f(int c) { c ? v : 1; }\n"
check("-fcond-mismatch", refused(ODD, NPKCEE) == [2] and refused(ODD, NPKCEE, "-fcond-mismatch") == refused(ODD, "gcc", "-fcond-mismatch") == [])

# What a debugger hears of unused types, and of the folder that a preprocessed file comes from.
TYPES = "struct un { int a; }; typedef struct un untd; enum une { A1, B1 }; typedef int (*way)(struct un *); int main(void) { return 0; }\n"
def told_types(compiler, *options):
    typed(TYPES, compiler, "-g", *options, "-x", "c", "-c", "-", "-o", "types.o")
    text = subprocess.run(["llvm-dwarfdump-20", "types.o"], cwd=folder, capture_output=True, text=True).stdout
    return {"un", "untd", "une", "way", "B1"} & set(re.findall(r'DW_AT_name\s+\("(\w+)"\)', text))
for words in [], ["-fno-eliminate-unused-debug-types"]:
    check("types that nothing uses, " + " ".join(words), told_types(NPKCEE, *words) == told_types("gcc", *words) and len(told_types("gcc", *words)) == (5 if words else 0), f"{told_types(NPKCEE, *words)}")
# Where a function starts: at its `{`. And an old one's parameter is where its type is.
STARTS = """#define HEAD(n) int n(void)
HEAD(a) { return 1; }
int b(void)

{
    return 2;
}
__attribute__((noinline)) int
c(int p,
  int q) {
  return p + q; }
int
d(x)
  int x;
{ return x; }
"""
def starts(compiler, *options):
    typed(STARTS, compiler, "-w", "-g", *options, "-x", "c", "-c", "-", "-o", "starts.o")
    at = [int(l.split()[0], 16) for l in subprocess.run(["nm", "starts.o"], cwd=folder, capture_output=True, text=True).stdout.splitlines() if " T " in l]
    rows = re.findall(r"^0x([0-9a-f]+)\s+(\d+)", subprocess.run(["llvm-dwarfdump-20", "--debug-line", "starts.o"], cwd=folder, capture_output=True, text=True).stdout, re.M)
    first = {}
    for a, line in rows: first.setdefault(int(a, 16), int(line))
    lines = re.findall(r"DW_AT_decl_line\s+\((\d+)\)", subprocess.run(["llvm-dwarfdump-20", "starts.o"], cwd=folder, capture_output=True, text=True).stdout)
    return [first[a] for a in sorted(at)], sorted(lines, key=int)
for words in [], ["-gdwarf-4"]:
    check("where functions start " + " ".join(words), starts(NPKCEE, *words) == starts("gcc", *words), f"{starts(NPKCEE, *words)} and not {starts('gcc', *words)}")

os.makedirs(os.path.join(folder, "elsewhere"), exist_ok=True)
for first, second in (NPKCEE, NPKCEE), (NPKCEE, "gcc"), ("gcc", NPKCEE):
    subprocess.run([first, "-g", "-E", "alone.c", "-o", "elsewhere/alone.i"], cwd=folder)
    subprocess.run([second, "-g", "-c", "alone.i", "-o", "alone.o"], cwd=os.path.join(folder, "elsewhere"))
    text = subprocess.run(["llvm-dwarfdump-20", "elsewhere/alone.o"], cwd=folder, capture_output=True, text=True).stdout
    check(f"the folder of what {first} preprocessed, by {second}", re.search(r'DW_AT_comp_dir\s+\("(.*)"\)', text)[1] == os.path.realpath(folder), text[:400])
check("no folder without -g", "//\"" not in subprocess.run([NPKCEE, "-E", "alone.c"], cwd=folder, capture_output=True, text=True).stdout
      and "//\"" not in subprocess.run([NPKCEE, "-g", "-fno-working-directory", "-E", "alone.c"], cwd=folder, capture_output=True, text=True).stdout
      and "//\"" in subprocess.run([NPKCEE, "-fworking-directory", "-E", "alone.c"], cwd=folder, capture_output=True, text=True).stdout)

# SSE taken away and given back, by options and by attributes. The names are those of sets of instructions. -m32 counts with SSE here, which GCC doesn't there.
# Each GCC has a processor of its own to begin with, so that's named.
SETS = re.compile("SSE|AVX|AES|SHA|GFNI|PCLMUL|CRC32|POPCNT|BMI|F16C|FMA|KL__|SM3|AMX|BIGGEST|FLT_EVAL|SOFT_FLOAT")
def sets_in(compiler, words, text=""):
    return {l for l in typed(text + "\n", compiler, "-dM", "-E", "-march=x86-64", *words, "-")[1].splitlines() if SETS.search(l.split()[1])}
for words in ("-mno-sse", "-mno-sse2", "-mno-sse -msse", "-mno-sse2 -msse", "-mno-sse -mbmi -maes -msse3", "-maes -msha -mgfni -mno-sse", "-march=haswell -mno-sse", "-mno-sse -march=haswell -msse4.1",
              "-march=x86-64-v4 -mno-sse2 -msha", "-mno-sse -march=sapphirerapids", "-msse4.2 -mno-sse", "-msse4.2 -mcrc32 -mno-sse", "-msse4.2 -mgeneral-regs-only", "-mgeneral-regs-only -mavx", "-mno-sse -mavx -mno-avx",
              "-mkl -mno-sse", "-mno-sse -mwidekl", "-msm3 -mno-sse2", "-mno-sse -mno-sse4"):
    ours, theirs = sets_in(NPKCEE, words.split()), sets_in("gcc", words.split())
    check("the sets with " + words, ours == theirs, f"only GCC {sorted(theirs - ours)}, only npkcee {sorted(ours - theirs)}")
ASKED = "".join(f"#ifdef {name}\nhas {name[2:-2]}\n#endif\n" for name in ("__SSE__", "__SSE2__", "__SSE_MATH__", "__SSE2_MATH__", "__SSE3__", "__SSE4_2__", "__AVX__", "__AVX2__", "__FMA__", "__BMI__", "__POPCNT__", "__CRC32__"))
for words, asked_for in ("", "no-sse"), ("", "no-sse2"), ("-march=haswell", "no-sse"), ("-march=haswell", "no-sse,sse3"), ("-mno-sse", "sse"), ("-mno-sse", "sse2"), ("-mno-sse", "avx"), ("", "general-regs-only"), ("-mavx2", "no-sse2,bmi"):
    ours, theirs = (typed(f'#pragma GCC target("{asked_for}")\n' + ASKED, c, "-E", "-P", "-march=x86-64", *words.split(), "-")[1].split() for c in (NPKCEE, "gcc"))
    check(f"the sets with {words} and target({asked_for})", ours == theirs, f"{ours} and not {theirs}")
NARROW = """typedef int v4 __attribute__((vector_size(16)));
__attribute__((target("%s"))) void f(v4 *a, v4 *b) { *a += *b; }
__attribute__((target("%s"))) void g(char *p) { for (int i = 0; i < 64; i++) p[i] = 0; }
"""
for words, asked_for, uses in ([], "no-sse", False), ([], "arch=haswell,no-sse", False), ([], "no-sse2,sse2", True), (["-mno-sse"], "sse2", True), (["-mno-sse"], "avx2", True), (["-mno-sse"], "bmi", False), (["-mno-sse"], "general-regs-only", False):
    text = typed(NARROW.replace("%s", asked_for), NPKCEE, "-O2", "-S", *words, "-xc", "-o", "-", "-")[1]
    check(f"registers of SSE with {words} and target({asked_for})", ("%xmm" in text or "%ymm" in text) == uses and "ret" in text, text[:600])
for asked_for, text in ("no-sse", "double f(double a) { return a; }"), ("no-sse", "double g(void); int f(void) { return g(); }"), ("general-regs-only", "float f(float a) { return a; }"):
    text = text.replace(" f(", ' __attribute__((target("%s"))) f(' % asked_for)
    check(f"{text} has no register", [typed(text, c, "-c", "-xc", "-o", "x.o", "-")[0] != 0 for c in (NPKCEE, "gcc")] == [True, True])

# Everything's far with -mcmodel=large, also what's small.
FAR = "static int *head; int big[4]; struct p { int **prev; int *q; }; void set(struct p *x) { if (head) head[0] = 1; x->prev = &head; x->q = big + 2; } void setup(int *p) { head = p; }\n"
for level in "-O0", "-O2":
    typed(FAR, NPKCEE, level, "-mcmodel=large", "-fno-pie", "-c", "-xc", "-o", "far.o", "-")
    text = run(folder, "readelf", "-rW", "far.o")[1]
    check("-mcmodel=large " + level, "R_X86_64_64" in text and not re.search("R_X86_64_(32S?|PC32) ", text), text)

# GCC's long names do what the short ones do, with their value after a `=` or as the next word.
put("long.h", "#define LONG 1\n")
put("long.c", """int f(char *p) {
#ifdef LONG
  return 7;
#endif
#ifdef __AVX2__
  return 2;
#endif
#ifdef __CHAR_UNSIGNED__
  return 3;
#endif
#if defined __STRICT_ANSI__ && defined __STDC_VERSION__
  return __STDC_VERSION__;
#elif defined __STRICT_ANSI__
  return 4;
#endif
#ifdef NDEBUG
  return 5;
#endif
#ifndef __linux__
  return 6;
#endif
  int unused; return p[0] * 2; }
""")
for long, short in (("--include long.h", "-include long.h"), ("--include=long.h", "-include long.h"), ("--imacros long.h", "-imacros long.h"), ("--imacros=long.h", "-imacros long.h"), ("--define-macro NDEBUG", "-DNDEBUG"),
                    ("--define-macro=NDEBUG", "-DNDEBUG"), ("--undefine-macro __linux__", "-U__linux__"), ("--undefine-macro=__linux__", "-U__linux__"), ("--std c99", "-std=c99"), ("--std=c11", "-std=c11"),
                    ("--ansi", "-ansi"), ("--machine-avx2", "-mavx2"), ("--machine=avx2", "-mavx2"), ("--machine avx2", "-mavx2"), ("--machine-avx2 --machine-no-avx2", ""), ("--unsigned-char", "-funsigned-char"),
                    ("--warn-unused", "-Wunused"), ("--warn-unused --warn-no-unused", ""), ("--all-warnings", "-Wall"), ("--optimize", "-O"), ("--optimize=2", "-O2"), ("--debug=2 --std gnu11", "-g2 -std=gnu11"),
                    ("--no-asynchronous-unwind-tables", "-fno-asynchronous-unwind-tables"), ("--language c", "-xc"), ("--pipe --pass-exit-codes --no-integrated-cpp --no-canonical-prefixes", ""), ("--PIC", "-fPIC")):
    ours, theirs = (run(folder, NPKCEE, "-S", "-o", "-", *words.split(), "long.c") for words in (long, short))
    check(long + " is " + short, ours == theirs and ours[0] == 0, str(ours)[:300])
    check(long + " is an option of GCC's", run(folder, "gcc", "-S", "-o", "-", *long.split(), "long.c")[0] == 0)
check("an option by its long name that's nobody's", '"--frobnicate"' in run(folder, NPKCEE, "-c", "--frobnicate", "long.c")[2])
put("main.c", "int main(void) { return 0; }\n")
for words in "--output long.x main.c", "--output=long.x main.c", "--for-linker --strip-all main.c --output long.x", "--for-linker=--strip-all main.c --output long.x", "--static main.c --output long.x", "--library-directory . --prefix ./ main.c --output long.x":
    told = run(folder, NPKCEE, *words.split())
    check(words, told[0] == 0 and run(folder, "./long.x")[0] == 0, str(told))
    os.remove(f"{folder}/long.x")

# What's reached by the table of addresses, and what's reached directly: as with GCC.
TABLE = """extern int v, *pv, arr[]; extern int __attribute__((weak)) wk; void g(void); extern void __attribute__((weak)) wg(void); extern struct s big; extern const int cv; extern __thread int t; int own;
extern int __attribute__((visibility("hidden"))) hid; int in(char *);
void *a1(void) { return g; } void *a2(void) { return wg; } void *a3(void) { return &wk; } int a4(void) { return wk; } int a5(void) { return v++; } int a6(int i) { return arr[i]; } void *a7(void) { return &big; }
int a8(void) { return cv + own; } void a9(void) { g(); } void *a10(void) { return &pv; } int a11(void) { return hid; } int a12(void) { return t; } int a13(void) { char b[40]; return in(b); }
"""
put("table.c", TABLE)
for words in "-fpie", "-fpic", "-fno-pie", "-fpie -mno-direct-extern-access", "-fno-pie -mcmodel=kernel", "-fpie -fvisibility=hidden", "-fpic -fvisibility=hidden":
    ours, theirs = ({n for n in re.findall(r"(\w+)@GOT(?!TP)", run(folder, c, "-O2", "-S", "-fstack-protector-strong", "-mstack-protector-guard=global", *words.split(), "-o", "-", "table.c")[1])} for c in (NPKCEE, "gcc"))
    check("what's in the table with " + words, ours == theirs, f"{sorted(ours)}, and with GCC {sorted(theirs)}")

# Without SSE floating-point numbers are passed on the stack, and with the first SSE alone in its registers: one half by npkcee, the other by GCC.
put("halves.h", """struct d { double a; }; struct ld { long b; double a; }; struct ff { float a, b; }; struct big { double a, b, c; }; typedef float v4 __attribute__((vector_size(16))); struct v { v4 a; };
int all(int a, double b, float c, struct d d, struct ld e, struct ff f, _Complex double g, struct big h, v4 i, struct v j, __float128 *k, long double l, int m, double n, double o, double p, double q);
void tell(int n, double *d);
""")
put("first.c", """#include "halves.h"
int all(int a, double b, float c, struct d d, struct ld e, struct ff f, _Complex double g, struct big h, v4 i, struct v j, __float128 *k, long double l, int m, double n, double o, double p, double q) {
  double all[] = { a, b, c, d.a, e.b, e.a, f.a, f.b, __real g, __imag g, h.a, h.b, h.c, i[0], i[3], j.a[1], l, m, n, o, p, q }; tell(sizeof all / sizeof *all, all); return m; }
int old(a, b, c) float a; double b; float c; { double all[] = { a, b, c }; tell(3, all); return 0; }
""")
put("second.c", """#include "halves.h"
int old(); int go(double *x, float *y) { struct d d = { x[3] }; struct ld e = { 4, x[5] }; struct ff f = { y[6], y[7] }; _Complex double g; __real g = x[8]; __imag g = x[9]; struct big h = { x[10], x[11], x[12] };
  v4 i = { y[13], 0, 0, y[14] }; struct v j = { { 0, y[15], 0, 0 } }; old(y[3], x[4], y[5]); return all(0, x[1], y[2], d, e, f, g, h, i, j, 0, x[16], 17, x[18], x[19], x[20], x[21]); }
""")
put("third.c", """#include <stdio.h>
int go(double *x, float *y); void tell(int n, double *d) { while (n--) printf("%g ", *d++); } int main(void) { double x[30]; float y[30]; for (int i = 0; i < 30; i++) x[i] = y[i] = i; return go(x, y); }
""")
run(folder, "gcc", "-c", "third.c")
for words in "-mno-sse", "-mno-sse -O2", "-mno-sse2", "-mno-sse2 -O2":
    for first, second in (NPKCEE, "gcc"), ("gcc", NPKCEE), (NPKCEE, NPKCEE):
        told = [run(folder, c, "-w", "-std=gnu17", "-march=x86-64", *words.split(), "-c", f)[2] for c, f in ((first, "first.c"), (second, "second.c"))]
        run(folder, "gcc", "first.o", "second.o", "third.o", "-o", "halves")
        told.append(run(folder, "./halves")[1])
        check(f"halves with {words}, by {first} and {second}", told == ["", "", "3 4 5 " + "".join(f"{i} " for i in range(22))], str(told)[:300])
# `preserve_none`, `preserve_most` and `preserve_all`: half of the program by npkcee, the other half by Clang
PRESERVES = """#include <stdio.h>
struct two { long a; double b; }; typedef struct two __attribute__((preserve_none)) back(struct two t, long a, long b, long c, long d, float g);
#define N __attribute__((preserve_none))
N long many(int a, long b, short c, char d, long *e, double f, float g, long h, unsigned char i, long j, long k, long l, long m, long n);
N struct two both(struct two t, back *then, long a, int b); N void none(void); __attribute__((preserve_most)) long most(long a, double b); __attribute__((preserve_all)) double all(long a, double b);
"""
put("keep1.c", PRESERVES + """N long many(int a, long b, short c, char d, long *e, double f, float g, long h, unsigned char i, long j, long k, long l, long m, long n) {
  return a + b * 2 + c * 3 + d * 4 + *e * 5 + (long)(f * 6) + (long)(g * 7) + h * 8 + i * 9 + j * 10 + k * 11 + l * 12 + m * 13 + n * 14; }
N struct two both(struct two t, back *then, long a, int b) { t.a += a; t.b += b; return then(t, a, b, 3, 4, 5.5f); }
N void none(void) { puts("none"); } __attribute__((preserve_most)) long most(long a, double b) { return a * b; } __attribute__((preserve_all)) double all(long a, double b) { return a + b; }
""")
put("keep2.c", PRESERVES + """N struct two back1(struct two t, long a, long b, long c, long d, float g) { t.a += a * 1000 + b * 100 + c * 10 + d; t.b += g; return t; }
int main(void) { long e = 5, k[6] = { 1, 2, 3, 4, 5, 6 }; double x = 1.5; printf("%ld\\n", many(1, 2, -3, 4, &e, 6.5, 7.5f, 8, 200, 10, 11, 12, 13, 14));
  struct two t = both((struct two) { 7, 0.25 }, back1, 8, 9); printf("%ld %g\\n", t.a, t.b); none(); printf("%ld %g\\n", most(k[2], x), all(k[5], x));
  printf("%ld %ld %ld %g\\n", k[0], k[4], e, x); return 0; }
""")
said = {}
for first, second in ((NPKCEE, NPKCEE), (NPKCEE, "clang-20"), ("clang-20", NPKCEE), ("clang-20", "clang-20")):
    for level in ("-O0", "-O2"):
        run(folder, first, "-w", level, "-c", "keep1.c"); run(folder, second, "-w", level, "-c", "keep2.c"); run(folder, NPKCEE, "keep1.o", "keep2.o", "-o", "keep")
        said[first, second, level] = run(folder, os.path.join(folder, "keep"))[1]
check("`preserve_none` and its siblings with Clang's functions", len(set(said.values())) == 1 and "1 5 5 1.5" in said[NPKCEE, NPKCEE, "-O0"], said)

# Clang's names for them too
put("three.c", 'const char *a = "a??/\\nb??(";\n')
for words, there in (("-std=gnu17", False), ("-trigraphs", True), ("-ftrigraphs", True), ("-std=c17", True), ("-std=c17 -fno-trigraphs", False), ("-fno-trigraphs -std=c17", True), ("-trigraphs -std=gnu17", False)):
    said = run(folder, NPKCEE, "-w", "-E", "-P", *words.split(), "three.c")[1]
    check(f"trigraphs with {words}", said == ('const char *a = "a\\\\nb[";\n' if there else 'const char *a = "a??/\\nb??(";\n'), said)

# What came with a newer C goes by the name that asked for it.
put("newer.c", "typedef int x; typedef int x;\n")
for words, name in (("-pedantic", "-Wpedantic"), ("-Wc99-c11-compat", "-Wc99-c11-compat"), ("-pedantic -Wc99-c11-compat -Werror=pedantic", "warning: the same typedef twice came with C11 [-Wc99-c11-compat]"),
                    ("-pedantic-errors -Wc99-c11-compat", "error: the same typedef twice came with C11 [-Wc99-c11-compat]"), ("-pedantic -Wno-c99-c11-compat", "")):
    said = run(folder, NPKCEE, "-std=c99", *words.split(), "-fsyntax-only", "newer.c")[2]
    check(f"the name of a warning of a newer C with {words}", name in said and bool(name) == bool(said), said)

# Which functions may have copies in others
put("copies.c", """static int f(int a) { int s = 0; for (int i = 0; i < a; i++) s += i * i ^ a; return s; }
static inline int g(int a) { int s = 0; for (int i = 0; i < a; i++) s += i * i ^ a + 1; return s; }
int x(int a) { return f(a) + f(a + 1); } int y(int a) { return g(a) + g(a + 1); }
""")
for words, left in (("", []), ("-fno-inline", ["f", "g"]), ("-fno-inline-functions", ["f"]), ("-fno-inline-functions -finline-functions", [])):
    text = run(folder, NPKCEE, "-O2", *words.split(), "-S", "-o", "-", "copies.c")[1]
    check(f"calls that are left with '{words}'", sorted(set(re.findall(r"call\w*\s+(\w+)", text))) == left, text[:3000])

# A parameter that's `restrict` is the only way to what it points at, which LLVM is told as by Clang.
put("only.c", """typedef int *restrict lone; struct s { int *restrict p; };
void a(int *restrict p, int *q) { } void b(int n, double x[restrict n], double y[n]) { } void c(int *restrict *p, int **restrict q) { } void d(const char *__restrict p, volatile void *restrict q) { }
void e(lone x, const lone y) { } void f(struct s x, int (*restrict y)[3]) { } void g(p, q) int *restrict p; int *q; { } static inline void h(float *restrict p, ...) { } void *k(void) { return h; }
""")
def lonely(text): return {m[1]: [i for i, p in enumerate(m[2].split(", ")) if "noalias" in p] for m in re.finditer(r"^define [^@]*@(\w+)\((.*?)\)[^()]*\{$", text, re.M)}
ours, theirs = (lonely(run(folder, c, "-w", "-O0", "-S", "-emit-llvm", "-std=gnu17", "-o", "-", "only.c")[1]) for c in (NPKCEE, "clang-20"))
check("parameters with `restrict`", ours == theirs and ours["a"] == [0], f"{ours} and with Clang {theirs}")

# With -mabi=ms the copies that C writes without a word call Windows' `memcpy`, which finds what it's given elsewhere.
put("windows.c", """struct s { char b[20000]; }; struct t { char b[100]; };
void *memcpy(void *to, const void *from, unsigned long n) { volatile char *a = to; const char *b = from; while (n--) *a++ = *b++; return to; }
void *memset(void *to, int c, unsigned long n) { volatile char *a = to; while (n--) *a++ = c; return to; }
__attribute__((noipa)) void copy(struct s *a, struct s *b) { *a = *b; }
__attribute__((noipa)) void small(struct t *a, struct t *b) { *a = *b; }
__attribute__((noipa)) void clear(struct s *a) { *a = (struct s){0}; }
__attribute__((noipa)) struct s back(struct s a) { a.b[0]++; return a; }
__attribute__((noipa)) void *by_name(void *a, const void *b, unsigned long n) { return __builtin_memcpy(a, b, n); }
__attribute__((noipa)) int loops(char *a, char *b, int n) { int s = 0; for (int i = 0; i < n; i++) a[i] = 0; for (int i = 0; i < n; i++) a[i] = b[i]; for (int i = 0; i < n; i++) s += a[i]; return s; }
__attribute__((noipa)) int varies(int n) { char a[n]; __builtin_memset(a, 2, n); return a[n - 1] + a[0]; }
__attribute__((sysv_abi)) int main(void) {
    static struct s x, y, z; static struct t v, w; w.b[99] = 7;
    for (int i = 0; i < 20000; i++) y.b[i] = i % 100;
    copy(&x, &y); if (x.b[19999] != 99 || x.b[17] != 17) return 1;
    clear(&x); if (x.b[19999]) return 2;
    small(&v, &w); if (v.b[99] != 7) return 3;
    z = back(y); if (z.b[0] != 1 || z.b[19999] != 99 || y.b[0]) return 4;
    if (by_name(&x, &z, 4000) != &x || x.b[0] != 1 || x.b[3999] != 99 || x.b[4000]) return 5;
    if (loops(x.b, y.b, 300) != 3 * 4950 || varies(70) != 4) return 6;
    return 42;
}
""")
for words in ("-O0", "-O2", "-O3 -march=x86-64-v3", "-Os", "-O1 -g"):
    for compiler in ("gcc", NPKCEE):
        code = run(folder, compiler, "-w", "-mabi=ms", *words.split(), "-o", "windows", "windows.c")
        if code[0] == 0: code = run(folder, "./windows")
        check(f"-mabi=ms {words} with {os.path.basename(compiler)}", code[0] == 42, str(code))

# configure asks for a function of the C library with `char strndup(void);` and a call, and a program can have its own ones: what's known of the library's says nothing of those.
with open(ROOT + "/src/parse/builtins.npk") as f:
    library = sorted(set(re.findall(r'library\(s, "(\w+)"', f.read())) | {"malloc", "calloc", "free", "memcpy", "strlen", "printf", "abs", "qsort", "setjmp", "exit"})
for kind, (shape, call) in enumerate((("char {0}(void);", "{0}()"), ("char {0}();", "{0}()"), ("double {0}(int);", "{0}(1)"), ("struct {{ long a[4]; }} {0}(int, int);", "{0}(1, 2).a[1]"), ("char *{0}(char *);", "*{0}(p)"),
                                       ("static long {0}(long a) {{ return a * 3; }}", "{0}(7)"), ("int {0}(long a, char *b, int c, double d, int e) {{ return a + *b + c + d + e; }}", "{0}(1, p, 2, 3, 4)"))):
    put(f"own{kind}.c", "".join(shape.format(n) + f"\nlong f{i}(char *p) {{ return {call.format(n)}; }}\n" for i, n in enumerate(library)))
    for words in ("-O0 -Wall -Wextra", "-O2 -w", "-O2 -Wall -Wextra -ffreestanding"):
        code = run(folder, NPKCEE, *words.split(), "-c", f"own{kind}.c")
        check(f"{len(library)} functions named as the library's, such as {shape.format('strndup')}, with {words}", code[0] == 0, str(code)[-300:])

# A large file needs more memory than a small one, but not by the square of its size.
put("many.c", "".join(f"int f{i}(int a, int b) {{ return a + b * {i}; }} __attribute__((used)) static int v{i};\n" for i in range(6000)))
for words in ("-O0", "-O0 -fsanitize=undefined", "-O0 --coverage", "-O0 -finstrument-functions-once", "-O0 -g"):
    code = run(folder, "bash", "-c", f"ulimit -v 1500000; {NPKCEE} {words} -S -emit-llvm -o many.ll many.c")
    check(f"the memory for a large file with {words}", code[0] == 0, str(code)[:300])

shutil.rmtree(folder)

for b in bad:
    print(b)
print(f"{count} checks of the command, {len(bad)} wrong")
sys.exit(len(bad) > 0)
