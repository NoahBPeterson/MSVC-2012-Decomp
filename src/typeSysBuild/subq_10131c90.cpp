// @ 0x10131c90 open 76%
// TypeSystem::TransitiveClosure::AddToWorkList: mark one type index in the
// closure's bit sets and queue it when it is new.
#include "../bitvect/storage.h"
#include "pool.h"
#include <vector>

tagSBV *SbvAlloc();

namespace TypeSystem {

class TransitiveClosure {
public:
    char field_0[8];
    tagBV *visited;             // 0x08: the type records already queued
    tagBV *primitives;          // 0x0c: the primitive types used
    std::vector<unsigned int, UTCPoolAllocator<38, unsigned int> > *workList;  // 0x10
private:
    void AddToWorkList(unsigned ti);
};

static __forceinline tagSBV *GetOrAddNode(tagBV *bv, unsigned long bit)
{
    tagSBV *node = bv->head;
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->head;
    while (node) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = SbvAlloc();
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

static __forceinline unsigned char TestAndSetBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetOrAddNode(bv, bit);
    BitWord mask = BIT_masks[bit & 63];
    BitWord now = node->bits | mask;
    mask &= node->bits;
    node->bits = now;
    return mask != 0;
}

static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetOrAddNode(bv, bit);
    node->bits |= BIT_masks[bit & 63];
}

void TransitiveClosure::AddToWorkList(unsigned ti)
{
    if (ti != 0) {
        if (ti >= 0x1000) {
            if (!TestAndSetBit(visited, ti))
                workList->push_back(ti);
        } else {
            SetBit(primitives, ti);
        }
    }
}

}
