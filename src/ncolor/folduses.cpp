// build: ltcg
// Folding a use into its reaching definition: the new register allocator's use-fold pass.
#include <string.h>
#pragma intrinsic(memset)
#include "tuple.h"
#include "context.h"

struct tagSYM {
    char pad_0[0xc];
    tagSYM *root;                                   // 0xc: the symbol whose storage this one is a part of
    char pad_10[0x14];
    int size;                                       // 0x24
    int offset;                                     // 0x28
    char pad_2c[0xc];
    unsigned candidate;                             // 0x38: index of its lifetime
    int field_3c;
    unsigned references;                            // 0x40
};

struct tagBV {
    void *nodes;                                    // 0x0
    signed char pool;                               // 0x4
};

enum tagMEMPOOL { MP_8 = 8 };

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;                        // 0x0
    unsigned position;                              // 0x4
};

struct tagNCOLREGION {
    char pad_0[0x14];
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    tagNCOLTUPNUMLIST *uses;                        // 0x18
};

struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                                    // 0x4
    char pad_8[0xc];
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    tagNCOLTUPNUMLIST *uses;                        // 0x18
    tagNCOLTUPNUMLIST *appearances;                 // 0x1c
    int field_20;
    tagBV *noFold;                                  // 0x24
    tagBV *foldableDefs;                            // 0x28
    char pad_2c[0x5c - 0x2c];
};

struct tagNCOLLOAD {
    tagNCOLLOAD *next;                              // 0x0
    int field_4;
    Tuple *def;                                     // 0x8
    int field_c;
    unsigned block;                                 // 0x10
    unsigned position;                              // 0x14
    unsigned defPosition;                           // 0x18
    unsigned flags;                                 // 0x1c
};

static __forceinline Tuple *TupleAt(unsigned position)
{
    CContext *state = &tlsContext;
    __assume(state != 0);                           // keeps the original's `add eax, 8`
    return state->tuples[position];
}

tagBV *BvAllocPbv(tagMEMPOOL);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
int NColMdIsFoldableDef(Tuple *);
int NColCheckForUncolored(unsigned, int);
int NColCanRecalc(tagNCOLLIFETIME *, unsigned);
unsigned NColUniqueReachingDef(tagNCOLLIFETIME *, tagNCOLLOAD *, unsigned *);
int NColMdNoFoldBenefit(Tuple *, Tuple *, tagSYM *, unsigned char);
int NColLoadCanBeRecalcd(tagNCOLLIFETIME *, tagNCOLLOAD *, unsigned);
void NColFoldAppearOnList(Tuple *, Tuple *, tagSYM *, Tuple *);
void NColUpdateRegionFirstAppear(tagNCOLREGION *, unsigned);
void NColInsertUse(tagNCOLLIFETIME *, unsigned);

// The bodies of tuple/finddstsym.cpp (0x10069360) and walks.cpp (0x1009adf0): the link sees that neither writes edx,
// and NColTryFoldUses keeps the symbol, then the position, there over the calls.
__declspec(noinline) Tuple *Tuple::FindDstSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->dst; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (s->root == sym->root && (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                break;
        }
    return leaf;
}

__declspec(noinline) void NColRemoveFromTupList(tagNCOLTUPNUMLIST **pptnl, unsigned num)
{
    tagNCOLTUPNUMLIST *ptnl;
    while ((ptnl = *pptnl) != 0 && ptnl->position != num)
        pptnl = &ptnl->next;
    *pptnl = (*pptnl)->next;
}

// @ 0x100ca3b0 forced 0,1,2,3,7,8,9,10,13,14,15,30,31,34,35,4,5,6,11,12,16,17,18,20,21,22,23,25,27,28,29,32,33,24,19,26; cse L34#5 off
int __fastcall NColTryFoldUses(tagNCOLREGION *region, tagNCOLLIFETIME *life)
{
    tagBV *foldableDefs = life->foldableDefs;
    if (!foldableDefs) {
        foldableDefs = BvAllocPbv(MP_8);
        foldableDefs->pool = 8;
        life->foldableDefs = foldableDefs;
        for (tagNCOLTUPNUMLIST *def = life->defs; def; def = def->next) {
            unsigned defPos = def->position;
            Tuple *defTuple = TupleAt(defPos);
            if (NColMdIsFoldableDef(defTuple) &&
                !NColCheckForUncolored(defPos, (1 << ((defTuple->type.bits >> 12) & 0x1f)) & 0x1e) &&
                NColCanRecalc(life, defPos))
                SbvSetBit(foldableDefs, defPos);
        }
    }
    if (!foldableDefs->nodes)
        return 0;

    tagNCOLLOAD load;
    memset(&load, 0, sizeof(load));
    tagSYM *sym = life->sym;
    tagBV *noFold = life->noFold;

    for (tagNCOLTUPNUMLIST *prevUse = 0, *use = region->uses, *nextUse; use; prevUse = use, use = nextUse) {
        nextUse = use->next;
        unsigned pos = use->position;
        if (noFold && SbvTestBit(noFold, pos))
            continue;
        load.position = pos;
        unsigned defPos = NColUniqueReachingDef(life, &load, 0);
        if (!defPos || !SbvTestBit(foldableDefs, defPos))
            continue;
        Tuple *defTuple = tlsContext.tuples[defPos];
        Tuple *useTuple = tlsContext.tuples[pos];
        if (NColMdNoFoldBenefit(useTuple, defTuple, sym, 0) == 0x7fffffff)
            continue;
        if (!NColLoadCanBeRecalcd(life, &load, defPos) || Tuple::FindDstSym(useTuple, sym))
            continue;

        if (prevUse)
            prevUse->next = nextUse;
        else
            region->uses = nextUse;
        use = prevUse;

        NColFoldAppearOnList(useTuple, useTuple->src, sym, defTuple);
        NColRemoveFromTupList(&life->appearances, pos);
        NColRemoveFromTupList(&life->uses, pos);
        NColUpdateRegionFirstAppear(region, pos);

        for (Tuple *src = defTuple->src; src; src = src->next) {
            unsigned char kind = src->kind;
            if (kind == KIND_REG)
                NColInsertUse(&tlsContext.candidates[src->sym->root->candidate], pos);
            else if (kind == 2)
                ++src->sym->root->references;
        }
    }

    if (!region->uses && !region->defs)
        return 1;
    return 0;
}
