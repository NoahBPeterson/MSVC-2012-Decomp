// DisamRemoveConvert (globlopt.obj): a conversion between operands that are not of base type 5 whose source is
// defined by another instruction of the list: every later use of the converted symbol is replaced by a copy of the
// definition's destination, and the conversion is unlinked. A conversion without such a source becomes a move.
#include "tuple.h"
enum tagMEMPOOL { MP_HEAP = 0 };
enum { };


struct tagSYM {
    char field_0[0x18];
    Tuple *def;                             // +18 the instruction that defines the symbol
};


unsigned long MapOpcode(unsigned long op);

// The mask in a local, returned by value, keeps the full-width `and` of the original (docs/codegen.md).
static __forceinline int regKindMask(Tuple *operand)
{
    int mask = (1 << operand->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

#define BASE_TYPE(operand) (((operand)->type >> 12) & 0x1f)

// @ 0x1008b3c0 forced 0,1,19,20,2,3,4,5,18,6,7,8,9,10,11,12,13,15,16,17,14; frame align pad; cse L17#5 off
void DisamRemoveConvert(Tuple *list)
{
    Tuple *next;
    for (Tuple *i = list; i; i = next) {
        next = i->next;
        if (i->opcode != 0x514)
            continue;
        Tuple *dst = i->dst;
        if (BASE_TYPE(dst) == 5)
            continue;
        Tuple *src = i->src;
        if (BASE_TYPE(src) == 5)
            continue;
        if (!regKindMask(src) || !src->sym->def) {
            i->opcode = MapOpcode(0x510);
            continue;
        }
        Tuple *def = src->sym->def;
        if (!regKindMask(dst) || !dst->sym->def)
            continue;
        for (Tuple *j = i; j; j = j->next) {
            if (!(j->flags & TUPLE_IS_INSTR))
                continue;
            Tuple *nextUse;
            for (Tuple *use = j->src; use; use = nextUse) {
                nextUse = use->next;
                if (regKindMask(use) && use->sym->def && use->sym == dst->sym) {
                    Tuple::ReplaceSrc(j, use, Tuple::Copy(def->dst, MP_HEAP));
                    Tuple::Unlink(i);
                }
            }
        }
    }
}
