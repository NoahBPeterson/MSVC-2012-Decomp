// One-word global initialisers from lur.obj: three loop settings, and its private copies of common
// tuple types. The functions carry their addresses.
#include "startup.h"

// @ 0x10284070 exact
AccessControlled<int, ValidateNoWorkerWrite> DbLurDFactor(-1);

// @ 0x10284080 exact
AccessControlled<int, ValidateNoWorkerWrite> DbLurWFactor(-1);

// @ 0x10284090 exact
AccessControlled<int, ValidateNoWorkerWrite> LurUnrollWhileLoopMaxCnt;

// @ 0x102840a0 exact
extern const TupleType g_103e7fc0; const TupleType g_103e7fc0(TY_SIGNED, 4);

// @ 0x102840b0 exact
TupleType g_103e7fc4(TY_SIGNED, 8);

// @ 0x102840c0 exact
extern const TupleType g_103e7fcc; const TupleType g_103e7fcc(TY_UNSIGNED, 4);

// @ 0x102840d0 exact
extern const TupleType g_103e7fd0; const TupleType g_103e7fd0(TY_UNSIGNED, 8);

// @ 0x102840e0 exact
TupleType g_103e7fc8(TY_VOID, 0);
