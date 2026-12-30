/* npkcee: -std=gnu17 -Wall */
// Texts that are cut short, with or without a 0 at their end.
#include <stdio.h>
#include <string.h>
void g(void *); int c(void); char d8[8], d4[4]; struct s { char n[4]; int k; } gs; char ns[4] __attribute__((nonstring));
void t1(void) { snprintf(d4, 4, "hello"); } //~ warning TYP-389
void t2(void) { snprintf(d4, sizeof d4, "%d", 12345); } //~ warning TYP-389
void t3(int x) { snprintf(d4, sizeof d4, "%d", x); }
int t4(void) { return snprintf(d4, 4, "hello"); } //~ warning TYP-389
void t5(void) { snprintf(d4, 0, "hello"); }
void t6(void) { snprintf(d8, 8, "hello"); }
void t7(int x) { snprintf(d4, 4, "abc%d", x); } //~ warning TYP-389
void s1(const char *s) { strncpy(d8, s, sizeof d8); } //~ warning TYP-390
void s2(const char *s) { strncpy(d8, s, sizeof d8); d8[sizeof d8 - 1] = 0; }
void s3(const char *s) { strncpy(d8, s, sizeof d8 - 1); }
void s4(void) { strncpy(d8, "hello", 5); } //~ warning TYP-390
void s5(void) { strncpy(d8, "hello", 3); } //~ warning TYP-390
void s6(void) { strncpy(d8, "hello", 6); }
void s7(const char *s) { strncpy(ns, s, sizeof ns); }
void s8(const char *s) { strncpy(gs.n, s, sizeof gs.n); } //~ warning TYP-390
void s9(struct s *p, const char *s) { strncpy(p->n, s, sizeof p->n); } //~ warning TYP-390
void s10(struct s *p, const char *s) { strncpy(p->n, s, sizeof p->n); p->n[3] = '\0'; }
void s11(char *p, const char *s) { strncpy(p, s, 4); }
void s12(void) { memcpy(d8, "hello", 5); }
void s13(const char *s) { char b[4]; strncpy(b, s, 4); g(b); } //~ warning TYP-390
void s14(const char *s) { char b[4]; strncpy(b, s, 4); b[3] = '\0'; g(b); }
int p1(void) { int *p; { int x = 1; p = &x; } return *p; }
void p2(void) { int *p; { int x = 1; p = &x; g(p); } g(p); }
void p3(void) { int *p; { int x = 1; p = &x; g(p); } }
void p4(void) { int *p = 0; for (int i = 0; i < 3; i++) { int x = i; p = &x; g(p); } g(p); }
void p5(void) { int *p; { static int x; p = &x; } g(p); }
void p6(void) { int *p, y; { int x = 1; p = &x; g(p); } p = &y; g(p); }
void p7(void) { char *p; if (c()) { char b[4] = "abc"; p = b; } else p = "x"; g(p); }
int last = ; //~ error SYN-032
