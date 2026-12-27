// One-word global initialisers from cgintrin.obj: the operand types that the expansions use, the size in the low
// 12 bits and the base type above. Neither the functions nor their globals have public names, so both carry their
// addresses. The volatile gives the store of 0 its immediate, where /O1 would write an `and`.
#include "startup.h"

// @ 0x10296ba0 exact
TupleType g_103fa608(TY_9, 0);

// @ 0x10296bb0 exact
TupleType g_103fa600(TY_FLOAT, 4);

// @ 0x10296bc0 exact
TupleType g_103fa604(TY_FLOAT, 8);

// @ 0x10296bd0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103fa610;

// @ 0x10296be0 exact
TupleType g_103fa5c8(TY_SIGNED, 2);

// @ 0x10296bf0 exact
TupleType g_103fa5c4(TY_SIGNED, 4);

// @ 0x10296c00 exact
TupleType g_103fa5bc(TY_SIGNED, 8);

// @ 0x10296c10 exact
TupleType g_103fa5cc(TY_SIGNED, 1);

// @ 0x10296c20 exact
TupleType g_103fa5c0(TY_F, 8);

// @ 0x10296c30 exact
TupleType g_103fa614(TY_POINTER, 8);
