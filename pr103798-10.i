# 1 "/tmp/claude-1000/-home-randy-Workspace-REPOS-npkcee/fa72a58a-8703-474d-9bb0-80fe050ee040/scratchpad/gcc15/gcc/testsuite/c-c++-common/pr103798-10.c"



int
f (char a)
{
  return __builtin_memchr ("ac", a, 1) == 0;
}
