#include "tuple.h"

unsigned long MapOpcode(unsigned long);

// @ 0x101b0c10 exact
void __fastcall FactPushDownMask(Tuple *t, __int64 mask)
{
    Tuple *outer = t->src;
    Tuple *first = outer->next;
    Tuple *second = outer->src->next;
    Tuple::UnlinkSrc(t, first);
    Tuple::UnlinkSrc(outer, second);
    // field_28/field_2c hold one 64-bit mask
    *(__int64 *)&first->field_28 = mask;
    Tuple::AppendSrc(t, second);
    Tuple::AppendSrc(outer, first);
    t->opcode = MapOpcode(outer->opcode);
    outer->opcode = MapOpcode(0x531);
}
