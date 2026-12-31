// Whether a tuple can be moved back to an earlier one without crossing a use or definition on any path.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
union tagYMMVALTYPE { unsigned words[8]; };
enum TyBaseType { TY_NONE };
enum TyFEAlign { TY_ALIGN };
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9[0x17];
    unsigned number;
};
struct tagEDGE {
    tagEDGE *next;
    int field_4;
    int field_8;
    tagBLOCK *block;
};
struct tagBLOCK {
    int field_0;
    tagBLOCK *next;
    int field_8;
    tagEDGE *preds;
    int field_10;
    int field_14;
    unsigned flags;
    Tuple *first;
    Tuple *last;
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
    for (tagBLOCK *b = block->next; b; b = b->next)
        b->flags &= ~0x100000;
    to->blk->flags |= 0x100000;
    for (tagEDGE *e = from->blk->preds; e; e = e->next)
        if (!(e->block->flags & 0x100000) && !PpCanPropagateBackwardStep(t, e->block, ItfUseOrDefInRange))
            return 0;
    return 1;
}
