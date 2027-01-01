#include "block.h"
#include "tuple.h"
struct tagFUNC;
struct tagARC;
struct tagSYMBOL;
tagBLOCK *FgInsertBlock(tagFUNC *func, tagBLOCK *after, Tuple *first, Tuple *last);
tagARC *FgAddArc(tagFUNC *func, tagBLOCK *from, tagBLOCK *to);
tagSYMBOL *newlabel();
Tuple *FgMakeGoto(Tuple *label, Tuple *where);

// Puts an empty block in front of a block, with a branch to it.
// @ 0x10044ce0 exact
tagBLOCK *MscCreateAirlock(tagFUNC *func, tagBLOCK *block)
{
    Tuple *t = Tuple::MakeBlock();
    Tuple::InsertBefore(block->first, t);
    tagBLOCK *airlock = FgInsertBlock(func, block, t, block->first);
    airlock->loopDepth = block->loopDepth;
    airlock->field_c0 = block->field_c0;
    FgAddArc(func, airlock, block);
    airlock->generated = 0;
    Tuple *label = Tuple::MakeLabel(newlabel());
    Tuple::InsertAfter(airlock->first, label);
    label->bb = airlock;
    FgMakeGoto(block->first->next, airlock->last);
    return airlock;
}
