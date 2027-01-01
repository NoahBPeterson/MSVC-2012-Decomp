// Avoiding lousy loads in loops, for the global-register pass.
#include "loop.h"
#include "bitvector.h"
#include "context.h"
#include "block.h"

enum tagMEMPOOL { tagMEMPOOL_9 = 9 };
struct tagFUNC;

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvFree(tagBV *bv);
void __fastcall SbvFreeList(tagBV *bv);
void __fastcall SbvOr(tagBV *dst, tagBV *src);
void __fastcall SbvMinus(tagBV *dst, tagBV *src);
void __fastcall SbvAnd(tagBV *dst, tagBV *src);

static __forceinline tagBV *NewLoopSet()
{
    tagBV *set = BvAllocPbv(tagMEMPOOL_9);
    set->pool = tagMEMPOOL_9;
    return set;
}

// @ 0x1016b740 forced 0,11,12,1,3,4,5,6,7,8,9,10,2; frame align on
void __fastcall GrgAvoidLousyLoadsInLoops(tagFUNC *func, tagLOOP *loop)
{
    tagBV *seen = NewLoopSet();
    tagBV *loads = NewLoopSet();
    for (; loop; loop = loop->next) {
        if (loop->child)
            GrgAvoidLousyLoadsInLoops(func, loop->child);
        if (loop->flags_4c & 1)
            continue;
        SbvFreeList(seen);
        SbvFreeList(loads);
        tagBLOCK *stop = loop->head->prev;
        for (tagBLOCK *b = loop->tail; b != stop; b = b->prev) {
            SbvOr(seen, b->field_2c);
            SbvOr(seen, b->field_30);
            SbvOr(loads, b->field_34);
        }
        SbvMinus(loads, seen);
        SbvAnd(loads, tlsContext.tls_df28);
        if (loads->head)
            SbvOr(loop->head->field_34, loads);
    }
    SbvFree(seen);
    SbvFree(loads);
}
