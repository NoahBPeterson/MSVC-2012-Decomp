// Turns a shift left of a value that was shifted right by the same constant into an `and` with a mask.
#include "immediates_b263.h"

// @ 0x1019a890 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,20,21,22,23,24,25,26,27,34,35,28,29,30,31,32,33/19; cse L22#7 off; cse L22#6 off; reg _dst$1 edi; reg _src$1 esi; frame align pad
int PpSsaShl(Tuple *t, Tuple **out)
{
    Tuple *dst = t->dst;
    if (!IsReg(dst))
        return 0;
    Tuple *src = t->src;
    if (!IsReg(src))
        return 0;
    if (RegOf(dst)->base != RegOf(src)->base)
        return 0;
    if (!IsIntConst(NextOf(src)))
        return 0;
    Tuple *count = NextOf(src);
    // Three tests with a return each: that gives the original's order of the two jumps after each compare.
    if (count->value < 0)
        return 0;
    if (RereadValue(count) >= t->type.Size() * 8)
        return 0;
    if (NextOf(src)->value > 0x1f)
        return 0;
    if (UseCount(FlagsOf(t)))
        return 0;
    if (!HasDef(src))
        return 0;
    Tuple *shift = DefOf(src);
    if (!shift || shift->opcode != 0x21a && shift->opcode != 0x28a)
        return 0;
    Tuple *value = shift->src;
    if (!IsIntConst(NextOf(value)) || ValueOf(NextOf(value)) != NextOf(src)->value)
        return 0;
    if (UseCount(FlagsOf(shift)))
        return 0;
    if (UseCount(shift->dst) != 1)
        return 0;
    t->opcode = MapOpcode(0xa);
    PpSsaTupReplaceSrc(t, src, shift->src);
    PpSsaTupRemove(shift);
    Tuple::ReplaceSrc(t, t->src->next, Tuple::MakeIntConst(t->type, (__int64)-1 << ValueOf(t->src->next)));
    *out = t;
    return 1;
}
