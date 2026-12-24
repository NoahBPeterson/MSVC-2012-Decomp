// Global initialisers from btopt.obj: each sets one of the module's TupleType constants.
// Neither the functions nor the constants have public names, so they carry their addresses.
#include "tuple.h"

extern TupleType g_103e7914, g_103e7918;

// @ 0x10256e00 exact
void sub_10256e00()
{
    g_103e7914.bits = 0x2004;
}

// @ 0x10256e10 exact
void sub_10256e10()
{
    g_103e7918.bits = 0x2008;
}
