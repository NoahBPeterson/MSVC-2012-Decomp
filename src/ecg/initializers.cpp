// One-word global initialisers from ecg.obj: the state of the invasion analysis. Neither the
// functions nor their globals have public names, so both carry their addresses.
#include "startup.h"

struct tagBV;
// Every store has to stay a plain `mov` of a constant, as in the original.

// @ 0x10256280 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e7298;

// @ 0x10256290 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e729c;

// @ 0x102562a0 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e72a0;

// @ 0x102562b0 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e7294;

// @ 0x102562c0 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e7290;

// @ 0x102562d0 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e72a4;

// @ 0x102562e0 exact
AccessControlled<unsigned __int64, ValidateNoWorkerWrite> g_103e72a8;

// @ 0x10256300 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e728c;

// @ 0x10256310 exact
AccessControlled<unsigned, ValidateNoWorkerWrite> g_103e72b0;

// @ 0x10256320 exact
TupleType g_103e72b4(TY_SIGNED, 4);
