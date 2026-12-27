// One-word global initialisers from rgnmd.obj. Neither the functions nor
// their globals have public names, so both carry their addresses.
// volatile keeps the plain store of 0, where /O1 has `and [mem], 0`; the original's declaration is not known.
#include "startup.h"

// @ 0x102973b0 exact
TupleType g_103fa84c(TY_9, 0);

// @ 0x102973c0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103fa854;

// @ 0x102973d0 exact
TupleType g_103fa83c(TY_SIGNED, 4);

// @ 0x102973e0 exact
TupleType g_103fa848(TY_SIGNED, 8);

// @ 0x102973f0 exact
TupleType g_103fa844(TY_SIGNED, 1);

// @ 0x10297400 exact
TupleType g_103fa850(TY_UNSIGNED, 1);

// @ 0x10297410 exact
TupleType g_103fa840(TY_VOID, 0);
