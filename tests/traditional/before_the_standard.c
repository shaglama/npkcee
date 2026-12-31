#ifdef __STDC__
#define ARGS(x) x
int standard = __STDC__;
#else
#define ARGS(x) ()
int from_before;
#endif
int one ARGS((int a, char *b));
int two ARGS((void));
#if __STDC__
int with_a_number;
#else
int without_a_number;
#endif
int hosted = __STDC_HOSTED__;
char *said = "__STDC__";
