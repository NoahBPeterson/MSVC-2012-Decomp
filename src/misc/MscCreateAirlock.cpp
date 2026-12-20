#include "tuple.h"

struct tagSYMBOL;
struct tagARC;
struct tagFUNC;
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;
    Tuple *last;
    int field_24;
    char field_28[0x96];
    short field_be;
    short field_c0;
};

tagBLOCK *__fastcall FgInsertBlock(tagFUNC *, tagBLOCK *, Tuple *, Tuple *);
tagARC *__fastcall FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
Tuple *__fastcall FgMakeGoto(Tuple *, Tuple *);
tagSYMBOL *__fastcall newlabel();

// Splits a new block off in front of `block`, falls through into it, and ends the new block with a goto.
// @ 0x10044ce0 exact
tagBLOCK *__fastcall MscCreateAirlock(tagFUNC *func, tagBLOCK *block)
{
    Tuple *mark = Tuple::MakeBlock();
    Tuple::InsertBefore(block->marker, mark);
    tagBLOCK *airlock = FgInsertBlock(func, block, mark, block->marker);
    airlock->field_be = block->field_be;
    airlock->field_c0 = block->field_c0;
    FgAddArc(func, airlock, block);
    airlock->field_24 = 0;
    Tuple *label = Tuple::MakeLabel(newlabel());
    Tuple::InsertAfter(airlock->marker, label);
    label->field_28 = (int)airlock;
    FgMakeGoto(block->marker->next, airlock->last);
    return airlock;
}
