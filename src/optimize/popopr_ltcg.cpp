// build: ltcg
// OptPopOpr (optimize.obj), moved from optimize/opt.cpp. The whole-program link knows that FindLeafPrev leaves its
// second argument in edx, so the original passes the leaf on to UnlinkSrc without saving it. The walk below is the
// body of tuple/list.cpp (0x1004cd00).
#include "tuple.h"

__declspec(noinline) Tuple *Tuple::FindLeafPrev(Tuple *list, Tuple *leaf)
{
    Tuple *prev = 0;
    while (list && list != leaf) {
        prev = list;
        list = list->next;
    }
    return prev;
}

// @ 0x101ddd50 forced frame align pad
void __fastcall OptPopOpr(Tuple *instr, Tuple *leaf, Tuple *newLeaf)
{
    if (instr) {
        Tuple *prev = Tuple::FindLeafPrev(instr->src, leaf);
        Tuple::UnlinkSrc(instr, leaf);
        if (prev)
            Tuple::InsertAfterLeaf(instr, prev, newLeaf);
        else {
            newLeaf->next = instr->src;
            instr->src = newLeaf;
        }
    }
}
