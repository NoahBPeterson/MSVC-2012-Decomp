// Searches outgoing edges of a block with high frequency to find an inlinee tail.
struct tagGRAPH;
struct tagBLOCK;

struct tagFUNC {
    char pad_00[0x08];
    tagGRAPH *graph; // 0x08
};

struct Edge {
    Edge *next;           // 0x00
    char pad_04[0x08];
    tagBLOCK *target;     // 0x0c
    char pad_10[0x18];
    __int64 weight;       // 0x28
};

struct tagBLOCK {
    char pad_00[0x0c];
    Edge *edges;          // 0x0c
};

void __fastcall GrInitUnvisited2(tagGRAPH *graph);
int __fastcall PtInlFindOneInlineeTail(tagFUNC *fn, tagBLOCK *blk, int *out);

// @ 0x1017f5b0 open 100% other: whole body; original relies on LTCG keeping edx intact across GrInitUnvisited2 (omits mov esi, edx before the call) and tests esi at loop head
int __fastcall PtInlFindInlineeTail(tagFUNC *fn, tagBLOCK *blk, int *out)
{
    GrInitUnvisited2(fn->graph);
    int found = 0;
    for (Edge *e = blk->edges; e; e = e->next) {
        if (e->weight >= 10000000LL)
            found |= PtInlFindOneInlineeTail(fn, e->target, out);
    }
    return found;
}
