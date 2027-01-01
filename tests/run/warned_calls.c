// Functions that the program is told not to call, and that it calls all the same. Each call is told of where it is, and it's of the function that's meant.
#include <stdio.h>
#include <stdarg.h>
struct big { long a[5]; }; struct two { double d; long l; };
__attribute__((warning("a"))) struct big f1(struct big, int, struct two) __asm__("its_1");
__attribute__((warning("b"))) struct two f2(struct two, _Complex float, long double) __asm__("its_2");
__attribute__((warning("c"))) int f3(const char *, ...) __asm__("its_3");
__attribute__((warning("d"))) int f4(int, double) __asm__("its_4");
__attribute__((warning("g"))) int say(const char *) __asm__("puts");
__attribute__((warning("e"))) void f5(signed char, _Bool, float) __asm__("its_5");
__attribute__((warning("f"))) __int128 f6(__int128, int, int, int, int, int, int, __int128) __asm__("its_6");
int main(void) {
  struct big b = {{1,2,3,4,5}}; struct two t = {1.5, 7};
  b = f1(b, 3, t); printf("%ld %ld\n", b.a[0], b.a[4]);
  t = f2(t, 2.0f + 1.0if, 3.5L); printf("%g %ld\n", t.d, t.l);
  printf("%d\n", f3("%d %g %s %Lg\n", 1, 2.5, "x", 3.5L));
  printf("%d\n", f4(1, 2.5));
  f5(-3, 1, 2.5f);
  printf("%d\n", (int)f6(5, 1, 2, 3, 4, 5, 6, 7));
  say("and by another name");
}

struct big its_1(struct big b, int n, struct two t) { b.a[0] += n + t.l; b.a[4] *= t.d; return b; }
struct two its_2(struct two t, _Complex float c, long double x) { t.d += __real__ c + x; t.l += __imag__ c; return t; }
int its_3(const char *f, ...) { va_list l; va_start(l, f); int n = vprintf(f, l); va_end(l); return n; }
int its_4(int a, double b) { return a + b * 2; }
void its_5(signed char a, _Bool b, float c) { printf("%d %d %g\n", a, b, c); }
__int128 its_6(__int128 a, int b, int c, int d, int e, int f, int g, __int128 h) { return a + b + c + d + e + f + g + h; }
