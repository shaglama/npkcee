/* npkcee: -std=gnu17 -Wc++-compat */
// What C++ has no room for.
#include <stdlib.h>
enum e { A, B }; enum f { C, D }; extern enum e ee; extern enum f ff; void te(enum e); void ti(int *); extern int i;
int *a1(void *p) { return p; } //~ warning TYP-412
void a2(void) { int *p = malloc(4); ti(calloc(1, 2)); void *v = p; (void)v; } //~ warning TYP-412 TYP-412
void a3(void) { ee = 1; ee = ff; te(0); } //~ warning TYP-412 TYP-412 TYP-412
void a4(void) { ee++; ee |= 1; ee = i ? A : B; ee = B; te(A); ee = (enum e)1; } //~ warning TYP-412 TYP-412
int class; struct virtual { int private; }; //~ warning SYN-119 SYN-119 SYN-119
int a5(int new, int and) { return new + and; } //~ warning SYN-119 SYN-119 SYN-119 SYN-119
int a6 = sizeof(struct inner { int a; }); //~ warning TYP-413
struct out { struct nested { int a; } n; enum en { E1 } e; };
struct nested other; int a7 = E1; //~ warning TYP-413 TYP-413
typedef int tag; struct tag { int a; }; //~ warning TYP-413
typedef struct same { int a; } same;
const int konst; extern const int k1; const int k2 = 1; //~ warning TYP-414
void a8(void) { const int k; (void)&k; } //~ warning TYP-414
struct empty { }; //~ warning TYP-414
int twice; int twice; //~ warning TYP-414
char arr[3] = "abc"; //~ warning TYP-414
int a9(int c) { return c ? A : D; } //~ warning TYP-412
int b1(void) { return A == C; } //~ warning TYP-219
int wrong = nobody; //~ error TYP-101
