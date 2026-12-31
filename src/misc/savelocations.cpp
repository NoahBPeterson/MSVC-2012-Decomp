#include "block.h"
struct tagBV;
struct Edge {
    char field_0[0xc];
    tagBLOCK *to;
};
struct tagSHRINKLOC {
    tagSHRINKLOC *next;
    tagBLOCK *block;
    int field_8;
    Edge *edge;
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;
};
unsigned char FbvTestBit(tagBV *bv, unsigned long bit);

// 1 when no block that saves a register dominates the end of the function.
// @ 0x10085a70 forced 0,1,10,2,3,5,8,9,4,6,7
int MscSaveLocationsDontReachExit(tagFUNC *func, tagSHRINKLOC **locations, unsigned long index)
{
    tagSHRINKLOC *l = locations[index];
    if (!l)
        return 0;
    tagBV *exit = func->graph->last->dominators_a8;
    for (; l; l = l->next) {
        tagBLOCK *block = l->block;
        if (!block)
            block = l->edge->to;
        if (FbvTestBit(exit, block->number_u))
            return 0;
    }
    return 1;
}
