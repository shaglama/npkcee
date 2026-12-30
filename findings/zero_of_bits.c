/* Correct C that Clang 20.1.8 can't compile at -O1 and above: "Cannot select". See FINDINGS.md. */
int is_there(_Float16 a) { __bf16 b; __builtin_memcpy(&b, &a, 2); return b ? 1 : 2; }
