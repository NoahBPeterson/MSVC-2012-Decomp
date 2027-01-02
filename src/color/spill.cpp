// build: ltcg
// Decisions about spilling or deferring a pseudo-register.
#include "coloring.h"

int __fastcall RestrictToReg(tagSYM *sym);
tagSYM *__fastcall InsertByBenefit(tagSYM *a, tagSYM *b);
void __fastcall ColSpill(tagFUNC *func, tagSYM *sym);
void __fastcall ForceNoAirlocks(tagSYM *sym);
void __fastcall ForceSingleBlockLives(tagSYM *sym);
void __fastcall CorrectDeadBitsBody(tagFUNC *func);

__declspec(noinline) void __fastcall CorrectDeadBits(tagFUNC *func, GLOBREGLASS_ENUM)
{
    CorrectDeadBitsBody(func);
}

static __forceinline tagSYM *Uncoloured()
{
    tagSYM **field = &tlsContext.uncolored;
    return *field ? *field : 0;
}

// @ 0x101bb570 forced reg t402 eax
tagBV *__fastcall SpillOrDefer(tagSYM *sym, tagFUNC *func, GLOBREGLASS_ENUM regclass)
{
    if (!(sym->marks & MARK_AIRLOCK) && RestrictToReg(sym)) {
        sym->nextList = tlsContext.uncolored;
        if (tlsContext.uncolored)
            tlsContext.uncolored->prevList = sym;
        tlsContext.uncolored = sym;
        return 0;
    }

    tagBV *bv = 0;
    if (!(sym->flags & 0x40) && tlsContext.uncolored) {
        sym->flags |= 0x40;
        tlsContext.uncolored = InsertByBenefit(tlsContext.uncolored, sym);
    } else if ((sym->marks & MARK_AIRLOCK) || (sym->firstBlock != sym->lastBlock && sym->storeCount > 0)) {
        if (sym->marks & MARK_AIRLOCK)
            ForceNoAirlocks(sym);
        else
            ForceSingleBlockLives(sym);
        sym->nextList = tlsContext.uncolored;
        if (Uncoloured())
            Uncoloured()->prevList = sym;
        tlsContext.uncolored = sym;
        bv = BvAllocPbv(MEMPOOL_COLOR_BV);
        bv->pool = MEMPOOL_COLOR_BV;
        SbvSetBit(bv, sym->regno);
        sym->flags |= GLOBREG_SPLIT;
        int isConst = (sym->variable->kind == SYM_CONST);
        for (sym = sym->nextList; sym; sym = sym->nextList) {
            if (sym->benefit_44 <= 0 &&
                ((sym->marks & MARK_AIRLOCK) || (sym->firstBlock != sym->lastBlock && sym->storeCount > 0)) &&
                isConst == (sym->variable->kind == SYM_CONST) &&
                (sym->flags & 0x40)) {
                if (sym->marks & MARK_AIRLOCK)
                    ForceNoAirlocks(sym);
                else
                    ForceSingleBlockLives(sym);
                SbvSetBit(bv, sym->regno);
                sym->flags |= GLOBREG_SPLIT;
            }
        }
    } else {
        ColSpill(func, sym);
        CorrectDeadBits(func, regclass);
    }

    return bv;
}
