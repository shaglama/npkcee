# 1 "/tmp/claude-1000/-home-randy-Workspace-REPOS-npkcee/fa72a58a-8703-474d-9bb0-80fe050ee040/scratchpad/gcc15/gcc/testsuite/c-c++-common/pr103798-8.c"



__attribute__ ((weak))
int f(int a)
{
   return __builtin_memchr ("aEgiHx19ABC", a, 8) != 0;
}

__attribute__ ((weak))
int g(char a)
{
  return (a == 'a' || a == 'E' || a == 'g' || a == 'i' || a == 'H'
   || a == 'x' || a == '1' || a == '9');
}

int
main ()
{
 for (int i = 0; i < 255; i++)
   if (f (i + 256) != g (i + 256))
     __builtin_abort ();

 return 0;
}
