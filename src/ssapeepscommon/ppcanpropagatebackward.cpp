// Whether a tuple can be moved back to an earlier one without crossing a use or definition on any path.
#include "arc.h"
#include "block.h"
#include "symbol.h"
#include "tuple.h"
union tagYMMVALTYPE { unsigned words[8]; };
enum TyBaseType { TY_NONE };
enum TyFEAlign { TY_ALIGN };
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
    for (tagBLOCK *b = block->prev; b; b = b->prev)
        b->flags &= ~0x100000;
    to->blk->flags |= 0x100000;
    for (tagARC *e = from->blk->preds_c; e; e = e->nextOut)
        if (!(e->destination->flags & 0x100000) && !PpCanPropagateBackwardStep(t, e->destination, ItfUseOrDefInRange))
            return 0;
    return 1;
}
