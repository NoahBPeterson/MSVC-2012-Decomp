// Assign stack element numbers and flag the kind-five subset for coloring.
#include "symbol.h"
#include "bitvector.h"

extern const unsigned __int64 BIT_masks[];
tagSBV *__fastcall SbvAlloc(tagBV *);
class StackPack {
    char pad_0[0x14];
    unsigned char mark;
    char pad_15[3];
    tagBV *allocated;
    tagSYM *first;
    tagSYM **elements;
    unsigned count;
    char pad_28[4];
    unsigned markedCount;
protected:
    void EnumerateStackElements();
};

static __forceinline tagSBV *SbvGetOrAddNode(tagBV *bv, unsigned long bit)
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
static __forceinline void SbvSetBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = SbvGetOrAddNode(bv, bit);
    node->bits |= BIT_masks[bit & 63];
}

// @ 0x100918e0 forced 0,1,2,3,4,7,10,11,12,13,14,15,16,8,9,5,6
void StackPack::EnumerateStackElements()
{
    for (tagSYM *s = first; s; s = s->next_34) {
        unsigned index = count++;
        elements[index] = s;
        if (s->kind == 5) {
            SbvSetBit(allocated, index);
            ++markedCount;
        }
        s->slot_u = index;
        if (mark && !(s->flags_44 & 1))
            s->flags_a |= 4;
    }
}
