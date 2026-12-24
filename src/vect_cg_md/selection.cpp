#include "tuple.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct VectorOptions {
    char field_0[0x20];
    unsigned flags;
};
extern __declspec(thread) VectorOptions *tls_dccc;

// @ 0x101a68f0 forced 0,1,3,4,2
bool VECT_CgMdTranslationRequired(Tuple *t)
{
    unsigned char kind = t->kind;
    _ReadWriteBarrier(); // Keep the kind load in al.
    if (kind != 0x12 || t->intrinNum != 0xc09)
        return false;
    return true;
}

// @ 0x10174fe0 forced 0,1,4,5,2,3
bool VECT_CgMdUseSetIntrinsic(Tuple *t, Tuple *operand)
{
    if ((t->opcode == 0x530 || t->opcode == 0x537) && operand == t->src->next)
        return true;
    return false;
}

static __forceinline unsigned short sizeOf(const TupleType &type)
{
    return (unsigned short)type.bits & 0xfff;
}

// @ 0x101772e0 forced 0,4,5/1,2,3
bool VECT_CgMdUseReciprocal(Tuple *t)
{
    return !(tls_dccc->flags & 0x1000) && t->type.BaseType() == 5 && sizeOf(t->type) == 4;
}
