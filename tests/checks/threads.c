// What -fsanitize=thread finds: see tests/checks.py.
//
// options: -g -fsanitize=thread
// options: -g -O2 -fsanitize=thread
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
int racy; atomic_int fine; int guarded; pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER; struct { int a : 3; int b : 5; } bits; atomic_int ready; int given;
void *plain(void *p) { racy++; return 0; }
void *careful(void *p) { fine++; pthread_mutex_lock(&m); guarded++; pthread_mutex_unlock(&m); return 0; }
void *beside(void *p) { if (p) bits.a = 1; else bits.b = 2; return 0; }
void *handed(void *p) { if (p) { given = 3; atomic_store_explicit(&ready, 1, memory_order_release); } else { while (!atomic_load_explicit(&ready, memory_order_acquire)) { } given++; } return 0; }
void *loose(void *p) { if (p) { given = 3; atomic_store_explicit(&ready, 1, memory_order_relaxed); } else { while (!atomic_load_explicit(&ready, memory_order_relaxed)) { } given++; } return 0; }
#define T(n, ...)
int main(int argc, char **argv) {
  void *(*work[])(void *) = { 0, plain, careful, beside, handed, loose };
  T(1) T(2) T(3) T(4) T(5)
  pthread_t a, b; int i = atoi(argv[1]);
  pthread_create(&a, 0, work[i], &a); pthread_create(&b, 0, work[i], 0);
  pthread_join(a, 0); pthread_join(b, 0);
  puts("fine");
  return 0;
}
