// build: ltcg
// Searches outgoing edges of a block with high frequency to find an inlinee tail.
// The whole-program link knows that GrInitUnvisited2 leaves edx (the block) alone, so e is read from edx after the
// call; the body below stands in for it and does the same.
#include "block.h"
struct tagGRAPH;

struct tagFUNC {
    char pad_00[0x08];
    tagGRAPH *graph; // 0x08
};

struct tagARC {
    tagARC *next;           // 0x00
    char pad_04[0x08];
    tagBLOCK *target;     // 0x0c
    char pad_10[0x18];
    __int64 weight;       // 0x28
};


struct tagGRAPH {
    char pad_00[0x10];
    unsigned flags_10;
};

__declspec(noinline) void __fastcall GrInitUnvisited2(tagGRAPH *graph)
{
    // The real one marks every block unvisited; it only reads its one argument.
    graph->flags_10 = 0;
}

int __fastcall PtInlFindOneInlineeTail(tagFUNC *fn, tagBLOCK *blk, int *out);

// @ 0x1017f5b0 forced 0,6,1,2,3,4,5,7
int __fastcall PtInlFindInlineeTail(tagFUNC *fn, tagBLOCK *blk, int *out)
{
    GrInitUnvisited2(fn->graph);
    int found = 0;
    for (tagARC *e = blk->edges; e; e = e->next) {
        if (e->weight >= 10000000LL)
            found |= PtInlFindOneInlineeTail(fn, e->target, out);
    }
    return found;
}
