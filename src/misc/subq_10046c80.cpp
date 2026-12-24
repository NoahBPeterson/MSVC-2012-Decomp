// build: /GS
#include "tuple.h"
#include <string.h>

struct tagFUNC;
struct tagBV;
struct tagARC {
    tagARC *next, *nextPred;
    tagBLOCK *source, *target;
};
struct tagBLOCK {
    tagBLOCK *prev, *next;
    tagARC *incoming, *outgoing;
    char field_10[0xc];
    Tuple *first;                        // 0x1c
    Tuple *last;                         // 0x20
    unsigned spIn;                       // 0x24
    char field_28[0x74];
    tagBV *dominators;                   // 0x9c
    char field_a0[0x18];
    unsigned long number;                // 0xb8
};
struct tagSHRINKLOC {
    tagSHRINKLOC *next;
    tagBLOCK *block;
    int field_8;
    tagARC *arc;
};
struct RegEntry {
    char field_0[0x2c];
    int bit;                             // 0x2c
    char field_30[0x34];
};

extern const unsigned long RegAttrib[];
tagBLOCK *MscCreateAirlock(tagFUNC *, tagBLOCK *);
int Dominates(tagSHRINKLOC *, tagSHRINKLOC *);
void FgRedirectTransfer(tagFUNC *, tagARC *, tagBLOCK *);
void FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);
Tuple *FgMakeGoto(Tuple *, Tuple *);
// The compiler's per-thread state, from offset 8 of the thread's block.
struct State {
    char field_0[0x113ec];
    RegEntry *regs;                      // 0x113ec
};
extern __declspec(thread) State tls_8;
extern __declspec(thread) RegEntry *tls_113f4;
static __forceinline State *GetState()
{
    State *state = &tls_8;
    __assume(state != 0);
    return state;
}

// The bit of a register in a block's spIn set: the register's own bit, plus 16 for
// the vector registers above the first 16.
static __forceinline unsigned RegBit(RegEntry *regs, unsigned reg)
{
    return 1u << (regs[reg].bit + (reg > 0x10 ? 0x10 : 0));
}

// Registers 0x11..0x8f are none that a function saves.
static __forceinline unsigned NextReg(unsigned reg) { return reg == 0x10 ? 0x90 : reg + 1; }

// The block that the restores of order[i] go to: a new one before the block of a register whose saves dominate this
// one's, or else before the common target.
static __forceinline tagBLOCK *MakeAirlock(tagFUNC *f, tagBLOCK *target, tagSHRINKLOC **saves, tagSHRINKLOC **restores,
                                           unsigned *order, int i)
{
    if (target->next->number == -1) {
        int j = i - 1;
        if (j >= 0) {
            tagSHRINKLOC *save = saves[order[i]];
            for (; j >= 0; j--) {
                unsigned other = order[j];
                if (Dominates(saves[other], save)) {
                    tagBLOCK *airlock = MscCreateAirlock(f, restores[other]->block);
                    if (airlock)
                        return airlock;
                    break;
                }
            }
        }
    } else {
        Tuple *last = target->next->last->prev;
        if ((last->flags & TUPLE_IS_INSTR) && !Tuple::HasFallThrough(last))
            return MscCreateAirlock(f, target);
        FgMakeGoto(target->first->next, last->next);
    }
    return MscCreateAirlock(f, target);
}

// Give each restore-edge group its own airlock block, ordered by dominance.
// @ 0x10046c80 forced 0,1,2,36,37,3,4,5,6,7,39,40,8,9,10,19,28,35,46,57,58,47,48,49,50,51,38,41,52,29,30,31,32,33,34,20,21,22,23,53,54,55,56,26,27,43,44,45,60,25,11,12,13,14,15,16,17,18,42,24/59; speed off; frame align pad; counts entry=1000000 fill; conv ?FgRedirectTransfer@@YIXPAUtagFUNC@@PAUtagARC@@PAUtagBLOCK@@@Z dead=0; reg t913 eax; swap 224; prio _target 50; reg _target$1#1 edi
void __fastcall MscSWPrepRestoreAirlocks(tagFUNC *f, int *pinned, tagSHRINKLOC **saves,
                                        tagSHRINKLOC **restores)
{
    int used[0xa1];
    unsigned order[0xa1];
    int cnt;
    int i, j;

    memset(used, 0, sizeof(used));
    for (unsigned reg = 1; reg <= 0x9f; reg = NextReg(reg)) {
        if ((RegAttrib[reg] & 3) == 1) {
            tagSHRINKLOC *p = restores[reg];
            if (p && (pinned[reg] || !p->block)) {
                used[reg] = 1;
                do {
                    tagARC *arc = p->arc;
                    if (!arc)
                        p->arc = arc = p->block->outgoing;
                    arc->source->spIn |= RegBit(GetState()->regs, reg);
                    p = p->next;
                } while (p);
            }
        }
    }
    cnt = 0;
    for (unsigned reg = 1; reg <= 0x9f; reg = NextReg(reg))
        if ((RegAttrib[reg] & 3) == 1 && used[reg])
            order[cnt++] = reg;

    // Selection sort by the dominance of the save blocks.
    for (i = 0; i < cnt - 1; i++) {
        unsigned first = order[i];
        unsigned best = first;
        int bestAt = i;
        for (j = i + 1; j < cnt; j++) {
            if (Dominates(saves[order[j]], saves[best])) {
                best = order[j];
                bestAt = j;
            }
        }
        if (best != first) {
            order[bestAt] = first;
            order[i] = best;
        }
    }

    for (i = 0; i < cnt; i++) {
        unsigned reg = order[i];
        tagSHRINKLOC *p = restores[reg];
        tagBLOCK *target = p->arc->target;
        tagBLOCK *airlock = MakeAirlock(f, target, saves, restores, order, i);
        restores[reg]->block = airlock;
        airlock->spIn |= airlock->outgoing->target->spIn & p->arc->source->spIn;
        airlock->spIn |= RegBit(tls_113f4, reg);
    }

    for (i = 0; i < cnt; i++) {
        tagSHRINKLOC *p = restores[order[i]];
        tagBLOCK *airlock = p->block;
        do {
            tagARC *arc = p->arc;
            if (arc->target != airlock) {
                FgRedirectTransfer(f, arc, airlock);
                FgChangeSink(arc, airlock, f);
            }
            p = p->next;
        } while (p);
        restores[order[i]]->arc = 0;
        restores[order[i]]->next = 0;
    }
}
