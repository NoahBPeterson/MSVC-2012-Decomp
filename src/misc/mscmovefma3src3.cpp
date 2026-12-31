// Moves an FMA3 instruction's third source before its first or second and switches to the matching opcode form.
// Whether the leaf's kind is one of the kinds in the mask.
#include "tuple.h"
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
unsigned long MapOpcode(unsigned long);
// @ 0x101d60d0 forced frame align pad
int MscMoveFMA3Src3(Tuple *t, int second)
{
    Tuple *third = t->src->next->next;
    unsigned long opcode = t->opcode_u32;
    Tuple::UnlinkSrc(t, third);
    Tuple::InsertBeforeSrc(t, second ? t->src->next : t->src, third);
    if (In(third->kind, 0x60) && !(third->operandFlags & 0x8000))
        Tuple::AppendSrcMemRefRegs(t, third);
    switch ((opcode - 0x486) % 3) {
    case 0:
        t->opcode_u32 = MapOpcode(opcode + 1);
        break;
    case 1:
        t->opcode_u32 = MapOpcode(second ? opcode - 1 : opcode + 1);
        break;
    default:
        if (!second)
            t->opcode_u32 = MapOpcode(opcode - 2);
        break;
    }
    return 1;
}
