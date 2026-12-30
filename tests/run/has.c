/* npkcee: -fopenmp -std=gnu23 */
// What a compiler has, asked in a condition and outside of one, where GCC makes a number of it as well.
#include <stdio.h>
#define TEXT(x) #x
#define EXPANDED(x) TEXT(x)
#define has __has_attribute
#if __has_c_attribute(gnu::packed) == 1 && __has_c_attribute(__gnu__::__packed__) && !__has_c_attribute(packed) && !__has_c_attribute(gnu::nothing) && !__has_c_attribute(others::packed)
#define VENDORS 1
#endif
#if __has_c_attribute(omp::directive) && __has_attribute(omp::sequence) && __has_c_attribute(__omp__::__decl__) && !__has_c_attribute(omp::others)
#define DIRECTIVES 2
#endif
#if __has_c_attribute(deprecated) == 202311L && __has_c_attribute(__maybe_unused__) == 202311L && __has_c_attribute(unsequenced) == 202311L && __has_c_attribute(reproducible) && __has_c_attribute(gnu::deprecated) == 1
#define YEARS 3
#endif
int numbers[] = { __has_attribute(packed), __has_builtin(__builtin_trap), __has_c_attribute(nodiscard), __has_attribute(nonsense), has(aligned) + __has_attribute (__aligned__) };
int main(void) {
    printf("%d %d %d\n", VENDORS, DIRECTIVES, YEARS);
    for (int i = 0; i < 5; i++) printf("%d ", numbers[i]);
    puts("\n" EXPANDED(__has_attribute(packed)) " " TEXT(__has_attribute(packed)));
    if (__has_attribute(packed) && !__has_builtin(no_such_thing)) puts("yes");
    return 0;
}
