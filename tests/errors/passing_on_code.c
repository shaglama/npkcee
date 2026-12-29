// Without a call there's nothing that the code of such a function could pass on, so it has none.
#define ALWAYS static inline __attribute__((always_inline))
int printf(const char *, ...);

int for_all(const char *how, ...) { return printf(how, __builtin_va_arg_pack()); }      //~ error TYP-191
int none_for_all(int n) { return n + __builtin_va_arg_pack_len(); }                     //~ error TYP-191
ALWAYS int pointed_to(const char *how, ...) { return printf(how, __builtin_va_arg_pack()); }            //~ error TYP-191
int (*pointer)(const char *, ...) = pointed_to;
ALWAYS int later(const char *how, ...);
int calls_early(void) { return later("%d", 1); }
ALWAYS int later(const char *how, ...) { return printf(how, __builtin_va_arg_pack()); } //~ error TYP-191
ALWAYS int unused(const char *how, ...) { return printf(how, __builtin_va_arg_pack()); }
