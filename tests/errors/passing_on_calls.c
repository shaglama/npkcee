/* npkcee: -O1 */
// What's wrong with a call shows only once it's known what's passed. That's when a function with GNU's error("...") would be called.
#define ALWAYS static inline __attribute__((always_inline))
#define ALONE extern inline __attribute__((always_inline, gnu_inline))
#define CREATE 64
int printf(const char *, ...);
extern void too_few(void) __attribute__((error("a new file needs a mode")));
extern void too_many(void) __attribute__((error("that's more than there is to say")));
extern void unlikely(void) __attribute__((warning("this may not be what you want")));
extern int real_open(const char *, int, ...);
extern int checked_open(const char *, int);

ALONE int my_open(const char *name, int how, ...)
{
    if (__builtin_va_arg_pack_len() > 1) too_many();
    if (__builtin_constant_p(how)) {
        if ((how & CREATE) && __builtin_va_arg_pack_len() < 1) { too_few(); return checked_open(name, how); }
        return real_open(name, how, __builtin_va_arg_pack());
    }
    if (__builtin_va_arg_pack_len() < 1) return checked_open(name, how);
    return real_open(name, how, __builtin_va_arg_pack());
}

int right(const char *name, int how) { return my_open(name, 0) + my_open(name, how) + my_open(name, CREATE, 0600) + my_open(name, how, 0600); }
int no_mode(const char *name) { return my_open(name, CREATE); }                         //~ error TYP-192
int no_mode_either(const char *name) { return my_open(name, CREATE | 1); }              //~ error TYP-192
int the_same(const char *name) { return my_open("again", CREATE); }                     //~ error TYP-192
int twice(const char *name) { return my_open(name, CREATE) + my_open(name, CREATE); }   //~ error TYP-192 error TYP-192
int more(const char *name, int how) { return my_open(name, how, 1, 2); }                //~ error TYP-192
int perhaps(const char *name, int how) { return how ? my_open(name, how) : my_open(name, CREATE); }     //~ error TYP-192
int never(const char *name) { if (sizeof(int) == 2) return my_open(name, CREATE); return 0; }
static int nobody_calls(const char *name) { return my_open(name, CREATE); }
static int somebody_calls(const char *name) { return my_open(name, CREATE); }           //~ error TYP-192
int calls(void) { return somebody_calls("a"); }

// One that another one calls: the mistake is where the program calls the first.
ALWAYS int new_file(const char *name, ...) { return my_open(name, CREATE, __builtin_va_arg_pack()); }
int through(const char *name) { return new_file(name, 0600) + new_file(name); }         //~ error TYP-192
int through_too(const char *name) { return new_file(name); }                            //~ error TYP-192

// Only what's left when the optimizer is done counts, as with GCC.
static const int off = 0;
int in_no_program(const char *name) { return off ? my_open(name, CREATE) : 0; }
int nor_this(const char *name, unsigned n) { if (n < 0) my_open(name, CREATE); for (int i = 0; i < off; i++) my_open(name, CREATE); return 0; }
static inline int by(const char *name, int make) { return make ? my_open(name, CREATE) : 0; }
int nor_by_another(const char *name) { return by(name, 0); }

// The same goes for a plain call.
extern int no_longer(void) __attribute__((error("this is gone")));
int plain(void) { return no_longer(); }                                                 //~ error TYP-192
int not_so(void) { return off && no_longer(); }
