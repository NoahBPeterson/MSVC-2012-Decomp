// One-word global initialisers from intrinfo.obj: each stores one operand type, the size in the low 12 bits and
// the base type above. Neither the functions nor their globals have public names, so both carry their addresses.
#include "startup.h"

// @ 0x10283cd0 exact
TupleType g_103e7ed0(TY_VOID, 0);

// @ 0x10283ce0 exact
TupleType g_103e7ee0(TY_VECTOR_FLOAT, 16);

// @ 0x10283cf0 exact
TupleType g_103e7ee4(TY_VECTOR_DOUBLE, 16);

// @ 0x10283d00 exact
TupleType g_103e7edc(TY_VECTOR_INT, 16);

// @ 0x10283d10 exact
TupleType g_103e7ee8(TY_VECTOR_FLOAT, 32);

// @ 0x10283d20 exact
TupleType g_103e7ef0(TY_VECTOR_DOUBLE, 32);

// @ 0x10283d30 exact
TupleType g_103e7eec(TY_VECTOR_INT, 32);
