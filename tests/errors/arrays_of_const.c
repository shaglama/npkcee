/* npkcee: -std=gnu17 */
// An array's qualifiers are its elements', and a pointer to one loses them as others do. Before C23 there's no other word for it.
typedef int row[3];
int plain[2][3];
const int fixed[2][3];
void reads(const int (*p)[3]), writes(int (*p)[3]), any(void *p), any_fixed(const void *p), reads_rows(const row *p), jumpy(volatile row *p);
const int (*fine(void))[3] { return plain; }
int (*loses(void))[3] { return fixed; }     //~ warning TYP-003
long uses(int c) {
    const int (*p)[3] = plain;
    int (*q)[3] = fixed;                    //~ warning TYP-003
    int (*n)[3] = plain;
    reads(plain); reads(fixed); reads_rows(plain); jumpy(plain); any_fixed(fixed);
    writes(fixed);                          //~ warning TYP-003
    any(fixed);                             //~ warning TYP-003
    p = n;
    n = p;                                  //~ warning TYP-003
    long far = p - n;
    far += (p == n) + (p < n);
    const int (*r)[3] = c ? p : n;
    int (*s)[3] = c ? p : n;                //~ warning TYP-003
    void *v = p;                            //~ warning TYP-003
    v = c ? p : v;                          //~ warning TYP-003
    const void *w = p;
    int *i = c ? p : 0;                     //~ warning TYP-004
    return far + (r == p) + (s != q) + (v != w) + (i != 0);
}
#pragma GCC diagnostic ignored "-Wdiscarded-array-qualifiers"
int (*quiet(void))[3] { return fixed; }
#pragma GCC diagnostic error "-Wdiscarded-array-qualifiers"
int (*wrong(void))[3] { return fixed; }     //~ error TYP-003
int (*other(void))[4] { return plain; }     //~ warning TYP-004
