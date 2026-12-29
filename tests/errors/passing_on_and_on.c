// It would need another copy each time.
static inline int more(int n, ...) { return more(n, 1, __builtin_va_arg_pack()); }
int f(void) { return more(1); }                         //~ error TYP-193
