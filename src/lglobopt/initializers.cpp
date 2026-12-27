// One-word global initialisers from lglobopt.obj: the TupleType constants
// lglobopt.obj keeps for itself. Neither the functions nor their globals have
// public names, so both carry their addresses.
#include "startup.h"

// @ 0x10296240 exact
TupleType g_103fa2b8(TY_VECTOR_FLOAT, 16);

// @ 0x10296250 exact
TupleType g_103fa2bc(TY_VECTOR_DOUBLE, 16);

// @ 0x10296260 exact
extern const TupleType g_103fa2c0; const TupleType g_103fa2c0(TY_VECTOR_INT, 16);

// @ 0x10296270 exact
extern const TupleType g_103fa2b4; const TupleType g_103fa2b4(TY_VECTOR_FLOAT, 32);

// @ 0x10296280 exact
TupleType g_103fa2b0(TY_VECTOR_DOUBLE, 32);

// @ 0x10296290 exact
extern const TupleType g_103fa2ac; const TupleType g_103fa2ac(TY_VECTOR_INT, 32);
