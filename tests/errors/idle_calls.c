/* npkcee: -std=gnu17 -Wall */
// Functions of the library's that only give something back, and nobody takes it. That's known of them by their names too, without the headers.
typedef __SIZE_TYPE__ size_t;
size_t strlen(const char *), strspn(const char *, const char *); int strcmp(const char *, const char *), memcmp(const void *, const void *, size_t); char *strchr(const char *, int);
void *memcpy(void *, const void *, size_t), *malloc(size_t); int puts(const char *), isalpha(int), toupper(int), ffs(int), atoi(const char *), isnan(double);
double fabs(double), sin(double), copysign(double, double), pow(double, double), sqrt(double), nan(const char *), cabs(double _Complex), creal(double _Complex), ldexp(double, int);
float floorf(float); double _Complex cexp(double _Complex), conj(double _Complex); _Float32 sinf32(_Float32), fabsf32(_Float32), powf32(_Float32, _Float32); _Float128 roundf128(_Float128);
static int strncmp(const char *a, const char *b, size_t n) { return puts(a) + puts(b) + (int)n; }

void texts(char *p, const char *q) {
  strlen(p); strspn(p, q); strcmp(p, q); //~ warning TYP-223 TYP-223 TYP-223
  memcmp(p, q, 3); strchr(p, 3); //~ warning TYP-223 TYP-223
  isalpha(*p); toupper(*p); ffs(3); //~ warning TYP-223 TYP-223 TYP-223
  __builtin_strlen(p); __builtin_isdigit(*p); //~ warning TYP-223 TYP-223
  malloc(3); __builtin_alloca(4); //~ warning TYP-266 TYP-266
  memcpy(p, q, 2); puts(p); atoi(p); strncmp(p, q, 3); (void)strlen(p); if (strlen(p)) puts(q);
  strlen((p[0] = 0, p));
}
void numbers(double x, double _Complex z) {
  fabs(x); sin(x); copysign(x, x); nan(""); isnan(x); //~ warning TYP-223 TYP-223 TYP-223 TYP-223 TYP-223
  cabs(z); creal(z); cexp(z); conj(z); //~ warning TYP-223 TYP-223 TYP-223 TYP-223
  floorf(2); sinf32(2); fabsf32(2); roundf128(2); //~ warning TYP-223 TYP-223 TYP-223 TYP-223
  pow(x, x); sqrt(x); ldexp(x, 3); powf32(x, x);
}
