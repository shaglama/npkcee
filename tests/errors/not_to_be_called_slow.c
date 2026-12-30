/* npkcee: -O0 */
// The same without optimization, where every call that can be come to is left.
__attribute__((warning("don't use it"))) void old(void);
__attribute__((error("never use it"))) void bad(int);
static inline void through(int n) { if (n > 3) old(); }     //~ warning TYP-192
void f(void) { through(2); old(); if (0) old(); }           //~ warning TYP-192
void g(int n) { if (sizeof n > 8) bad(1); if (n) bad(2); }  //~ error TYP-192
