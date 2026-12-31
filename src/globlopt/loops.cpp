// Tests on the shape of a loop, and finding the block a loop ends at.
#include "block.h"
struct tagBV;


struct tagLoopEdge {
    tagBLOCK *block;
    tagLoopEdge *next;
};

struct tagLOOP {
    int field_0, field_4, field_8, field_c;
    void *field_10;
    tagBLOCK *header;
    void *field_18;
    tagBLOCK *field_1c;
    int field_20;
    tagLoopEdge *edges;
};

// A tuple-like node in the chain hanging off a block's field_8.
struct ChainNode {
    int field_0;
    ChainNode *next;
    void *field_8;
};

struct tagGRAPHNODE;
struct tagGRAPHEDGE;
tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *a, tagGRAPHNODE *b);
int FgOutArcCount(tagBLOCK *block);
int FgInArcCount(tagBLOCK *block);
unsigned char FbvTestBit(tagBV *bits, unsigned long bit);

// @ 0x1015b890 exact
unsigned char LoptHasContinue(tagLOOP *loop)
{
    ChainNode *n = (ChainNode *)loop->header->incoming;
    int count = 0;
    for (; n; n = n->next) {
        if (n->field_8 != loop->field_10 && n->field_8 != loop->field_18)
            return 1;
        ++count;
    }
    if (count != 2)
        return 1;
    return 0;
}

unsigned char LoptBlockDominatesAllExits(tagBLOCK *block, tagLOOP *loop);

tagBLOCK *LoptGetLastBlock(tagLOOP *loop);
