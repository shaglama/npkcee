// Strings with bytes that are no UTF-8, but EUC-JP, Shift-JIS and Latin-1: they stay as they are. Some of them look like UTF-8 at first.
#include <stdio.h>

static void show(const char *s, int n) { for (int i = 0; i < n; i++) printf("%02x", (unsigned char) s[i]); puts(""); }

int main(void)
{
#define SHOW(s) show(s, sizeof s)
    SHOW("¤³¤ó¤Ë¤Á¤Ï");      // ¤³¤ó¤Ë¤Á¤Ï
    SHOW("ƒeƒXƒg");
    SHOW("déjà vu");
    SHOW("À€ í € ô€€ ð€€¯ à€¯");
    SHOW(R"(Á¤)");
    SHOW("Ã©â‚¬ðŸ˜€");
    printf("%d %d\n", (unsigned char) 'é', (unsigned char) "Á¤"[1]);
    return 0;
}
