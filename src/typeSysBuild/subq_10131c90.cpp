// build: /O2
// TypeSystem::TransitiveClosure::AddToWorkList: a type index of the module (0x1000 and up) is queued the first time it is
// met; a primitive type is only marked.
#include "pool.h"
#include <vector>

typedef unsigned __int64 BitWord;
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV { tagSBV *head; };
extern const BitWord BIT_masks[];
tagSBV *SbvAlloc(tagBV *);

namespace TypeSystem {

class TransitiveClosure {
public:
    char field_0[8];
    tagBV *visited;             // 0x08
    tagBV *primitives;          // 0x0c
    std::vector<unsigned int, UTCPoolAllocator<38, unsigned int> > *workList;  // 0x10
private:
    void AddToWorkList(unsigned ti);
};

// The node that holds a bit, made and linked in order when there is none.
static __forceinline tagSBV *GetOrAdd(tagBV *bv, unsigned long bit)
{
    unsigned long base = bit & ~63UL;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    for (; node; link = &node->next, node = *link) {
        if (node->firstBit >= base) {
            if (node->firstBit == base)
                return node;
            break;
        }
    }
    node = SbvAlloc(bv);
    node->firstBit = base;
    node->next = *link;
    *link = node;
    return node;
}

static __forceinline unsigned char TestAndSet(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetOrAdd(bv, bit);
    BitWord old = node->bits;
    BitWord mask = BIT_masks[bit & 63];
    node->bits |= mask;
    if (old & mask)
        return 1;
    return 0;
}
static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    GetOrAdd(bv, bit)->bits |= BIT_masks[bit & 63];
}

// @ 0x10131c90 forced 0,1,2,3,4,5,7,6,8,17,10,11,14,16,12,13,15,9; headmerge L3#1 off; shrinkwrap off; prio _node$1 first; reg _node$1#1 edx; reg _node$1 eax; reg _mask$1 edi; reg _mask$2 esi; reg _old$1 ebx; reg _old$2 ecx; reg _ti$1#1 edx; reg t299 edx; reg t300 ecx; prio _old$2 last; reg _ti$1 ecx; reg _base$1#1 esi; reg _link$1#1 edi; prio _base$1 first; prio _link$1 first; reg t307 ecx
void TransitiveClosure::AddToWorkList(unsigned ti)
{
    if (ti == 0)
        return;
    if (ti >= 0x1000) {
        if (!TestAndSet(visited, ti))
            workList->push_back(ti);
    } else {
        SetBit(primitives, ti);
    }
}

}
