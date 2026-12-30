// GNU's raw strings, on one line and on more, in macros, and with every prefix.
#include <stdio.h>
#include <wchar.h>
#define STR(x) #x
#define X R"(in a "macro" \n)"
int main(void) {
  puts(R"(plain \n " ')");
  puts(R"x(a )" b)x" "\tjoined\n" R"()");
  puts(R"(two
lines and a \
splice)");
  puts(STR(R"(what
"goes" \here)")); puts(X); puts(STR(X));
  printf("%zu %zu %zu %zu\n", sizeof LR"(ab\)", sizeof u8R"(é)", sizeof uR"(é)", sizeof UR"(\u00e9)");
  printf("%ls\n", LR"--(wide)--"); int R = 3; printf("%d %d\n", R, '\u00e9'); puts(R"abcdefghijklmnop(16)abcdefghijklmnop"); printf("%d\n", __LINE__);
#if 1
  puts(R"(
#endif
)");
#endif
}
