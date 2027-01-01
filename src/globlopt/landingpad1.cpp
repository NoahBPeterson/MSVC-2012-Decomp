// First phase of optimizing a landing pad: refresh the available-expression set.
#include "loop.h"
#include "func.h"
#include "bitvector.h"
#include "tuple.h"
#include "context.h"

enum tagMEMPOOL;
struct tagGOPTLIST {
    char pad[4];
    Tuple *next;
};

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvCopy(tagBV *dst, tagBV *src);
void __fastcall SbvFree(tagBV *bv);
unsigned char __fastcall GoptCopyPropagation(Tuple *t);
void __fastcall GoptUpdateAvail(Tuple *t, int arg);
void __fastcall GoptOptimizeExpressionRange(Tuple *first, Tuple *last, tagFUNC *func);

// @ 0x10163290 forced 0,4,1,2,3,5
void __fastcall LoptOptimizeLandingPadPhase1(tagLOOP *loop, tagFUNC *func)
{
    tagFUNC *f = loop->func;
    tagBV *bv = BvAllocPbv((tagMEMPOOL)9);
    bv->pool = 9;
    SbvCopy(bv, (tagBV *)f->frameOffset);
    tlsContext.available = bv;
    for (Tuple *t = f->first_1c->next; t != f->last; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            GoptCopyPropagation(t);
            GoptUpdateAvail(t, 0);
            tlsContext.tls_de44 = 0;
        }
    }
    SbvFree(tlsContext.available);
    GoptOptimizeExpressionRange((Tuple *)f->first_1c, f->last, func);
}
