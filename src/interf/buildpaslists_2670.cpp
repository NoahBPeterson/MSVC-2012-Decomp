// Builds the symbol list of every points-to set that is used.
#include "context.h"
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    unsigned char pool;
};
extern const unsigned __int64 BIT_masks[64];
char *getmem(unsigned pool, unsigned size);
void BuildPASListForIndex(unsigned set, unsigned next);
// SbvGetNode, inlined: the node that holds the bit, or 0.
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
// @ 0x10052670 forced 0,1,4,5,2,3,6,7,9,10,14,15,11,12,13,8
void BuildPASLists()
{
    unsigned first = tlsContext.tls_ec48;
    unsigned count = tlsContext.tls_ebc4;
    tlsContext.setsCapacity = count + 1 + count / 4;
    ((int *&)tlsContext.tls_ebc8) = (int *)getmem(0, tlsContext.setsCapacity * sizeof(int));
    for (unsigned set = 1; set <= count; set++)
        if (TestBit(tlsContext.symSets, set) && (set >= first || tlsContext.pasSets[set]))
            BuildPASListForIndex(set, set + 1);
}

