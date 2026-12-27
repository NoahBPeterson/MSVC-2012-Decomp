// build: /O2
// One-word global initialisers from intrinfo.obj: the tuple types that the file uses. Neither the functions nor their
// globals have public names, so both carry their addresses. Compiled for speed: /O1 would store the zero of
// g_103e7ed8 with a shorter "and", the original has a plain mov.
#include "startup.h"

// @ 0x10283bf0 exact
TupleType g_103e7ea0(TY_FLOAT, 4);

// @ 0x10283c00 exact
TupleType g_103e7ea4(TY_FLOAT, 8);

// @ 0x10283c10 exact
TupleType g_103e7ec0(TY_FLOAT, 10);

// @ 0x10283c20 exact
TupleType g_103e7ed8(TY_NONE, 0);

// @ 0x10283c30 exact
TupleType g_103e7eac(TY_SIGNED, 2);

// @ 0x10283c40 exact
TupleType g_103e7eb0(TY_SIGNED, 4);

// @ 0x10283c50 exact
TupleType g_103e7ecc(TY_SIGNED, 8);

// @ 0x10283c60 exact
TupleType g_103e7ea8(TY_SIGNED, 1);

// @ 0x10283c70 exact
TupleType g_103e7ec8(TY_POINTER, 8);

// @ 0x10283c80 exact
TupleType g_103e7eb4(TY_POINTER, 4);

// @ 0x10283c90 exact
TupleType g_103e7ebc(TY_UNSIGNED, 2);

// @ 0x10283ca0 exact
TupleType g_103e7ec4(TY_UNSIGNED, 4);

// @ 0x10283cb0 exact
TupleType g_103e7eb8(TY_UNSIGNED, 8);

// @ 0x10283cc0 exact
TupleType g_103e7ed4(TY_UNSIGNED, 1);
