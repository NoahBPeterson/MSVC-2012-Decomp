// Gather register preferences for a tuple, preserving an existing list and
// optionally appending new preferences to its tail.
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(nextPreference)
CHECKED_READ(sym)

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
};

struct tagSYM {
    char pad_0[0xc];
    tagSYM *home;
    char pad_10[0x10];
    unsigned index;
    char pad_24[0x10];
    tagSYM *nextPreference;
    union { unsigned candidate; unsigned position; };
};

struct tagNCOLREGION {
    char pad_0[0x1c];
    tagSYM *reg;
};

struct tagNCOLLIFETIME {
    char pad_0[0xc];
    tagNCOLREGION *tree;
    char pad_10[0x3c];
    unsigned flags;
    char pad_50[0xc];
};

struct AllocatorState {
    char pad_0[0xf638];
    tagNCOLLIFETIME *lifetimes;
};
extern __declspec(thread) AllocatorState tls_8;
void NColRewriteAsTree(tagNCOLLIFETIME *);
tagNCOLREGION *NColFindRegionInTree(tagNCOLREGION *, unsigned);

static __forceinline tagSBV *FindWord(tagBV *allowed, unsigned base)
{
    tagSBV *word = allowed->head;
    for (; word; word = word->next) {
        if (word->firstBit < base)
            continue;
        if (word->firstBit == base)
            return word;
        break;
    }
    return 0;
}

// @ 0x100691f0 open 92% regalloc: kind still tested through ecx before saving ebx, and the null-region exit shares a different return
tagSYM *NColAddToPreferences(Tuple *t, unsigned position, tagBV *allowed,
                             tagSYM *head, int append)
{
    if (t->kind != KIND_REG)
        return head;

    tagSYM *reg = t->reg;
    if (!reg) {
        tagNCOLLIFETIME *life = &tls_8.lifetimes[Read_sym(t)->home->candidate];
        if (life->flags & 0x100) {
            NColRewriteAsTree(life);
            life->flags &= ~0x100;
        }
        tagNCOLREGION *region = NColFindRegionInTree(life->tree, position);
        if (!region || !region->reg)
            return head;
        reg = region->reg;
    }

    unsigned index = reg->index;
    unsigned base = index & ~63u;
    tagSBV *word = FindWord(allowed, base);
    if (!word || !(BIT_masks[index & 63] & word->bits))
        return head;

    tagSYM *p;
    for (p = head; p; p = Read_nextPreference(p))
        if (p == reg)
            break;
    if (p)
        return head;

    reg->position = position;
    if (!append) {
        reg->nextPreference = head;
        return reg;
    }
    reg->nextPreference = 0;
    if (!head)
        return reg;
    p = head;
    tagSYM *next = p->nextPreference;
    while (next) {
        p = next;
        next = p->nextPreference;
    }
    p->nextPreference = reg;
    return head;
}
