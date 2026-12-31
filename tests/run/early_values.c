/* What a variable starts with, worked out before the program starts: complex literals, functions of the library for numbers and text, addresses, vectors, and
   a few values with a long way between them. */
#include <complex.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

struct z { _Complex double z; int k; };
static _Complex double c1 = (_Complex double) { 1 };
static _Complex float c2[2] = { (_Complex float) { 1.5f }, 4 };
static struct z c3 = { (_Complex double) { 5i }, 3 };
static _Complex double c4 = -(_Complex double) { 2.0 + 3.0i };
static double re = creal(1.0 + 2.0i), im = cimag(CMPLX(1, -2)), sign = copysign(1, -0.0), power = __builtin_powi(2.0, 3);
static float power_f = __builtin_powif(3.0f, -1);
static int kinds[] = { fpclassify(0.0) == FP_ZERO, fpclassify(1.0f) == FP_NORMAL, fpclassify(1e-310) == FP_SUBNORMAL, fpclassify(INFINITY) == FP_INFINITE, fpclassify(NAN) == FP_NAN };

static const char text[] = "a word of text";
static const char *found[] = { strchr("abc", 'b'), strrchr("a.b.c", '.'), strchr(text, 'w'), strstr("one two", "two"), strchr("abc", 0), memchr("abcdef", 'e', 6), strstr(text, "of") + 3 };
static const char *none[] = { strchr("abc", 'x'), strstr("abc", "abd"), memchr("abcdef", 'e', 3), strrchr("", 'a') };

static int there[4];
static long address[] = { (long) there & -1L, (long) there * 1, (long) (there + 1) | 0, (long) there >> 0 };
static int truths[] = { (long) "abc" != 0, "a" == "b", "ab" != "ac", (long) &there[1] == 0, there != 0 };

typedef int v4 __attribute__((vector_size(16)));
typedef unsigned char v16 __attribute__((vector_size(16)));
typedef float f4 __attribute__((vector_size(16)));
typedef long v2 __attribute__((vector_size(16)));
static const v4 base = { 1, 2, 3, 4 };
static v4 vectors[] = { (v4) { 1, 2, 3, 4 } + 1, -(v4) { 1, 2, 3, 4 }, (v4) { 1, 2, 3, 4 } == 2, ~(v4) { 1, 2 }, (v4) { 1, 2, 3, 4 } << (v4) { 4, 3, 2, 1 }, base * base - 1,
    __builtin_shufflevector((v4) { 1, 2, 3, 4 }, base * 10, 0, 4, 1, 7), (v4) ((v2) { 1, 2 } + 1), (v4) (f4) { 1, 2, 3, 4 }, __builtin_convertvector((f4) { 1.5f, -2.5f, 3, 4 } * 2, v4) };
static v16 bytes = (v16) { 250, 251, 252 } + 10;
static f4 floats = ((f4) { 1, 2, 3, 4 } + 0.5f) / 2;

static int far_apart[100000] = { [50000] = 7, [99999] = 8 };
static struct { char name[5000]; int *at; short tail[5000]; } mixed = { "begin", &there[2], { [2500] = 9, [4990] = 10 } };

static void show(v4 v) { printf("%d %d %d %d\n", v[0], v[1], v[2], v[3]); }

int main(void) {
    static v4 inside = (v4) { 1, 2, 3, 4 } * 3;
    static const char *const in_here = strchr("inside", 's');
    printf("%g %g %g %g %g %d\n", creal(c1), cimag(c1), crealf(c2[0]), crealf(c2[1]), cimag(c3.z), c3.k);
    printf("%g %g %g %g %g %g %.9g\n", creal(c4), cimag(c4), re, im, sign, power, power_f);
    for (int i = 0; i < 5; i++) printf("%d", kinds[i]);
    printf("\n");
    for (int i = 0; i < 7; i++) printf("[%s]", found[i]);
    for (int i = 0; i < 4; i++) printf("%d", none[i] == 0);
    printf(" %s %d\n", in_here, (int) (found[2] - text));
    printf("%d%d%d%d ", address[0] == (long) there, address[1] == (long) there, address[2] == (long) &there[1], address[3] == (long) there);
    for (int i = 0; i < 5; i++) printf("%d", truths[i]);
    printf("\n");
    for (int i = 0; i < 10; i++) show(vectors[i]);
    show(inside);
    show((v4) bytes);
    printf("%g %g %g %g\n", floats[0], floats[1], floats[2], floats[3]);
    long sum = 0, where = 0;
    for (int i = 0; i < 100000; i++) if (far_apart[i]) { sum += far_apart[i]; where = where * 100 + i; }
    for (int i = 0; i < 5000; i++) if (mixed.tail[i] || mixed.name[i]) { sum += mixed.tail[i] + mixed.name[i]; where += i; }
    printf("%ld %ld %s %d\n", sum, where, mixed.name, mixed.at == &there[2]);
}
