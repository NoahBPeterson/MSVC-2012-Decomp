// Vector code generation, x64 machine description: the small functions.
#include "fleet/tuple_s077.h"

// A stub: the 256-bit form of this translate is the one that is used.
// @ 0x10255760 exact
Tuple *VECT_CgMdTranslateSet64(Tuple *)
{
    __debugbreak();
    __assume(0);
}

// @ 0x10254d70 exact
unsigned short VECT_CgMdGetPermuteIntrinsic(TupleType t)
{
    switch (t.bits) {
    case 0xc020: return 0x7f5;
    case 0xd020: return 0x7f6;
    default: return 0x7f7;
    }
}

void VECT_CgMdStoreNoncontiguous_i32xN(Tuple *, Tuple **, Tuple *, int);

// @ 0x102553d0 forced frame align pad
void VECT_CgMdStoreNoncontiguous_i32x4(Tuple *t, Tuple **bases, Tuple *dst)
{
    VECT_CgMdStoreNoncontiguous_i32xN(t, bases, dst, 4);
}

void VECT_CgMdStoreNoncontiguous_i32xN(Tuple *t, Tuple **bases, Tuple *dst, int n);
// The two 256-bit helpers are templates on the store/reduction function; their instantiation names are not reconstructed.
