// Annotate a data set with dynamic profile information.
#include "datasets.h"

tagSYMBOL *PogoGetVCallSymbol(unsigned);
CHECKED_READ(flags)

// The callee of each block of a function, or null; it sits in the function's profile data.
#define BLOCK_CALLEES(pogo) (*(tagSYMBOL ***)&(pogo)->field_38[0])

// The count of block i of a data set, or 0 when the data set's function has no such block.
static __forceinline __int64 BlockCount(tagPOGODATASET *ds, int i)
{
    if (i >= 0 && (unsigned)i < (unsigned)ds->node->pogo->blockCount)
        return ds->blocks[i];
    return 0;
}

// @ 0x10218ce0 open 98% regalloc: the original keeps the callee node across the multiply and reads its profile data again
void PogoPrepDynamicInfoDataSet(tagCALLGRAPHNODE *cg, tagPOGODATASET *ds)
{
    tagPOGOFUNCDATA *pogo = cg->pogo;
    pogo->dynamicInstructions += ds->dynamicInstructions;
    cg->pogo->count += ds->count;
    for (unsigned i = 0; i < (unsigned)cg->pogo->blockCount; ++i) {
        tagSYMBOL *callee = BLOCK_CALLEES(cg->pogo)[i];
        if (callee && !(callee->node->pathsDone) && (callee->flags & 0x800)) {
            __int64 count = BlockCount(ds, i);
            if (count) {
                callee->node->pogo->count += count;
                tagCALLGRAPHNODE *node = callee->node;
                node->pogo->dynamicInstructions += node->pogo->field_5c * count;
            }
        } else if (!FPogoNotOptEditedFunc.value && callee && !(callee->node->pathsDone) &&
                   !(Read_flags(callee->node) & 0x2000)) {
            __int64 count = BlockCount(ds, i);
            callee->node->pogo->count += count;
        }
    }
    tagPROBEINFO *values = ds->values;
    if (values) {
        for (unsigned i = 0; i < values->info->count; ++i) {
            unsigned __int64 id = values->records->values[i];
            if (id) {
                tagSYMBOL *target = PogoGetVCallSymbol((unsigned)id - 1);
                if (target && !(target->node->pathsDone) && (target->flags & 0x800)) {
                    __int64 count = values->hits->values[i];
                    target->node->pogo->count += count;
                    tagPOGOFUNCDATA *targetPogo = target->node->pogo;
                    targetPogo->dynamicInstructions += targetPogo->field_5c * count;
                }
            }
        }
    }
}
