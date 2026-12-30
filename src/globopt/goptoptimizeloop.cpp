// Optimizes a loop and brings the available expressions after it up to date when they changed.
#include "bitvector.h"

struct tagFUNC;
struct tagBLOCK { tagBLOCK *next; char field_4[0x50]; tagBV *available; char field_58[0x60]; int order; };
struct tagLOOP { tagLOOP *inner; char field_4[0xc]; tagBLOCK *before; tagBLOCK *head; tagBLOCK *tail; tagBLOCK *after; };
tagBV *GoptCountLoopAvailOut(tagLOOP *);
tagBLOCK *LoptGetLastBlock(tagLOOP *);
tagBV *SbvCreateFrom(tagBV *);
void GoptOptimizeLoopHelper(tagLOOP *, tagFUNC *);
void GdfAvailableExpressions(tagBLOCK *, tagBLOCK *);
void SbvMinus(tagBV *, tagBV *);
void SbvFree(tagBV *);
void GdfUpdateRangeAvail(tagBLOCK *, tagBLOCK *);
// @ 0x1015c3a0 forced 0,2,17,1,3,5,7,8,9,10,6,11,12,13,15,16,14,4; frame align on
void GoptOptimizeLoop(tagLOOP *loop, tagFUNC *func)
{
    tagLOOP *inner = loop->inner;
    tagBV *counted = 0;
    tagBV *available = 0;
    if (inner) {
        counted = GoptCountLoopAvailOut(loop);
        available = SbvCreateFrom(LoptGetLastBlock(loop)->available);
    }
    GoptOptimizeLoopHelper(loop, func);
    if (!inner)
        return;
    tagBLOCK *first = loop->before;
    if (!first)
        first = loop->head;
    GdfAvailableExpressions(first, LoptGetLastBlock(loop));
    tagBV *now = GoptCountLoopAvailOut(loop);
    SbvMinus(counted, now);
    int changed;
    if (counted->head) {
        changed = 1;
    } else {
        SbvMinus(available, LoptGetLastBlock(loop)->available);
        changed = available->head != 0;
    }
    SbvFree(now);
    SbvFree(counted);
    SbvFree(available);
    if (changed) {
        first = loop->after ? loop->after : loop->tail->next;
        while (inner->inner)
            inner = inner->inner;
        tagBLOCK *last = inner->after ? inner->after : inner->tail;
        if (first->order <= last->order)
            GdfUpdateRangeAvail(first, last);
    }
}
