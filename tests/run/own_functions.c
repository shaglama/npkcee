// A static function can have the name of one of the library's, and do something else. What the compiler knows of the library's doesn't count for it.
int printf(const char *, ...);

#define ONE(name)                                                                        \
    static double name(double x) { return x * 30 + 1; }                                  \
    static double (*const by_##name)(double) = name;                                     \
    static float name##f(float x) { return x * 20 + 2; }                                 \
    static long double name##l(long double x) { return x * 10 + 3; }                     \
    static void use_##name(double x) {                                                   \
        printf(#name " %g %g %g %g %g %g\n", name(2.5), by_##name(0.5), name(x), (double)name##f(2.5f), (double)name##f((float)x), (double)name##l(2.5L)); \
    }
#define TWO(name)                                                                        \
    static double name(double x, double y) { return x * 30 + y; }                        \
    static float name##f(float x, float y) { return x * 20 + y; }                        \
    static void use_##name(double x) { printf(#name " %g %g %g\n", name(2.5, 2), name(x, 2), (double)name##f(2.5f, 2)); }
#define ALL_ONE(X) X(acos) X(asin) X(atan) X(cbrt) X(ceil) X(cos) X(cosh) X(erf) X(exp) X(exp2) X(exp10) X(expm1) X(fabs) X(floor) X(log) X(log10) X(log1p) X(log2) X(logb) \
    X(nearbyint) X(rint) X(round) X(roundeven) X(sin) X(sinh) X(sqrt) X(tan) X(tanh) X(trunc)
#define ALL_TWO(X) X(atan2) X(copysign) X(fdim) X(fmax) X(fmin) X(fmod) X(hypot) X(pow) X(remainder)
ALL_ONE(ONE)
ALL_TWO(TWO)

static int abs(int x) { return x + 1; }
static int ilogb(double x) { return (int)x + 40; }
static unsigned long strlen(const char *s) { return s[0]; }
static int strcmp(const char *a, const char *b) { return a[0] * 1000 + b[0]; }
static int toupper(int c) { return c - 1; }
static int ffs(int x) { return x * 3; }
static void *memcpy(void *to, const void *from, unsigned long n) { ((char *)to)[0] = ((const char *)from)[n]; return 0; }
static void abort(void) { printf("nothing ends here, %d\n", 1); }
static int puts(const char *s) { return printf("<%s>\n", s); }

// Nobody takes what these return, and they still do something.
static long done;
static long labs(long x) { done += 1; return x; }
static long long llabs(long long x) { done += 10; return x; }
static char *strdup(const char *s) { done += 100; return 0; }
static char *strndup(const char *s, unsigned long n) { done += 1000; return 0; }
static void *malloc(unsigned long n) { done += 10000; return 0; }
static void free(void *p) { done += 100000; }

int main(int count, char **names) {
#define USE(name) use_##name(count + 0.5);
    ALL_ONE(USE)
    ALL_TWO(USE)
    char a[4] = "xyz";
    void *none = memcpy(a, "abc", 2);
    printf("%d %d %lu %d %d %d %s %d\n", abs(-5), ilogb(8), strlen("hello"), strcmp("a", "a"), toupper('b'), ffs(8), a, none == 0);
    labs(1); llabs(2); strdup("a"); strndup("a", 1); free(malloc(3)); malloc(2);
    printf("%ld\n", done);
    abort();
    printf("%d\n", puts("four") == 7);
    return 0;
}
