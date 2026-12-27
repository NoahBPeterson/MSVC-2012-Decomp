// One-word global initialisers from globregs.obj. Neither the functions nor
// their globals have public names, so both carry their addresses.
#include "startup.h"

// @ 0x10256e90 exact
TupleType g_103e7938(TY_UNSIGNED, 4);

// @ 0x10256ea0 exact
extern const TupleType g_103e7948; const TupleType g_103e7948(TY_VECTOR_DOUBLE, 16);

// @ 0x10256eb0 exact
extern const TupleType g_103e793c; const TupleType g_103e793c(TY_VECTOR_FLOAT, 32);

// @ 0x10256ec0 exact
extern const TupleType g_103e7940; const TupleType g_103e7940(TY_VECTOR_DOUBLE, 32);

// @ 0x10256ed0 exact
extern const TupleType g_103e7944; const TupleType g_103e7944(TY_VECTOR_INT, 32);
