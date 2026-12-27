// One-word global initialisers from wpatd.obj. Neither the functions nor the globals have public names. The first two
// globals are tuple types (the base type in bits 12..16, the size in bytes below).
#include "startup.h"

struct tagWPACONSTINFO;
struct tagWPARANGEDESC;
// volatile keeps the original's `mov` of the 0, which would be an `and` otherwise

// @ 0x10295280 exact
TupleType g_103f9868(TY_SIGNED, 4);

// @ 0x10295290 exact
TupleType g_103f9864(TY_POINTER, 8);

// @ 0x102952a0 exact
AccessControlled<tagWPACONSTINFO *, ValidateNoWorkerWrite> g_103f985c;

// @ 0x102952b0 exact
AccessControlled<tagWPARANGEDESC **, ValidateNoWorkerWrite> g_103f9860;

// @ 0x102952c0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103f9858;
