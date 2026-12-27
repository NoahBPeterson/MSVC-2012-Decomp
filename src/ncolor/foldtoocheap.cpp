// build: ltcg
// Fold a rematerializable definition into every use, then discard its lifetime.
#include "tuple.h"
#include <string.h>
#include <limits.h>
#include "context.h"

struct tagSYM {
    char pad[0xc];
    tagSYM *home;                       // 0xc
    char pad2[0x28];
    unsigned candidate;                 // 0x38
};

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    int field_4;
    unsigned start;                     // 0x8
    unsigned end;                       // 0xc
};

struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad_4[0xc];
    tagNCOLTUPRGN *ranges;              // 0x10
    int field_14;
    tagNCOLTUPNUMLIST *uses;            // 0x18
};

struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                        // 0x4
    tagNCOLREGION *regions;             // 0x8
    char pad_c[8];
    tagNCOLTUPNUMLIST *defs;            // 0x14
    tagNCOLTUPNUMLIST *uses;            // 0x18
    tagNCOLTUPNUMLIST *appearances;     // 0x1c
    char pad_20[0x20];
    unsigned start;                     // 0x40
    unsigned end;                       // 0x44
    char pad_48[0x14];
};

int NColMdIsFoldableDef(Tuple *);
int NColCanRecalc(tagNCOLLIFETIME *, unsigned);
int NColMdNoFoldBenefit(Tuple *, Tuple *, tagSYM *, unsigned char);
Tuple *NColFindAppearOnList(Tuple *, tagSYM *);
void NColMdFoldDef(Tuple *, Tuple *, Tuple *);
void NColInsertInNumList(tagNCOLTUPNUMLIST **, unsigned);
void NColUpdateLiveness(tagNCOLLIFETIME *, tagNCOLLIFETIME *, int);
void NColRemoveUse(tagNCOLLIFETIME *, unsigned);
void NColTupRemove(Tuple *, unsigned, int);

static __forceinline tagNCOLLIFETIME *LifetimeOf(Tuple *reg)
{
    return &tlsContext.candidates[reg->sym->home->candidate];
}

// Counts the registers among a definition's operands. Returns the first memory operand, after which the count stops;
// none when there is no memory operand.
static __forceinline Tuple *MemoryOf(Tuple *src, unsigned &regs)
{
    for (; src; src = src->next) {
        if (src->kind == KIND_REG)
            ++regs;
        else if (src->kind == 6)
            return src;
    }
    return src;
}

// @ 0x10066040 forced 0,1,2,3,4,5,6,7,13,17,15,16,32,10,11,12,14,18,19,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,22,23,24,25,26,27,28,29,30,31,56,8,9~,55,20,21; speed off; frame align on; counts entry=35063 fill L10#1=107471/80626 @19=90964 @20=16507 L13#1=2094/15164 L16#2=65627/26680 @17=1343 @18=751 @55=0 @56=23553 L33#1=40333/8192 @127=0 @128=15361 @131=0 @132=15488 L50#1=26277/14832
void NColFoldTooCheap(unsigned count)
{
    for (unsigned i = 1; i <= count; ++i) {
        tagNCOLLIFETIME *life = &tlsContext.candidates[i];
        tagNCOLTUPNUMLIST *d = life->defs;
        if (!d)
            continue;

        unsigned position = d->position;
        Tuple *def = tlsContext.tuples[position];
        if (!NColMdIsFoldableDef(def))
            continue;
        for (d = d->next; d; d = d->next) {
            if (Tuple::CmpInstrs(def, tlsContext.tuples[d->position]))
                break;
        }
        if (d || !NColCanRecalc(life, position))
            continue;

        unsigned regs = 0;
        Tuple *src;
        if (MemoryOf(def->src, regs))
            continue;
        if (regs < 1)
            continue;

        // The original adds the costs up, but nothing reads the sum: only INT_MAX for one use stops the folding.
        unsigned cost = 0;
        tagNCOLTUPNUMLIST *u;
        tagSYM *sym = life->sym;
        for (u = life->uses; u; u = u->next) {
            Tuple *use = tlsContext.tuples[u->position];
            int delta = NColMdNoFoldBenefit(use, def, sym, ((unsigned char &)tlsContext.favorSpeed));
            if (delta == INT_MAX)
                break;
            cost += delta;
        }
        __assume(cost != INT_MAX);  // keeps the sum; what the original did with it is not known
        if (u)
            continue;

        for (u = life->uses; u; u = u->next) {
            unsigned point = u->position;
            Tuple *use = tlsContext.tuples[point];
            NColMdFoldDef(use, NColFindAppearOnList(use->src, sym), def);
            for (src = def->src; src; src = src->next) {
                if (src->kind == KIND_REG) {
                    tagNCOLLIFETIME *dep = LifetimeOf(src);
                    NColInsertInNumList(&dep->uses, point);
                    NColInsertInNumList(&dep->appearances, point);
                    if (point > dep->end)
                        dep->end = point;
                }
            }
        }

        for (src = def->src; src; src = src->next) {
            if (src->kind == KIND_REG) {
                tagNCOLLIFETIME *dep = LifetimeOf(src);
                NColUpdateLiveness(dep, life, --regs != 0);
            }
        }
        for (d = life->defs; d; d = d->next) {
            unsigned defPosition = d->position;
            Tuple *t = tlsContext.tuples[defPosition];
            for (src = t->src; src; src = src->next) {
                if (src->kind == KIND_REG)
                    NColRemoveUse(LifetimeOf(src), defPosition);
            }
            NColTupRemove(t, defPosition, 0);
        }
        memset(life, 0, sizeof(*life));
    }
}

static void RemoveFromTupList(tagNCOLTUPNUMLIST **list, unsigned position)
{
    tagNCOLTUPNUMLIST *p;
    while ((p = *list) != 0 && p->position != position)
        list = &p->next;
    *list = (*list)->next;
}

// Here for the link to see that edx is left alone across the call; the function itself is in ncolor/removeuse2.cpp.
__declspec(noinline) void NColRemoveUse(tagNCOLLIFETIME *life, unsigned point)
{
    RemoveFromTupList(&life->uses, point);
    RemoveFromTupList(&life->appearances, point);
    if (point == life->start)
        life->start = life->appearances->position;
    for (tagNCOLREGION *r = life->regions; r; r = r->next) {
        tagNCOLTUPRGN *range;
        for (range = r->ranges; range; range = range->next)
            if (point >= range->start && point <= range->end)
                break;
        if (range) {
            RemoveFromTupList(&r->uses, point);
            return;
        }
    }
}
