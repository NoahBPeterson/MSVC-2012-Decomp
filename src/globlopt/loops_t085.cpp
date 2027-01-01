// Tests on the shape of a loop, and finding the block a loop ends at.
#include "loop.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct tagBV;

struct tagBLOCK {
    int field_0;
    int field_4;
    void *field_8;
    char pad_c[0x90];
    tagBV *field_9c;
    char pad_a0[0x18];
    tagBV *field_b8;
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

unsigned char LoptHasContinue(tagLOOP *loop);

// @ 0x1015cc90 forced 0,1,2,5,7,3,4,6; shrinkwrap off
unsigned char LoptBlockDominatesAllExits(tagBLOCK *block, tagLOOP *loop)
{
    tagBLOCKLIST *e = loop->edges;
    if (e) {
        _ReadWriteBarrier(); // Only read the block after the empty exit test.
        tagBV *bits = block->field_b8;
        do {
            unsigned char present = FbvTestBit(e->block->field_9c, (unsigned long)bits);
            if (!present)
                return present;
            e = e->next;
        } while (e);
    }
    return 1;
}
