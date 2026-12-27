// build: ltcg
// RgnSetRegionBlock (rgn.obj). The whole-program link knows that Tuple::set_region leaves ecx (the tuple) alone, so
// the walk keeps the tuple in ecx over the call; the body below is the real set_region (tupleGetSet/region.cpp,
// 0x1004d720), which does the same.
#include "tuple.h"
#include "context.h"

__declspec(noinline) void Tuple::set_region(tagREGION *region)
{
    block = (tagBLOCK *)(tlsContext.managed ? 0 : region);
}

struct RgnList { char pad[4]; Tuple *head; };
struct tagBLOCK { char pad[0x1c]; RgnList *list; Tuple *end; };

// Every instruction and every label of the block goes into the region.
// @ 0x101e45b0 exact
void __fastcall RgnSetRegionBlock(tagBLOCK *block, tagREGION *region)
{
    for (Tuple *t = block->list->head; t != block->end; t = t->next) {
        if ((t->flags & TUPLE_IS_INSTR) || t->kind == KIND_LABEL)
            t->set_region(region);
    }
}
