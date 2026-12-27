// build: /O2
// One-word global initialisers from getattr.obj: the tuple types that the file uses. Neither the functions nor their
// globals have public names, so both carry their addresses. Compiled for speed: /O1 would store the zero of
// g_103e7378 with a shorter "and", the original has a plain mov.
#include "startup.h"

// @ 0x10256620 exact
TupleType g_103e7374(TY_FLOAT, 4);

// @ 0x10256630 exact
extern const TupleType g_103e7398; const TupleType g_103e7398(TY_7, 0);

// @ 0x10256640 exact
extern const TupleType g_103e7378; const TupleType g_103e7378(TY_NONE, 0);

// @ 0x10256650 exact
extern const TupleType g_103e7394; const TupleType g_103e7394(TY_VOID, 0);

// @ 0x10256660 exact
extern const TupleType g_103e737c; const TupleType g_103e737c(TY_VECTOR_FLOAT, 16);

// @ 0x10256670 exact
extern const TupleType g_103e7380; const TupleType g_103e7380(TY_VECTOR_DOUBLE, 16);

// @ 0x10256680 exact
extern const TupleType g_103e7384; const TupleType g_103e7384(TY_VECTOR_INT, 16);

// @ 0x10256690 exact
extern const TupleType g_103e7388; const TupleType g_103e7388(TY_VECTOR_FLOAT, 32);

// @ 0x102566a0 exact
extern const TupleType g_103e7390; const TupleType g_103e7390(TY_VECTOR_DOUBLE, 32);

// @ 0x102566b0 exact
extern const TupleType g_103e738c; const TupleType g_103e738c(TY_VECTOR_INT, 32);
