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
        tagSHRINKLOC *save = saves[order[i]];
        for (int j = i - 1; j >= 0; j--) {
            unsigned other = order[j];
            if (Dominates(saves[other], save)) {
                tagBLOCK *airlock = MscCreateAirlock(f, restores[other]->block);
                if (airlock)
                    return airlock;
                break;
            }
        }
    } else {
        Tuple *last = target->next->last->prev;
        if (!(last->flags & TUPLE_IS_INSTR) || Tuple::HasFallThrough(last))
            FgMakeGoto(target->first->next, last->next);
    }
    return MscCreateAirlock(f, target);
}

// Give each restore-edge group its own airlock block, ordered by dominance.
// @ 0x10046c80 open 92% regalloc: with `frame align pad`, `speed off` and a guessed profile (`counts entry=1000 fill ...`) about 12 instructions differ. The stack arrays then stand where the original has them. The original computes the thread's block once before the loop that makes the airlocks and keeps it on the stack, ours computes it in the loop
void __fastcall MscSWPrepRestoreAirlocks(tagFUNC *f, int *pinned, tagSHRINKLOC **saves,
                                        tagSHRINKLOC **restores)
{
    int used[0xa1];
    unsigned order[0xa1];
    int cnt = 0;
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
