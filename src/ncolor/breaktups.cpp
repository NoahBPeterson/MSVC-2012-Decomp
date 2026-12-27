// build: ltcg
// Split a tuple interval where adjacent blocks have no connecting edge.
#include "context.h"
struct tagBLOCK;
struct BlockNest {
    BlockNest *next;
    char pad_4[8];
    tagBLOCK *nested;
};
struct tagBLOCK {
    char pad_0[0xc];
    BlockNest *nests;
};
struct BlockData {
    char pad_0[0x24];
    unsigned start;
    char pad_28[0xc];
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
char *getmem(unsigned, unsigned);

// Same as walks.cpp. The link sees that the successor survives the call.
__declspec(noinline) int NColBlIsSucc(tagBLOCK *succ, tagBLOCK *block)
{
    for (BlockNest *edge = block->nests; edge; edge = edge->next)
        if (edge->nested == succ)
            return 1;
    return 0;
}

// @ 0x10186fa0 forced 0,8,1,2,6,7,3,5,4; shrinkwrap off; reg t273 edx
void NColBreakUpTups(tagNCOLTUPRGN *region)
{
    unsigned lo = tlsContext.blockOf[region->start];
    unsigned end = region->end;
    unsigned hi = tlsContext.blockOf[end];
    if (lo == hi)
        return;
    tagBLOCK *block = tlsContext.blocks[lo];
    for (;;) {
        tagBLOCK *next = tlsContext.blocks[++lo];
        if (!NColBlIsSucc(next, block)) {
            tagNCOLTUPRGN *tail = (tagNCOLTUPRGN *)getmem(8, sizeof(tagNCOLTUPRGN));
            unsigned start = tlsContext.blockData[lo].start;
            tail->start = start;
            tail->end = end;
            region->end = start - 1;
            tail->next = region->next;
            if (region->next)
                region->next->prev = tail;
            tail->prev = region;
            region->next = tail;
            region = tail;
        }
        if (lo == hi)
            break;
        block = next;
    }
}
