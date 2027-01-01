// What `__PRETTY_FUNCTION__` and its siblings are outside of a function.
#include <stdio.h>
const char *pretty = __PRETTY_FUNCTION__, *func = __func__, *function = __FUNCTION__;
struct s { char as_long[sizeof __PRETTY_FUNCTION__], as_this[sizeof __func__]; };
int main(void) { printf("[%s] [%s] [%s] %zu %s\n", pretty, func, function, sizeof(struct s), __func__); return 0; }
