#include "tuple.h"
struct tagFUNC { char field_0[0xe8]; unsigned flags; };
extern const TupleType g_103e818c;
extern const TupleType g_103e8188;
extern const TupleType g_103e8184;
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
static __forceinline bool FitsXmm(const TupleType &type)
{
    _ReadWriteBarrier(); // Each base type test has its own size load.
    return ((unsigned short)type.bits & 0xfff) <= 16;
}

// @ 0x1017ec20 forced 0,2,4,7,8,9,11,10/1,3,5,6
void RdrSetXmmFlagsFromTuple(tagFUNC *func, Tuple *t)
{
    const TupleType &type = t->type;
    unsigned base = type.BaseType();
    if ((base == 12 && FitsXmm(type)) || (base == 13 && FitsXmm(type)) ||
        (base == 14 && FitsXmm(type)))
        func->flags |= 0x10;
    else if (TupleType::EquivType(type, g_103e8184) ||
             TupleType::EquivType(type, g_103e8188) ||
             TupleType::EquivType(type, g_103e818c))
        func->flags |= 0x20;
}
