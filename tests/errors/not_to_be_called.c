/* npkcee: -O2 */
// What isn't left when the optimizer is done has no message, and nor has what a pragma hides. Each call has its own.
__attribute__((warning("don't use it"))) void old(void);
__attribute__((error("never use it"))) void bad(int);
static inline void through(int n) { if (n > 3) old(); }     //~ warning TYP-192
void f(int n) {
    old();                                  //~ warning TYP-192
    through(2);
    through(5);
    if (__builtin_constant_p(n)) bad(1);
    bad(2);                                 //~ error TYP-192
}
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wattribute-warning"
void g(void) { old(); }
#pragma GCC diagnostic error "-Wattribute-warning"
void h(void) { old(); }                     //~ error TYP-192
#pragma GCC diagnostic pop
void i(void) { old(); old(); }              //~ warning TYP-192 warning TYP-192
