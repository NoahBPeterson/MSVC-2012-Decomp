// Building and maintaining the block-layout call graph.
#include "layout.h"

char *getmem(unsigned pool, unsigned size);          // ?getmem@@YIPADII@Z

// @ 0x10212df0 exact
tagLOGGRAPH *LayoutCreateGraph()
{
    tagLOGGRAPH *g = (tagLOGGRAPH *)getmem(5, 0x3c);
    g->head = 0;
    g->tail = 0;
    g->field_8 = 0;
    g->field_c = 0;
    g->edge_pool = 5;
    g->field_14 = 0x40;
    g->field_18 = 0x20;
    g->field_1c = 0;
    g->field_20 = 0;
    LogGraph.value = g;
    g->node_count = 0;
    g->first_node = 0;
    g->edge_count = 0;
    return g;
}

// @ 0x10212e40 exact
int __cdecl LayoutEdgeCompare(const void *pa, const void *pb)
{
    tagLOGEDGE *a = *(tagLOGEDGE **)pa;
    tagLOGEDGE *b = *(tagLOGEDGE **)pb;
    if (b->weight >= a->weight)
        return 1;
    return -1;
}

// @ 0x10213090 exact
int __cdecl LayoutNodeCompare(const void *pa, const void *pb)
{
    tagLOGNODE *a = *(tagLOGNODE **)pa;
    tagLOGNODE *b = *(tagLOGNODE **)pb;
    if (b->weight >= a->weight)
        return 1;
    return -1;
}
