// build: ltcg
// Searches outgoing edges of a block with high frequency to find an inlinee tail.
// The whole-program link knows that GrInitUnvisited2 leaves edx (the block) alone, so e is read from edx after the
// call; the body below stands in for it and does the same.
#include "arc.h"
#include "block.h"
#include "func.h"
struct tagGRAPH;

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
    GrInitUnvisited2((tagGRAPH *)fn->graph);
    int found = 0;
    for (tagARC *e = blk->edges; e; e = e->nextOut) {
        if (e->probability >= 10000000LL)
            found |= PtInlFindOneInlineeTail(fn, e->destination, out);
    }
    return found;
}
