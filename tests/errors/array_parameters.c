/* npkcee: -std=gnu17 -Wall */
// Every way to write a parameter that's an array, after every other one.
void f0_0(int n, int m, int *a); void f0_0(int n, int m, int *a);
void f0_1(int n, int m, int *a); void f0_1(int n, int m, int a[]);
void f0_2(int n, int m, int *a); void f0_2(int n, int m, int a[2]); //~ warning TYP-369
void f0_3(int n, int m, int *a); void f0_3(int n, int m, int a[3]); //~ warning TYP-369
void f0_4(int n, int m, int *a); void f0_4(int n, int m, int a[static 2]); //~ warning TYP-369
void f0_5(int n, int m, int *a); void f0_5(int n, int m, int a[static 3]); //~ warning TYP-369
void f0_6(int n, int m, int *a); void f0_6(int n, int m, int a[n]); //~ warning TYP-369
void f0_7(int n, int m, int *a); void f0_7(int n, int m, int a[m]); //~ warning TYP-369
void f0_8(int n, int m, int *a); void f0_8(int n, int m, int a[*]); //~ warning TYP-369
void f0_9(int n, int m, int *a); void f0_9(int n, int m, int a[static n]); //~ warning TYP-369
void f0_10(int n, int m, int *a); void f0_10(int n, int m, int a[n+1]); //~ warning TYP-369
void f1_0(int n, int m, int a[]); void f1_0(int n, int m, int *a);
void f1_1(int n, int m, int a[]); void f1_1(int n, int m, int a[]);
void f1_2(int n, int m, int a[]); void f1_2(int n, int m, int a[2]); //~ warning TYP-369
void f1_3(int n, int m, int a[]); void f1_3(int n, int m, int a[3]); //~ warning TYP-369
void f1_4(int n, int m, int a[]); void f1_4(int n, int m, int a[static 2]); //~ warning TYP-369
void f1_5(int n, int m, int a[]); void f1_5(int n, int m, int a[static 3]); //~ warning TYP-369
void f1_6(int n, int m, int a[]); void f1_6(int n, int m, int a[n]); //~ warning TYP-369
void f1_7(int n, int m, int a[]); void f1_7(int n, int m, int a[m]); //~ warning TYP-369
void f1_8(int n, int m, int a[]); void f1_8(int n, int m, int a[*]); //~ warning TYP-369
void f1_9(int n, int m, int a[]); void f1_9(int n, int m, int a[static n]); //~ warning TYP-369
void f1_10(int n, int m, int a[]); void f1_10(int n, int m, int a[n+1]); //~ warning TYP-369
void f2_0(int n, int m, int a[2]); void f2_0(int n, int m, int *a); //~ warning TYP-369
void f2_1(int n, int m, int a[2]); void f2_1(int n, int m, int a[]); //~ warning TYP-369
void f2_2(int n, int m, int a[2]); void f2_2(int n, int m, int a[2]);
void f2_3(int n, int m, int a[2]); void f2_3(int n, int m, int a[3]); //~ warning TYP-369
void f2_4(int n, int m, int a[2]); void f2_4(int n, int m, int a[static 2]);
void f2_5(int n, int m, int a[2]); void f2_5(int n, int m, int a[static 3]); //~ warning TYP-369
void f2_6(int n, int m, int a[2]); void f2_6(int n, int m, int a[n]); //~ warning TYP-369
void f2_7(int n, int m, int a[2]); void f2_7(int n, int m, int a[m]); //~ warning TYP-369
void f2_8(int n, int m, int a[2]); void f2_8(int n, int m, int a[*]); //~ warning TYP-369
void f2_9(int n, int m, int a[2]); void f2_9(int n, int m, int a[static n]); //~ warning TYP-369
void f2_10(int n, int m, int a[2]); void f2_10(int n, int m, int a[n+1]); //~ warning TYP-369
void f3_0(int n, int m, int a[3]); void f3_0(int n, int m, int *a); //~ warning TYP-369
void f3_1(int n, int m, int a[3]); void f3_1(int n, int m, int a[]); //~ warning TYP-369
void f3_2(int n, int m, int a[3]); void f3_2(int n, int m, int a[2]); //~ warning TYP-369
void f3_3(int n, int m, int a[3]); void f3_3(int n, int m, int a[3]);
void f3_4(int n, int m, int a[3]); void f3_4(int n, int m, int a[static 2]); //~ warning TYP-369
void f3_5(int n, int m, int a[3]); void f3_5(int n, int m, int a[static 3]);
void f3_6(int n, int m, int a[3]); void f3_6(int n, int m, int a[n]); //~ warning TYP-369
void f3_7(int n, int m, int a[3]); void f3_7(int n, int m, int a[m]); //~ warning TYP-369
void f3_8(int n, int m, int a[3]); void f3_8(int n, int m, int a[*]); //~ warning TYP-369
void f3_9(int n, int m, int a[3]); void f3_9(int n, int m, int a[static n]); //~ warning TYP-369
void f3_10(int n, int m, int a[3]); void f3_10(int n, int m, int a[n+1]); //~ warning TYP-369
void f4_0(int n, int m, int a[static 2]); void f4_0(int n, int m, int *a); //~ warning TYP-369
void f4_1(int n, int m, int a[static 2]); void f4_1(int n, int m, int a[]); //~ warning TYP-369
void f4_2(int n, int m, int a[static 2]); void f4_2(int n, int m, int a[2]);
void f4_3(int n, int m, int a[static 2]); void f4_3(int n, int m, int a[3]); //~ warning TYP-369
void f4_4(int n, int m, int a[static 2]); void f4_4(int n, int m, int a[static 2]);
void f4_5(int n, int m, int a[static 2]); void f4_5(int n, int m, int a[static 3]); //~ warning TYP-369
void f4_6(int n, int m, int a[static 2]); void f4_6(int n, int m, int a[n]); //~ warning TYP-369
void f4_7(int n, int m, int a[static 2]); void f4_7(int n, int m, int a[m]); //~ warning TYP-369
void f4_8(int n, int m, int a[static 2]); void f4_8(int n, int m, int a[*]); //~ warning TYP-369
void f4_9(int n, int m, int a[static 2]); void f4_9(int n, int m, int a[static n]); //~ warning TYP-369
void f4_10(int n, int m, int a[static 2]); void f4_10(int n, int m, int a[n+1]); //~ warning TYP-369
void f5_0(int n, int m, int a[static 3]); void f5_0(int n, int m, int *a); //~ warning TYP-369
void f5_1(int n, int m, int a[static 3]); void f5_1(int n, int m, int a[]); //~ warning TYP-369
void f5_2(int n, int m, int a[static 3]); void f5_2(int n, int m, int a[2]); //~ warning TYP-369
void f5_3(int n, int m, int a[static 3]); void f5_3(int n, int m, int a[3]);
void f5_4(int n, int m, int a[static 3]); void f5_4(int n, int m, int a[static 2]); //~ warning TYP-369
void f5_5(int n, int m, int a[static 3]); void f5_5(int n, int m, int a[static 3]);
void f5_6(int n, int m, int a[static 3]); void f5_6(int n, int m, int a[n]); //~ warning TYP-369
void f5_7(int n, int m, int a[static 3]); void f5_7(int n, int m, int a[m]); //~ warning TYP-369
void f5_8(int n, int m, int a[static 3]); void f5_8(int n, int m, int a[*]); //~ warning TYP-369
void f5_9(int n, int m, int a[static 3]); void f5_9(int n, int m, int a[static n]); //~ warning TYP-369
void f5_10(int n, int m, int a[static 3]); void f5_10(int n, int m, int a[n+1]); //~ warning TYP-369
void f6_0(int n, int m, int a[n]); void f6_0(int n, int m, int *a); //~ warning TYP-369
void f6_1(int n, int m, int a[n]); void f6_1(int n, int m, int a[]); //~ warning TYP-369
void f6_2(int n, int m, int a[n]); void f6_2(int n, int m, int a[2]); //~ warning TYP-369
void f6_3(int n, int m, int a[n]); void f6_3(int n, int m, int a[3]); //~ warning TYP-369
void f6_4(int n, int m, int a[n]); void f6_4(int n, int m, int a[static 2]); //~ warning TYP-369
void f6_5(int n, int m, int a[n]); void f6_5(int n, int m, int a[static 3]); //~ warning TYP-369
void f6_6(int n, int m, int a[n]); void f6_6(int n, int m, int a[n]);
void f6_7(int n, int m, int a[n]); void f6_7(int n, int m, int a[m]); //~ warning TYP-369
void f6_8(int n, int m, int a[n]); void f6_8(int n, int m, int a[*]); //~ warning TYP-369
void f6_9(int n, int m, int a[n]); void f6_9(int n, int m, int a[static n]);
void f6_10(int n, int m, int a[n]); void f6_10(int n, int m, int a[n+1]); //~ warning TYP-369
void f7_0(int n, int m, int a[m]); void f7_0(int n, int m, int *a); //~ warning TYP-369
void f7_1(int n, int m, int a[m]); void f7_1(int n, int m, int a[]); //~ warning TYP-369
void f7_2(int n, int m, int a[m]); void f7_2(int n, int m, int a[2]); //~ warning TYP-369
void f7_3(int n, int m, int a[m]); void f7_3(int n, int m, int a[3]); //~ warning TYP-369
void f7_4(int n, int m, int a[m]); void f7_4(int n, int m, int a[static 2]); //~ warning TYP-369
void f7_5(int n, int m, int a[m]); void f7_5(int n, int m, int a[static 3]); //~ warning TYP-369
void f7_6(int n, int m, int a[m]); void f7_6(int n, int m, int a[n]); //~ warning TYP-369
void f7_7(int n, int m, int a[m]); void f7_7(int n, int m, int a[m]);
void f7_8(int n, int m, int a[m]); void f7_8(int n, int m, int a[*]); //~ warning TYP-369
void f7_9(int n, int m, int a[m]); void f7_9(int n, int m, int a[static n]); //~ warning TYP-369
void f7_10(int n, int m, int a[m]); void f7_10(int n, int m, int a[n+1]); //~ warning TYP-369
void f8_0(int n, int m, int a[*]); void f8_0(int n, int m, int *a); //~ warning TYP-369
void f8_1(int n, int m, int a[*]); void f8_1(int n, int m, int a[]); //~ warning TYP-369
void f8_2(int n, int m, int a[*]); void f8_2(int n, int m, int a[2]); //~ warning TYP-369
void f8_3(int n, int m, int a[*]); void f8_3(int n, int m, int a[3]); //~ warning TYP-369
void f8_4(int n, int m, int a[*]); void f8_4(int n, int m, int a[static 2]); //~ warning TYP-369
void f8_5(int n, int m, int a[*]); void f8_5(int n, int m, int a[static 3]); //~ warning TYP-369
void f8_6(int n, int m, int a[*]); void f8_6(int n, int m, int a[n]);
void f8_7(int n, int m, int a[*]); void f8_7(int n, int m, int a[m]);
void f8_8(int n, int m, int a[*]); void f8_8(int n, int m, int a[*]);
void f8_9(int n, int m, int a[*]); void f8_9(int n, int m, int a[static n]);
void f8_10(int n, int m, int a[*]); void f8_10(int n, int m, int a[n+1]);
void f9_0(int n, int m, int a[static n]); void f9_0(int n, int m, int *a); //~ warning TYP-369
void f9_1(int n, int m, int a[static n]); void f9_1(int n, int m, int a[]); //~ warning TYP-369
void f9_2(int n, int m, int a[static n]); void f9_2(int n, int m, int a[2]); //~ warning TYP-369
void f9_3(int n, int m, int a[static n]); void f9_3(int n, int m, int a[3]); //~ warning TYP-369
void f9_4(int n, int m, int a[static n]); void f9_4(int n, int m, int a[static 2]); //~ warning TYP-369
void f9_5(int n, int m, int a[static n]); void f9_5(int n, int m, int a[static 3]); //~ warning TYP-369
void f9_6(int n, int m, int a[static n]); void f9_6(int n, int m, int a[n]);
void f9_7(int n, int m, int a[static n]); void f9_7(int n, int m, int a[m]); //~ warning TYP-369
void f9_8(int n, int m, int a[static n]); void f9_8(int n, int m, int a[*]); //~ warning TYP-369
void f9_9(int n, int m, int a[static n]); void f9_9(int n, int m, int a[static n]);
void f9_10(int n, int m, int a[static n]); void f9_10(int n, int m, int a[n+1]); //~ warning TYP-369
void f10_0(int n, int m, int a[n+1]); void f10_0(int n, int m, int *a); //~ warning TYP-369
void f10_1(int n, int m, int a[n+1]); void f10_1(int n, int m, int a[]); //~ warning TYP-369
void f10_2(int n, int m, int a[n+1]); void f10_2(int n, int m, int a[2]); //~ warning TYP-369
void f10_3(int n, int m, int a[n+1]); void f10_3(int n, int m, int a[3]); //~ warning TYP-369
void f10_4(int n, int m, int a[n+1]); void f10_4(int n, int m, int a[static 2]); //~ warning TYP-369
void f10_5(int n, int m, int a[n+1]); void f10_5(int n, int m, int a[static 3]); //~ warning TYP-369
void f10_6(int n, int m, int a[n+1]); void f10_6(int n, int m, int a[n]); //~ warning TYP-369
void f10_7(int n, int m, int a[n+1]); void f10_7(int n, int m, int a[m]); //~ warning TYP-369
void f10_8(int n, int m, int a[n+1]); void f10_8(int n, int m, int a[*]); //~ warning TYP-369
void f10_9(int n, int m, int a[n+1]); void f10_9(int n, int m, int a[static n]); //~ warning TYP-369
void f10_10(int n, int m, int a[n+1]); void f10_10(int n, int m, int a[n+1]);
int last = ; //~ error SYN-032
