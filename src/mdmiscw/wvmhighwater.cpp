// Register pressure of a function's local variables, block by block.
#include "bitvector.h"
#include "fleet/mdmiscw_wvm.h"

struct tagBLK_REGPRES_DATA {
    tagBV *liveIn, *liveOut;
    tagBV *use, *kill, *defined;
    tagBV *reachingIn, *reachingOut;
};
typedef void (__fastcall *RpCallback)(tagBLOCK *, Tuple *, unsigned char);

tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvCopy(tagBV *dst, tagBV *src);
unsigned long SbvCount(tagBV *bv);
unsigned char SbvTestAndSetBit(tagBV *bv, unsigned long bit);
unsigned char SbvTestAndClrBit(tagBV *bv, unsigned long bit);
int WvmTupIsRPCandidate(Tuple *t, unsigned long *index);

// @ 0x101f7f50 forced frame align pad
unsigned char WvmRPComputeHighWaterMarks(tagFUNC *func, tagBLK_REGPRES_DATA *data, RpCallback callback, unsigned char)
{
    unsigned high = 0;
    tagBLOCK *block = func->graph->firstBlock;
    tagBLOCK *last = func->graph->lastBlock;
    tagBV *live = BvAllocPbv((tagMEMPOOL)0x1d);
    live->pool = 0x1d;
    for (tagBLOCK *end = last->next; block != end; block = block->next) {
        SbvCopy(live, data[block->number].liveOut);
        unsigned count = SbvCount(live);
        if (high < count)
            high = count;
        for (Tuple *t = block->last->prev; t != block->first; t = t->prev) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            unsigned long index;
            for (Tuple *leaf = t->dst; leaf; leaf = leaf->next)
                if (WvmTupIsRPCandidate(leaf, &index) && SbvTestAndClrBit(live, index))
                    count--;
            for (Tuple *leaf = t->src; leaf; leaf = leaf->next)
                if (WvmTupIsRPCandidate(leaf, &index) && !SbvTestAndSetBit(live, index))
                    count++;
            if (high < count)
                high = count;
            if (callback)
                callback(block, t, count > 0xff ? 0xff : count);
        }
        block->pressure = count;
    }
    return high > 0xff ? 0xff : high;
}
