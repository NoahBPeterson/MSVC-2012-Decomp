// Second phase of optimizing a landing pad: rebuild the available set over a range.
#include "loop.h"
#include "bitvector.h"
#include "tuple.h"
#include "context.h"
#include "func.h"

enum tagMEMPOOL;

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvCopy(tagBV *dst, tagBV *src);
void __fastcall SbvFree(tagBV *bv);
unsigned char __fastcall GoptCopyPropagation(Tuple *t);
void __fastcall GoptUpdateAvail(Tuple *t, int arg);
void __fastcall GoptOptimizeExpressionRange(Tuple *first, Tuple *last, tagFUNC *func);

// @ 0x101a65e0 forced counts entry=1000 bi@9.0=0:0:0 fill; speed off
void __fastcall LoptOptimizeLandingPadRange(Tuple *first, Tuple *last, tagLOOP *loop, tagFUNC *func)
{
    tagFUNC *f = loop->func;
    tlsContext.available = (tagBV *)f->frameOffset;
    tagBV *bv = BvAllocPbv((tagMEMPOOL)9);
    bv->pool = 9;
    SbvCopy(bv, (tagBV *)f->frameOffset);
    tlsContext.available = bv;
    Tuple *current = first;
    while (current != last->next) {
        if (current->flags & TUPLE_IS_INSTR) {
            GoptCopyPropagation(current);
            GoptUpdateAvail(current, 0);
        }
        current = current->next;
    }
    SbvFree(tlsContext.available);
    GoptOptimizeExpressionRange(first, last, func);
}
