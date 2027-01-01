// A const array is somewhere else than a string with the same bytes, so a list can end with its address.
#include <stdio.h>
static const char end[] = "", also[1], word[] = "stop";
const char everyones[] = "go";
static const char *const first[] = { "a", "", "b", end }, *const second[] = { "", "", also }, *const third[] = { "stop", "go", "stop", word, everyones };
__attribute__((noinline)) static int until(const char *const *p, const char *mark) { int n = 0; while (p[n] != mark) n++; return n; }
int main(void)
{
    printf("%d %d %d %d\n", until(first, end), until(second, also), until(third, word), until(third, everyones));
    printf("%d %d\n", (const char *)"" == end, *first[1] == *end);
}
