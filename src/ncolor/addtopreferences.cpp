// Gather register preferences for a tuple, preserving an existing list and
// optionally appending new preferences to its tail.
#include "tuple.h"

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
struct ThreadBlock {
    char pad_0[8];
    AllocatorState state;
};
extern __declspec(thread) ThreadBlock tls_0;

// The allocator's state, read through a pointer: its address is worked out once and the fields are read relative to it.
static __forceinline AllocatorState *State()
{
    AllocatorState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

void NColRewriteAsTree(tagNCOLLIFETIME *);
tagNCOLREGION *NColFindRegionInTree(tagNCOLREGION *, unsigned);

// SbvGetNode, inlined: the node that holds the bit, or 0.
static __forceinline tagSBV *GetNode(tagBV *bv, unsigned bit)
{
    unsigned first = bit & ~63u;
    for (tagSBV *node = bv->head; node; node = node->next)
        if (node->firstBit >= first) {
            if (node->firstBit != first)
                return 0;
            return node;
        }
    return 0;
}

// The register of an operand at a position: the operand's own, or the one its lifetime was given there; 0 for none.
static __forceinline tagSYM *RegisterAt(Tuple *t, unsigned position)
{
    tagSYM *reg = t->reg;
    if (!reg) {
        tagNCOLLIFETIME *life = &State()->lifetimes[t->sym->home->candidate];
        if (life->flags & 0x100) {
            NColRewriteAsTree(life);
            life->flags &= ~0x100;
        }
        tagNCOLREGION *region = NColFindRegionInTree(life->tree, position);
        if (!region)
            return 0;
        reg = region->reg;
    }
    return reg;
}

// SbvTestBit, inlined.
static __forceinline int TestBit(tagBV *bv, unsigned bit)
{
    tagSBV *node = GetNode(bv, bit);
    if (!node)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}

// @ 0x100691f0 forced 0,1,2,3,4,5,20,21,14,15,16,19,23,24,25,11,12,33,6,8,10,17,26,27,18~,9,7,28,29,22,13,30,31,32; speed off; counts entry=1000 @1=1 @2=0 fill
tagSYM *NColAddToPreferences(Tuple *t, unsigned position, tagBV *allowed,
                             tagSYM *head, int append)
{
    if (t->kind != KIND_REG)
        return head;

    tagSYM *reg = RegisterAt(t, position);
    if (!reg || !TestBit(allowed, reg->index))
        return head;

    tagSYM *p;
    for (p = head; p; p = p->nextPreference)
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
    for (p = head; p->nextPreference; p = p->nextPreference)
        ;
    p->nextPreference = reg;
    return head;
}
