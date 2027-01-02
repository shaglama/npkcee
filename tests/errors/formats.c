/* npkcee: -std=gnu17 -Wformat=2 */
// Formats beside their arguments, and what else a function says of what it's given.
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <wchar.h>
#include <time.h>
#include <syslog.h>
#include <stddef.h>
#include <string.h>
#include <unistd.h>
#define LOG(fmt, ...) printf("x " fmt "\n", ##__VA_ARGS__)
extern void err1(const char *, ...) __attribute__((format(printf, 1, 2)));
extern const char *tr(const char *) __attribute__((format_arg(1)));
struct ops { void (*log)(int, const char *, ...) __attribute__((format(printf, 2, 3))); };
extern int must(void) __attribute__((warn_unused_result)); [[deprecated("use g")]] int olde(void); extern void nn(char *, char *) __attribute__((nonnull(2))); extern void nl(char *, ...) __attribute__((sentinel));
enum E { A } e; struct S { int a; } s;
int f(long l, int i, unsigned u, char c, short sh, size_t z, ptrdiff_t pd, intmax_t im, int64_t i64, uint32_t u32, char *p, const char *cp, unsigned char *up, void *v, double d, long double ld, float fl, wchar_t *w, wint_t wi, struct ops *o, long long ll, unsigned long long ull, FILE *fp, signed char sc) {
  printf("%d %u %x %c %hd %hhd %hhu %hx", i, u, u, c, sh, c, sc, sh);
  printf("%zu %zd %td %jd %ld %u", z, pd, pd, im, i64, u32); printf("%" PRId64 " %" PRIu32 " %" PRIx64, i64, u32, (uint64_t)1);
  printf("%s %s %s %p %p", p, cp, up, v, p); printf("%f %g %Lf %e", d, fl, ld, d); printf("%ls %lc %S", w, wi, w);
  printf("%lld %llu %lx", ll, ull, l); printf("%d", e); printf("%*d %.*s %*.*f", i, i, i, p, i, i, d); printf("%%"); printf("%m"); printf("%#x %+d % d %05d %-5d", u, i, i, i, i);
  printf("%2$s %1$d", i, p); LOG("%d", i); LOG("plain"); err1("%s", p); fprintf(fp, "%d", i); printf("%lf", d); printf("%'d", i); printf(i ? "%d" : "%u", i);
  printf("%d", l); // 21 //~ warning TYP-251
  printf("%ld", i); //~ warning TYP-251
  printf("%lld", l); //~ warning TYP-251
  printf("%s", i); //~ warning TYP-251
  printf("%d", p); //~ warning TYP-251
  printf("%s", v); //~ warning TYP-251
  printf("%p", i); //~ warning TYP-251
  printf("%f", i); //~ warning TYP-251
  printf("%d", d); //~ warning TYP-251
  printf("%Lf", d); //~ warning TYP-251
  printf("%f", ld); //~ warning TYP-251
  printf("%c", p); //~ warning TYP-251
  printf("%s %d", p); //~ warning TYP-250
  printf("%s", p, i); //~ warning TYP-262
  printf("%y", i); //~ warning TYP-255 TYP-262
  printf("%"); //~ warning TYP-254
  printf(""); //~ warning TYP-259
  printf("%*d", l, i); //~ warning TYP-251
  printf("%.*s", l, p); //~ warning TYP-251
  printf("%n", l); //~ warning TYP-251
  printf("%hs", p); //~ warning TYP-256
  printf("%-05d", i); //~ warning TYP-253
  printf("%+s", p); //~ warning TYP-253
  printf("%0s", p); //~ warning TYP-253
  printf("%  d", i); //~ warning TYP-253
  printf("%.3c", i); //~ warning TYP-253
  printf("%1$d %d", i, i); //~ warning TYP-261
  printf("%1$d %3$d", i, i, i);
  printf("a\0b%d", i); //~ warning TYP-260
  printf(L"%d", i); //~ warning TYP-004 TYP-258
  LOG("%d", l); //~ warning TYP-251
  LOG("%s"); //~ warning TYP-250
  err1("%d", p); //~ warning TYP-251
  o->log(1, "%d", p); //~ warning TYP-251
  printf(tr("%d"), p); //~ warning TYP-251
  printf(i ? "%d" : "%s", i); //~ warning TYP-251
  printf("%d", s); //~ warning TYP-251
  printf("%d", (void *)0); //~ warning TYP-251
  printf("%lu", i); //~ warning TYP-251
  printf("%zu", i); //~ warning TYP-251
  printf("%zu", u); //~ warning TYP-251
  printf("%ls", p); //~ warning TYP-251
  printf("%s", w); //~ warning TYP-251
  printf("%lc", l); //~ warning TYP-251
  printf("%hhd", l); //~ warning TYP-251
  printf("%u", ll); //~ warning TYP-251
  printf("%x", p); //~ warning TYP-251
  syslog(LOG_ERR, "%s", i); //~ warning TYP-251
  scanf("%d %u %ld %s %c %f %lf %Lf %hd %hhd %x %n", &i, &u, &l, p, &c, &fl, &d, &ld, &sh, &sc, &u, &i); // 69
  scanf("%d", i); //~ warning TYP-251
  scanf("%d", &l); //~ warning TYP-251
  scanf("%ld", &i); //~ warning TYP-251
  scanf("%f", &d); //~ warning TYP-251
  scanf("%lf", &fl); //~ warning TYP-251
  scanf("%s", &i); //~ warning TYP-251
  scanf("%s", &p); //~ warning TYP-251
  scanf("%d"); //~ warning TYP-250
  scanf("%d", &i, &i); //~ warning TYP-262
  scanf("%*d %d", &i);
  scanf("%[a-z] %5[^]x]", p, p);
  scanf("%[a-z", p); //~ warning TYP-254
  scanf("%d", (const int *)&i); //~ warning TYP-252
  scanf("%ms", &p);
  scanf("%p", &v);
  scanf("%hd", &i); //~ warning TYP-251
  scanf("%zu", &z);
  scanf("%0d", &i); //~ warning TYP-253
  char buf[9]; time_t t = 0; strftime(buf, 9, "%Y %y %Ey %q", localtime(&t)); //~ warning TYP-257 TYP-257 TYP-255
  strftime(buf, 9, "%", localtime(&t)); //~ warning TYP-254
  sprintf(buf, "%d", l); snprintf(buf, 9, "%d", l); snprintf(buf, 9, "%s", i); //~ warning TYP-251 TYP-251 TYP-251
  nn(0, 0); nl(p, p); nl(p, p, (char *)0); nl(p, 0); nl(p, NULL); must(); (void)must(); olde(); //~ warning TYP-267 TYP-268 TYP-268 TYP-266 TYP-265
  printf(p); printf(p, i); fprintf(fp, cp); strlen(NULL); memcpy(NULL, p, 1); //~ warning TYP-263 TYP-264 TYP-263 TYP-267 TYP-267
  static const char fmt[] = "%d"; printf(fmt, l); const char *const f2 = "%s"; printf(f2, i); //~ warning TYP-251 TYP-264
  printf("%d %s\n" //~ warning TYP-251
    "%d\n", i, i, i);
  printf("%b %B", u, u); printf("%w32d", i); printf("%F %a", d, d); printf("%hf", d); printf("%ll", l); printf("%l", l); printf("%-", l); printf("%5", i); printf("%.", i); printf("%D", l); printf("%i", l); //~ warning TYP-256 TYP-254 TYP-254 TYP-254 TYP-254 TYP-254 TYP-255 TYP-262 TYP-251
  // One of two that's empty, or shows less than there is, is fine if the other isn't.
  printf(""); scanf("%d" + 2); strftime(buf, 9, "", localtime(&t)); printf("", i); //~ warning TYP-259 TYP-259 TYP-259 TYP-259
  printf(i ? "" : "x"); printf(i ? "" : p); strftime(buf, 9, i ? "" : "%Y", localtime(&t)); printf(i ? i > 3 ? "" : "a" : ""); //~ warning TYP-263
  printf(i ? "" : ""); strftime(buf, 9, i ? "" : "", localtime(&t)); //~ warning TYP-259 TYP-259
  printf(i ? "%d" : "x", i); printf(i ? "" : "%d", i); printf(i ? "y" : p, i); //~ warning TYP-264
  printf(i ? "y" : "x", i); //~ warning TYP-262
  printf(i ? "" : "x", i); //~ warning TYP-259 TYP-262
  return 0;
}
int last = ; //~ error SYN-032
