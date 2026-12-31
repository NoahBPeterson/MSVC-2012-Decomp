// Freeing the dominator information of a flow graph.
#include "block.h"
#include "bitvector.h"
#include "context.h"


struct tagFLOWGRAPH {
    tagBLOCK *first;          // +0
};

// @ 0x10083950 forced 0,1,2,3,4,6,7,8,5
void __fastcall FgFreeDomInfoGraph(tagFLOWGRAPH *graph)
{
    for (tagBLOCK *block = graph->first; block; block = block->next) {
        if (block->bv_9c) {
            tagBV *bv = block->bv_9c;
            int p = (signed char)bv->pool;
            bv->nextFree = tlsContext.freeVectors[p];
            tlsContext.freeVectors[p] = bv;
            block->bv_9c = nullptr;
        }
        if (block->postDominators) {
            tagBV *bv = block->postDominators;
            int p = (signed char)bv->pool;
            bv->nextFree = tlsContext.freeVectors[p];
            tlsContext.freeVectors[p] = bv;
            block->postDominators = nullptr;
        }
    }
}
