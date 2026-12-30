/* npkcee: -std=gnu17 */
// The attribute musttail, where it can't be.
int g(int); long h(int); int v(int, ...); int w(int, int); void clean(int *);
int a(int x) { __attribute__((musttail)) return g(x); }
int b(int x) { __attribute__((musttail)) return g(x) + 1; } //~ error TYP-332
int c(int x) { __attribute__((musttail)) return h(x); } //~ error TYP-332
int d(int x) { __attribute__((musttail)) return v(x); } //~ error TYP-332
int e(int x) { __attribute__((musttail)) return w(x, 1); } //~ error TYP-332
int last = ; //~ error SYN-032
