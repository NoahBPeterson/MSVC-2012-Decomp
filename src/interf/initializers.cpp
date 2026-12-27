// Global initialisers from interf.obj. The functions carry their addresses.
#include "startup.h"

struct tagSYMBOL;

// @ 0x102573b0 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e7a94;

// @ 0x102573c0 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e7a98;

// @ 0x10257400 exact
TupleType g_103e7a9c(TY_SIGNED, 4);
