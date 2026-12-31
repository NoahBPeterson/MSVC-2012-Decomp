// Whether a block is being added to the cluster of a loop body (uses.cpp has the function open: its blocks
// are the original's once their order is forced, so that is what its marker says here).
#include "block.h"

// A basic block. Only what this reads is named.

int NColAppearsInLoop(tagBLOCK *block);

// A block that joins a cluster and is not in the loop: the cluster is growing by a loop body.
// @ 0x1018a120 forced 0,1,3,2
int NColAddingLoopBodyToCluster(tagBLOCK *block, unsigned flag)
{
    int result = 0;
    if (block->loop_int != 0 && NColAppearsInLoop(block) == 0)
        result = 1;
    return result;
}
