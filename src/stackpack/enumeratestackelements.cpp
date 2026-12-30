// Assign stack element numbers and flag the kind-five subset for coloring.
#include "bitvector.h"

struct tagSYM {
    char pad_0[8];
    unsigned char kind, flags, flags_a;
    char pad_b[0x29];
    tagSYM *next;
    char pad_38[8];
    unsigned slot;
    unsigned char flags44;
};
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
    for (tagSYM *s = first; s; s = s->next) {
        unsigned index = count++;
        elements[index] = s;
        if (s->kind == 5) {
            SbvSetBit(allocated, index);
            ++markedCount;
        }
        s->slot = index;
        if (mark && !(s->flags44 & 1))
            s->flags_a |= 4;
    }
}
