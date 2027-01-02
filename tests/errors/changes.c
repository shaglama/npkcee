/* npkcee: -std=gnu17 -Wall -Wextra -Wconversion -Wsign-conversion -Wdouble-promotion */
// Conversions that can change a number.
void takes(char); void takef(float); void takeu(unsigned); void takes2(short); enum E { A, B = 300 }; struct B { unsigned a : 3; int b : 5; } st;
void c1(int i, unsigned u, long l, unsigned long ul, char c, short s, unsigned char uc, float f, double d, long double ld, unsigned short us, enum E e, _Bool b) {
  c = i; c = l; s = i; i = l; i = u; u = i; l = ul; ul = l; i = ul; u = l; l = u; l = i; ul = i; ul = u; //~ warning TYP-311 TYP-311 TYP-311 TYP-311 TYP-310 TYP-310 TYP-310 TYP-310 TYP-311 TYP-311 TYP-310
  uc = c; c = uc; us = s; s = us; uc = i; us = i; //~ warning TYP-310 TYP-310 TYP-310 TYP-310 TYP-311 TYP-311
  f = d; f = ld; d = ld; f = i; f = l; d = i; d = l; f = s; f = us; f = u; d = u; d = ul; ld = l; i = f; i = d; l = d; c = f; u = d; //~ warning TYP-313 TYP-313 TYP-313 TYP-313 TYP-313 TYP-313 TYP-313 TYP-313 TYP-312 TYP-312 TYP-312 TYP-312 TYP-312
  c = c + 1; c += 1; s = s + s; uc = uc & 0xf; uc = i & 0xff; uc = i & 0xfff; c = i & 0x7f; uc = i >> 24; uc = u >> 24; uc = uc << 1; uc |= 0x80; uc = uc | 0x80; uc = uc ^ uc; s = c * c; uc = ~uc; uc = -uc; //~ warning TYP-311 TYP-311 TYP-311 TYP-311
  c = 'a'; c = 200; c = -1; uc = -1; uc = 200; u = -1; ul = -1; i = 4000000000u; i = 3.5; i = 3.0; f = 3.1; f = 1.5; f = 16777217; d = 9007199254740993; u = 3000000000.0; f = 1e40; f = 0.1;  //~ warning TYP-311 TYP-310 TYP-310 TYP-310 TYP-310 TYP-312 TYP-313 TYP-313 TYP-313 TYP-313 TYP-313
  takes(i); takef(d); takeu(i); takes2(i); st.a = i; st.a = 9; st.b = i; st.a = u & 7; e = i; i = e; c = e; b = i; i = b; c = b; //~ warning TYP-311 TYP-313 TYP-310 TYP-311 TYP-311 TYP-225 TYP-311
  c = b ? i : c; c = b ? 1 : 2; c = b ? 300 : 2; c = b ? i : 1; c = (char)i; i = b ? u : i; c = i = 3; c = (i, 300); c = i == 3; c = !i; c = i && u; //~ warning TYP-311 TYP-311 TYP-311 TYP-226 TYP-310 TYP-310 TYP-223 TYP-225 TYP-311
  i += l; i += d; c += i; i -= u; u += i; f += d; f *= 2.0; i *= 1.5; uc += 1; uc++; i <<= l; c <<= 1; c = c << 1; us = us >> 1; us = us + 1; s = us / 2; s = us % 100; c = i % 10; c = i / 1000; uc = u % 256; uc = u % 255;  //~ warning TYP-311 TYP-312 TYP-311 TYP-310 TYP-310 TYP-310 TYP-313 TYP-314 TYP-313 TYP-314 TYP-312 TYP-310 TYP-310 TYP-311 TYP-311 TYP-311
  i = i + u; u = i + u; u = u - i; i = i * l; if (u + i) ; ul = u * i; l = i + u; ul = sizeof(int) * i; i = sizeof(int); i = sizeof(int) * 3; u = sizeof(st); d = f * 2; f = f * 2.0; f = f * 2.5f; d = f; d = f + 1; d = f * f; //~ warning TYP-310 TYP-310 TYP-310 TYP-310 TYP-311 TYP-310 TYP-237 TYP-310 TYP-310 TYP-310 TYP-314 TYP-313
}
int c2(long l) { return l; } char c3(int i) { return i; } unsigned c4(int i) { return i; } float c5(double d) { return d; } double c6(float f) { return f; } unsigned char c7(void) { return -1; } int c8(void) { return 3.7; } int c9(unsigned a, int b) { return a + b; } //~ warning TYP-311 TYP-311 TYP-310 TYP-313 TYP-310 TYP-312 TYP-310 TYP-310
char g1 = 1000, g2 = 3 + 4; unsigned g3 = -5; int g4 = 5000000000; short g5[] = { 1, 70000 }; float g6 = 1.1; int g7 = 'a' + 1; //~ warning TYP-225 TYP-310 TYP-225 TYP-225 TYP-313
int last = ; //~ error SYN-032
