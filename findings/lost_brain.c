/* Correct C that Clang 20.1.8 gets wrong at -O0, for a processor without AVX512_BF16: it should print 1.25 1.25,
   and prints 1.25 0. See FINDINGS.md. */
#include <stdio.h>
__attribute__((noinline)) __bf16 made(float x) { return x; }
__attribute__((noinline)) float taken(__bf16 x) { return x; }
int main(void) { __bf16 a = made(1.25f); printf("%g ", taken(a)); float b = taken(made(1.25f)); printf("%g\n", b); }
