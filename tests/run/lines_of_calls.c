// The line that __LINE__ gives in a macro whose call goes over several: that of the call's first, and in an argument its own.
int printf(const char *, ...);
#define HERE __LINE__
#define AND(a, b) a, b, __LINE__
#define LAST(a) a, HERE, __LINE__
#define BUILT_IN(a) __builtin_LINE()
#define NEXT LAST

int main(void) {
    printf("%d %d %d\n", AND(1,
        2));
    printf("%d %d %d\n", LAST(
        3
    ));
    printf("%d %d %d\n", AND(__LINE__,

        HERE
    ));
    printf("%d\n", BUILT_IN(
        4
    ));
    printf("%d %d %d\n", LAST(
        HERE + (LAST(
            6),
            7)));
    printf("%d %d %d\n", NEXT
        (
        9));
    printf("%d\n",
        __LINE__ + 0 *
        __LINE__);
    return 0;
}
