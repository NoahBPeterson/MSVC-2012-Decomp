#include "loop.h"
struct tagBLOCK;

// Gives a loop a new tail block, and the loops around it that ended in the same block.
// @ 0x10048480 forced 0,1,3,2~
void LgUpdateTails(tagLOOP *loop, tagBLOCK *tail)
{
    tagBLOCK *old = loop->tail;
    do {
        loop->tail = tail;
        loop = loop->parent;
    } while (loop && loop->tail == old);
}
