# 1 "/tmp/claude-1000/-home-randy-Workspace-REPOS-npkcee/fa72a58a-8703-474d-9bb0-80fe050ee040/scratchpad/gcc15/gcc/testsuite/c-c++-common/pr103798-7.c"



__attribute__ ((weak))
int f(char a)
{
   return __builtin_memchr ("aEgiHjZ", a, 7) == 0;
}

__attribute__ ((weak))
int g(char a)
{
  return (a != 'a' && a != 'E' && a != 'g' && a != 'i' && a != 'H'
   && a != 'j' && a != 'Z');
}

int
main ()
{
 for (int i = 0; i < 255; i++)
   if (f (i) != g (i))
     __builtin_abort ();

 return 0;
}
