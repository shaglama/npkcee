# 1 "/tmp/claude-1000/-home-randy-Workspace-REPOS-npkcee/fa72a58a-8703-474d-9bb0-80fe050ee040/scratchpad/gcc15/gcc/testsuite/c-c++-common/pr103798-9.c"



int
f (char a)
{
  return __builtin_memchr ("a", a, 1) == 0;
}
