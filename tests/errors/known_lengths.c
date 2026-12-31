// What stands for a constant, and what doesn't.
static const int n = 7;
extern const int unknown;
static const int below = -7;
int a[n];                               //~ warning TYP-427
int b[unknown];                         //~ error TYP-084
int c[below];                           //~ error TYP-084
struct { int x[n]; } d;                 //~ warning TYP-427
_Alignas(2.9 > 1) char e;               //~ error CEV-001
_Alignas(n) char f;                     //~ error CEV-001
_Alignas((int) 2.9 + 6) char g;
int h[(int) (2.9 + 1)];                 //~ warning TYP-427
int i = sizeof(int [n]);
int j = sizeof(int [unknown]);          //~ error CEV-003
int f1(int k) {
    const int m = 4, l = k;
    static int x[m];                    //~ warning TYP-427
    static int y[l];                    //~ error TYP-144
    int z[m] = { 1 };                   //~ warning TYP-427
    int w[l] = { 1 };                   //~ error TYP-147
    int v[m];
    extern int a[m + 3];                //~ warning TYP-427
    return x[0] + y[0] + z[0] + w[0] + v[0];
}
const char *no_text = __builtin_strchr(unknown ? "a" : "b", 'a');              //~ error CEV-003
