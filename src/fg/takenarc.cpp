// Whether an arc is the taken one in a block.
#include "arc.h"
#include "tuple.h"
#include "block.h"

// @ 0x101c1fe0 exact
int __fastcall FgIsTakenArc(tagARC *arc, tagBLOCK *block)
{
    tagARC *first = block->outgoing;
    tagARC *next = first->nextOut;
    if (next->destination != block->next)
        first = next;
    return arc == first;
}
