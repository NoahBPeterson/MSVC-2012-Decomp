// Separates the registers that an instruction's memory operands use from its own operands.
#include "tuple.h"
struct tagSYM {
    char field_0[0x18];
    Tuple *def;
    void *hash;
};
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
static __forceinline int InSigned(signed char kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
// @ 0x100b9780 forced 0,4,5,6,8,9,11,12,13,1,3,7,10,2
void Tuple::DetachInstrMemRefRegs(Tuple *t)
{
    for (Tuple *dst = t->dst; dst; dst = dst->next) {
        if (InSigned(dst->kind, 0x60))
            dst->operandFlags |= 0x8000;
    }
    Tuple *prev = 0;
    Tuple *next;
    for (Tuple *src = t->src; src; src = next) {
        next = src->next;
        if (InSigned(src->kind, 0x60))
            src->operandFlags |= 0x8000;
        if (In(src->kind, 0xffe) && src->operandFlags & 0x80) {
            prev->next = next;
            src->next = 0;
        } else {
            prev = src;
        }
    }
}
