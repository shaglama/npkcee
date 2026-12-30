// Threads that count at the same time, with -fprofile-update=atomic: see tests/coverage.py.
#include <pthread.h>
#include <stdio.h>
static void *work(void *p) {
  long n = 0;
  for (int i = 0; i < 100000; i++)
    n += i & 1;
  return (void *)n;
}
int main(void) {
  pthread_t t[4];
  long all = 0;
  for (int i = 0; i < 4; i++)
    pthread_create(&t[i], 0, work, 0);
  for (int i = 0; i < 4; i++) {
    void *r;
    pthread_join(t[i], &r);
    all += (long)r;
  }
  printf("%ld\n", all);
  return 0;
}
