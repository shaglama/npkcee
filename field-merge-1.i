# 1 "/tmp/claude-1000/-home-randy-Workspace-REPOS-npkcee/fa72a58a-8703-474d-9bb0-80fe050ee040/scratchpad/gcc15/gcc/testsuite/gcc.dg/field-merge-1.c"







struct TL {
  unsigned char p;
  unsigned int a;
  unsigned char q;
  unsigned int b;
  unsigned char r;
  unsigned int c;
  unsigned char s;
} __attribute__ ((packed, aligned (4), scalar_storage_order ("little-endian")));

struct TB {
  unsigned char p;
  unsigned int a;
  unsigned char q;
  unsigned int b;
  unsigned char r;
  unsigned int c;
  unsigned char s;
} __attribute__ ((packed, aligned (4), scalar_storage_order ("big-endian")));




struct TL vL = { (unsigned char)0xaa, (unsigned int)0x12345678, (unsigned char)0xaa, (unsigned int)0x12345678, (unsigned char)0xaa, (unsigned int)0x12345678, (unsigned char)0xaa };
struct TB vB = { (unsigned char)0xaa, (unsigned int)0x12345678, (unsigned char)0xaa, (unsigned int)0x12345678, (unsigned char)0xaa, (unsigned int)0x12345678, (unsigned char)0xaa };

void f (void) {


  if (0
      || vL.p != (unsigned char)0xaa
      || vB.p != (unsigned char)0xaa
      || vL.s != (unsigned char)0xaa
      || vB.q != (unsigned char)0xaa
      || vL.a != (unsigned int)0x12345678
      || vB.b != (unsigned int)0x12345678
      || vL.c != (unsigned int)0x12345678
      || vB.c != (unsigned int)0x12345678
      || vL.b != (unsigned int)0x12345678
      || vL.q != (unsigned char)0xaa
      || vB.a != (unsigned int)0x12345678
      || vB.r != (unsigned char)0xaa
      || vB.s != (unsigned char)0xaa
      || vL.r != (unsigned char)0xaa
      )
    __builtin_abort ();
}

int main () {
  f ();
  return 0;
}
