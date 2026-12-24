// SmdDeleteHalfInit: drops the assignment that half-initialises a register.
#include "tuple.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagSYM {
    char field_0[0x18];
    Tuple *def;              // 0x18
    char field_1c[0xc];
    int field_28;            // 0x28
    char field_2c[0xd];
    unsigned char field_39;  // 0x39
};

// The assertion keeps the load of the kind apart from its test.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline int IsRegKind(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10143120 forced 0,1,17,2,3,4/5,6,7,8,9,10,11,12,13,14,15,16; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align pad; reg _src$1 esi; reg _result$1 edi
Tuple *__fastcall SmdDeleteHalfInit(Tuple *t)
{
    Tuple *src = t->src;
    Tuple *result = t->prev;
    if (!src)
        return result;
    for (src = src->next; src && (src->operandFlags & 0x80); src = src->next)
        ;
    if (!src)
        return result;
    if (!IsRegKind(src))
        return result;
    tagSYM *sym = src->sym;
    if (!sym->def)
        return result;
    if (0x40 - sym->field_39 > 8)
        return result;
    Tuple *dst = t->dst;
    if (dst->kind != 1)
        return result;
    if (dst->sym->field_28 != 0)
        return result;
    if (dst->field_28 != src->field_28)
        return result;
    _ReadWriteBarrier(); // the original reads sym->def a second time
    Tuple *def = sym->def;
    if (def->opcode != 0x510)
        return result;
    if (KindOf(def->src) != 7)
        return result;
    if (def->dst->sym->field_28 != 0)
        return result;
    if (def == result)
        result = def->prev;
    Tuple::Remove(def, 0);
    Tuple::RemoveSrc(t, src);
    return result;
}
