/* npkcee: -std=gnu17 */
// And where something has to be cleaned up after the call.
int g(int); void clean(int *);
int f(int x) { __attribute__((cleanup(clean))) int y = x; __attribute__((musttail)) return g(y); } //~ error TYP-332
