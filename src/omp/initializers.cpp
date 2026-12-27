// One-word global initialisers from omp.obj: the TupleType constants omp.obj
// keeps for itself. Neither the functions nor their globals have public names,
// so both carry their addresses.
#include "startup.h"

// @ 0x10284900 exact
TupleType g_103e81ec(TY_SIGNED, 2);

// @ 0x10284910 exact
TupleType g_103e81dc(TY_SIGNED, 4);

// @ 0x10284920 exact
TupleType g_103e81e4(TY_SIGNED, 8);

// @ 0x10284930 exact
TupleType g_103e81e8(TY_SIGNED, 1);

// @ 0x10284940 exact
TupleType g_103e81e0(TY_VOID, 0);

// @ 0x10284950 exact
AccessControlled<long, ValidateNoWorkerWrite> g_103e81d8;
