/* npkcee: -w */
// Variables that whoever starts the program leaves alone, and constructors that are inline.
#include <stdio.h>

int unset __attribute__((noinit)), many[20] __attribute__((noinit));
static int hidden __attribute__((noinit));
int kept __attribute__((persistent)) = 3;
static char text[] __attribute__((persistent)) = "words";
static int started;
__attribute__((constructor)) static inline void first(void) { started += 1; }
__attribute__((constructor(300))) static inline void earlier(void) { started = started * 2 + 10; }
extern char *place;
char *place = text;

int main(void)
{
    // On this system nothing of it differs: the first ones are zero, as the program's memory is new.
    unset++, many[3] += 2, hidden--, kept *= 2, text[0] = 'W';
    printf("%d %d %d %d %s %s %d\n", unset, many[3], hidden, kept, text, place, started);
    return 0;
}
