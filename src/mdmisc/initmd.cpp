// One-time initialization of the machine-dependent state.
#include "context.h"
extern "C++" int __fastcall libname(int, int, int, int);

struct InitRoot {
    char gap_e8[0xe8];
    int flags_e8;                                   // +0xe8
};
struct InitTable {
    char gap_394[0x394];
    int flags_394;                                  // +0x394
    int flags_398;                                  // +0x398
};
