// One-word global initialisers from sym.obj. Neither the functions nor
// their globals have public names, so both carry their addresses.
#include "startup.h"

// @ 0x10294e00 exact
extern const TupleType g_103f33a4; const TupleType g_103f33a4(TY_SIGNED, 4);

// @ 0x10294e10 exact
extern const TupleType g_103f33a8; const TupleType g_103f33a8(TY_VECTOR_FLOAT, 32);

// @ 0x10294e20 exact
extern const TupleType g_103f33ac; const TupleType g_103f33ac(TY_VECTOR_DOUBLE, 32);

// @ 0x10294e30 exact
extern const TupleType g_103f33b0; const TupleType g_103f33b0(TY_VECTOR_INT, 32);
