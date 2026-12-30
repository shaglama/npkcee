/* npkcee: -std=c89 */
/* C89 had all of this, and where nobody asks there's nothing to say of it, but for library functions that aren't what C89 takes them for. */
static x;
char *p;
twice(a) { return a + a; }
int nothing(void) { return; }
int inline_is_a_name(int inline, int restrict, int asm, int typeof) { return inline + restrict + asm + typeof; }
#define u "a macro, and "
const char *text = u"a string";
int uses(void) {
    register i = 1;
    const c = 2;
    extern y;
    i = unheard_of(i) + abs(c) + putchar(65) + memcmp("a", "b", 1);
    i = i + strlen("abc");                  //~ warning TYP-100 error LEX-064
    p = malloc(3);                          //~ warning TYP-100
    exit(i + x + y);                        //~ warning TYP-100
}
int wrong(void) { return 1 +; }             //~ error SYN-032
