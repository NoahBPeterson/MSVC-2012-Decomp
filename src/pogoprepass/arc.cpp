// Adding an arc to a block's list.
#include "arc.h"
#include "block.h"
#include "pool.h"

// @ 0x10217560 exact
void __fastcall PogoPrepAddArcToList(tagBLOCK *block, int value)
{
    tagARC *arc = (tagARC *)getmem(8, 0x38);
    arc->destination = (tagBLOCK *)value;
    arc->nextOut = block->arcs;
    block->arcs = arc;
}
