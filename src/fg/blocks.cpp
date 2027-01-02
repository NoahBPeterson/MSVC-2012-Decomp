// Inserting a block into a flow graph and filling in its fields.
#include "fleet/flowblocks_t192.h"

struct tagGRAPH;
struct tagGRAPHNODE;
tagGRAPHNODE *__fastcall GrInsertNode(tagGRAPH *, tagGRAPHNODE *);

// @ 0x10045860 forced 0,2,1; frame align pad
tagBLOCK *__fastcall FgInsertBlock(tagFUNC *func, tagBLOCK *block, Tuple *marker, Tuple *last)
{
    tagBLOCK *b = (tagBLOCK *)GrInsertNode((tagGRAPH *)func->graph, (tagGRAPHNODE *)block);
    b->marker = marker;
    b->last = last;
    b->number = -1;
    b->depth = 0;
    b->field_c0 = -1;
    marker->field_28 = (int)b;
    tagBLOCK *prev = b->prev;
    if (prev)
        prev->last = marker;
    return b;
}
