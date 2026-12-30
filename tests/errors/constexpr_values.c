/* npkcee: -std=gnu23 */
// What C23 asks of a constexpr, and of a type that comes from the value.
auto a1 = (struct s1 { int a; }){1}; //~ error CEV-006
__auto_type a2 = (struct s2 { int a; }){1};
void f(void) {
  auto b1 = ({ struct s3 { int a; } x = {1}; x.a; }); //~ error CEV-006
  auto b2 = ({ struct s4 *x = 0; x != 0; }); //~ error CEV-006
  constexpr int b3 = sizeof ({ struct s5 { int a; } x = {1}; x.a; }); //~ error CEV-006
  auto b4 = sizeof(struct s6); //~ error TYP-112 CEV-006
  auto b5 = sizeof(struct s7 *); //~ error CEV-006
  static auto b6 = sizeof(struct s8 *); //~ error CEV-006
  constexpr struct s9 { int a; } b7 = {1}; //~ error CEV-006
  constexpr struct s10 *b8 = 0; //~ error CEV-006
  int constexpr b9 = 3;
  constexpr float b10 = 0.1; //~ error CEV-007
  constexpr float b11 = 0.1f;
  constexpr float b12 = 0.5;
  constexpr double b13 = 0.1L; //~ error CEV-007
  constexpr int b14 = 5.0; //~ error CEV-007
  constexpr int b15 = (int)5.0;
  constexpr _Bool b16 = 2; //~ error CEV-007
  constexpr _Bool b17 = 1;
  constexpr _Bool b18 = 0.5; //~ error CEV-007
  constexpr char b19 = 200; //~ error CEV-007
  constexpr unsigned b20 = -1; //~ error CEV-007
  constexpr unsigned b21 = ~0u;
  constexpr int b22 = 0x80000000; //~ error CEV-007
  constexpr double b23 = 1;
  constexpr float b24 = 16777217; //~ error CEV-007
  constexpr float b25 = 16777216;
  constexpr double _Complex b26 = 1.0;
  constexpr char b27[] = "abc";
  constexpr unsigned char b28[] = "abc";
  constexpr int b29[2] = { 1, 1.0 }; //~ error CEV-007
  constexpr struct { char c; float f; } b30 = { 300, 0.1 }; //~ error CEV-006 CEV-007 CEV-007
  constexpr char *b31 = 0;
  constexpr char *b32 = "abc"; //~ error CEV-007
  constexpr char *b33 = (char *)1; //~ error CEV-007
  static int st;
  constexpr int *b34 = &st; //~ error CEV-007
  enum e { E = 5 };
  constexpr enum e b35 = 7;
  constexpr unsigned char b36 = 'a';
  constexpr unsigned char b37 = E;
  constexpr float b38 = __builtin_inff();
  constexpr float b39 = __builtin_inf();
  constexpr double b40 = __builtin_nan("");
  constexpr float b41 = __builtin_nan("");
  constexpr void (*b42)(void) = 0;
  constexpr void (*b43)(void) = f; //~ error CEV-007
  constexpr long b44 = 5;
  constexpr int b45 = 5L;
  constexpr int b46 = b45 + 1;
  constexpr unsigned b47 = b45;
  constexpr float b48 = b45;
  constexpr int b49 = 'a' + sizeof(int);
}
int last = ; //~ error SYN-032
