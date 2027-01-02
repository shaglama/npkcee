// A function of the file's own that's put into its callers, and the C library's of that name, which has another one in C.
#include <stddef.h>
#include <stdio.h>
extern void *real_copy(void *, const void *, size_t) __asm__("memcpy");
static inline __attribute__((always_inline)) void *memcpy(void *a, const void *b, size_t n) { printf("mine "); return real_copy(a, b, n); }
int main(void) { char a[9] = "12345678"; volatile size_t n = 3; memcpy(a, "abcd", n); puts(a); real_copy(a, "xy", n); puts(a); return 0; }
