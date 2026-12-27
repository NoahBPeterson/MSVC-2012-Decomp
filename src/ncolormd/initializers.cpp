// Global initialisers from ncolormd.obj: the TupleType constants ncolormd.obj
// keeps for itself, and the table of the type of each register class, which is
// filled from three of them. Neither the functions nor their globals have
// public names, so both carry their addresses.
#include "startup.h"

extern TupleType g_103fa330[3];                 // indexed by register class

// @ 0x10296420 exact
TupleType g_103fa324(TY_SIGNED, 8);

// @ 0x10296430 exact
TupleType g_103fa32c(TY_F, 8);

// @ 0x10296440 exact
TupleType g_103fa33c(TY_VOID, 0);

// @ 0x10296450 exact
TupleType g_103fa328(TY_VECTOR_FLOAT, 32);

// @ 0x10296460 exact
TupleType g_103fa344(TY_VECTOR_DOUBLE, 32);

// @ 0x10296470 exact
TupleType g_103fa340(TY_VECTOR_INT, 32);

// @ 0x10296480 exact
void sub_10296480()
{
    g_103fa330[0] = g_103fa324;
    g_103fa330[1] = g_103fa328;
    g_103fa330[2] = g_103fa32c;
}
