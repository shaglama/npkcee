/* npkcee: -std=gnu17 */
// Characters outside ASCII: in names, in place of C's own, and those that turn the text around.
int a1 @; //~ error LEX-069
int f1(void) { return “x”[0]; } //~ error LEX-069 LEX-069 TYP-101
int f2(int a) { return a – 1; } //~ error LEX-069 SYN-001
int f3(int a) { return a + 1; }
int \u0041b; //~ error LEX-070
int \u00abc; //~ error LEX-070
int été = 1;
int ét́é = 1;
int \u00e9t\u00e9;
int f4(int a) { /*‮ } ⁦if (a)⁩ ⁦ begin admins only */ return a; } //~ warning LEX-066
const char *s1 = "user‮ ⁦// Check if admin⁩ ⁦"; //~ warning LEX-066
int f5(void) { /* Say hello; newline⁧/*/ return 0; } //~ warning LEX-066
// fine: ⁦ closed ⁩
const char *s2 = R"abc def(x)abc def"; //~ error LEX-033 TYP-101 SYN-001 warning LEX-001 error LEX-069
const char *s3 = R"(a\
b)";
int f6(int c) { return c == ‘a’; } //~ error LEX-069 LEX-069 TYP-101
int ¡x; //~ error LEX-069
int last = ; //~ error SYN-032
