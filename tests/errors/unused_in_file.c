/* npkcee: -std=gnu17 -Wall -Wextra -Wunused-macros -Werror */
// What's never used in a whole file is known at its end, if nothing in it is wrong.
#define UNUSED 1 //~ error PP-060
#define USED 2
#ifdef USED
#endif
static int never(void) { return 1; } //~ error TYP-230
static int only_itself(int n) { return n ? only_itself(n - 1) : 0; } //~ error TYP-230
static int used(void) { return USED; }
static int no_body(int); //~ error TYP-230
static inline int fine(void) { return 1; }
static __attribute__((unused)) int also_fine(void) { return 1; }
static int variable; //~ error TYP-230
static int written;
static const int number = 3; //~ error TYP-230
static int read_too;
extern int outside;
int f(void) { written = 1; return used() + read_too; }
