"""Random programs whose statements are in regions of OpenMP or OpenACC, and what npkcee's print beside what GCC's do: tests/openmp.py and tests/openacc.py."""
import os, random, re, shutil, tempfile

import programs


class Statements:
    """Statements about numbers, arrays and a struct. What a region has for itself is never read before it's set."""

    def __init__(self, seed):
        self.r = random.Random(seed)
        self.lines, self.names = [], 0

    def fresh(self, what):
        self.names += 1
        return f"{what}{self.names}"

    def number(self, readable):
        r = self.r
        return r.choice([str(r.randint(-9, 99)), *readable * 2, *(f"(x[{r.randint(0, 7)}] % 1000)" for _ in "ab"), "s.a", "(s.b[2] & 255)"])

    def sum(self, readable):
        return f" {self.r.choice('+-^')} ".join(self.number(readable) for _ in range(self.r.randint(1, 3)))

    def statements(self, depth, readable, writable, loops):
        for _ in range(self.r.randint(1, 3)):
            self.statement(depth, readable, writable, loops)

    def add(self, depth, line):
        self.lines.append("  " * depth + line)

    def statement(self, depth, readable, writable, loops):
        r = self.r
        kind = r.random()
        if kind < 0.35 and writable:
            self.add(depth, f"{r.choice(writable)} {r.choice(['=', '+=', '^='])} {self.sum(readable)};")
        elif kind < 0.6:
            at = r.choice([str(r.randint(0, 7)), *(f"({v} & 7)" for v in loops * 2)])
            self.add(depth, f"{r.choice(['x', 'y', 's.b', 'z[1]'])}[{at}] {r.choice(['=', '+=', '-='])} {self.sum(readable)};")
        elif kind < 0.7:
            self.add(depth, f"s.a += {self.sum(readable)};")
        elif kind < 0.85:
            name = self.fresh("own")
            self.add(depth, f"{{ int {name} = {self.sum(readable)};")
            self.statements(depth + 1, readable + [name], writable + [name], loops)
            self.add(depth, "}")
        else:
            self.add(depth, f"if ({self.sum(readable)} > 0) {{")
            self.statements(depth + 1, readable, writable, loops)
            self.add(depth, "}")

    # The program's own variables: five of the function's, and one that's there for the whole program.
    NUMBERS = ["n0", "n1", "n2", "n3", "n4", "g0"]

    # What a name can be besides an int: how it's declared, and what the number is then. No array of variable length, since GCC 15.2 forgets a reduction
    # of one in a `simd` loop.
    SHAPES = [("long long {n} = {v};", "{n}"), ("unsigned char {n} = {v} & 255;", "{n}"), ("int {n}[3] = {{ 1, {v}, 9 }};", "{n}[1]"),
              ("struct with {n} = {{ 1.5, {v} }};", "{n}.m"), ("struct with {n}[2][2]; {n}[1][1].m = {v};", "{n}[1][1].m")]
    REDUCERS = "".join(f"#pragma omp declare reduction({op}: struct with: omp_out.m {op}= omp_in.m) initializer(omp_priv = {{ 0, 0 }})\n" for op in "+^|")

    def program(self, shapes=False):
        """What `body` has put into the lines, with what it's about. With `shapes` some numbers are part of something else, and a directive names all of that."""
        body = "\n".join(self.lines).replace("show();", f"show((int[]){{ {', '.join(self.NUMBERS[:-1])} }});")
        start = dict(zip(self.NUMBERS, (10, -3, 77, 4, 1000)))
        declared = []
        for n, v in start.items():
            how, use = self.r.choice(self.SHAPES) if shapes and self.r.random() < 0.4 else ("int {n} = {v};", "{n}")
            declared.append(how.format(n=n, v=v))
            body = "\n".join(line if line.lstrip().startswith("#pragma") else re.sub(rf"\b{n}\b", use.format(n=n), line) for line in body.split("\n"))
        extra = f"struct with {{ double d; int m; }};\n{self.REDUCERS}" if shapes else ""
        return f"""#include <stdio.h>
static int x[8] = {{ 3, 1, 4, 1, 5, 9, 2, 6 }}, y[8], z[2][8], g0 = 7;
static struct {{ int a, b[8]; }} s = {{ 5, {{ 1, 2, 3 }} }};
{extra}static void show(const int *n) {{
  unsigned h = 0;
  for (int i = 0; i < 8; i++) h = h * 31 + x[i] * 3 + y[i] * 5 + z[0][i] * 7 + z[1][i] * 11 + s.b[i];
  printf("%d %d %d %d %d, %d, %d %u\\n", n[0], n[1], n[2], n[3], n[4], g0, s.a, h);
}}
int main(void) {{
  {' '.join(declared)}
{body}
  return 0;
}}
"""


def beside_gcc(text, seed, options, run):
    """The program with that seed: the seed, "" or "wrong" or "GCC" if that doesn't take it, and why. Where the two differ,
    Clang is asked too, if there's LLVM's libomp for it, for which $LIBOMP can have options: GCC loses what some regions do (findings/shared_task.c)."""
    folder = tempfile.mkdtemp(prefix="npkcee-regions-")

    def told(*compiler):
        code, said = run([*compiler, "-w", "-fwrapv", *options, "a.c", "-o", "a"], folder, 300)
        return (code, said[:600]) if code != 0 else run(["./a"], folder, 60)
    try:
        with open(folder + "/a.c", "w") as f:
            f.write(text)
        gcc = told("gcc", "-O0")
        if gcc[0] == 1:
            return seed, "GCC", gcc[1]
        for level in "-O0", "-O2":
            mine = told(programs.NPKCEE, level)
            if mine != gcc:
                if "-fopenmp" in options and mine[0] == 0 and mine == told("clang-20", "-O1", *os.environ.get("LIBOMP", "").split()):
                    continue
                return seed, "wrong", f"seed {seed}: npkcee {level}\n{mine[1]}\nand GCC\n{gcc[1]}"
        return seed, "", ""
    finally:
        shutil.rmtree(folder, ignore_errors=True)


def count(told, what):
    """Prints what `beside_gcc` told, and says whether that's bad."""
    told = list(told)
    wrong = [t for t in told if t[1] == "wrong"]
    left = [t for t in told if t[1] == "GCC"]
    if left and "-v" in os.environ.get("SHOW", ""):
        print(left[0][0], left[0][2])
    print("\n".join([w[2] for w in wrong[:3]] + [f"{len(told)} random programs with {what}, {len(wrong)} wrong, {len(left)} that GCC doesn't take"]))
    return bool(wrong) or len(left) > len(told) // 10
