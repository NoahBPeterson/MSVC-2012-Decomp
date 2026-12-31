// Adding an arc to a block's list.
#include "block.h"
#include "pool.h"

struct tagARC {
    tagARC *next;
    char field_4[8];
    int value;
};


// @ 0x10217560 exact
void __fastcall PogoPrepAddArcToList(tagBLOCK *block, int value)
{
    tagARC *arc = (tagARC *)getmem(8, 0x38);
    arc->value = value;
    arc->next = block->arcs;
    block->arcs = arc;
}
