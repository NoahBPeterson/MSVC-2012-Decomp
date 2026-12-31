#include "tuple.h"
extern TupleType g_103f38dc;
extern TupleType g_103f38e0;
extern TupleType g_103f38e4;

// The scalar type behind a vector type.
// @ 0x10176980 forced 0,1,3,5,4,2
TupleType VECT_CgUnvectorizeType(TupleType type)
{
    switch ((type.bits >> 12) & 0x1f) {
    case 13:
        return g_103f38dc;
    case 12:
        return g_103f38e0;
    default:
        return g_103f38e4;
    }
}
