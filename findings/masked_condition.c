/* What GCC 15.2's -fcondition-coverage gets wrong: `gcc --coverage -fcondition-coverage masked_condition.c -o m && ./m && gcov --conditions m-masked_condition.gcno`.
   In both of these `c` alone decides, so nothing else counts (MC/DC by masking). GCC says so of the first, and counts `a` in the second. See FINDINGS.md. */
int odd(int x) { return x & 1; }
int r;
void without(int a, int b, int c) { if ((a || (b & 1)) && c) r++; }
void with(int a, int b, int c) { if ((a || odd(b)) && c) r++; }
int main(void) {
    without(1, 1, 0);
    with(1, 1, 0);
    return r;
}
