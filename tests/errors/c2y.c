/* npkcee: -std=gnu2y */
// Tags that are written out again, declarations in the head of an if, and loops with names.
struct s { int a; };
struct s { int a; };
struct s { long a; }; //~ error TYP-071
struct s { int b; }; //~ error TYP-071
union s { int a; }; //~ error TYP-070
union u { int a; float b; };
union u { float b; int a; }; //~ error TYP-071
enum e { A, B };
enum e { B = 1, A = 0 };
enum e { A, B, C }; //~ error TYP-071
enum f { D };
enum f { D = 1 }; //~ error TYP-041 TYP-071
struct in { struct in { int x; } y; }; //~ error TYP-071
void f(void)
{
    struct s { int a; } p; extern void takes(struct s); takes(p);
    struct t { int a; } *q; struct t2 { int a; } *r = q; //~ warning TYP-004
    { struct t { long a; } *o = q; struct t { int a; } *z; (void)z; (void)o; } //~ warning TYP-004 error TYP-071
    enum e { A, B } *ep; enum e2 { X } *e2 = ep; unsigned *un = ep; int *in = ep; //~ warning TYP-004 TYP-004
}
void g(int n)
{
    if (int i = n, j = 2) ; //~ error SYN-001
    if (int i) ; //~ error SYN-099
    if (int i = n, j = 2; i > j) ;
    if (static int k = 5) ;
    if (struct s v = { 1 }) ; //~ error TYP-070 TYP-142
    switch (float x = 1) { case 1: ; } //~ error TYP-133
    while (int i = n) ; //~ error SYN-032
top:
    for (int i = 0; i < n; i++) {
        break top; continue top; break other; continue other; //~ error SYN-052 SYN-052
    sw: switch (n) { case 0: continue sw; case 1: break sw; case 2: continue top; } //~ error SYN-052
    }
    break top; //~ error SYN-052
here: n++;
    while (n) { break here; } //~ error SYN-052
}
int o1 = 0o8, o2 = 0o, o3 = 0O12; //~ error LEX-040 LEX-040
int last = ; //~ error SYN-032
