// build: ltcg
// Mark successors whose first tuple is available within the requested range.
#include "context.h"
struct tagSYM;
struct tagNCOLTUPRGN;
tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);

struct tagBLOCK;
struct tagEDGE {
    tagEDGE *nextSucc, *nextPred;
    tagBLOCK *from, *to;
};
struct tagBLOCK {
    char pad[0xc];
    tagEDGE *succs;
    char pad_10[0xa8];
    unsigned cluster;
};
struct ClusterSlot {
    unsigned entry, exit, start, stop;
    int marked, passThrough;
};
struct BlockData {
    char pad[0x24];
    unsigned start;
    char rest[0xc];
};

// @ 0x100c9060 forced 0,1,2,3,4,5,6,7,8,9,10,11,12; speed off; swap 50; counts entry=10000000 fill @3=20000 @4=9980000 L6#1=2790903/13678787 L6#2=27358/13651429 L9#2=13446470/26947 L11#1=12794540/651930 @1=9980000 @2=6489690; order 3 5 < 2
unsigned __fastcall NColMarkSuccessors(unsigned index, tagSYM *reg, unsigned skip, unsigned low, unsigned high)
{
    unsigned result = index + 1;
    for (tagEDGE *edge = tlsContext.blocks[index]->succs; edge; edge = edge->nextSucc) {
        unsigned block = edge->to->cluster;
        unsigned start = tlsContext.blockData[block].start;
        if (start > high || start < low || !((tagNCOLTUPRGN **&)tlsContext.tls_f678)[start])
            continue;
        ClusterSlot *hot = tlsContext.tls_f680;
        if (hot[block].entry == skip || !NColFindFirstOverlappingAvailRegion(reg, start, start))
            continue;
        if (block < result)
            result = block;
        hot[block].marked = 1;
    }
    return result;
}
