#include "arc.h"
#include "block.h"
#include "tuple.h"
struct BranchInfo {
    char field_0[0x20];
    __int64 taken;
    __int64 fallThrough;
    char field_30[0x20];
};
char *getmem(unsigned pool, unsigned size);

// Writes the counts of the two ways out of a block to its branch.
// @ 0x10082cc0 forced 0,1,2,4,6,7,3,5,8
void BpAnnotateBranchTuple(Tuple *t, tagBLOCK *block)
{
    tagBLOCK *next = block->next;
    if (!t->info)
        t->info = (tagSWITCHINFO *)getmem(0, sizeof(BranchInfo));
    BranchInfo *info = (BranchInfo *)t->info;
    for (tagARC *e = block->succs; e; e = e->nextOut)
        if (e->destination == next)
            info->fallThrough = e->probability;
        else
            info->taken = e->probability;
}
