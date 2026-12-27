// build: ltcg
// Whether a label tuple can be removed.
#include "tuple.h"
#include "accessors.h"
#include "context.h"

CHECKED_READ(kind)
CHECKED_READ(flags)

#pragma pack(push, 1)
struct BlockBits {
    char pad[0x3f];
    int field_3f;
    char pad2[4];
    unsigned char flags;
};
#pragma pack(pop)

struct LabelMarker {
    int field_0, code;
};

// Both searches leave the zero in edx live across the call.
__declspec(noinline) Tuple *Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & TUPLE_IS_INSTR)
            return t;
    return 0;
}

__declspec(noinline) Tuple *Tuple::FindPrevInstr(Tuple *t)
{
    for (t = t->prev; t; t = t->prev)
        if (t->flags & TUPLE_IS_INSTR)
            return t;
    return 0;
}

// @ 0x10048d50 forced 0,11,14,15,12,13/1,2,3,4,5,6,7,8,9,10
unsigned char __fastcall FgCanRemoveLabel(Tuple *t)
{
    CContext *state = &tlsContext;     // first: the zero of result then takes edx after the thread index has left it
    unsigned char result = 0;
    if (state->profileMode == 2 && tlsContext.tls_10748) {
        Tuple *prev = Tuple::FindPrevInstr(t);
        if (prev && Read_kind(prev) == 0x14 && prev->opcode == 0x58f &&
            ((LabelMarker *)prev->field_28)->code == 0xf)
            return 0;
        Tuple *next = Tuple::FindNextInstr(t);
        if (next && Read_kind(next) == 0x14 && next->opcode == 0x58f &&
            ((LabelMarker *)next->field_28)->code == 0x10)
            return 0;
    }
    BlockBits *block = (BlockBits *)t->field_2c;
    if (!block->field_3f && !(Read_flags(block) & 1))
        result = 1;
    return result;
}
