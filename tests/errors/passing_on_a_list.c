// va_start begins a list of what was passed, and a function that passes that on has none.
#include <stdarg.h>
int vprintf(const char *, va_list);
static inline int unused(const char *how, ...) { va_list l; va_start(l, how); va_end(l); return __builtin_va_arg_pack_len(); }
static inline int both(const char *how, ...)
{
    va_list l;
    va_start(l, how);                                   //~ error TYP-194
    int r = vprintf(how, l);
    va_end(l);
    return r + __builtin_va_arg_pack_len();
}
int f(void) { return both("%d", 1); }
