// Join consecutive tuple ranges only when the next block is a control-flow successor.
#include "ncolranges.h"
#include "block.h"
#include "context.h"

int __fastcall NColBlIsSucc(tagBLOCK *, tagBLOCK *);

// @ 0x10186af0 forced 0,1,2,3,6,7,8,9,4,5
void __fastcall NColMergeAdjacentRanges(tagNCOLTUPRGN *list)
{
    tagNCOLTUPRGN *cur = list->next;
    if (!cur)
        return;
    do {
        unsigned end = list->end;
        if (end + 1 == cur->start) {
            tagBLOCK *block = tlsContext.blocks[tlsContext.blockOf[end]];
            tagBLOCK *succ = block->next;
            if (NColBlIsSucc(succ, block)) {
                list->end = cur->end;
                list->next = cur->next;
                if (list->next)
                    list->next->prev = list;
                continue;
            }
        }
        list = cur;
    } while ((cur = list->next) != 0);
}
