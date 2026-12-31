/* npkcee: -fopenacc -lgomp */
// OpenACC where there's no other device: which variables a region has for itself, and what's left after it.
#include <acc_prof.h>
#include <openacc.h>
#include <stdio.h>
#include <stdlib.h>

int g = 1, a[8] = { 3, 1, 4, 1, 5, 9, 2, 6 }, b[8]; struct { int n, m[4]; } r;
#pragma acc declare create(r)

#pragma acc routine vector
static int sum(const int *p, int n)
{
    int all = 0;
#pragma acc loop vector reduction(+: all)
    for (int i = 0; i < n; i++) all += p[i];
    return all;
}

#pragma acc routine nohost
int only_there(void) { __asm__("this is for another processor"); return 1; }

static int began, ended;
static void begin(acc_prof_info *info, acc_event_info *event, acc_api_info *api) { began += event->event_type == acc_ev_compute_construct_start && info->version == _ACC_PROF_INFO_VERSION; }
static void end(acc_prof_info *info, acc_event_info *event, acc_api_info *api) { ended += event->event_type == acc_ev_compute_construct_end; }

int main(void)
{
    int n = 10, i = 77, j = 78, left = 1;
    acc_prof_register(acc_ev_compute_construct_start, begin, acc_reg);
    acc_prof_register(acc_ev_compute_construct_end, end, acc_reg);
#pragma acc parallel
    { n = 20; g = 20; b[0] = n; r.n = g; }
    printf("%d %d %d %d\n", n, g, b[0], r.n);           // a number is a copy, and the others aren't
#pragma acc parallel copy(n) present(g)
    { n = 20; g = 20; }
    printf("%d %d\n", n, g);
#pragma acc kernels
    { n = 30; g = 30; }
    printf("%d %d\n", n, g);
#pragma acc data copyin(n)
    {
#pragma acc serial firstprivate(g) private(left)
        { left = 5; n += left; g += left; }
    }
    printf("%d %d %d\n", n, g, left);
#pragma acc parallel loop gang collapse(2) private(left)
    for (i = 0; i < 2; i++) for (j = 0; j < 4; j++) { left = i * 4 + j; b[left] = left * left; }
    printf("%d %d %d %d %d\n", i, j, left, b[3], b[7]);         // a loop's variables are what they were
    int all = 0, most = 0;
#pragma acc parallel
    {
#pragma acc loop reduction(+: all) reduction(max: most)
        for (int k = 0; k < 8; k++) { all += a[k]; if (a[k] > most) most = a[k]; }
    }
#pragma acc parallel reduction(+: all)
    all += 1000;
    printf("%d %d\n", all, most);
#pragma acc parallel loop tile(2, 3) copy(b[0:8])
    for (int k = 0; k < 4; k++) for (int l = 0; l < 2; l++) b[k * 2 + l] -= k;
    int seen = 0;
#pragma acc parallel copy(seen) async(n) num_gangs(n - 25)
    {
#pragma acc loop gang
        for (int k = 0; k < 2; k++) {
            int here = sum(a + k, 4);
#pragma acc atomic
            seen += here;
        }
    }
#pragma acc wait(n)
#pragma acc enter data copyin(a[0:8]) create(b)
#pragma acc update self(b[2:3], n) device(r)
#pragma acc exit data delete(a) copyout(b) finalize
    int *at = 0;
#pragma acc host_data use_device(a)
    at = a;
    printf("%d %d %d %d\n", seen, b[5], b[7], at == a);
#pragma acc serial copyout(n)
    n = acc_on_device(acc_device_host) ? 7 : 8;
    printf("%d %d %d\n", n, began, began == ended);
    float *f = acc_malloc(4 * sizeof *f);
#pragma acc parallel deviceptr(f) vector_length(4)
#pragma acc loop vector independent
    for (int k = 0; k < 4; k++) f[k] = k / 2.f;
    printf("%g %d %d\n", f[3], acc_get_device_type() == acc_device_host, _OPENACC);
    acc_free(f);
    return 0;
}
