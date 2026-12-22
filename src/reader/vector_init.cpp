#include "tuple.h"
struct tagSYM {
    int field_0[3];
    tagSYM *base;
    int field_10[6];
    int offset;
};
Tuple *RdrRevertZeroInit(Tuple *, tagSYM *, TupleType, int, int);

// @ 0x101a6760 open 92% inline: counts entry=1000 bi@1.0=0:0:0 fill and speed off restore the bottom loop test but leave the TupleType copy out of line and drop the second null check.
Tuple *RdrConstantVectorInitHelper(Tuple *t, tagSYM *base, TupleType type, int offset, int end)
{
    Tuple *last = 0;
    int size = type.bits & 0xfff;
    while (t) {
        if (offset >= end)
            break;
        if (!(t->flags & TUPLE_IS_INSTR))
            return 0;
        if (t->opcode == 0x50d)
            return RdrRevertZeroInit(t, base, type, offset, end);
        if (t->opcode != 0x510 || t->dst->kind != 2)
            return 0;
        Tuple *src = t->src;
        if (src->kind != 7 && src->kind != 8)
            return 0;
        tagSYM *sym = t->dst->sym;
        if (sym->base != base || t->type.bits != type.bits || sym->offset != offset)
            return 0;
        offset += size;
        last = t;
        t = t->next;
    }
    if (!t)
        return 0;
    return last;
}
