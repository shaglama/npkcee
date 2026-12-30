// Two processes write their counts, and one becomes another program: see tests/coverage.py.
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
static int lib(int x) { if (x > 3) return 1; return 0; }
void __gcov_dump(void);
int main(int c, char **v) {
  pid_t p = fork();
  if (p == 0) { lib(5); if (c > 1) execlp("true", "true", (char *)0); _exit((__gcov_dump(), 0)); }
  waitpid(p, 0, 0);
  printf("%d\n", lib(1));
  return 0;
}
