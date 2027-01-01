/* npkcee: -std=c23 */ // Mistakes that only C23 has room for.
int f(void) { constexpr int x; return 0; } //~ error CEV-004
int g(void) { constexpr int x = f(); return 0; } //~ error CEV-007
#embed "c23.c" limit(3          //~ error PP-041
int one = {
#embed "c23.c" prefix(1, (2)    //~ error PP-061
};
#embed "c23.c" suffix([1        //~ error PP-061
#embed "c23.c" limit(-1)        //~ error PP-063
#embed "c23.c" gnu::offset(-1)  //~ error PP-063
#embed "c23.c" gnu::offset(1) __gnu__::offset(2) //~ error PP-060
#embed "c23.c" gnu::nosuch(1)   //~ error PP-060
#embed "." gnu::base64("SGV#")  //~ error PP-060
#embed "c23.c" gnu::base64("SGVs") //~ error PP-060
[[123]] int oddly;             //~ error SYN-003
