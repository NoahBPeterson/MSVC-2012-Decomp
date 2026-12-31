// Marking a function's flow graph dead before the local global optimiser recomputes it.
#include "func.h"
#include "block.h"

struct tagARC {
    tagARC *next;
    int field_4[3];
    unsigned flags;                               // bit 0: dead
};

// @ 0x1007c4e0 forced 0,1,3,4,5,2
void LgoInitFgDead(tagFUNC *func)
{
    tagBLOCK *b = func->blocks_8_block;                   // a header: the blocks start at its next
    while ((b = b->next) != 0) {
        b->flags |= 1;
        for (tagARC *e = b->edges; e; e = e->next)
            e->flags |= 1;
    }
}
