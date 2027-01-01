// The nearest dominator of a block, as the global-register pass looks for it.
#include "block.h"

struct tagBV;
struct tagARC;

// An operand node: its kind at +0xc, the operand it wraps at +0x18, a record at +0x30 whose field_4 is tested.
struct DomOperand;
struct DomRecord {
    int field_0;
    int field_4;
};
struct DomOperand {
    char pad_0[0xc];
    unsigned char kind;                         // 0xc
    char pad_d[0xb];
    DomOperand *inner;                          // 0x18
    char pad_1c[0x14];
    DomRecord *record;                          // 0x30
};
struct DomInstr {
    char pad_0[0x18];
    DomOperand *operand;                        // 0x18
};


// An arc: its target block at +8, whose +0x9c is a set of block numbers.
struct DomBlock {
    char pad_0[0x9c];
    tagBV *set;                                 // 0x9c
};
struct tagARC {
    char pad_0[8];
    DomBlock *block;                            // 0x8
};

void __fastcall FbvAnd(tagBV *a, tagBV *b);
unsigned long __fastcall FbvNext(tagBV *bv);

// @ 0x10053cc0 forced 0,1,2,3,5,6,7,8,9,10,13,14,4,11,12
tagBLOCK *__fastcall GrgFindNearestDominator(tagBV *bv, tagBLOCK *block, tagARC *arc)
{
    unsigned long last = (unsigned long)-1;
    FbvAnd(bv, arc->block->set);
    for (unsigned long n = FbvNext(bv); n != (unsigned long)-1; n = FbvNext(0))
        last = n;
    if ((int)last >= block->number)
        return 0;
    tagBLOCK *dom;
    for (dom = block->prev; dom; dom = dom->prev)
        if (dom->number == (int)last)
            break;
    DomOperand *op = ((DomInstr *)dom->last)->operand;
    if (op->kind == 0x11 && op->inner->kind == 0x19 && op->record->field_4)
        dom = dom->prev;
    return dom;
}
