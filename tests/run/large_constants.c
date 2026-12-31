// Decimal numbers that no type of C has room for with a sign: C99 lets them have another, and GCC gives them __int128.
#include <stdio.h>
#include <stdint.h>
enum e { A = 18446744073709551615, B = 1 }; enum f { C = 9223372036854775808 };
#define T(x) _Generic((x), int: "int", unsigned: "uint", long: "long", unsigned long: "ulong", long long: "llong", unsigned long long: "ullong", __int128: "i128", default: "?")
unsigned long g = 18446744073709551615; double d = 18446744073709551615; char a[18446744073709551615 > 0 ? 3 : 1];
int f(unsigned long x) { switch (x) { case 18446744073709551615: return 1; case 9223372036854775808: return 2; } return 0; }
int main(void) {
  printf("%s %s %s %lu %lu %zu\n", T(A), T(B), T(C), (unsigned long)A, (unsigned long)C, sizeof(enum e));
  printf("%llu %llu %d\n", 18446744073709551615, 9223372036854775808, 7);
  printf("%lu %f %zu %d %d %d\n", g, d, sizeof a, f(-1), f(1ul << 63), f(3));
  long x = -9223372036854775808; unsigned long y = 9223372036854775808 / 2; printf("%ld %lu %d\n", x, y, x == -9223372036854775808);
  printf("%d %d\n", INT64_MIN == -9223372036854775807 - 1, 18446744073709551615 == -1);
  static uint64_t t[] = { 10000000000000000000, 18446744073709551615, 5 }; printf("%lu %lu\n", t[0], t[1]);
  printf("%lu\n", (unsigned long)(18446744073709551615 % 10)); y = 5; y *= 18446744073709551615; printf("%lu %d\n", y, y < 18446744073709551615);
  float q = 9223372036854775808; printf("%f %d\n", q, (int)(18446744073709551615 >> 60)); return 0; }
