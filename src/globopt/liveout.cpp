// Live-out bit vectors of a loop: OR in the vectors of exits out of the loop.
#include "arc.h"
#include "loop.h"
#include "block.h"
struct tagBV;
void __fastcall SbvFreeList(tagBV *bv);
void __fastcall SbvOr(tagBV *dst, tagBV *src);

// @ 0x1015d0e0 forced 0,3,4,5,6,7,8,1,2,9; frame align pad
void __fastcall GoptCalcLoopLiveOut(tagLOOP *loop, tagBV *out)
{
    SbvFreeList(out);
    tagBLOCKLIST *n = loop->exits;
    while (n) {
        tagBLOCK *blk = n->block;
        for (tagARC *a = blk->arcs; a; a = a->nextOut) {
            tagBLOCK *d = a->destination;
            if (d->loop != loop)
                SbvOr(out, d->bv);
        }
        n = n->next;
    }
}
