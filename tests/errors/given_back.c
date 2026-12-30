/* npkcee: -std=gnu17 -Wall -Wextra */
// Memory and files that are used after they were given back, or given back to somebody else. And enums for integers, and numbers out of range.
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
struct n { struct n *next; int v; }; void g(void *); int c(void);
void u1(struct n *p) { free(p); g(p->next); } //~ warning TYP-388
void u2(struct n *p) { while (p) { struct n *n = p->next; free(p); p = n; } }
void u3(struct n *p) { while (p) { free(p); p = p->next; } } //~ warning TYP-388
void u4(char *p) { free(p); g(p); } //~ warning TYP-388
void u5(char *p) { free(p); p = 0; g(p); }
void u6(char *p) { if (c()) free(p); if (!c()) g(p); }
void u7(char *p) { free(p); if (c()) g(p); } //~ warning TYP-388
void u8(char *p) { if (c()) { free(p); return; } g(p); }
void u9(char *p, char *q) { free(p); if (p == q) g(q); }
void u10(void) { FILE *f = fopen("a", "r"); fclose(f); fprintf(f, "x"); } //~ warning TYP-388
void u11(char *p) { free(p); free(p); } //~ warning TYP-388
void u12(char *p) { free(p); *p = 1; } //~ warning TYP-388
void u13(char **p) { free(*p); g(*p); }
void u14(void) { for (int i = 0; i < 3; i++) { char *p = malloc(3); g(p); free(p); } }
void u15(char *p) { do { free(p); } while (c()); }
void u16(char *p) { char *q = realloc(p, 4); if (!q) g(p); }
void d1(void) { FILE *f = fopen("a", "r"); free(f); } //~ warning TYP-387
void d2(void) { char *p = malloc(3); fclose((FILE *) p); } //~ warning TYP-387
void d3(void) { FILE *f = popen("a", "r"); fclose(f); } //~ warning TYP-387
void d4(void) { FILE *f = popen("a", "r"); pclose(f); }
void d5(void) { char *p = strdup("a"); free(p); }
void d6(void) { FILE *f = fopen("a", "r"); freopen("b", "r", f); }
void my_free(void *); __attribute__((malloc(my_free))) void *my_alloc(int);
void d7(void) { void *p = my_alloc(3); free(p); } //~ warning TYP-387
void d8(void) { void *p = my_alloc(3); my_free(p); }
void d9(void) { void *p = malloc(3); my_free(p); } //~ warning TYP-387
void d10(void *p) { my_free(p); free(p); } //~ warning TYP-388
enum e { A }; enum e ei1(void); unsigned ei1(void); //~ warning TYP-386
void ei2(enum e); void ei2(unsigned x) { } //~ warning TYP-386 TYP-230
extern enum e ei3; extern unsigned ei3; //~ warning TYP-386
void ei4(enum e *); void ei4(unsigned *); //~ warning TYP-386
double o1 = 1e999, o2 = 1e-999, o3 = 0.0e5, o4 = 1e308; float o5 = 1e39f, o6 = 1e-50f, o7 = 1e39; long double o8 = 1e999L, o9 = 0x0p0, o10 = 0x1p-1080; //~ warning TYP-385 TYP-385 TYP-385 TYP-385 TYP-385
struct [[nodiscard]] nd { int a; }; struct nd nd1(void); void nd2(void) { nd1(); struct nd x = nd1(); g(&x); } //~ warning TYP-266
int last = ; //~ error SYN-032
