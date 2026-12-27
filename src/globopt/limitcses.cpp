// Limiting common subexpressions across a loop by its altered registers.
#include "context.h"
struct tagBV { char pad_0[4]; unsigned char field_4; };
struct LoopInner { char pad_0[0x50]; tagBV *field_50; };
struct TupleNode { char pad_0[0x54]; tagBV *field_54; };
struct CseList { TupleNode *tuple; CseList *next; };
struct tagLOOP {
    char pad_0[0x14];
    LoopInner *field_14;
    char pad_18[0xc];
    CseList *field_24;
};

enum tagMEMPOOL { MPOOL_9 = 9 };
void __fastcall GoptCalcLoopAltered(tagLOOP *loop);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvCopy(tagBV *dst, tagBV *src);
void __fastcall SbvOr(tagBV *dst, tagBV *src);
void __fastcall SbvMinus(tagBV *dst, tagBV *src);
void __fastcall SbvAnd(tagBV *dst, tagBV *src);
void __fastcall SbvFree(tagBV *bv);

// @ 0x1015c2f0 exact
void __fastcall GoptLimitCsesFromLoop(tagLOOP *loop)
{
    GoptCalcLoopAltered(loop);
    tagBV *altered = BvAllocPbv(MPOOL_9);
    altered->field_4 = 9;
    SbvCopy(altered, loop->field_14->field_50);
    SbvOr(altered, tlsContext.tls_e2a8);

    tagBV *keep = BvAllocPbv(MPOOL_9);
    keep->field_4 = 9;
    SbvCopy(keep, tlsContext.tls_de14);
    SbvMinus(keep, tlsContext.tls_e2a8);

    for (CseList *c = loop->field_24; c; c = c->next) {
        TupleNode *n = c->tuple;
        SbvAnd(n->field_54, altered);
        SbvMinus(n->field_54, keep);
    }
    SbvFree(altered);
    SbvFree(keep);
}
