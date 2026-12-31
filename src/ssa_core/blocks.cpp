#include "block.h"
#include "ssa.h"


struct tagFUNC {
    char field_0[8];
    tagBLOCK **blocks;
};

// The block delimiters themselves do not get a containing block.
// @ 0x100867a0 forced 0,5,6,7,1,4,2,3
void SsaSetContainingBlocks(tagFUNC *func)
{
    for (tagBLOCK *block = *func->blocks; block; block = block->next)
        for (Tuple *t = block->first->next; t != block->last; t = t->next)
            if (t->flags & 1)
                t->containingBlock = block;
}

// @ 0x1018da90 forced 0,5,6,7,1,4,2,3
void SsaClearContainingBlocks(tagFUNC *func)
{
    for (tagBLOCK *block = *func->blocks; block; block = block->next)
        for (Tuple *t = block->first->next; t != block->last; t = t->next)
            if (t->flags & 1)
                t->containingBlock = 0;
}
