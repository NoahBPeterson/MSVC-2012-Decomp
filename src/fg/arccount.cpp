#include "block.h"
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
};


// @ 0x10106aa0 exact
int FgInArcCount(tagBLOCK *block)
{
    int count = 0;
    for (tagARC *arc = block->incoming; arc; arc = arc->nextIn)
        ++count;
    return count;
}

// @ 0x10106a60 exact
int FgOutArcCount(tagBLOCK *block)
{
    int count = 0;
    for (tagARC *arc = block->outgoing; arc; arc = arc->nextOut)
        ++count;
    return count;
}
