// What's wrong with a #pragma, and what one says is wrong.
#pragma GCC warning "careful"               //~ warning PP-036
#pragma GCC error "no"                      //~ error PP-036
#pragma GCC warning                         //~ error PP-037
#pragma GCC warning careful                 //~ error PP-037
#pragma GCC error ("never closed"           //~ error PP-037
#pragma GCC warning "one" two               //~ warning PP-001 PP-036
#pragma message                             //~ warning PP-031
#pragma message ("never closed"             //~ warning PP-031
#pragma message ("closed") and more         //~ warning PP-001
#define OLD 1
#define USES bad
int bad;
#pragma GCC poison OLD bad                  //~ warning PP-038
#pragma GCC poison 5                        //~ error PP-037
int OLD;                                    //~ error PP-039
int size = sizeof USES;
#define NEW bad                             //~ error PP-039
#ifdef bad                                  //~ error PP-039
#endif
#if defined bad || 0                        //~ error PP-039
#endif
#if 0
bad
#endif
#define JOINED(x, y) x##y
int JOINED(b, ad);                          //~ error PP-039
#define TEXT(x) #x
const char *text = TEXT(bad) "bad";         //~ error PP-039
#pragma weak                                //~ warning PP-031
#pragma weak 5                              //~ warning PP-031
#pragma weak a =                            //~ warning PP-031
#pragma weak a b                            //~ warning PP-001
#pragma redefine_extname a                  //~ warning PP-031
#pragma redefine_extname a 5                //~ warning PP-031
#pragma redefine_extname a b c              //~ warning PP-001
#pragma GCC system_header                   //~ warning PP-031
#pragma GCC visibility pop                  //~ warning PP-033
#pragma GCC visibility push hidden          //~ warning PP-031
#pragma GCC visibility push(nowhere)        //~ warning PP-031
#pragma GCC visibility push(hidden          //~ warning PP-031
#pragma GCC visibility push(hidden) more    //~ warning PP-001
#pragma GCC visibility pop more             //~ warning PP-001
#pragma GCC visibility pull                 //~ warning PP-031
#pragma scalar_storage_order big-endian     //~ error TYP-052
#pragma scalar_storage_order little-endian
#pragma scalar_storage_order default
#pragma nobody knows this one
#pragma 5
#pragma pack 1                              //~ warning PP-031
#pragma pack(TEXT)                          //~ warning PP-031
#pragma pack(push 1)                        //~ warning PP-031
#pragma pack(push,)                         //~ warning PP-031
#pragma pack(3)                             //~ warning PP-032
#pragma pack(16)
#pragma pack(32)                            //~ warning PP-032
#pragma pack(push, 1.0)                     //~ warning PP-032
#pragma pack(pop)                           //~ warning PP-033
#pragma pack(push, a, 1) and more           //~ warning PP-001
#pragma pack(pop, c)                        //~ warning PP-033
#pragma GCC diagnostic                      //~ warning PP-031
#pragma GCC diagnostic silence              //~ warning PP-031
#pragma GCC diagnostic ignored              //~ warning PP-031
#pragma GCC diagnostic ignored -Wcpp        //~ warning PP-031
#pragma GCC diagnostic ignored "Wcpp"       //~ warning PP-031
#pragma GCC diagnostic ignored "-Wno-cpp"   //~ warning PP-031
#warning this is heard                      //~ warning PP-019
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wcpp"
#warning nobody hears this
#pragma GCC diagnostic error "-Wcpp"
#warning and this is an error               //~ error PP-019
#pragma GCC diagnostic pop
#warning this is heard again                //~ warning PP-019
#pragma GCC diagnostic ignored_attributes   //~ warning PP-031
#pragma GCC diagnostic ignored_attributes "vendor"              //~ error PP-037
#pragma GCC diagnostic ignored_attributes "vendor::x other::"   //~ error PP-037
#pragma GCC diagnostic ignored_attributes "vendor::x"
[[vendor::x]] int hushed;
[[vendor::y]] int heard;                    //~ warning TYP-052
#pragma GCC dependency                      //~ error PP-037
#pragma GCC dependency pragmas.c            //~ error PP-037
#if '1                                      //~ warning LEX-001 error PP-047
#endif
int last = nowhere;                         //~ error TYP-101
#pragma GCC dependency "no such file"       //~ error PP-005
