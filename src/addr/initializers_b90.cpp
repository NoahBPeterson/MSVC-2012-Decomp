// One-word global initialisers from addr.obj: TupleType constants. Neither the
// functions nor their globals have public names, so both carry their addresses.
#include "tuple.h"

extern TupleType g_103fa5ac, g_103fa5b0;

// @ 0x10296b80 exact
void sub_10296b80()
{
    g_103fa5ac.bits = 0x1008;
}

// @ 0x10296b90 exact
void sub_10296b90()
{
    g_103fa5b0.bits = 0x1001;
}
