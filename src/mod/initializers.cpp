// One-word global initialisers from mod.obj: each stores one word to the
// global it names. The functions carry their addresses.
#include "startup.h"

struct tagMOD;
struct tagSYMLIST;

// @ 0x10284820 exact
InterlockedCounter<unsigned long> L2Key(0xffffffff);

// @ 0x10284830 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e81b8;

// @ 0x10284840 exact
AccessControlled<tagMOD *, ValidateNoWorkerWrite> g_103e81b4;

// @ 0x10284850 exact
AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> g_103e81ac;

// @ 0x10284860 exact
AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> g_103e81b0;

// @ 0x10284870 exact
AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> g_103e81a8;

// @ 0x10284880 exact
AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> g_103e81a0;
