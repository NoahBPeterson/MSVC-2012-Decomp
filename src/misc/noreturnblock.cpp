#include "arc.h"
#include "block.h"
#include "tuple.h"
// 1 when every way into a block ends in a call that does not return.
// @ 0x10085000 forced 0,7,1,4,5,9,2,3,6,8,10,11
int MscCheckNoReturnBlock(tagBLOCK *block)
{
    for (tagARC *e = block->preds; e; e = e->nextIn) {
        Tuple *last = e->source->end->prev;
        if (last->kind == 0x1a) {
            if (!MscCheckNoReturnBlock(e->source))
                return 0;
        } else if (last->opcode != 0x54e && last->opcode != 0x54d) {
            return 0;
        }
    }
    return 1;
}
