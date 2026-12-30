# 1 "/tmp/claude-1000/-home-randy-Workspace-REPOS-npkcee/fa72a58a-8703-474d-9bb0-80fe050ee040/scratchpad/gcc15/gcc/testsuite/gcc.dg/torture/convert-dfp-2.c"
# 10 "/tmp/claude-1000/-home-randy-Workspace-REPOS-npkcee/fa72a58a-8703-474d-9bb0-80fe050ee040/scratchpad/gcc15/gcc/testsuite/gcc.dg/torture/convert-dfp-2.c"
_Decimal32 var32;
_Decimal64 var64;
_Decimal128 var128;
_Float16 var16;

void __attribute__ ((__noinline__)) foo32 (_Decimal32 param32)
{
  var16 = param32;
}

void __attribute__ ((__noinline__)) foo64 (_Decimal64 param64)
{
  var16 = param64;
  var32 = param64;
}

void __attribute__ ((__noinline__)) foo128 (_Decimal128 param128)
{
  var16 = param128;
  var32 = param128;
  var64 = param128;
}

int main ()
{
  foo32 (var32);
  foo64 (var64);
  foo128 (var128);
  return 0;
}
