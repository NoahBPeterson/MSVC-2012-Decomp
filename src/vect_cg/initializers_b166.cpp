// One-word global initialisers from vect_cg.obj: TupleType constants (base type in bits 12 to 16, size in the low
// 12). Neither the functions nor their globals have public names, so both carry their addresses.
#include "startup.h"

extern TupleType g_103f38cc;

// @ 0x10295110 exact
TupleType g_103f38e0(TY_FLOAT, 4);

// @ 0x10295120 exact
TupleType g_103f38dc(TY_FLOAT, 8);

// @ 0x10295130 exact
void sub_10295130()
{
    // volatile for the plain store: without it the compiler clears the word with `and`.
    *(volatile unsigned *)&g_103f38cc.bits = 0;
}

// @ 0x10295140 exact
TupleType g_103f38e4(TY_SIGNED, 4);

// @ 0x10295150 exact
TupleType g_103f38ec(TY_SIGNED, 8);

// @ 0x10295160 exact
TupleType g_103f38e8(TY_UNSIGNED, 4);

// @ 0x10295170 exact
TupleType g_103f38f0(TY_UNSIGNED, 8);

// @ 0x10295180 exact
TupleType g_103f38d0(TY_VECTOR_FLOAT, 32);

// @ 0x10295190 exact
TupleType g_103f38d4(TY_VECTOR_DOUBLE, 32);

// @ 0x102951a0 exact
TupleType g_103f38d8(TY_VECTOR_INT, 32);
