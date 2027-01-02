// Tests on the shape of a loop, and finding the block a loop ends at.
#include "loop.h"
#include "block.h"

// A tuple-like node in the chain hanging off a block's field_8.
struct ChainNode {
    int field_0;
    ChainNode *next;
    void *field_8;
};

// @ 0x1015b890 exact
unsigned char LoptHasContinue(tagLOOP *loop)
{
    ChainNode *n = (ChainNode *)loop->header->incoming;
    int count = 0;
    for (; n; n = n->next) {
        if (n->field_8 != loop->field_10_void && n->field_8 != loop->field_18_void)
            return 1;
        ++count;
    }
    if (count != 2)
        return 1;
    return 0;
}

