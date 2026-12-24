// One-word global initialisers from ecg.obj: the state of the invasion analysis. Neither the
// functions nor their globals have public names, so both carry their addresses.
#include "tuple.h"

struct tagBV;
// Every store has to stay a plain `mov` of a constant, as in the original.
extern tagBV *volatile g_103e7298;
extern tagBV *volatile g_103e729c;
extern tagBV *volatile g_103e72a0; // entry points
extern tagBV *volatile g_103e7294; // escaping types
extern tagBV *volatile g_103e7290; // invading types
extern tagBV *volatile g_103e72a4; // address-taken functions
extern tagBV *volatile g_103e728c; // functions already visited
extern volatile unsigned __int64 g_103e72a8; // analysis complexity
extern volatile unsigned g_103e72b0; // generation counter
extern TupleType g_103e72b4; // type of the size constants of virtual calls

// @ 0x10256280 exact
void sub_10256280()
{
    g_103e7298 = 0;
}

// @ 0x10256290 exact
void sub_10256290()
{
    g_103e729c = 0;
}

// @ 0x102562a0 exact
void sub_102562a0()
{
    g_103e72a0 = 0;
}

// @ 0x102562b0 exact
void sub_102562b0()
{
    g_103e7294 = 0;
}

// @ 0x102562c0 exact
void sub_102562c0()
{
    g_103e7290 = 0;
}

// @ 0x102562d0 exact
void sub_102562d0()
{
    g_103e72a4 = 0;
}

// @ 0x102562e0 exact
void sub_102562e0()
{
    g_103e72a8 = 0;
}

// @ 0x10256300 exact
void sub_10256300()
{
    g_103e728c = 0;
}

// @ 0x10256310 exact
void sub_10256310()
{
    g_103e72b0 = 0;
}

// @ 0x10256320 exact
void sub_10256320()
{
    g_103e72b4.bits = 0x1004;
}
