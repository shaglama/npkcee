/* npkcee: -std=gnu17 -Wall -Wextra */
// What a function did with a pointer before shows how much room there is where it points.
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
extern char *f; void use(void *);
void a1(void) { char *p = malloc(4); strcpy(p, "hello"); use(p); } //~ warning TYP-195
void a2(void) { char d[8]; char *p = d; memcpy(p, f, 9); use(p); } //~ warning TYP-195
void a3(void) { char d[8]; char *p = d + 4; memcpy(p, f, 5); use(d); } //~ warning TYP-195
void a4(int c) { char d[8], e[20]; char *p = c ? d : e; memcpy(p, f, 9); memcpy(p, f, 21); use(p); } //~ warning TYP-195
void a5(int c) { char d[8], e[20]; char *p = d; if (c) p = e; memcpy(p, f, 9); use(p); }
void a6(void) { int *p = malloc(16); p[4] = 1; p[3] = 1; use(p); } //~ warning TYP-320
void a7(void) { int a[4]; int *p = a; p[4] = 1; p[-1] = 2; use(a); } //~ warning TYP-320 TYP-320
void a8(void) { char *p = calloc(2, 4); sprintf(p, "%08d", 1); use(p); } //~ warning TYP-196
void a9(void) { char d[8]; char *p = d; p++; memcpy(p, f, 8); use(d); }
int *b1(void) { int x = 1; int *p = &x; return p; } //~ warning TYP-307
int *b2(int c) { static int s; int x = 1; int *p = &x; if (c) p = &s; return p; }
void b3(void) { int x; int *p = &x; free(p); } //~ warning TYP-304
void b4(void) { char *p = malloc(4); free(p + 1); } //~ warning TYP-304
void b5(void) { char *p = malloc(4); p++; free(p); }
void b6(void) { char *p = "abc"; free(p); } //~ warning TYP-304
void b7(char *q) { char *p = q ? q : malloc(4); strcpy(p, "hello"); }
void b8(void) { char *p; use(&p); strcpy(p, "hello"); }
void b9(int n) { char *p = malloc(n); strcpy(p, "hello"); use(p); }
void c1(void) { char *p = malloc(6); strcpy(p, "hello"); use(p); }
void c2(void) { char *p = malloc(5); if (!p) return; strcpy(p, "hello"); use(p); p = malloc(100); if (p) strcpy(p, "hello, everybody"); use(p); }
void c3(void) { struct { int n; char s[4]; } *p = malloc(sizeof *p); strcpy(p->s, "1234"); use(p); }
void c4(void) { char *p = alloca(4); memset(p, 0, 5); use(p); } //~ warning TYP-195
void c5(void) { char *p = strdup("abc"); strcpy(p, "hello"); use(p); }
void c6(void) { char b[4]; char *p = b; for (int i = 0; i < 4; i++) *p++ = 0; memset(b, 0, 4); use(b); }
void c7(void) { long *p = malloc(4); if (p) *p = 1; use(p); } //~ warning TYP-306 TYP-320
extern void *mine(int, size_t) __attribute__((alloc_size(2)));
void c8(void) { char *p = mine(1, 4); memset(p, 0, 5); use(p); } //~ warning TYP-195
int last = ; //~ error SYN-032
