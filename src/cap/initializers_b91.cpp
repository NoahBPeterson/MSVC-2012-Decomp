// Global initialisers from cap.obj: each sets one of the module's TupleType constants.
// Neither the functions nor the constants have public names, so they carry their addresses.
#include "tuple.h"

extern TupleType g_103fa348, g_103fa34c;

// @ 0x102964a0 exact
void sub_102964a0()
{
    g_103fa348.bits = 0x2008;
}

// @ 0x102964b0 exact
void sub_102964b0()
{
    g_103fa34c.bits = 0x8000;
}
