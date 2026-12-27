// Second phase of optimizing a landing pad: rebuild the available set over a range.
#include "tuple.h"
#include "context.h"

struct tagBV {
    char pad[4];
    unsigned char field_4;
};
enum tagMEMPOOL;
struct tagFUNC {
    char pad[0x1c];
    Tuple *first;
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

// @ 0x101a65e0 forced counts entry=1000 bi@9.0=0:0:0 fill; speed off
void __fastcall LoptOptimizeLandingPadRange(Tuple *first, Tuple *last, tagLOOP *loop, tagFUNC *func)
{
    tagFUNC *f = loop->func;
    tlsContext.available = f->field_50;
    tagBV *bv = BvAllocPbv((tagMEMPOOL)9);
    bv->field_4 = 9;
    SbvCopy(bv, f->field_50);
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
