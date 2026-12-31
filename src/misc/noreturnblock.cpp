#include "tuple.h"
struct tagBLOCK;
struct Edge {
    int field_0;
    Edge *next;
    tagBLOCK *from;
};
struct tagBLOCK {
    char field_0[8];
    Edge *preds;
    char field_c[0x14];
    Tuple *end;
};

// 1 when every way into a block ends in a call that does not return.
// @ 0x10085000 forced 0,7,1,4,5,9,2,3,6,8,10,11
int MscCheckNoReturnBlock(tagBLOCK *block)
{
    for (Edge *e = block->preds; e; e = e->next) {
        Tuple *last = e->from->end->prev;
        if (last->kind == 0x1a) {
            if (!MscCheckNoReturnBlock(e->from))
                return 0;
        } else if (last->opcode != 0x54e && last->opcode != 0x54d) {
            return 0;
        }
    }
    return 1;
}
