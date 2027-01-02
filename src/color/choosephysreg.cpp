// build: ltcg /GS
// Picking the physical register of one value in the old allocator, which this DLL has but does not use when it optimises
// (NColor assigns the registers there).
#include "callees.h"

void __fastcall FlagAsNotReallyLastUseEasy(tagSYM *sym, Tuple *t);
void __fastcall FlagAsNotReallyLastUseHard(tagSYM *sym, Tuple *t);
void __fastcall ColFreeDefLists(tagDEFLIST *list);

// Fields read through a pointer to them that is used twice: the compiler does not share such reads, and the original
// does not share these.
static __forceinline Tuple *DstOf(Tuple *t)
{
    Tuple **field = &t->dst;
    return *field ? *field : 0;
}

static __forceinline Tuple *SrcOf(Tuple *t)
{
    Tuple **field = &t->src;
    return *field ? *field : 0;
}

static __forceinline tagSYM *RegOf(Tuple *op)
{
    tagSYM **field = &op->reg;
    return *field ? *field : 0;
}

static __forceinline tagDEFLIST *LastUseCopies()
{
    tagDEFLIST **field = &tlsContext.lastUseCopies;
    return *field ? *field : 0;
}

static __forceinline unsigned long *RegOrderOf(int cls)
{
    unsigned long **p = &tlsContext.regOrder[cls];
    __assume(p != 0);
    return *p;
}

// The cost of a register is what the neighbours lose: how often each of them wants it, and 100 times the benefit of a
// neighbour that can have no other. What sym itself wants counts against the cost. The cheapest register wins, the
// first in the order of preference among equals.
// @ 0x101b7110 forced prio _d#1 first; reg _d#1 edi; swap 170; swap 171
void __fastcall ChoosePhysReg(tagSYM *sym, GLOBREGLASS_ENUM cls, tagBV *neighbours)
{
    int cost[353] = { 0 };

    if (neighbours->head) {
        unsigned long r;
        for (tagBV *set = neighbours; (r = SbvNext(set)) != (unsigned long)-1; set = 0) {
            tagSYM *other = ColGetGlobreg(r);
            int benefit = other->benefit_44;
            if (benefit > 0) {
                for (tagPref *p = (tagPref *)other->prefs; p; p = p->next) {
                    unsigned long reg = p->reg->regno;
                    if (SbvTestBit(other->available, reg))
                        cost[reg] += p->count;
                }
                tagBV *available = other->available;
                if (SbvCount(available) == 1) {
                    int only = 0;
                    bool found = false;                 // with a break the first test is moved out of the loop
                    do {
                        if (SbvTestBit(available, only))
                            found = true;
                        else
                            only++;
                    } while (!found);
                    cost[only] += benefit * 100;
                }
            }
        }
    }

    for (tagPref *p = (tagPref *)sym->prefs; p; p = p->next)
        cost[p->reg->regno] -= p->count;

    unsigned long best = 0;
    int bestCost;
    int i = 0;
    if (RegOrderOf(cls)[i]) do {
        if (SbvTestBit(sym->available, RegOrderOf(cls)[i]) &&
            (!best || cost[RegOrderOf(cls)[i]] < bestCost)) {
            best = RegOrderOf(cls)[i];
            bestCost = cost[best];
        }
    } while (RegOrderOf(cls)[++i]);

    sym->phys = &tlsContext.registers[best];
    SbvFree(sym->available);
    sym->available = 0;

    unsigned long regno = sym->regno;
    for (tagBLOCK *b = sym->firstBlock;; b = b->next) {
        if (SbvTestBit(b->touched, regno)) {
            SbvSetBit(b->physTouched, best);
            if (SbvTestBit(b->liveIn, regno))
                SbvSetBit(b->physIn, best);
            if (SbvTestBit(b->liveOut, regno))
                SbvSetBit(b->physOut, best);
            if (b == sym->lastBlock)
                break;
        }
    }

    if (LastUseCopies()) {
        for (tagDEFLIST *d = LastUseCopies(); d; d = d->next) {
            Tuple *copy = d->tuple;
            if (RegOf(DstOf(copy))->kind == SYM_PHYSREG) {
                if (RegOf(DstOf(copy))->base->regno == best)
                    FlagAsNotReallyLastUseEasy(sym, copy);
            } else if (RegOf(SrcOf(copy)) == sym) {
                if (RegOf(DstOf(copy))->phys->regno == best)
                    FlagAsNotReallyLastUseHard(sym, copy);
            } else {
                if (RegOf(SrcOf(copy))->phys->regno == best)
                    FlagAsNotReallyLastUseHard(RegOf(SrcOf(copy)), copy);
            }
        }
        ColFreeDefLists(LastUseCopies());
        tlsContext.lastUseCopies = 0;
    }

    unsigned long r;
    for (tagBV *set = tlsContext.wantSameReg; (r = SbvNext(set)) != (unsigned long)-1; set = 0)
        AddPref(ColGetGlobreg(r), sym->phys);
    SbvFreeList(tlsContext.wantSameReg);
}
