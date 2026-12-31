#include "tuple.h"
struct tagFUNC;
struct tagARC;
struct tagSYMBOL;
struct tagBLOCK;
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
    Tuple *last;
    int field_24;
    char field_28[0x96];
    unsigned short field_be;
    unsigned short field_c0;
};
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
    airlock->field_be = block->field_be;
    airlock->field_c0 = block->field_c0;
    FgAddArc(func, airlock, block);
    airlock->field_24 = 0;
    Tuple *label = Tuple::MakeLabel(newlabel());
    Tuple::InsertAfter(airlock->first, label);
    label->bb = airlock;
    FgMakeGoto(block->first->next, airlock->last);
    return airlock;
}
