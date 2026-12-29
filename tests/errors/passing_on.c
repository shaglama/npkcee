// GNU's __builtin_va_arg_pack() is the last argument of a call, where the function takes "...", and nothing else.
#define ALWAYS static inline __attribute__((always_inline))
int printf(const char *, ...);
int two(int, int);
int whatever();
int (*pointer)(const char *, ...);
struct s { int n; };

int outside = __builtin_va_arg_pack_len();                                              //~ error TYP-189
int also[__builtin_va_arg_pack()];                                                      //~ error TYP-189

ALWAYS int right(const char *how, ...) { return printf(how, __builtin_va_arg_pack()) + pointer(how, 1, __builtin_va_arg_pack()) + whatever(__builtin_va_arg_pack()); }
ALWAYS int value(const char *how, ...) { return __builtin_va_arg_pack(); }              //~ error TYP-190
ALWAYS int kept(const char *how, ...) { int n = __builtin_va_arg_pack(); return n; }    //~ error TYP-190
ALWAYS int sum(const char *how, ...) { return printf(how, 1 + __builtin_va_arg_pack()); }           //~ error TYP-190
ALWAYS int cast(const char *how, ...) { return printf(how, (long)__builtin_va_arg_pack()); }        //~ error TYP-190
ALWAYS int not_last(const char *how, ...) { return printf(how, __builtin_va_arg_pack(), 1); }       //~ error TYP-190
ALWAYS int again(const char *how, ...) { return printf(how, __builtin_va_arg_pack(), __builtin_va_arg_pack()); }        //~ error TYP-190
ALWAYS int named(int n, ...) { return two(n, __builtin_va_arg_pack()); }                //~ error TYP-190
ALWAYS int first(const char *how, ...) { return printf(__builtin_va_arg_pack()); }      //~ error TYP-190
ALWAYS int too_many(int n, ...) { return two(n, n, __builtin_va_arg_pack()); }          //~ error TYP-108
ALWAYS int with(const char *how, ...) { return printf(how, __builtin_va_arg_pack(1)); } //~ error TYP-160
ALWAYS int with_too(const char *how, ...) { return __builtin_va_arg_pack_len(how); }    //~ error TYP-160
ALWAYS int early(int n, ...) { switch (n) { case __builtin_va_arg_pack_len(): return 1; } return 0; }        //~ error CEV-001
ALWAYS int sure(int n, ...) { _Static_assert(__builtin_va_arg_pack_len() < 9, ""); return n; }               //~ error CEV-001
int calls(void) { return right(); }                                                     //~ error TYP-108
