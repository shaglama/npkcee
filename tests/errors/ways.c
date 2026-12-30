/* npkcee: -std=gnu17 -Wall -Wextra -Wswitch-default */
// Which ways lead through a function, and how statements stand.
enum E { A, B, C }; enum F { X = 1, Y = 2 };
int g(int);
int s1(enum E e) { switch (e) { case A: return 1; case B: return 2; } return 0; } //~ warning TYP-239 TYP-240
int s2(enum E e) { switch (e) { case A: return 1; default: return 2; } return 0; }
int s3(enum E e) { switch (e) { case A: return 1; case 7: return 2; case B: case C: ; } return 0; } //~ warning TYP-239 TYP-241
int s4(int e) { switch (e) { case A: return 1; } return 0; } //~ warning TYP-239
int s5(enum E e) { switch ((int)e) { case A: return 1; } return 0; } //~ warning TYP-239 TYP-240 TYP-240
int s6(enum F e) { switch (e) { case X ... Y: return 1; } return 0; } //~ warning TYP-239
int s7(_Bool b, int n) { switch (b) { case 1: return 1; } switch (n > 1) { case 0: return 1; } switch (!n) { case 0: return 1; default: ; } return 0; } //~ warning TYP-239 TYP-239
int s8(char c) { switch (c) { case 1000: return 1; case 128: return 2; case -129: return 1; } return 0; } //~ warning TYP-239 TYP-374 TYP-374 TYP-374
int s9(int n) { switch (n) { int q; q = 1; g(q); case 1: return q; } switch (n) { return 1; } switch (n) { g(1); default: ; } switch (n) { } return 0; } //~ warning TYP-239 TYP-242 TYP-239 TYP-242 TYP-242 TYP-239 TYP-233
int s10(int n) { switch (n) { default: return 1; } }
int t1(int n) { switch (n) { case 1: g(1); case 2: g(2); break; case 3: g(3); /* fall through */ case 4: g(4); __attribute__((fallthrough)); case 5: g(5); //~ warning TYP-232
   // FALLTHRU
   case 6: if (n) return 1; else return 2; case 7: if (n) return 1; case 8: { g(1); } case 9: for (;;) ; case 10: g(1); { break; } case 11: g(1); //~ warning TYP-232 TYP-232 TYP-232
   default: ; } return 0; }
int t2(int n) { switch (n) { case 1: n++; lab: case 2: return 1; case 3: goto lab; case 4: ; case 5: n = 1; ; case 6: { n = 2; { n = 3; } } default: return 0; } } //~ warning TYP-232 TYP-232 TYP-232
int t3(int n) { switch (n) { case 1: while (n) { if (n == 2) break; } case 2: do { return 1; } while (0); case 3: switch (n) { case 1: return 1; default: return 2; } case 4: n = 1; case 5: break; } return 0; } //~ warning TYP-239 TYP-232
void e1(int x) { if (x) ; if (x) ; else ; if (x) g(1); else ; while (x) ; for (;x;) ; do ; while (x); if (x) { } else { } } //~ warning TYP-237 TYP-237 TYP-237 TYP-237
void e2(int x) { if (x) if (x > 1) g(1); else g(2); if (x) { if (x > 1) g(1); else g(2); } if (x) for (;;) if (x) g(1); else g(2); if (x) while (x) if (x) g(1); } //~ warning TYP-238 TYP-238
int r1(int x) { if (x) return 1; } //~ warning TYP-231
int r2(int x) { while (1) { if (x) break; } } //~ warning TYP-231
int r3(int x) { while (1) { if (x) return 1; } }
int r4(int x) { for (;;) ; } //~ warning TYP-230
int r5(int x) { if (x) return 1; else return 2; }
int r6(int x) { switch (x) { case 1: return 1; default: return 2; } }
int r7(int x) { switch (x) { case 1: return 1; } } //~ warning TYP-239 TYP-231
extern void die(void) __attribute__((noreturn)); int r8(int x) { if (x) return 1; die(); }
int r9(int x) { do { return 1; } while (0); } //~ warning TYP-230
int r10(int x) { goto a; a: ; } //~ warning TYP-230 TYP-231
int r11(void) { __builtin_unreachable(); } int r12(void) { __builtin_abort(); } int r13(void) { __builtin_trap(); } int r14(void) { asm("ret"); } //~ warning TYP-231
extern int di(void) __attribute__((noreturn)); __attribute__((noreturn)) int r15(void) { die(); } int r16(void) { } //~ warning TYP-231
int last = ; //~ error SYN-032
