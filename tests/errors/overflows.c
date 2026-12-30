// Calls that write past the end of what they get. They're warnings, and the last line is an error, since each of these files has to have one.
#define _GNU_SOURCE
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/random.h>
#include <sys/socket.h>
struct two { char a[8], b[8]; };
struct end { int n; char a[8]; };
struct old { int n; char a[1]; };
struct flex { int n; char a[]; };
struct in { struct two t; int last; };
struct around { int n; struct old o; };
union either { char few[4], many[16]; };
extern char d[8], one[1], rows[3][8], unknown[];
extern struct two s;
extern struct in deep;
extern struct around padded;
extern struct flex elsewhere;
struct flex here = { 1, "1234567" };
extern union either u;
extern int numbers[2];
static const char name[] = "12345678";
void use(void *);

void lengths(const char *f, char *to, int k)
{
    memcpy(d, f, 8), memmove(d, f, 8), memset(d, 0, 8), mempcpy(d, f, 8), bcopy(f, d, 8), bzero(d, 8), explicit_bzero(d, 8);
    memcpy(d, f, 9);                                                                    //~ warning TYP-195
    memmove(d, f, 9);                                                                   //~ warning TYP-195
    memset(d, 0, 9);                                                                    //~ warning TYP-195
    mempcpy(d, f, 9);                                                                   //~ warning TYP-195
    bcopy(f, d, 9);                                                                     //~ warning TYP-195
    bzero(d, 9);                                                                        //~ warning TYP-195
    explicit_bzero(d, 9);                                                               //~ warning TYP-195
    strncpy(d, f, 8), stpncpy(d, f, 8), strncat(d, f, 7), strlcpy(d, f, 8), strlcat(d, f, 8), memccpy(d, f, 0, 8);
    strncpy(d, f, 9);                                                                   //~ warning TYP-195
    stpncpy(d, f, 9);                                                                   //~ warning TYP-195
    strncat(d, f, 8);                                                                   //~ warning TYP-195
    strlcpy(d, f, 9);                                                                   //~ warning TYP-195
    strlcat(d, f, 9);                                                                   //~ warning TYP-195
    memccpy(d, f, 0, 9);                                                                //~ warning TYP-195
    memcpy(d, f, k), memset(d, 0, k), strncat(d, "1234567", 99), strncat(d, f, k);
    strncat(d, "12345678", 99);                                                         //~ warning TYP-195
    memcpy(d, f, 0), memcpy(d + 8, f, 0), memcpy(d, f, k ? 8 : 9);
    memcpy(d + 8, f, 1);                                                                //~ warning TYP-195
    memcpy(d + 9, f, 1);                                                                //~ warning TYP-195
    memset(to, 0, -1);                                                                  //~ warning TYP-195
    memset(d, 0, -1);                                                                   //~ warning TYP-195
    memset(d, 0, sizeof(struct two));                                                   //~ warning TYP-195
    __builtin_memcpy(d, f, 9), (memcpy)(d, f, 9);                                       //~ warning TYP-195 warning TYP-195
    __builtin___memcpy_chk(to, f, 9, 9), __builtin___memcpy_chk(d, f, 8, -1);
    __builtin___memcpy_chk(to, f, 9, 8);                                                //~ warning TYP-195
}

void reading(FILE *file, const char *f, va_list ap)
{
    read(0, d, 8), pread(0, d, 8, 0), recv(0, d, 8, 0), recvfrom(0, d, 8, 0, 0, 0), fgets(d, 8, file), fread(d, 2, 4, file), readlink(f, d, 8), readlinkat(0, f, d, 8);
    read(0, d, 9);                                                                      //~ warning TYP-195
    pread(0, d, 9, 0);                                                                  //~ warning TYP-195
    recv(0, d, 9, 0);                                                                   //~ warning TYP-195
    recvfrom(0, d, 9, 0, 0, 0);                                                         //~ warning TYP-195
    fgets(d, 9, file);                                                                  //~ warning TYP-195
    fread(d, 3, 3, file);                                                               //~ warning TYP-195
    readlink(f, d, 9);                                                                  //~ warning TYP-195
    readlinkat(0, f, d, 9);                                                             //~ warning TYP-195
    getcwd(d, 8), gethostname(d, 8), getdomainname(d, 8), getlogin_r(d, 8), ttyname_r(0, d, 8), ptsname_r(0, d, 8), getentropy(d, 8), getrandom(d, 8, 0), confstr(0, d, 8), inet_ntop(2, f, d, 8), strerror_r(1, d, 8);
    getcwd(d, 9);                                                                       //~ warning TYP-195
    gethostname(d, 9);                                                                  //~ warning TYP-195
    getdomainname(d, 9);                                                                //~ warning TYP-195
    getlogin_r(d, 9);                                                                   //~ warning TYP-195
    ttyname_r(0, d, 9);                                                                 //~ warning TYP-195
    ptsname_r(0, d, 9);                                                                 //~ warning TYP-195
    getentropy(d, 9);                                                                   //~ warning TYP-195
    getrandom(d, 9, 0);                                                                 //~ warning TYP-195
    confstr(0, d, 9);                                                                   //~ warning TYP-195
    inet_ntop(2, f, d, 9);                                                              //~ warning TYP-195
    strerror_r(1, d, 9);                                                                //~ warning TYP-195
    snprintf(d, 8, "%s", f), vsnprintf(d, 8, f, ap), snprintf(0, 0, "%s", f);
    snprintf(d, 9, "%s", f);                                                            //~ warning TYP-195
    vsnprintf(d, 9, f, ap);                                                             //~ warning TYP-195
}

void texts(const char *f, int k)
{
    strcpy(d, "1234567"), strcat(d, "1234567"), stpcpy(d, "1234567"), strcpy(d, f), strcpy(d, k ? "1" : "12345678"), strcpy(d, "1234\0" "56789"), strcpy(d, name + 1);
    strcpy(d, "12345678");                                                              //~ warning TYP-195
    strcat(d, "12345678");                                                              //~ warning TYP-195
    stpcpy(d, "12345678");                                                              //~ warning TYP-195
    strcpy(d, name);                                                                    //~ warning TYP-195
    strcpy(d + 8, "");                                                                  //~ warning TYP-195
}

void places(const char *f, struct two *p, struct end *e, struct old *o, struct flex *x, int k)
{
    char own[8], many[k], *got = malloc(8);
    int number;
    static struct flex lasts;
    use(own), use(many), use(got), use(&number), use(&lasts);
    memcpy(own, f, 9);                                                                  //~ warning TYP-195
    memcpy(&number, f, sizeof(long));                                                   //~ warning TYP-195
    memcpy((char[8]){ 0 }, f, 9);                                                       //~ warning TYP-195
    memcpy(many, f, 9), memcpy(unknown, f, 9), memcpy(numbers, f, 8);
    memcpy(numbers, f, 9);                                                              //~ warning TYP-195
    memcpy(numbers + 1, f, 5);                                                          //~ warning TYP-195
    memcpy(&d[3], f, 5), memcpy(d + 3, f, 5), memcpy(rows[1], f, 16);
    memcpy(&d[3], f, 6);                                                                //~ warning TYP-195
    memcpy(d + 3, f, 6);                                                                //~ warning TYP-195
    memcpy(rows[1], f, 17);                                                             //~ warning TYP-195
    // memcpy may go on to the next member, and strncpy may not.
    memcpy(s.a, f, 16), memcpy(p->a, f, 99), memcpy(&s, f, 16), strncpy(p->a, f, 8), strncpy(deep.t.b, f, 8);
    memcpy(s.a, f, 17);                                                                 //~ warning TYP-195
    memcpy(&s, f, 17);                                                                  //~ warning TYP-195
    strncpy(s.a, f, 9);                                                                 //~ warning TYP-195
    strncpy(p->a, f, 9);                                                                //~ warning TYP-195
    strncpy(p->a + 2, f, 7);                                                            //~ warning TYP-195
    strncpy(deep.t.b, f, 9);                                                            //~ warning TYP-195
    strncpy(rows[1], f, 9);                                                             //~ warning TYP-195
    strncpy(e->a, f, 9);                                                                //~ warning TYP-195
    // There's more behind a pointer than an array of 1 or of none at the end says, but not in a variable.
    strncpy(o->a, f, 99), strncpy(x->a, f, 99), strncpy(elsewhere.a, f, 99), strncpy(here.a, f, 8), strncpy(u.few, f, 16);
    strncpy(here.a, f, 9);                                                              //~ warning TYP-195
    strncpy(lasts.a, f, 1);                                                             //~ warning TYP-195
    strncpy(u.few, f, 17);                                                              //~ warning TYP-195
    strncpy(one, f, 2);                                                                 //~ warning TYP-195
    // Unless it's at the end of a struct in a struct: then it's the variable's end that counts.
    strncpy(padded.o.a, f, 4), read(0, padded.o.a, 4);
    strncpy(padded.o.a, f, 5);                                                          //~ warning TYP-195
    read(0, padded.o.a, 5);                                                             //~ warning TYP-195
    // A row ends where the next one starts, if the text says which it is. *rows can mean all of them.
    read(0, rows[1], 8), read(0, &rows[1][2], 6), read(0, rows, 24), read(0, *rows, 24), read(0, *(rows + 1), 16), strncpy(*rows, f, 24), strncpy(rows[k], f, 24);
    read(0, rows[1], 9);                                                                //~ warning TYP-195
    read(0, rows[0], 9);                                                                //~ warning TYP-195
    read(0, &rows[1][2], 7);                                                            //~ warning TYP-195
    read(0, *rows, 25);                                                                 //~ warning TYP-195
    strncpy(*(rows + 1), f, 17);                                                        //~ warning TYP-195
}

void formats(const char *f, int k, double x, va_list ap)
{
    sprintf(d, "1234567"), sprintf(d, "%s", f), sprintf(d, "%d", k), sprintf(d, "%7d", k), sprintf(d, "%s", "1234567"), sprintf(d, f), sprintf(d, "%d", 1234567), sprintf(d, "%.7s", name), sprintf(d, "%.1e", x), vsprintf(d, "%7d", ap); //~ warning TYP-263
    sprintf(d, "12345678");                                                             //~ warning TYP-196
    sprintf(d, "%8d", k);                                                               //~ warning TYP-196
    sprintf(d, "%08x", k);                                                              //~ warning TYP-196
    sprintf(d, "%-8s", f);                                                              //~ warning TYP-196
    sprintf(d, "%s", "12345678");                                                       //~ warning TYP-196
    sprintf(d, "%s", name);                                                             //~ warning TYP-196
    sprintf(d, "%d", -1234567);                                                         //~ warning TYP-196
    sprintf(d, "%*d", 8, k);                                                            //~ warning TYP-196
    sprintf(d, "%.*d", 8, k);                                                           //~ warning TYP-196
    sprintf(d, "1234567%d", k);                                                         //~ warning TYP-196
    sprintf(d, "123456%p", f);                                                          //~ warning TYP-196
    sprintf(d, "%f", x);                                                                //~ warning TYP-196
    sprintf(d, "%.2e", x);                                                              //~ warning TYP-196
    sprintf(s.a, "12345678");                                                           //~ warning TYP-196
    sprintf(one, "%d", k);                                                              //~ warning TYP-196
    sprintf(one + 1, "%s", f);                                                          //~ warning TYP-196
    vsprintf(d, "%8d", ap);                                                             //~ warning TYP-196
    __builtin___sprintf_chk(d, 1, 8, "%8d", k);                                         //~ warning TYP-196
    __builtin_sprintf(d, "%8d", k);                                                     //~ warning TYP-196
}

// Nothing is said of a call that no way leads to.
void nowhere(const char *f, int k)
{
    if (sizeof d > 8) memcpy(d, f, 9);
    if (sizeof d == 8) memcpy(d, f, 9);                                                 //~ warning TYP-195
    if (k) memcpy(d, f, 9);                                                             //~ warning TYP-195
    0 && memcpy(d, f, 9), 1 || memcpy(d, f, 9), sizeof d > 8 ? memcpy(d, f, 9) : 0, sizeof memcpy(d, f, 9), __builtin_choose_expr(0, memcpy(d, f, 9), 0);
    k && memcpy(d, f, 9);                                                               //~ warning TYP-195
    while (0) memcpy(d, f, 9);
    do memcpy(d, f, 9); while (0);                                                      //~ warning TYP-195
    switch (sizeof d) { case 4: memcpy(d, f, 9); break; case 8 ... 9: memcpy(d, f, 8); break; default: memcpy(d, f, 99); }
    switch (sizeof d) { default: memcpy(d, f, 9); break; case 4: memcpy(d, f, 99); }    //~ warning TYP-195
    switch (sizeof d) { case 8: k++; /* fall through */ case 4: memcpy(d, f, 9); }      //~ warning TYP-195
    switch (k) { case 4: memcpy(d, f, 9); }                                             //~ warning TYP-195
    if (k) exit(1), memcpy(d, f, 9);
    if (k) { __builtin_unreachable(); memcpy(d, f, 9); }
    goto out;
    memcpy(d, f, 9);
out:
    return;
    memcpy(d, f, 9);
}
static void nobody_calls_this(const char *f) { memcpy(d, f, 9); }                       //~ warning TYP-195
static inline void this_neither(const char *f) { memcpy(d, f, 9); }                     //~ warning TYP-195

int error = ;                                                                           //~ error SYN-*
