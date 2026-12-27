// Sets one bit of a sparse set when another bit of it is set, and gives whether it was.
#include "context.h"
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
enum tagMEMPOOL : int;

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    union {
        BitWord *words;
        tagSBV *head;
        tagBV *nextFree;
    };
    int pool : 8;
    unsigned bitCount : 24;
};

struct VectorPools {
    tagSBV *first[47];
    tagSBV *last[47];
    tagBV *vectors[47];
};

tagSBV *SbvAlloc(tagBV *);

// Copies a bit of a sparse set to another place in the set.
// @ 0x10187140 forced 0,1,2,3,4,5,11,12,14,15,16,19,18,7,8,9,10,6,13,17; counts entry=1000 fill; speed off; frame align pad; reg _toBase$1 ebx; copyprop L6#2 off
unsigned char SbvTransferSetBit(tagBV *bv, unsigned long from, unsigned long to)
{
    tagSBV **link = &bv->head;
    tagSBV *dst = *link;
    unsigned long fromBase = from & ~63UL;
    unsigned long toBase = to & ~63UL;
    for (tagSBV *src = dst; src; src = src->next) {
        if (src->firstBit <= toBase)
            dst = src;
        if (src->firstBit >= fromBase) {
            if (src->firstBit != fromBase || !(BIT_masks[from & 63] & src->bits))
                return 0;
            while (dst) {
                if (dst->firstBit >= toBase) {
                    if (dst->firstBit != toBase)
                        break;
                    dst->bits |= BIT_masks[to & 63];
                    return 1;
                }
                link = &dst->next;
                dst = *link;
            }
            tagSBV *node = SbvAlloc(bv);
            node->firstBit = toBase;
            node->next = *link;
            *link = node;
            node->bits = BIT_masks[to & 63];
            return 1;
        }
        if (src->firstBit <= toBase)
            link = &src->next;
    }
    return 0;
}
