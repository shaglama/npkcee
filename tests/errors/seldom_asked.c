/* npkcee: -std=gnu17 -O2 -Wall -Wextra -Wno-unused -Waggregate-return -Wzero-as-null-pointer-constant -Wuseless-cast -Wlarger-than=100k -Wmissing-variable-declarations -Wpadded -Wflex-array-member-not-at-end -Wjump-misses-init -Wmissing-parameter-name -Woverlength-strings -Wtrailing-whitespace -Wleading-whitespace=tabs */
// Warnings that are only there for those who ask for them. tests/seldom.py has random lines for most of them, beside GCC's.
#include <stddef.h>
extern int known;
int known;
int unknown; //~ warning TYP-275
static int own;
extern int *p;
struct two { int a, b; };
struct two whole(void);
struct two given(struct two x) { return x; } //~ warning TYP-401
int part(void) { return whole().a; } //~ warning TYP-401
int *zero = 0; //~ warning TYP-398 TYP-275
int is_zero(void) { return p == 0; } //~ warning TYP-398
int is_null(void) { return p == NULL || p == (void *)0; }
int same(int x) { return (int)x; } //~ warning TYP-399
long other(int x) { return (long)x; }
static char large[200000]; //~ warning TYP-402
struct holes { char a; int b; }; //~ warning TYP-403
struct tail { int a; char b; }; //~ warning TYP-403
struct open { int n; int more[]; };
struct closed { struct open o; int after; }; //~ warning TYP-404
struct at_end { int before; struct open o; };
int past(int n) { if (n) goto x; int k = 1; own += k; x: return own; } //~ warning SYN-118
int by_case(int n) { switch (n) { int k = 1; case 1: return k; default: return 0; } } //~ warning SYN-118 SYN-118 TYP-242
float taken_for(int i) { return *(float *)&i; } //~ warning TYP-405
int bytes(int i) { return *(char *)&i; }
int nameless(int, int b) { return b; } //~ warning SYN-102
int wrong(void) { return nobody; } //~ error TYP-101
int blank; //~ warning TYP-275
int blanks; //~ warning TYP-275 LEX-075 
  int indented; //~ warning LEX-075 TYP-275
