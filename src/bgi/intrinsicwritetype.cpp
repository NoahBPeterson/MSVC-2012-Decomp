// Gives the type an intrinsic writes through its destination.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
extern TupleType g_103e79a0;
extern TupleType g_103e79a4;
extern TupleType g_103e79b0;
// @ 0x101c8690 forced 0,1,2,3,4,5,6,8,7,9,10
TupleType IntrinsicWriteType(Tuple *t)
{
    switch (t->intrinNum) {
    case 0x2b1:
    case 0x2b6:
    case 0x2b7:
    case 0x31c:
        return g_103e79a4;
    case 0x748:
        return g_103e79a0;
    }
    if ((unsigned short)t->type.bits & 0xfff)
        return t->type;
    return g_103e79b0;
}
