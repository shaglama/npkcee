// What sections given by name are asked to hold. This is seen when all else is right.
int zeros __attribute__((section(".bss.mine"))) = 0, none __attribute__((section(".bss.mine")));
int three __attribute__((section(".bss.mine"))) = 3; //~ error TYP-451
int *address __attribute__((section(".sbss"))) = &zeros; //~ error TYP-451
_Thread_local int own __attribute__((section(".tbss.mine"))) = 3; //~ error TYP-451
int another_name __attribute__((section(".bssx"))) = 3;

const int fixed __attribute__((section("one"))) = 1;
int written __attribute__((section("one"))) = 2; //~ error TYP-452
const int fixed_too __attribute__((section("one"))) = 3;
char first __attribute__((section("two")));
const volatile char second __attribute__((section("two"))) = 2; //~ error TYP-452
static int left_out __attribute__((section("three")));                     // nothing needs it, so it's nowhere
const int alone __attribute__((section("three"))) = 1;
extern int elsewhere __attribute__((section("four")));
const int here __attribute__((section("four"))) = 1;
