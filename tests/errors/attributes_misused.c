/* npkcee: -std=gnu17 */
// Attributes on things that have no use for them, and with something in their brackets that isn't right.
[[gnu::musttail(1)]] int zz; int foo(int); int bar(int p) { [[gnu::musttail(1)]] return foo(p + 1); } //~ error TYP-052 warning TYP-052 error TYP-052
__attribute__((null_terminated_string_arg)) void na1(char *); //~ error TYP-052
__attribute__((null_terminated_string_arg(1, 2))) void na2(char *); //~ error TYP-052 warning TYP-052
__attribute__((null_terminated_string_arg(0))) void na3(char *); //~ warning TYP-052
__attribute__((null_terminated_string_arg(2))) void na4(char *); //~ warning TYP-052
__attribute__((null_terminated_string_arg(1))) void na5(int); //~ warning TYP-052
__attribute__((null_terminated_string_arg("a"))) void na6(char *); //~ warning TYP-052
__attribute__((access)) void nb1(char *, int); //~ error TYP-052
__attribute__((access())) void nb2(char *, int); //~ error TYP-052
__attribute__((access(read_only))) void nb3(char *, int); //~ error TYP-052
__attribute__((access(rdonly, 1))) void nb4(char *, int); //~ error TYP-052
__attribute__((access(read_only, 1, 1))) void nb5(char *, int); //~ error TYP-052
__attribute__((access(read_only, 2))) void nb6(char *, int); //~ error TYP-052
__attribute__((access(read_only, -1))) void nb7(char *, int); //~ error TYP-052
__attribute__((access(read_only, 5))) void nb8(char *, int); //~ error TYP-052
__attribute__((access(read_only, "x"))) void nb9(char *, int); //~ error TYP-052
__attribute__((access(" ", 1))) void nc1(char *, int); //~ error TYP-052
__attribute__((access(read_only, 1, 2, 3))) void nc2(char *, int); //~ error TYP-052
__attribute__((access(read_only, 1, 2))) void nc3(char *, int);
__attribute__((access(none, 1))) void nc4(char *, int);
__attribute__((access(write_only, 1))) void nc5(const char *, int); //~ error TYP-052
__attribute__((access(read_only, 1, 3))) void nc6(char *, int); //~ error TYP-052
__attribute__((access(read_only, 0))) void nc7(char *, int); //~ error TYP-052
void nd0(void *); __attribute__((malloc(nd0))) int *nd1(void);
__attribute__((malloc(nd0, 1))) int *nd2(void);
__attribute__((malloc(nd0, 2))) int *nd3(void); //~ error TYP-052
__attribute__((malloc(nd9))) int *nd4(void); //~ error TYP-101
__attribute__((malloc)) int nd5(void); //~ warning TYP-052
void ndi(int); __attribute__((malloc(ndi))) int *nd6(void); //~ error TYP-052
__attribute__((malloc(int))) int *nd7(void); //~ error SYN-002
__attribute__((malloc(1))) int *nd8(void); //~ error SYN-002
__attribute__((aligned(3))) int ne1; //~ error TYP-050
__attribute__((aligned(-1))) int ne2; //~ error TYP-050
__attribute__((aligned("a"))) int ne3; //~ error CEV-001
__attribute__((aligned(1.0))) int ne4; //~ error CEV-001
__attribute__((packed)) int ne5; //~ warning TYP-052
__attribute__((section(1))) int ne6; //~ error SYN-004
__attribute__((section)) int ne7; //~ error SYN-001
__attribute__((alias("nosuch"))) int ne8; //~ error TYP-161
__attribute__((alias("nosuch"))) void ne9(void); //~ error TYP-161
__attribute__((visibility("nosuch"))) int nf1; //~ error TYP-052
__attribute__((visibility)) int nf2; //~ error SYN-001
__attribute__((mode(NOSUCH))) int nf3; //~ error TYP-051
__attribute__((mode(SF))) int nf4; //~ error TYP-051
__attribute__((mode(DI))) float nf5; //~ error TYP-051
__attribute__((vector_size(3))) int nf6; //~ error TYP-169
__attribute__((vector_size(12))) int nf7; //~ error TYP-169
__attribute__((vector_size(16))) struct { int a; } nf8; //~ error TYP-168
__attribute__((format(printf, 1, 2))) void ng1(char *, ...);
__attribute__((format(printf, 1, 3))) void ng2(char *, ...); //~ error TYP-052
__attribute__((format(printf, 2, 3))) void ng3(char *, int, ...); //~ error TYP-052
__attribute__((format(nosuch, 1, 2))) void ng4(char *, ...); //~ warning TYP-052
__attribute__((format(printf, 1))) void ng5(char *, ...); //~ error SYN-001
__attribute__((format(printf, 0, 1))) void ng6(char *, ...); //~ error TYP-052
__attribute__((format(printf, 1, 2))) void ng7(char *); //~ error TYP-052
__attribute__((format_arg(1))) char *ng8(int); //~ error TYP-052
__attribute__((format_arg(1))) int ng9(char *); //~ error TYP-052
__attribute__((nonnull(1))) void nh1(int); //~ warning TYP-052
__attribute__((nonnull(3))) void nh2(char *); //~ warning TYP-052
__attribute__((nonnull(0))) void nh3(char *); //~ warning TYP-052
__attribute__((nonnull)) void nh4(void);
__attribute__((alloc_size(1))) void *nh5(void); //~ warning TYP-052
__attribute__((alloc_size(1))) void *nh6(char *); //~ warning TYP-052
__attribute__((alloc_size(1))) int nh7(int); //~ warning TYP-052
__attribute__((alloc_size)) void *nh8(int); //~ error SYN-001
__attribute__((alloc_align(1))) void *nh9(char *); //~ warning TYP-052
__attribute__((cleanup(nosuch))) int ni1; //~ warning TYP-052
void ni2(void) { __attribute__((cleanup(nosuch))) int x; } //~ error TYP-146
void ni3(void) { __attribute__((cleanup(1))) int x; } //~ error SYN-002
int nib; void ni4(void) { __attribute__((cleanup(nib))) int x; } //~ error TYP-146
void nic(int); void ni5(void) { __attribute__((cleanup(nic))) int x; } //~ error TYP-006
void nid(void); void ni6(void) { __attribute__((cleanup(nid))) int x; } //~ error TYP-146
__attribute__((constructor(5))) void nj1(void) { } //~ warning TYP-364
__attribute__((constructor(70000))) void nj2(void) { } //~ error TYP-052
__attribute__((constructor)) int nj3; //~ warning TYP-052
__attribute__((noreturn)) int nj4; //~ warning TYP-052
__attribute__((noinline)) int nj5; //~ warning TYP-052
__attribute__((noreturn(1))) void nj6(void); //~ error TYP-052
__attribute__((unused(1))) int nj7; //~ error TYP-052
__attribute__((nosuch)) int nj8; //~ warning TYP-052
__attribute__((nosuch::foo)) int nj9; //~ warning TYP-052 error SYN-001
[[nosuch]] int nk1; //~ warning TYP-052
[[gnu::nosuch]] int nk2; //~ warning TYP-052
[[deprecated(0)]] int nk3; //~ error SYN-004
[[deprecated(("a"))]] int nk4; //~ error SYN-004
[[deprecated("a", "b")]] int nk5; //~ error SYN-001
[[nodiscard(0)]] int nk6(void); //~ error SYN-004
[[nodiscard]] int nk7; //~ warning TYP-052
[[maybe_unused("a")]] int nk8; //~ error TYP-052
[[noreturn]] int nk9; //~ warning TYP-052
[[fallthrough]] int nl1; //~ warning TYP-052
void nl2(void) { __attribute__((fallthrough)); } //~ error SYN-050
void nl3(void) { [[fallthrough]]; } //~ error SYN-050
void nl4(int a) { switch (a) { case 1: a++; [[fallthrough]]; } } //~ warning TYP-052
void nl5(int a) { switch (a) { case 1: a++; [[fallthrough]]; case 2:; } }
[[unsequenced(1)]] int nl6(void); //~ error TYP-052
int nl7(void) [[unsequenced]];
int nl8(void) [[unsequenced(1)]]; //~ error TYP-052
int nl9(void) [[reproducible((""))]]; //~ error TYP-052
__attribute__((weak)) static int nm1; //~ error TYP-178
__attribute__((weakref("a"))) int nm2; //~ error TYP-137
__attribute__((ifunc("nosuch"))) int nm3(void); //~ error TYP-161
__attribute__((tls_model("nosuch"))) __thread int nm4; //~ error TYP-052
__attribute__((tls_model("local-exec"))) int nm5; //~ warning TYP-052
__attribute__((transparent_union)) int nm6; //~ warning TYP-052
__attribute__((designated_init)) int nm7; //~ error TYP-052
__attribute__((warn_if_not_aligned(8))) int nm8; //~ error TYP-052
__attribute__((common, nocommon)) int nm9; //~ warning TYP-052
__attribute__((always_inline, noinline)) void nn1(void) { } //~ warning TYP-052
__attribute__((hot, cold)) void nn2(void) { } //~ warning TYP-052
__attribute__((target("nosuch"))) void nn3(void) { } //~ warning TYP-052
__attribute__((target(1))) void nn4(void) { } //~ error SYN-004
__attribute__((optimize("nosuch"))) void nn5(void) { } //~ warning TYP-052
__attribute__((patchable_function_entry(1, 2))) void nn6(void) { } //~ error TYP-052
__attribute__((patchable_function_entry(-1))) void nn7(void) { } //~ error TYP-052
__attribute__((assume(1))) int nn8; //~ warning TYP-052
void nn9(void) { __attribute__((assume)); } //~ error SYN-001
__attribute__((counted_by(n))) int no1; //~ error TYP-052
struct no2 { int n; __attribute__((counted_by(m))) int a[]; }; //~ error TYP-330
struct no3 { int n; __attribute__((counted_by(n))) int a[4]; }; //~ error TYP-330
struct no4 { float n; __attribute__((counted_by(n))) int a[]; }; //~ error TYP-330
__attribute__((nonstring)) int no5; //~ warning TYP-052
__attribute__((no_sanitize("address"))) void no6(void) { }
__attribute__((no_sanitize(1))) void no7(void) { } //~ error SYN-004
__attribute__((zero_call_used_regs("nosuch"))) void no8(void) { } //~ error TYP-052
__attribute__((zero_call_used_regs)) void no9(void) { } //~ error SYN-001
__attribute__((copy(nosuch))) void np1(void) { } //~ error TYP-101
__attribute__((symver("a"))) void np2(void) { } //~ error TYP-187
__attribute__((sentinel)) void np3(char *); //~ warning TYP-052
__attribute__((sentinel(-1))) void np4(char *, ...); //~ warning TYP-052
__attribute__((error(1))) void np5(void); //~ warning TYP-052
__attribute__((warning)) void np6(void); //~ error TYP-052
__attribute__((flag_enum)) int np7; //~ warning TYP-052
__attribute__((enum_extensibility(1))) int np8; //~ warning TYP-052
__attribute__((unavailable(1))) int np9; //~ error SYN-004
int last = ; //~ error SYN-032
