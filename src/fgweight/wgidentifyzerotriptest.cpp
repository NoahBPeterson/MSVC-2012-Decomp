// Marks the block that tests for zero trips before a loop: a two-way branch whose taken side enters the loop's end part directly.
#include "arc.h"
#include "loop.h"
#include "block.h"
#include "context.h"
void FgTakenNotTaken(tagBLOCK *, tagARC **, tagARC **);
// @ 0x101c2af0 exact
void WGIdentifyZeroTripTest(tagARC *arc, tagLOOP *loop)
{
    tagBLOCK *block = arc->source;
    if (block->outgoing && !block->outgoing->nextOut) {
        tagARC *in = block->incoming;
        if (!in || in->nextIn)
            return;
        block = in->source;
    }
    tagARC *second = block->outgoing->nextOut;
    if (!second || second->nextOut)
        return;
    tagARC *taken, *notTaken;
    FgTakenNotTaken(block, &taken, &notTaken);
    tagBLOCK *entered = taken->destination;
    if (loop != entered->loop)
        return;
    if (loop && entered->number < loop->last->number)
        return;
    if (((char *&)tlsContext.lastExits)[taken->number])
        return;
    tlsContext.zeroTripTests[block->number] = 1;
}
