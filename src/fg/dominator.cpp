// Freeing the dominator information of a flow graph.
#include "context.h"
struct tagBV {
    tagBV *next;              // +0
    signed char pool;         // +4
    char pad_5[3];
};

struct tagBLOCK {
    tagBLOCK *next;           // +0
    char pad_4[0x9c - 4];
    tagBV *field_9c;          // +9c
    tagBV *field_a0;          // +a0
};

struct tagFLOWGRAPH {
    tagBLOCK *first;          // +0
};

// @ 0x10083950 forced 0,1,2,3,4,6,7,8,5
void __fastcall FgFreeDomInfoGraph(tagFLOWGRAPH *graph)
{
    for (tagBLOCK *block = graph->first; block; block = block->next) {
        if (block->field_9c) {
            tagBV *bv = block->field_9c;
            int p = (signed char)bv->pool;
            bv->next = tlsContext.freeVectors[p];
            tlsContext.freeVectors[p] = bv;
            block->field_9c = nullptr;
        }
        if (block->field_a0) {
            tagBV *bv = block->field_a0;
            int p = (signed char)bv->pool;
            bv->next = tlsContext.freeVectors[p];
            tlsContext.freeVectors[p] = bv;
            block->field_a0 = nullptr;
        }
    }
}
