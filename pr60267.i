# 1 "/tmp/claude-1000/-home-randy-Workspace-REPOS-npkcee/fa72a58a-8703-474d-9bb0-80fe050ee040/scratchpad/gcc15/gcc/testsuite/gcc.dg/pr60267.c"




void
foo (int *a, int *b, int *c)
{
  int i;
#pragma GCC ivdep
  for (i = 0; i < 64; i++)
    a[i] = b[i] * c[i];
}
