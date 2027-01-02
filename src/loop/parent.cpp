#include "flowblocks.h"

struct tagNATURALLOOP {
    tagNATURALLOOP *parent;
};

// @ 0x101882d0 forced 0,3,4,1,5,6,7,2
int LpIsParentLoop(tagNATURALLOOP *loop, tagNATURALLOOP *parent)
{
    for (; loop; loop = loop->parent)
        if (loop == parent)
            return 1;
    return 0;
}

// @ 0x10188140 exact
int LpBlockInLoop(tagNATURALLOOP *loop, tagBLOCK *block)
{
    return LpIsParentLoop(block->loop_b0, loop) != 0;
}
