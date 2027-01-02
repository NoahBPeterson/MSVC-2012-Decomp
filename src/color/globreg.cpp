// build: ltcg
// Updating the global registers affected by a split.
#include "colorcallees.h"

int __fastcall CanRecalc(Tuple *);
void __fastcall TryToRecalc(tagSYM *);
void __fastcall InsertAdditionalSplits(tagFUNC *, tagBV *, tagBV *);

// @ 0x101bcf60 forced 0,1,2,3,4,5,6,7,8,10,11,12,9,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35; reg _splits ebx; reg t362 ecx
tagBV *__fastcall UpdateAffectedGlobregs(tagFUNC *func, GLOBREGLASS_ENUM cls, tagSYM *sym,
                                        tagBV *affected, tagBV *extra)
{
    tagBV *splits = 0;
    CContext *state = &tlsContext;
    __assume(state != 0);
    tagBV *table = state->regSet[cls];
    if (affected->head) {
        unsigned long number = sym->phys->regno;
        for (unsigned long bit = SbvNext(affected); bit != -1UL; bit = SbvNext(0)) {
            tagSYM *gr = ColGetGlobreg(bit);
            SbvClrBit(gr->available, number);
            if (!gr->available->head) {
                if ((gr->flags & GLOBREG_HAS_REFS) || !BetterToDefer(gr)) {
                    if (!splits) {
                        splits = BvAllocPbv(MEMPOOL_COLOR_BV);
                        splits->pool = MEMPOOL_COLOR_BV;
                    }
                    SbvSetBit(splits, bit);
                }
            }
        }
    }
    SbvFree(affected);
    if (extra) {
        for (unsigned long bit = SbvNext(extra); bit != -1UL; bit = SbvNext(0)) {
            tagSYM *gr = ColGetGlobreg(bit);
            gr->flags |= GLOBREG_SPLIT;
            if ((gr->flags & GLOBREG_HAS_REFS) || !BetterToDefer(gr)) {
                if (!(gr->flags & GLOBREG_NO_RECALC) && CanRecalc(gr->def_40) && gr->available->head)
                    TryToRecalc(gr);
            }
        }
    }
    if (splits) {
        InsertAdditionalSplits(func, splits, table);
        for (unsigned long bit = SbvNext(splits); bit != -1UL; bit = SbvNext(0)) {
            tagSYM *gr = ColGetGlobreg(bit);
            gr->flags |= GLOBREG_SPLIT;
            if (!(gr->flags & GLOBREG_NO_RECALC) && CanRecalc(gr->def_40))
                TryToRecalc(gr);
            if (!extra) {
                extra = BvAllocPbv(MEMPOOL_COLOR_BV);
                extra->pool = MEMPOOL_COLOR_BV;
            }
            SbvSetBit(extra, bit);
        }
        SbvFree(splits);
    }
    if (extra && !extra->head) {
        SbvFree(extra);
        return 0;
    }
    return extra;
}
