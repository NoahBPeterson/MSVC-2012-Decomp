// build: ltcg
// Conversion removal needs the same translation unit as FindLeafPrev.
#include "tuple.h"

// FindLeafPrev must be in this translation unit so the call is inlined.
Tuple *Tuple::FindLeafPrev(Tuple *list, Tuple *leaf)
{
    Tuple *prev = 0;
    while (list && list != leaf) { prev = list; list = list->next; }
    return prev;
}

// @ 0x101de0e0 exact
void __fastcall OptRemoveCvt(Tuple *instr, Tuple *other)
{
    Tuple *prev = Tuple::FindLeafPrev(instr->src, other);
    Tuple::UnlinkSrc(instr, other);
    Tuple *saved = other->src;
    other->src = 0;
    if (prev)
        Tuple::InsertAfterLeaf(instr, prev, saved);
    else {
        saved->next = instr->src;
        instr->src = saved;
    }
    Tuple::Free(other);
}
