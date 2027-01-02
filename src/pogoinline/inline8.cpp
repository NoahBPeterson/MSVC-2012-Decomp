// PGO inlining analysis (continued).
#include "fleet/pogoinline_s056.h"

// The successor list hanging off a block: the block pointer is at +8.
struct tagSuccEdge {
    char pad0[4];
    tagSuccEdge *next;                              // +4
    tagBLOCK *block;                                // +8
};

// What a block's field_24 leads to: where its pair of arcs starts in a function shape's bit vector.
struct ShapeArcs {
    char pad_0[8];
    int firstBit;                                   // +8
    char pad_c[8];
    unsigned char index;                            // +0x14
};
struct ShapeBranch {
    char pad_0[8];
    ShapeArcs *arcs;                                // +8
};

static __forceinline int IsNext(tagBLOCK *pred, tagBLOCK *b)
{
    int same = pred->next == b;
    __assume(pred != 0); // Behind the comparison: keeps its result a value of its own.
    return same;
}

void __fastcall SbvClrBit(tagBV *, unsigned long);

// @ 0x10211050 exact
void __fastcall PogoInlinePruneArcsFromShape(tagBLOCK *b, tagBV *bv)
{
    for (tagSuccEdge *e = (tagSuccEdge *)b->incoming; e; e = e->next) {
        tagBLOCK *pred = e->block;
        if (pred->flags & 1) {
            ShapeArcs *arcs = ((ShapeBranch *)pred->field_24)->arcs;
            int bit = arcs->firstBit + arcs->index * 2;
            SbvClrBit(bv, (unsigned long)(bit + IsNext(pred, b)));
        }
    }
    b->flags = b->flags | 1;
    PogoInlineMarkPtInlSuccs(b);
}
