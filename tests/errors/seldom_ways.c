/* npkcee: -std=gnu17 -O2 -Wall -Wextra -Wnull-dereference -Wmissing-format-attribute -Wsuggest-attribute=noreturn -Wdeprecated-non-prototype -Winit-self */
// More that's seldom asked for: what comes of the ways through a function.
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
struct s { int a; struct s *n; int c[3]; };
extern int g; void h(void); struct s *find(int);
int null1(struct s *p) { if (!p) return p->a; return 0; } //~ warning TYP-406
int null2(struct s *p) { if (p) return 1; return p->n->a; } //~ warning TYP-406
int null3(int n) { struct s *p = NULL; if (n) p = find(n); return p->a; } //~ warning TYP-406
int null4(int c) { int *p = c ? &g : 0; return *p; } //~ warning TYP-406
int null5(struct s *p) { while (p) p = p->n; return p->a; } //~ warning TYP-406
int fine1(int n) { struct s *p = NULL; if (n) p = find(n); if (!p) return 0; return p->a; }
int fine2(int n) { char *s = 0; if (n > 3) s = "abc"; if (n > 3) return s[0]; return 0; }
int fine3(struct s *p) { if (!p) h(); return p->a; }
int fine4(struct s *p) { if (p == NULL || p->a) return 1; return p->n->a; }
jmp_buf j;
int lost(int n) { int k = n; if (setjmp(j)) return k; k++; h(); return k; } //~ warning TYP-407
int kept1(int n) { volatile int k = n; if (setjmp(j)) return k; k++; h(); return k; }
int kept2(int n) { int k = n; if (setjmp(j)) return k; h(); return k; }
int real(int a) { return a; }
void unlike(int) __attribute__((alias("real"))); //~ warning TYP-408
int alike(int) __attribute__((alias("real")));
int next(int *p);
int last(int *p) { int x = *p; __attribute__((musttail)) return next(&x); } //~ warning TYP-409
void says(const char *f, ...) { va_list a; va_start(a, f); vprintf(f, a); va_end(a); } //~ warning TYP-410
void ends(void) { exit(1); } //~ warning TYP-411
int old(); int calls(void) { return old(1); } //~ warning TYP-415
int from_itself(void) { int x = x + 1; return x; } //~ warning TYP-233
int itself(void) { int x = x; return x; } //~ warning TYP-233
int empty1(void) { struct s q; return q.a; } //~ warning TYP-233
int empty2(int i) { int a[3]; return a[i]; } //~ warning TYP-233
int empty3(int c) { struct s q; if (c) q.c[1] = 1; return q.c[1]; } //~ warning TYP-234
int full1(void) { struct s q; q.a = 1; return q.a; }
int full2(void) { int a[3], *p = a; p[0] = 1; return a[0]; }
