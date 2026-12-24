// build: ltcg
// Mark successors whose first tuple is available within the requested range.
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
struct BlockCluster {
    unsigned entry, exit, start, stop;
    int marked, passThrough;
};
struct tagNCOLBLOCKDATA {
    char pad[0x24];
    unsigned start;
    char rest[0xc];
};

struct AllocatorState {
    char pad_0[0xf640];
    tagNCOLBLOCKDATA *blocks;
    tagBLOCK **graph;
    char pad_f650[0x28];
    tagNCOLTUPRGN **rangeAt;
    char pad_f67c[0x4];
    BlockCluster *clusters;
};
struct ThreadBlock {
    char pad_0[8];
    AllocatorState state;
};
__declspec(thread) ThreadBlock tls_0;

// @ 0x100c9060 forced 0,1,2,3,4,5,6,7,8,9,10,11,12; speed off; swap 50; counts entry=10000000 fill @3=20000 @4=9980000 L6#1=2790903/13678787 L6#2=27358/13651429 L9#2=13446470/26947 L11#1=12794540/651930 @1=9980000 @2=6489690; order 3 5 < 2
unsigned __fastcall NColMarkSuccessors(unsigned index, tagSYM *reg, unsigned skip, unsigned low, unsigned high)
{
    unsigned result = index + 1;
    for (tagEDGE *edge = tls_0.state.graph[index]->succs; edge; edge = edge->nextSucc) {
        unsigned block = edge->to->cluster;
        unsigned start = tls_0.state.blocks[block].start;
        if (start > high || start < low || !tls_0.state.rangeAt[start])
            continue;
        BlockCluster *hot = tls_0.state.clusters;
        if (hot[block].entry == skip || !NColFindFirstOverlappingAvailRegion(reg, start, start))
            continue;
        if (block < result)
            result = block;
        hot[block].marked = 1;
    }
    return result;
}
