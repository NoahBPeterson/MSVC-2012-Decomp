// Adds a register to the list of those a region would best get (the head of the list is what the caller keeps).
#include "tuple.h"

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;                                   // 0x4
    tagSBV *next;                                   // 0xc
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    signed char pool;                               // 0x4
};

struct tagSYM {
    char pad_0[0xc];
    tagSYM *widest;                                 // 0xc
    char pad_10[0x10];
    unsigned index;                                 // 0x20
    char pad_24[0x10];
    tagSYM *nextPreferred;                          // 0x34
    unsigned position;                              // 0x38
};

struct tagNCOLREGION {
    char pad_0[0x1c];
    tagSYM *sym;                                    // 0x1c
};
// One 0x5c-byte entry of the candidates the thread keeps.
struct Candidate {
    char pad_0[0xc];
    tagNCOLREGION *tree;                            // 0xc
    char pad_10[0x3c];
    unsigned flags;                                 // 0x4c
    char pad_50[0xc];
};
// A register operand's symbol: the widest of its chain has the number of the candidate.
struct RegSym {
    char pad_0[0xc];
    struct { char pad_0[0x38]; unsigned slot; } *widest; // 0xc
};

// The thread's state, reached through its own address (docs/codegen.md, "Thread-local state").
struct AllocatorState {
    char pad_0[0xf638];
    Candidate *candidates;                          // 0xf640 of the thread's block
};
extern __declspec(thread) AllocatorState tls_8;
tagNCOLREGION *NColFindRegionInTree(tagNCOLREGION *, unsigned);
void NColRewriteAsTree(Candidate *);

static __forceinline unsigned char SbvTestBit(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV *node = bv->head;
    while (node && node->firstBit < first)
        node = node->next;
    if (node && node->firstBit != first)
        return 0;
    if (!node)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}

// @ 0x100691f0 open 89% schedule: the original puts the region lookup (symbol-less operand) after the main path and keeps the bit-vector walk rotated (one cmp reused for jb/jne); the build lays the lookup first
tagSYM *NColAddToPreferences(Tuple *t, unsigned position, tagBV *useable, tagSYM *prefs, int atEnd)
{
    if (t->kind != KIND_REG)
        return prefs;
    tagSYM *sym = t->reg;
    if (!sym) {
        Candidate *cand = &tls_8.candidates[((RegSym *)t->sym)->widest->slot];
        if (cand->flags & 0x100) {
            NColRewriteAsTree(cand);
            cand->flags &= ~0x100u;
        }
        tagNCOLREGION *region = NColFindRegionInTree(cand->tree, position);
        if (!region)
            return prefs;
        sym = region->sym;
        if (!sym)
            return prefs;
    }
    if (!SbvTestBit(useable, sym->index))
        return prefs;
    tagSYM *p;
    for (p = prefs; p; p = p->nextPreferred)
        if (p == sym)
            return prefs;
    sym->position = position;
    if (!atEnd) {
        sym->nextPreferred = prefs;
        return sym;
    }
    sym->nextPreferred = 0;
    if (!prefs)
        return sym;
    tagSYM *last = prefs;
    for (tagSYM *n = last->nextPreferred; n; n = last->nextPreferred)
        last = n;
    last->nextPreferred = sym;
    return prefs;
}
