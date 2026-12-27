// One-time initialization of the machine-dependent state.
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
struct InitTls {
    char gap_850[0x850];
    InitTable *table;                               // +0x850
    char gap_dccc[0xdccc - 0x850 - 4];
    InitRoot *root;                                 // +0xdccc
    char gap_dcf0[0xdcf0 - 0xdccc - 4];
    unsigned char initialized;                      // +0xdcf0
};
extern __declspec(thread) InitTls tls_0;
