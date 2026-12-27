// Marks the block that tests for zero trips before a loop: a two-way branch whose taken side enters the loop's end part directly.
#include "context.h"
struct tagLOOP;
struct tagBLOCK;
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *destination;
    char field_10[0x14];
    int number;
};
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    char field_10[0x9c];
    tagLOOP *loop;
    char field_b0[8];
    int number;
};
struct tagLOOP {
    char field_0[0x18];
    tagBLOCK *last;
};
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
