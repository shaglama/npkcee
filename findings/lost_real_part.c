/* `gcc -O2 lost_real_part.c` with GCC 15.2 makes a program that prints 216; with npkcee it prints 286. At -O0 and -O1 GCC stops with "internal compiler error: in
   extract_component". The two parts of `z` are each worked out with a `goto *` in a `({ })` with labels of its own, and the first is lost. See FINDINGS.md. */
int printf(const char *, ...);
__attribute__((noinline, noclone)) int f(int n) {
    _Complex int z = ({ int k = 7; static void *const t[] = { &&a }; goto *t[0]; a: k += k; }) + ({ int k = 2; static void *const t[] = { &&b, &&c }; goto *t[1]; c: k += n; b: k += 200; }) * 1i;
    return __real__ z * 5 + __imag__ z + 1;
}
int main(void) { printf("%d\n", f(13)); }
