/* npkcee: -w -std=gnu17 */
/* What C had room for once, and GCC 14 and Clang 16 refuse: -w doesn't hide it. */
void number(int);
void place(int *);
void calls(int (*)(int));
int other(long);
x;                                          //~ error SYN-015
f() { return 1; }                           //~ error SYN-015
int no_type(a) { return a; }                //~ error SYN-015
int with_type(a) int a; { return a; }
int bare(a, b);                             //~ error SYN-095
int within(int g(a), int b);                //~ error SYN-095
int *five = 5;                              //~ error TYP-005
int *zero = 0;
struct s { const y; int z; };               //~ error SYN-015
const;
int nothing(void) { return; }               //~ error TYP-135
void something(void) { return 1; }          //~ error TYP-134
int *back(int n) { return n; }              //~ error TYP-005
void uses(int n, int *p, long *q) {
    number("a");                            //~ error TYP-006
    place(n);                               //~ error TYP-005
    n = p;                                  //~ error TYP-006
    calls(other);                           //~ error TYP-004
    unheard_of(n);                          //~ error TYP-100
    place(q);
    n = p == n;
    n ? p : n;
}
