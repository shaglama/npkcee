/* What a struct is given before the program starts, and what's read of it then. Each pair has to be the same.
   GCC 15.2 prints "61 61000000", "15 0", "5 500000000000000" and "1f 3": it writes the string, the _Float16 and the pointer in one
   order and reads them in the other, and __builtin_clear_padding takes the bits that are in use for the ones that aren't. */
#include <stdio.h>
#include <string.h>
struct __attribute__((scalar_storage_order("big-endian"))) S { __WCHAR_TYPE__ text[2]; _Float16 half; void *p; unsigned b : 5; } s = { L"a", 1.5f16, (void *)5, 31 };
int main(void) {
  struct S t;
  memset(&t, 0, sizeof t);
  t.b = 31;
  __builtin_clear_padding(&t);
  printf("61 %x\n", (unsigned)s.text[0]);
  printf("15 %d\n", (int)(s.half * 10));
  printf("5 %lx\n", (unsigned long)s.p);
  printf("1f %x\n", t.b);
}
