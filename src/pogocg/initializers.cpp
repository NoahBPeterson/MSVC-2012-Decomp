// One-word global initialisers from pogocg.obj: each clears the global
// it names. Neither the functions nor the globals have public names, so
// they carry their addresses.
#include "startup.h"

struct tagCALLGRAPHNODE;
struct tagSYMBOL;

// A 64-bit counter is cleared one word at a time.
template <> __forceinline AccessControlled<__int64, ValidateNoWorkerWrite>::AccessControlled()
{
    ((volatile int *)&value)[0] = 0;
    ((volatile int *)&value)[1] = 0;
}

// @ 0x10295fa0 exact
AccessControlled<tagSYMBOL **, ValidateNoWorkerWrite> g_103fa21c;

// @ 0x10295fb0 exact
AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> g_103fa200;

// @ 0x10295fc0 exact
AccessControlled<tagCALLGRAPHNODE **, ValidateNoWorkerWrite> g_103fa204;

// @ 0x10295fd0 exact
AccessControlled<unsigned, ValidateNoWorkerWrite> g_103fa208;

// @ 0x10295fe0 exact
AccessControlled<__int64, ValidateNoWorkerWrite> g_103fa210;

// @ 0x10296000 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103fa218;

// @ 0x10296010 exact
AccessControlled<unsigned, ValidateNoWorkerWrite> g_103fa20c;
