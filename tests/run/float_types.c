/* npkcee: -w -lm */
// _Float32, _Float64, _Float32x and _Float64x are types of their own: which type comes out, what goes through `...`, and <tgmath.h>.
#define __STDC_WANT_IEC_60559_TYPES_EXT__ 1
#define __STDC_WANT_IEC_60559_FUNCS_EXT__ 1
#include <math.h>
#include <tgmath.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <complex.h>
#define K(x) _Generic((x), float: "float", double: "double", long double: "long double", _Float16: "f16", _Float32: "f32", _Float64: "f64", _Float32x: "f32x", _Float64x: "f64x", _Float128: "f128", int: "int", \
  _Complex float: "cf", _Complex double: "cd", _Complex long double: "cl", _Complex _Float32: "cf32", _Complex _Float64: "cf64", _Complex _Float32x: "cf32x", _Complex _Float64x: "cf64x", _Complex _Float128: "cf128", _Complex _Float16: "cf16", default: "?")
static double take(int n, ...) { va_list ap; va_start(ap, n); double r = va_arg(ap, _Float32) + va_arg(ap, double) + va_arg(ap, _Float64) + va_arg(ap, _Float32x) + (double) va_arg(ap, _Float64x) + va_arg(ap, _Float16); va_end(ap); return r; }
struct s { _Float32 a; _Float64 b; _Float32x c; _Float64x d; } g = { 1.5f32, 2.5f64, 3.5f32x, 4.5f64x };
_Float32 arr[] = { 1, 2.5, 3.5f, 4.5f32 };
int main(void) {
  float f = 1.5f; double d = 2; long double l = 3; _Float16 h = 1; _Float32 a = 1.25f32; _Float64 b = 2; _Float32x c = 3; _Float64x e = 4; _Float128 q = 5; int i = 6; _Complex _Float32 z = 1 + 2i;
#define V(X) X(f) X(d) X(l) X(h) X(a) X(b) X(c) X(e) X(q) X(i) X(z)
#define ROW(x) printf("%s: %s %s %s %s %s %s %s %s %s %s %s\n", #x, K(x + f), K(x + d), K(x + l), K(x + h), K(x + a), K(x + b), K(x + c), K(x + e), K(x + q), K(x + i), K(x + z));
  V(ROW)
#define UN(x) printf("%s: %s %s %s %s\n", #x, K(+x), K(-x), K(1 ? x : 0), K((x, x)));
  V(UN)
#define TG(x) printf("tg %s: %s %s %s %g\n", #x, K(sqrt(x)), K(pow(x, 2)), K(fabs(x)), (double) sqrt(x));
  TG(f) TG(d) TG(l) TG(a) TG(b) TG(c) TG(e) TG(q) TG(i)
  printf("%g %g %g %g\n", take(6, a, f, b, c, e, h), (double) g.a + g.b + g.c + (double) g.d, (double) arr[2], (double) sqrtf32(a));
  a += 1; b *= a; c = a / 3; e = c - 1; printf("%g %g %g %g %s %s %s\n", (double) a, (double) b, (double) c, (double) e, K(1.0f32), K(1.0f64x), K(1.0f32x));
  float *pf = (float *) &a; printf("%g %zu %zu\n", *pf, sizeof(_Float64x), _Alignof(_Float32x));
  z = z * z; printf("%g %g %s\n", (double) __real__ z, (double) __imag__ z, K(__real__ z)); _Float32 v __attribute__((vector_size(16))) = { 1, 2, 3, 4 }; v += 1; printf("%g\n", (double) v[3]);
  return (int) a - 2; }
