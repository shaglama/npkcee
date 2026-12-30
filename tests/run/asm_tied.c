/* An asm whose result and input are in the same register, and have different sizes. */
#include <stdio.h>
int main(void) {
  char buf[16]; void *p = buf; int r;
  __asm__("mov %q0, %q0" : "=c"(r) : "0"(p)); printf("%d\n", r == (int)(long)p);
  __asm__("cmp %2, %q1\n\tsete %b0\n\tmovzbl %b0, %0" : "=c"(r) : "0"(p), "r"(p)); printf("%d\n", r);
  long l; int i = -5; __asm__("movslq %1, %0" : "=r"(l) : "0"(i)); printf("%ld\n", l);
  unsigned char b; unsigned long big = 0x123456789abcdefUL; __asm__("shr $8, %1\n\tmov %0, %0" : "=r"(b) : "0"(big)); printf("%x\n", b);
  short s; __asm__("" : [out] "=a"(s) : [in] "[out]"(0x12345678L)); printf("%x\n", s);
  int o[11]; __asm__("" : "=r"(o[0]), "=r"(o[1]), "=r"(o[2]), "=r"(o[3]), "=r"(o[4]), "=r"(o[5]), "=r"(o[6]), "=r"(o[7]), "=m"(o[8]), "=m"(o[9]), "=r"(o[10]) : "10"(77), "0"(5)); printf("%d %d\n", o[0], o[10]);
  void *q; __asm__("" : "=r"(q) : "0"((long)buf)); printf("%d\n", q == p);
  __asm__("" : "=r"(q) : "0"(7)); printf("%ld\n", (long)q);
}
