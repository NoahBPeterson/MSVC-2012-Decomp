// Tests on the shape of a loop, and finding the block a loop ends at.
#include "loop.h"
#include "block.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct tagBV;

unsigned char FbvTestBit(tagBV *bits, unsigned long bit);

// @ 0x1015cc90 forced 0,1,2,5,7,3,4,6; shrinkwrap off
unsigned char LoptBlockDominatesAllExits(tagBLOCK *block, tagLOOP *loop)
{
    tagBLOCKLIST *e = loop->edges;
    if (e) {
        _ReadWriteBarrier(); // Only read the block after the empty exit test.
        tagBV *bits = (tagBV *)block->index_int;
        do {
            unsigned char present = FbvTestBit(e->block->bv_9c, (unsigned long)bits);
            if (!present)
                return present;
            e = e->next;
        } while (e);
    }
    return 1;
}
