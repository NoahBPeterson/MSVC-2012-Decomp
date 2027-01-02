// build: ltcg /Ob1
#include "tuple.h"

int SzoRemoveOpImp(Tuple *, int, TupleType *);

// Keep the use and operand live across the shift test.
__declspec(noinline) int SmdOpcodeIsShift(Tuple *t)
{
    switch (t->opcode_u32) {
    case 0x21a:
    case 0x288:
    case 0x28a:
        return 1;
    }
    return 0;
}

// @ 0x10141b80 forced 0,2,8,10,11,3,4,5,6,9,1,7; reg t ebx; swap 12
int SmdRemoveOpCausesPartialRegStall(Tuple *t)
{
    // The two out parameters share a stack word; only the size survives FindUse.
    // TupleType has a copy constructor, which a union member may not have: the word is kept as an unsigned.
    union { unsigned typeBits; Tuple *operand; };
    if (SzoRemoveOpImp(t, 0, (TupleType *)&typeBits))
        return 0;
    unsigned short size = typeBits & 0xfff;
    if (size >= 4)
        return 0;
    Tuple *use = Tuple::FindUse(t, &operand);
    if (!use)
        return 0;
    if ((use->opcode_u32 == 0x537 || use->opcode_u32 == 0x530 || SmdOpcodeIsShift(use)) &&
        operand == use->src->next)
        return 0;
    unsigned short useSize = 0xfff;
    useSize &= operand->type.bits;
    return size < useSize;
}
