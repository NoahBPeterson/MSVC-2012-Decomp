// build: ltcg
// The colouring loop: one register class after the other, the highest priority first.
#include "coloring.h"
#include "colorcallees.h"

void __fastcall freemem(tagMEMPOOL pool);
void __fastcall SubsumeGlobregs(tagFUNC *func, tagBV **const globregs);
void __fastcall CreateBlockBvs(tagFUNC *func);
tagBV *__fastcall InitialSplitPoints(tagFUNC *func, GLOBREGLASS_ENUM cls, tagBV *globregs, int registers);
void __fastcall Spillcosts(tagFUNC *func, GLOBREGLASS_ENUM cls, tagBV *globregs);
tagSYM *__fastcall RemoveSplitGlobregs(tagSYM *list);
void __fastcall ColProcessSplitGlobregs(tagFUNC *func, tagBV *split, int cls);
tagSYM *__fastcall InsertNewGlobregs(tagBV *globregs, tagSYM *list);
tagBV *__fastcall HandleCurrUncolorable(tagSYM *sym, GLOBREGLASS_ENUM cls);
tagBV *__fastcall InsertSplitPoints(tagFUNC *func, tagSYM *sym, GLOBREGLASS_ENUM cls, tagBV *all, tagBV *neighbours,
                                    tagBV *coloured, int registers);
void __fastcall ChoosePhysReg(tagSYM *sym, GLOBREGLASS_ENUM cls, tagBV *neighbours);
tagBV *__fastcall UpdateAffectedGlobregs(tagFUNC *func, GLOBREGLASS_ENUM cls, tagSYM *sym, tagBV *neighbours,
                                         tagBV *split);
void __fastcall RewriteAsReal(tagFUNC *func);

// Read through a pointer that is used twice: the compiler does not share these reads, and the original has none shared.
static __forceinline tagSYM *Uncoloured()
{
    tagSYM **field = &tlsContext.uncolored;
    return *field ? *field : 0;
}

static __forceinline tagBV *NewSplits()
{
    tagBV **field = &tlsContext.newSplits;
    return *field ? *field : 0;
}

static __forceinline tagBV *GlobregsOf(int cls)
{
    CContext *ctx = &tlsContext;
    return ctx->globregsOfClass[cls] ? ctx->globregsOfClass[cls] : 0;
}

static __forceinline int RegCountOf(int cls)
{
    return tlsContext.regCount[cls];
}

// @ 0x101b7c60 forced prio _first$1 5; reg t1304 ecx; reg s528 ecx; reg _first$1 edi; swap 344; swap 346; swap 347; swap 348; swap 349; swap 350; swap 352; swap 353; swap 354; swap 355; swap 356
void __fastcall Color(tagFUNC *func)
{
    int cls;
    for (cls = 0; cls < 8; cls++) {
        if (GlobregsOf(cls)->head)
            break;
    }
    if (cls == 8) {
        freemem(MEMPOOL_COLOR);
        freemem(MEMPOOL_COLOR_BV);
        freemem(MEMPOOL_15);
        tlsContext.nothingToColor = 1;
        return;
    }

    tlsContext.nothingToColor = 0;
    tlsContext.freeBlockLists = 0;
    tlsContext.freeDefLists = 0;
    tlsContext.freeGlobLists = 0;
    tlsContext.components = 0;
    tlsContext.colorBlockCount = 0;
    tlsContext.uncolored = 0;
    tagBV *wantSameReg = BvAllocPbv(MEMPOOL_COLOR_BV);
    wantSameReg->pool = MEMPOOL_COLOR_BV;
    tlsContext.wantSameReg = wantSameReg;
    SubsumeGlobregs(func, tlsContext.globregsOfClass);
    FoldTooCheapDefs(func, tlsContext.globregsOfClass[0]);
    CreateBlockBvs(func);
    tlsContext.regCount[0] = 0;

    for (int c = 7; c >= 0; c--) {
        if (!GlobregsOf(c)->head)
            continue;

        tagBV *first = InitialSplitPoints(func, (GLOBREGLASS_ENUM)c, GlobregsOf(c), RegCountOf(c));
        Spillcosts(func, (GLOBREGLASS_ENUM)c, GlobregsOf(c));
        SpillObvious(func, (GLOBREGLASS_ENUM)c, GlobregsOf(c), first);
        if (first && !first->head) {
            SbvFree(first);
            first = 0;
        }
        tagBV *all = SbvCreateFrom(GlobregsOf(c));
        SbvFreeList(GlobregsOf(c));
        tagBV *split = OrderGlobregs(func, (GLOBREGLASS_ENUM)c, first);
        tagBV *coloured = BvAllocPbv(MEMPOOL_COLOR_BV);
        coloured->pool = MEMPOOL_COLOR_BV;

        if (Uncoloured()) do {
            if (split) {
                tlsContext.uncolored = RemoveSplitGlobregs(Uncoloured());
                ColProcessSplitGlobregs(func, split, c);
                SbvOr(all, GlobregsOf(c));
                Spillcosts(func, (GLOBREGLASS_ENUM)c, GlobregsOf(c));
                SpillObvious(func, (GLOBREGLASS_ENUM)c, GlobregsOf(c), 0);
                tlsContext.uncolored = InsertNewGlobregs(GlobregsOf(c), tlsContext.uncolored);
                SbvFreeList(GlobregsOf(c));
                if (!Uncoloured())
                    break;
                if (NewSplits()) {
                    split = NewSplits();
                    tlsContext.newSplits = 0;
                    continue;
                }
            }

            tagSYM *sym = Uncoloured();
            tagSYM *next = sym->nextList;
            tlsContext.uncolored = next;
            if (next)
                next->prevList = 0;

            if (sym->benefit_44 > 0 ||
                (sym->benefit_44 == 0 && sym->firstBlock == sym->lastBlock && sym->variable->kind != 0xd &&
                 sym->offset > 2 && tlsContext.favorSpeed)) {
                if (!(sym->flags & GLOBREG_HAS_REFS))
                    BetterToDefer(sym);
                if (!sym->available->head) {
                    split = HandleCurrUncolorable(sym, (GLOBREGLASS_ENUM)c);
                } else {
                    SbvSetBit(coloured, sym->regno);
                    tagBV *neighbours = BvAllocPbv(MEMPOOL_COLOR_BV);
                    neighbours->pool = MEMPOOL_COLOR_BV;
                    tagBV *newSplit = InsertSplitPoints(func, sym, (GLOBREGLASS_ENUM)c, all, neighbours, coloured,
                                                        RegCountOf(c));
                    ChoosePhysReg(sym, (GLOBREGLASS_ENUM)c, neighbours);
                    split = UpdateAffectedGlobregs(func, (GLOBREGLASS_ENUM)c, sym, neighbours, newSplit);
                }
            } else {
                split = SpillOrDefer(sym, func, (GLOBREGLASS_ENUM)c);
            }
        } while (Uncoloured());

        SbvFree(coloured);
        SbvFree(all);
    }

    RewriteAsReal(func);
    freemem(MEMPOOL_COLOR);
    freemem(MEMPOOL_COLOR_BV);
    freemem(MEMPOOL_15);
}
