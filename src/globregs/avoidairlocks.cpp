// Extending liveness across join blocks to avoid register airlocks on back-edges and merges.
#include "block.h"
#include "symbol.h"
#include "bitvector.h"
#include "context.h"

enum tagMEMPOOL { MP_9 = 9 };


class Tuple;

struct tagARC {
    int field_0;                                    // 0x00
    tagARC *next;                                   // 0x04
    tagBLOCK *from;                                 // 0x08
};


struct tagFUNC {
    char pad_0[0x8];
    tagBLOCK *firstBlock;                           // 0x08
};

tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void __fastcall BvFreePbv(tagBV *);
void __fastcall SbvFree(tagBV *);
void __fastcall SbvCopy(tagBV *, tagBV *);
void __fastcall SbvMinus(tagBV *, tagBV *);
void __fastcall SbvSetBit(tagBV *, unsigned long);
unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
unsigned long __fastcall SbvNext(tagBV *);
tagBV *__fastcall FbvCreateFrom(tagBV *);
void __fastcall FbvCopy(tagBV *, tagBV *);
tagBLOCK *__fastcall GrgFindNearestDominator(tagBV *, tagBLOCK *, tagARC *);
int __fastcall ShouldExtendLiveness(tagBLOCK *, tagBLOCK *);
int __fastcall CanExtendLiveness(unsigned long, tagBLOCK *, tagBLOCK *);
void __fastcall DoExtendLiveness(tagBV *, tagBLOCK *, tagBLOCK *);
Tuple *__fastcall GetEnterInsertPoint(tagBLOCK *, tagSYM *, tagFUNC *);
Tuple *__fastcall CmdInsertEnter(tagSYM *, tagSYM *, Tuple *);

// @ 0x1016b840 forced 0,1,2,3,25,26,27,29,4,5,24,6,8,9,10,12,13,14,15,20,21,23,16,17,18,19,7,28,22/11
void __fastcall AvoidAirlocks(tagFUNC *func)
{
    tagBV *domBv = 0;
    tagBV *diffBv = BvAllocPbv(MP_9);
    diffBv->pool = 9;

    for (tagBLOCK *blk = func->firstBlock->next_4; blk; blk = blk->next_4) {
        tagARC *arc = blk->preds;
        if (arc && arc->next) {
            do {
                if (arc->from->number < blk->number) {
                    SbvCopy(diffBv, blk->liveIn);
                    SbvMinus(diffBv, arc->from->liveOut);
                    if (diffBv->head) {
                        if (!domBv)
                            domBv = FbvCreateFrom(blk->doms);
                        else
                            FbvCopy(domBv, blk->doms);
                        tagBLOCK *dom = GrgFindNearestDominator(domBv, blk, arc);
                        if (dom && (tlsContext.profileMode != 2 || ShouldExtendLiveness(blk, dom))) {
                            tagBV *extBv = 0;
                            for (unsigned long bit = SbvNext(diffBv); bit != (unsigned long)-1; bit = SbvNext(0)) {
                                tagSYM *sym = tlsContext.tls_df9c[bit];
                                if (sym->kind == 0xd || CanExtendLiveness(bit, blk, dom)) {
                                    if (!extBv) {
                                        extBv = BvAllocPbv(MP_9);
                                        extBv->pool = 9;
                                    }
                                    SbvSetBit(extBv, bit);
                                    tagBV *domLiveOut = dom->liveOut;
                                    if (!SbvTestBit(domLiveOut, bit)) {
                                        SbvSetBit(domLiveOut, bit);
                                        SbvSetBit(dom->field_34, bit);
                                        SbvSetBit(dom->field_2c, bit);
                                        Tuple *ins = GetEnterInsertPoint(dom, sym, func);
                                        CmdInsertEnter(sym, &(*(tagSYM *)tlsContext.noreg), ins);
                                    }
                                }
                            }
                            if (extBv) {
                                DoExtendLiveness(extBv, blk, dom);
                                SbvFree(extBv);
                            }
                        }
                    }
                }
                arc = arc->next;
            } while (arc);
        }
    }

    SbvFree(diffBv);
    if (domBv)
        BvFreePbv(domBv);
}
