// build: ltcg
// Whether an expression is used or defined along the flow path between two tuples.
#include "block.h"
#include "tuple.h"

struct tagARC {
    tagARC *nextOut;                        // 0
    tagARC *nextIn;                         // 4
    tagBLOCK *source;                       // 8
    tagBLOCK *destination;                  // 0xc
};

Tuple *__fastcall ItfUseOrDefInRange(Tuple *a, Tuple *b, Tuple *c);

// Its body stands in tuple/instrblock.cpp. It is here because the linked caller keeps `b` in edx over the call.
__declspec(noinline) tagBLOCK *Tuple::FindBlock(Tuple *t)
{
    do {
        if (t->kind == KIND_BLOCK)
            return (tagBLOCK *)t->field_28;
        t = t->prev;
    } while (t);
    return 0;
}

// @ 0x1015f550 forced 0,5,6,1,2,3,4
unsigned char __fastcall GoptReferencedInFlow(Tuple *a, Tuple *b, Tuple *c)
{
    tagBLOCK *blk = Tuple::FindBlock(a);
    tagBLOCK *last = Tuple::FindBlock(b);
    while (blk != last) {
        if (ItfUseOrDefInRange(a, blk->last, c))
            return 1;
        blk = blk->outgoing->destination;
        a = blk->marker;
    }
    return ItfUseOrDefInRange(a, b, c) != 0;
}
