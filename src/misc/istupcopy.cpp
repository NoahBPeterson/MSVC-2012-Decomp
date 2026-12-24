// Is this instruction a plain copy of its source, one that keeps the whole value? (misc.obj)
#include "tuple.h"

extern const TupleType g_103e7370, g_103e736c, g_103e7368;

static __forceinline const TupleType &typeOf(Tuple *t)
{
    __assume(t != 0);
    return t->type;
}

// A vector type, or one of the base types 12 to 14 when it fits an XMM register.
static __forceinline bool isVectorType(const TupleType &type)
{
    return TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) ||
           TupleType::EquivType(type, g_103e7368) ||
           (((type.bits >> 12) & 0x1f) == 12 && ((unsigned short)type.bits & 0xfff) <= 16) ||
           (((type.bits >> 12) & 0x1f) == 13 && ((unsigned short)type.bits & 0xfff) <= 16) ||
           (((type.bits >> 12) & 0x1f) == 14 && ((unsigned short)type.bits & 0xfff) <= 16);
}

// @ 0x10067fe0 forced 0,1,2,3,33,4,5,6,7,8,9,10,11,30,34,31,32~,12,13,14,15,17,19,20,21,22,23,24,26,28,29/16,18,25,27
int MscIsTupCopy(Tuple *t, int)
{
    switch ((unsigned)t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x344: case 0x345:
        return 1;
    case 0x32b:
        return 1;
    case 0x151: case 0x33c:
        if (!isVectorType(typeOf(t->src)) || !isVectorType(typeOf(t->dst)))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        if (((unsigned short)typeOf(t).bits & 0xfff) < 16)
            return 1;
        break;
    }
    return 0;
}
