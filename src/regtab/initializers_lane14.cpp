// One-word global initialisers from regtab.obj. Neither the functions nor
// their globals have public names, so both carry their addresses. g_103ea52c is
// compared with symbol types (required_subreg.cpp); the others look alike.
#include "startup.h"

// @ 0x10294c70 exact
TupleType g_103ea50c(TY_VECTOR_FLOAT, 8);

// @ 0x10294c80 exact
TupleType g_103ea504(TY_VECTOR_DOUBLE, 16);

// @ 0x10294c90 exact
TupleType g_103ea510(TY_VECTOR_DOUBLE, 8);

// @ 0x10294ca0 exact
TupleType g_103ea508(TY_VECTOR_INT, 16);

// @ 0x10294cb0 exact
TupleType g_103ea51c(TY_VECTOR_INT, 4);

// @ 0x10294cc0 exact
TupleType g_103ea514(TY_VECTOR_INT, 8);

// @ 0x10294cd0 exact
TupleType g_103ea4fc(TY_VECTOR_FLOAT, 32);

// @ 0x10294ce0 exact
extern const TupleType g_103ea52c; const TupleType g_103ea52c(TY_VECTOR_DOUBLE, 32);
