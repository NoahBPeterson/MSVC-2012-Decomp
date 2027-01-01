// Whether an arc is the taken one in a block.
#include "fleet/tuple_s012.h"
#include "block.h"

struct tagARC {
    tagARC *next;
    int field_4;
    int field_8;
    int field_c;
};

// @ 0x101c1fe0 exact
int __fastcall FgIsTakenArc(tagARC *arc, tagBLOCK *block)
{
    tagARC *first = block->outgoing;
    tagARC *next = first->next;
    if (next->field_c != (int)block->next)
        first = next;
    return arc == first;
}
