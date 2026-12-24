// SsaMarkWeb (ssa_alias.obj): follows the operands of a phi to the phis that define them.
#include "alias.h"

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;                         // 0x00
    BitWord bits;                                   // 0x04
    tagSBV *next;                                   // 0x0c
};
#pragma pack(pop)

tagSBV *SbvAlloc(tagBV *bv);

static __forceinline tagSBV *GetNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBV *node = bv->head; node; node = node->next)
        if (node->firstBit >= first) {
            if (node->firstBit != first)
                return 0;
            return node;
        }
    return 0;
}

static __forceinline bool TestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetNode(bv, bit);
    if (!node)
        return false;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}

static __forceinline tagSBV *GetOrAddNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = SbvAlloc(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetOrAddNode(bv, bit);
    node->bits |= BIT_masks[bit & 63];
}

// Read before the assertion, the marks go through a register.
static __forceinline unsigned char MarkOf(Tuple *t)
{
    unsigned char mark = t->mark;
    __assume(t != 0);
    return mark;
}

static __forceinline unsigned char StateOf(Tuple *t)
{
    unsigned char state = t->state;
    __assume(t != 0);
    return state;
}

// @ 0x1008ea10 forced 0,2,3,6,4,8,9,11,12,31,32,13,16,14,18,20,21,22,23,24,25,26,27,28,5,15,29,1,17,19,7,10,30; frame align pad; cse L9#1 off
int SsaMarkWeb(Tuple *phi, tagBV *visited)
{
    if (MarkOf(phi))
        return 1;
    if (StateOf(phi))
        return 0;
    unsigned long number = phi->block->number;
    if (TestBit(visited, number))
        return 0;
    SetBit(visited, number);
    for (Tuple *leaf = phi->src; leaf; leaf = leaf->next) {
        Tuple *def = leaf->link;
        if (!def) {
            phi->mark = 1;
            __assume(0);        // every operand has a definition here
        }
        if ((def->tag & 3) != 2)
            continue;
        def = def->link;
        if (def && def->opcode == 0x529 && SsaMarkWeb(def, visited)) {
            phi->mark = 1;
            return 1;
        }
    }
    return 0;
}
