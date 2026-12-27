// One-word global initialisers from vect.obj: the tuple types the vectoriser compares with (the base type in bits
// 12..16, the size in bytes below). Neither the functions nor the globals have public names.
#include "startup.h"

// @ 0x10295060 exact
TupleType g_103f38c4(TY_FLOAT, 4);

// @ 0x10295070 exact
TupleType g_103f38c8(TY_FLOAT, 8);

// @ 0x10295080 exact
TupleType g_103f38b8(TY_NONE, 0);

// @ 0x10295090 exact
TupleType g_103f38a0(TY_SIGNED, 4);

// @ 0x102950a0 exact
extern const TupleType g_103f38bc; const TupleType g_103f38bc(TY_SIGNED, 8);

// @ 0x102950b0 exact
TupleType g_103f38a8(TY_UNSIGNED, 4);
