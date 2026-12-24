// One-word global initialisers from vect.obj: TupleType constants. The last three
// are the ones good_candidate.cpp compares a type with. Neither the functions
// nor their globals have public names, so both carry their addresses.
#include "tuple.h"

extern TupleType g_103f38c0, g_103f38a4, g_103f38ac, g_103f38b0, g_103f38b4;

// @ 0x102950c0 exact
void sub_102950c0()
{
    g_103f38c0.bits = 0x2008;
}

// @ 0x102950d0 exact
void sub_102950d0()
{
    g_103f38a4.bits = 0x8000;
}

// @ 0x102950e0 exact
void sub_102950e0()
{
    g_103f38ac.bits = 0xc020;
}

// @ 0x102950f0 exact
void sub_102950f0()
{
    g_103f38b0.bits = 0xd020;
}

// @ 0x10295100 exact
void sub_10295100()
{
    g_103f38b4.bits = 0xe020;
}
