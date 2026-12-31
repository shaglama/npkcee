// The linker has one name for one thing: this is seen when all else is right.
int one(void) __asm__("two");
int one(void) { return 1; } //~ error TYP-442
int two(void) { return 2; }
