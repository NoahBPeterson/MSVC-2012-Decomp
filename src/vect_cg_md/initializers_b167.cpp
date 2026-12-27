// Global initialisers from vect_cg_md.obj: the operand types that the vector code uses, the size in the low 12 bits and
// the base type above. Neither the functions nor their globals have public names, so both carry their addresses.
#include "startup.h"

// @ 0x10297490 exact
extern const TupleType g_103fa874; const TupleType g_103fa874(TY_FLOAT, 4);

// @ 0x102974a0 exact
TupleType g_103fa888(TY_FLOAT, 8);

// @ 0x102974b0 exact
extern const TupleType g_103fa87c; const TupleType g_103fa87c(TY_SIGNED, 4);

// @ 0x102974c0 exact
TupleType g_103fa898(TY_SIGNED, 8);

// @ 0x102974d0 exact
TupleType g_103fa894(TY_UNSIGNED, 4);

// @ 0x102974e0 exact
TupleType g_103fa89c(TY_UNSIGNED, 8);

// @ 0x102974f0 exact
TupleType g_103fa880(TY_VECTOR_FLOAT, 16);

// @ 0x10297500 exact
TupleType g_103fa878(TY_VECTOR_FLOAT, 8);

// @ 0x10297510 exact
extern const TupleType g_103fa884; const TupleType g_103fa884(TY_VECTOR_DOUBLE, 16);

// @ 0x10297520 exact
TupleType g_103fa88c(TY_VECTOR_INT, 16);

// @ 0x10297530 exact
TupleType g_103fa890(TY_VECTOR_INT, 8);
