// @ 0x10131c90 open 76% regalloc: the original is `if (ti >= 0x1000) { if (!TestAndSetBit(visited, ti)) push_back } else SetBit(primitives, ti)` over the node loop of src/bitvect, for speed; written that way it differs in the registers (node stays in eax, the old high word is spilled) and scores lower than this body
// TypeSystem::TransitiveClosure::AddToWorkList: mark one type index in the
// closure's bit sets and queue it when it is new.
#include "pool.h"
#include <vector>

struct tagSBV {
    unsigned base;              // 0x00
    unsigned bits1;             // 0x04
    unsigned bits2;             // 0x08
    tagSBV *next;               // 0x0c
};

struct tagBV {
    tagSBV *head;               // 0x00
};

extern unsigned __int64 BIT_masks[];
extern unsigned __int64 g_100013b4[];
tagSBV *SbvAlloc();

namespace TypeSystem {

class TransitiveClosure {
public:
    char field_0[8];
    tagBV *smallSet;            // 0x08
    tagBV *bigSet;              // 0x0c
    std::vector<unsigned int, UTCPoolAllocator<38, unsigned int> > workList;  // 0x10
private:
    void AddToWorkList(unsigned ti);
};

static __forceinline tagSBV *FindNode(tagBV *bv, unsigned base)
{
    tagSBV *node = bv->head;
    while (node && node->base < base)
        node = node->next;
    return node && node->base == base ? node : 0;
}

static __forceinline tagSBV *GetNode(tagBV *bv, unsigned base)
{
    tagSBV **pnext = &bv->head;
    tagSBV *node = *pnext;
    while (node && node->base < base) {
        pnext = &node->next;
        node = *pnext;
    }
    if (!node || node->base != base) {
        node = SbvAlloc();
        node->base = base;
        node->next = *pnext;
        *pnext = node;
    }
    return node;
}

void TransitiveClosure::AddToWorkList(unsigned ti)
{
    tagSBV *node;

    if (ti == 0) {
        workList.push_back(ti);
        return;
    }
    if (ti >= 0x1000) {
        unsigned old1;
        unsigned old2;
        unsigned m1;
        unsigned m2;

        node = GetNode(bigSet, ti & ~0x3f);
        old1 = node->bits1;
        old2 = node->bits2;
        m2 = (unsigned)g_100013b4[ti & 0x3f];
        m1 = (unsigned)BIT_masks[ti & 0x3f];
        node->bits1 = old1 | m1;
        node->bits2 = old2 | m2;
        if (((old1 & m1) | (old2 & m2)) == 0)
            workList.push_back(ti);
    } else {
        node = FindNode(smallSet, ti & ~0x3f);
        if (node == 0) {
            node = GetNode(smallSet, ti & ~0x3f);
            workList.push_back(ti);
        }
        node->bits1 |= (unsigned)BIT_masks[ti & 0x3f];
        node->bits2 |= (unsigned)g_100013b4[ti & 0x3f];
    }
}

}
