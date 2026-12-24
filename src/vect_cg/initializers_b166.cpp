// One-word global initialisers from vect_cg.obj: TupleType constants (base type in bits 12 to 16, size in the low
// 12). Neither the functions nor their globals have public names, so both carry their addresses.
#include "tuple.h"

extern TupleType g_103f38e0, g_103f38dc, g_103f38cc, g_103f38e4, g_103f38ec;
extern TupleType g_103f38e8, g_103f38f0, g_103f38d0, g_103f38d4, g_103f38d8;

// @ 0x10295110 exact
void sub_10295110()
{
    g_103f38e0.bits = 0x5004;
}

// @ 0x10295120 exact
void sub_10295120()
{
    g_103f38dc.bits = 0x5008;
}

// @ 0x10295130 exact
void sub_10295130()
{
    // volatile for the plain store: without it the compiler clears the word with `and`.
    *(volatile unsigned *)&g_103f38cc.bits = 0;
}

// @ 0x10295140 exact
void sub_10295140()
{
    g_103f38e4.bits = 0x1004;
}

// @ 0x10295150 exact
void sub_10295150()
{
    g_103f38ec.bits = 0x1008;
}

// @ 0x10295160 exact
void sub_10295160()
{
    g_103f38e8.bits = 0x2004;
}

// @ 0x10295170 exact
void sub_10295170()
{
    g_103f38f0.bits = 0x2008;
}

// @ 0x10295180 exact
void sub_10295180()
{
    g_103f38d0.bits = 0xc020;
}

// @ 0x10295190 exact
void sub_10295190()
{
    g_103f38d4.bits = 0xd020;
}

// @ 0x102951a0 exact
void sub_102951a0()
{
    g_103f38d8.bits = 0xe020;
}
