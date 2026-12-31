// Whether a tuple can be moved back to an earlier one without crossing a use or definition on any path.
#include "block.h"
#include "symbol.h"
#include "tuple.h"
union tagYMMVALTYPE { unsigned words[8]; };
enum TyBaseType { TY_NONE };
enum TyFEAlign { TY_ALIGN };
struct tagARC {
    tagARC *next;
    int field_4;
    int field_8;
    tagBLOCK *block;
};
Tuple *ItfUseOrDefInRange(Tuple *, Tuple *, Tuple *);
int PpCanPropagateBackwardStep(Tuple *, tagBLOCK *, Tuple *(*)(Tuple *, Tuple *, Tuple *));
// @ 0x10185b60 forced 0,1,14/2,4,5,6,7,8,9,10,11,12,13,3
int PpCanPropagateBackward(Tuple *t, Tuple *to, Tuple *from, Tuple *start, Tuple *(*check)(Tuple *, Tuple *, Tuple *))
{
    tagBLOCK *block = to->blk;
    if (from->blk == block)
        return !ItfUseOrDefInRange(start, to->def, t);
    if (ItfUseOrDefInRange(start, from->blk->last, t))
        return 0;
    if (ItfUseOrDefInRange(block->first, to->def, t))
        return 0;
    for (tagBLOCK *b = block->next_4; b; b = b->next_4)
        b->flags &= ~0x100000;
    to->blk->flags |= 0x100000;
    for (tagARC *e = from->blk->preds_c; e; e = e->next)
        if (!(e->block->flags & 0x100000) && !PpCanPropagateBackwardStep(t, e->block, ItfUseOrDefInRange))
            return 0;
    return 1;
}
