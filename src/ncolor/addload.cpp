// Prepend a region load. The flags and fields correspond to fixuplifetime.cpp
// and the predecessor and block arguments passed by region_loads.cpp.
#include "tuple.h"
#include "context.h"

struct tagNCOLLOAD {
    tagNCOLLOAD *next;
    int field_4;
    Tuple *def;
    unsigned predecessor;
    unsigned block;
    unsigned position;
    unsigned defPosition;
    unsigned flags;
};

struct tagNCOLREGION {
    char pad_0[0x20];
    tagNCOLLOAD *loads;
};

enum { AT_START = 1, BEFORE = 2, FLAG_8 = 8 };

char *getmem(unsigned pool, unsigned size);

// @ 0x100c9960 forced 0,1,3,2
void __fastcall NColAddLoad(tagNCOLREGION *region, unsigned pos, unsigned pred, unsigned block, unsigned flags)
{
    tagNCOLLOAD *node = (tagNCOLLOAD *)getmem(8, sizeof(tagNCOLLOAD));
    node->position = pos;
    node->predecessor = pred;
    node->block = block;
    node->flags = flags;
    node->next = region->loads;
    region->loads = node;
    if (!(flags & (AT_START | FLAG_8)) && tlsContext.tuples[pos]->kind == KIND_BLOCK)
        node->flags |= BEFORE;
}
