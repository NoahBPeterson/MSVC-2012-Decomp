#include "context.h"
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x14];
    unsigned flags;
    char field_1c[0x9c];
    unsigned long index;
};
struct tagBV;
unsigned char FbvTestBit(tagBV *, unsigned long);

static __forceinline bool IsHeader(tagBLOCK *b)
{
    return (b->flags & 0x8000000) || (b->next && (b->next->flags & 0x8000000));
}

// @ 0x100721b0 forced 0,1,2,3,5,6,7,8,10,11,12,14,13,9,4
int BpLoopHeaderHeuristic(tagBLOCK *block, tagBLOCK *taken, tagBLOCK *fallthrough)
{
    int first = 0, second = 0;
    tagBV *bits = tlsContext.postDoms[block->index];
    if (!FbvTestBit(bits, taken->index) && IsHeader(taken))
        first = 1;
    if (!FbvTestBit(bits, fallthrough->index) && IsHeader(fallthrough))
        second = 1;
    return first == second ? -1 : first != 0;
}
