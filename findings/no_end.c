/* `clang -O1 -c no_end.c` never ends, with LLVM 20.1. Its pass CodeGenPrepare goes round for ever: one step of it writes `a + 2` as `p - 2`, since the block
   ends with `goto *` and `p` is needed after that anyway, and another one writes that as `a + 2` again. It takes a `goto *` in the first block of a function, an
   array there, and a place in it that's needed beyond. npkcee tells llc -addr-sink-using-gep=0 for files with `goto *`. See FINDINGS.md. */
void fill(long *);
long f(int n, long *q) {
    long a[8];
    static void *const t[] = { &&x, &&y };
    fill(a);
    long *p = &a[4];
    goto *t[n];
x:  fill(q);
    p = q;
y:  return *p + a[2];
}
