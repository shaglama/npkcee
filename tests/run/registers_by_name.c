// A function's own variable in a register that the program names, and that nothing is put in: it's what that register has.
int printf(const char *, ...);

__attribute__((noinline)) static unsigned long top(void) {
    register unsigned long sp asm("rsp");
    return sp;
}

__attribute__((noinline)) static void *top_as_pointer(void) {
    register void *sp asm("rsp");
    return sp;
}

__attribute__((noinline)) static unsigned low(void) {
    register unsigned sp asm("esp");
    return sp;
}

__attribute__((noinline)) static long kept(long n) {
    register long v asm("r12");
    asm volatile("lea 7(%0), %%r12" : : "r"(n) : "r12");
    return v * 2;
}

__attribute__((noinline)) static int in_part(int n) {
    register int v asm("r13");
    asm volatile("lea 1(%q0), %%r13" : : "r"(n) : "r13");
    return v;
}

__attribute__((noinline)) static double wide(double x) {
    register double d asm("xmm9");
    asm volatile("movsd %0, %%xmm9" : : "m"(x) : "xmm9");
    return d;
}

// What an asm says that it makes is the variable's from then on.
__attribute__((noinline)) static long made(void) {
    register long v asm("r14");
    asm volatile("mov $41, %0" : "=r"(v));
    long first = v;
    v++;
    return first + (v == 42);
}

// The stack pointer as an operand, which older kernels have with each call in an asm.
__attribute__((noinline)) static long through(long n) {
    register void *sp asm("rsp");
    long r;
    asm volatile("lea 3(%2), %0" : "=r"(r), "+r"(sp) : "r"(n));
    return r;
}

int main(void) {
    char here;
    unsigned long at = (unsigned long)&here, sp = top();
    printf("%d\n", sp < at && at - sp < 4096);
    at = (unsigned long)&here, sp = (unsigned long)top_as_pointer();
    printf("%d\n", sp < at && at - sp < 4096);
    printf("%d\n", (unsigned)at - low() < 4096);
    printf("%ld %d %g\n", kept(14), in_part(9), wide(2.5));
    printf("%ld %ld\n", made(), through(4));
    return 0;
}
