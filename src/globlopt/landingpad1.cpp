// First phase of optimizing a landing pad: refresh the available-expression set.
#include "tuple.h"
#include "context.h"

struct tagBV {
    char pad[4];
    unsigned char field_4;
};
enum tagMEMPOOL;
struct tagGOPTLIST {
    char pad[4];
    Tuple *next;
};
struct tagFUNC {
    char pad[0x1c];
    tagGOPTLIST *first;
    Tuple *last;
    char pad2[0x2c];
    tagBV *field_50;
};
struct tagLOOP {
    char pad[0x10];
    tagFUNC *func;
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
    bv->field_4 = 9;
    SbvCopy(bv, f->field_50);
    tlsContext.available = bv;
    for (Tuple *t = f->first->next; t != f->last; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            GoptCopyPropagation(t);
            GoptUpdateAvail(t, 0);
            tlsContext.tls_de44 = 0;
        }
    }
    SbvFree(tlsContext.available);
    GoptOptimizeExpressionRange((Tuple *)f->first, f->last, func);
}
