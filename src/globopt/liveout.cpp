// Live-out bit vectors of a loop: OR in the vectors of exits out of the loop.
#include "block.h"
struct tagBV;
void __fastcall SbvFreeList(tagBV *bv);
void __fastcall SbvOr(tagBV *dst, tagBV *src);

struct tagLOOP;
struct tagARC {
    tagARC *next;                              // 0
    char pad_4[8];
    tagBLOCK *dest;                         // 0xc
};
struct BlockNode {
    tagBLOCK *block;                        // 0
    BlockNode *next;                        // 4
};
struct tagLOOP {
    char pad_0[0x24];
    BlockNode *blocks;                      // 0x24
};

// @ 0x1015d0e0 forced 0,3,4,5,6,7,8,1,2,9; frame align pad
void __fastcall GoptCalcLoopLiveOut(tagLOOP *loop, tagBV *out)
{
    SbvFreeList(out);
    BlockNode *n = loop->blocks;
    while (n) {
        tagBLOCK *blk = n->block;
        for (tagARC *a = blk->arcs; a; a = a->next) {
            tagBLOCK *d = a->dest;
            if (d->loop != loop)
                SbvOr(out, d->bv);
        }
        n = n->next;
    }
}
