// What -fsanitize=thread finds between the threads of OpenMP: see tests/checks.py. libgomp isn't made for it, so with GCC and Clang it takes most of what's right for races, too.
//
// options: -g -fopenmp -fsanitize=thread only=npkcee
// options: -g -O2 -fopenmp -fsanitize=thread only=npkcee
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#define T(n, ...) if (which == n) { __VA_ARGS__ }
#define EACH(...) _Pragma("omp parallel num_threads(4)") { int me = omp_get_thread_num(); (void) me; __VA_ARGS__ }
static volatile long t, u[64];
// Two threads that touch something only a few times and at the same moment can be missed: one of them may write over what the library had noted of the other.
#define OFTEN for (int turn = 0; turn < 200000; turn++)
static int own;
#pragma omp threadprivate(own)
// Two threads are here, whichever they are. Nobody waits for anybody by that.
static void together(int *come) {
    #pragma omp atomic
    ++*come;
    for (int now = 0; now < 2; ) {
        #pragma omp atomic read
        now = *come;
    }
}
int main(int argc, char **argv) {
    int which = atoi(argv[1]), come = 0;
    long sum = 0;
    omp_lock_t l; omp_init_lock(&l);
    omp_nest_lock_t nl; omp_init_nest_lock(&nl);
    T(1, EACH(
        OFTEN t += me;                                                                  // found by 1
    ))
    T(2, EACH(
        #pragma omp critical
        t += me;
    ))
    T(3, EACH(
        #pragma omp atomic
        t += me;
    ))
    T(4, EACH( omp_set_lock(&l); t += me; omp_unset_lock(&l); ))
    T(5, EACH( while (!omp_test_lock(&l)) { } t += me; omp_unset_lock(&l); ))
    T(6, EACH( omp_set_nest_lock(&nl); omp_set_nest_lock(&nl); t += me; omp_unset_nest_lock(&nl); omp_unset_nest_lock(&nl); ))
    T(7, EACH(
        #pragma omp critical(one)
        OFTEN t++;                                                                      // found by 7
        #pragma omp critical(two)
        OFTEN t++;                                                                      // found by 7
    ))
    T(8, EACH(
        #pragma omp for schedule(static) nowait
        for (int i = 0; i < 64; i++) u[i] = i;                                          // found by 8
        sum = u[(me * 16 + 17) % 64];                                                   // found by 8
    ))
    T(9, EACH(
        #pragma omp for schedule(static)
        for (int i = 0; i < 64; i++) u[i] = i;
        own += u[(me * 16 + 17) % 64];
    ))
    T(10, EACH(
        #pragma omp for schedule(dynamic, 3) reduction(+: sum) lastprivate(which)
        for (int i = 0; i < 64; i++) { u[i] = i; sum += i; which = i; }
        own += sum + which;
    ))
    T(11, EACH(
        #pragma omp for ordered schedule(dynamic)
        for (int i = 0; i < 64; i++) {
            u[i]++;
            #pragma omp ordered
            t += i;
        }
    ))
    T(12, EACH(
        #pragma omp for ordered(1)
        for (int i = 1; i < 60; i++) {
            #pragma omp ordered depend(sink: i - 1)
            u[i] = u[i - 1] + 1;
            #pragma omp ordered depend(source)
        }
    ))
    T(13, EACH(
        #pragma omp master
        OFTEN t = 5;                                                                    // found by 13
        OFTEN own = t;                                                                  // found by 13
    ))
    T(14, EACH(
        #pragma omp master
        t = 5;
        #pragma omp barrier
        own = t;
    ))
    T(15, EACH(
        long x;
        #pragma omp single copyprivate(x)
        { t = 4; x = 3; }
        own = t + x;
    ))
    T(16, EACH(
        #pragma omp sections
        {
            #pragma omp section
            { together(&come); OFTEN t = 1; }                                           // found by 16
            #pragma omp section
            { together(&come); OFTEN t = 2; }                                           // found by 16
        }
    ))
    T(17, EACH(
        #pragma omp sections reduction(max: sum)
        {
            #pragma omp section
            u[1] = sum = 4;
            #pragma omp section
            u[2] = sum = 5;
        }
        own = u[1] + u[2] + sum;
    ))
    T(18, EACH(
        #pragma omp single
        {
            #pragma omp task shared(come)
            { together(&come); OFTEN t = 1; }                                           // found by 18
            #pragma omp task shared(come)
            { together(&come); OFTEN t = 2; }                                           // found by 18
        }
    ))
    T(19, EACH(
        #pragma omp single
        {
            #pragma omp task shared(come)
            { together(&come); OFTEN t = 1; }                                           // found by 19
            together(&come);
            OFTEN t += 5;                                                               // found by 19
        }
    ))
    T(20, EACH(
        #pragma omp single
        {
            #pragma omp task depend(out: t)
            t = 1;
            #pragma omp task depend(inout: t)
            t += 2;
            #pragma omp taskwait
            t += 5;
        }
    ))
    T(21, EACH(
        #pragma omp single
        #pragma omp taskloop reduction(+: sum) grainsize(1)
        for (int i = 0; i < 50; i++) { sum += i; u[i]++; }
        own = sum + u[4];
    ))
    T(22, EACH(
        #pragma omp single
        {
            #pragma omp taskgroup
            for (long i = 0; i < 40; i++) {
                #pragma omp task
                {
                    #pragma omp task
                    u[i] = i;
                }
            }
            for (int i = 0; i < 40; i++) t += u[i];
        }
    ))
    // What a thread writes before the others say that they have seen it, they can read.
    T(23, EACH(
        if (me == 0) {
            t = 5;
            #pragma omp atomic write release
            come = 1;
        }
        else {
            for (int now = 0; !now; ) {
                #pragma omp atomic read acquire
                now = come;
            }
            own = t;
        }
    ))
    // And without that order they can't.
    T(24, EACH(
        if (me == 0) {
            OFTEN t = 5;                                                                // found by 24
            #pragma omp atomic write
            come = 1;
        }
        else {
            for (int now = 0; !now; ) {
                #pragma omp atomic read
                now = come;
            }
            OFTEN own = t;                                                              // found by 24
        }
    ))
    // One program after the other: what's in the first is done when the second begins.
    T(25,
        #pragma omp parallel for
        for (int i = 0; i < 64; i++) u[i] = i;
        for (int i = 0; i < 64; i++) u[i]++;
        #pragma omp parallel for schedule(guided)
        for (int i = 0; i < 64; i++) u[63 - i]++;
        t = u[5];
    )
    T(26, EACH(
        long mine = me;
        #pragma omp parallel num_threads(2) reduction(+: mine)
        mine += omp_get_thread_num();
        own = mine;
    ))
    T(27, EACH(
        #pragma omp for schedule(dynamic)
        for (int i = 0; i < 64; i++) {
            u[i] = i;
            #pragma omp cancellation point for
            #pragma omp cancel for if(i == 20)
        }
        own = u[3];
    ))
    T(28, EACH(
        #pragma omp single
        {
            omp_event_handle_t e;
            #pragma omp task detach(e) depend(out: t)
            t = 1;
            #pragma omp task
            { u[1] = 4; omp_fulfill_event(e); }
            #pragma omp task depend(in: t)
            u[2] = t + u[1];
            #pragma omp taskwait
            own = u[2];
        }
    ))
    T(29, EACH(
        #pragma omp single
        {
            #pragma omp target nowait map(tofrom: u) depend(out: u)
            u[1] = 4;
            #pragma omp target nowait map(tofrom: u) depend(inout: u)
            u[1]++;
            #pragma omp taskwait
            t = u[1];
        }
    ))
    T(30,
        #pragma omp target teams distribute parallel for num_teams(2) reduction(+: sum) map(u)
        for (int i = 0; i < 64; i++) { u[i]++; sum += u[i]; }
        t = u[1] + sum;
    )
    T(31, EACH(
        #pragma omp scope reduction(+: sum)
        sum += me;
        #pragma omp masked filter(2)
        t = sum;
    ))
    T(32, EACH(
        static _Complex double wide;
        #pragma omp critical
        wide += me;
        _Atomic long double w2;
        static long double w3;
        #pragma omp atomic
        w3 += me;
    ))
    puts("fine");
    return 0;
}
