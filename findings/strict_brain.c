/* Correct C that Clang 20.1.8 gets wrong at every level, for a processor without AVX512_BF16: it should print 3f8d,
   and prints 000d. See FINDINGS.md. */
#include <stdio.h>
#include <string.h>
#pragma STDC FENV_ACCESS ON
int main(void) { volatile double d = 1.1; __bf16 r = d; unsigned short u; memcpy(&u, &r, 2); printf("%04x\n", u); return 0; }
