// Adding nodes and weighted edges to the block-layout call graph.
#include "layout.h"

// @ 0x10213490 exact
tagLOGEDGE *LogMakeEdge(tagLOGNODE *from, tagLOGNODE *to, __int64 weight)
{
    tagLOGEDGE *e = (tagLOGEDGE *)GrAddEdge((tagGRAPH *)LogGraph.value, (tagGRAPHNODE *)from, (tagGRAPHNODE *)to);
    LogGraph.value->edge_count++;
    e->weight = weight;
    return e;
}

// @ 0x102134c0 exact
void LogSubComponentEdge(tagLOGNODE *from, tagLOGNODE *to, __int64 weight)
{
    tagLOGEDGE *e = (tagLOGEDGE *)GrFindEdge((tagGRAPHNODE *)from, (tagGRAPHNODE *)to);
    if (e) {
        if (e->weight > weight)
            e->weight -= weight;
        else
            e->weight = 0;
    }
}

// @ 0x10213460 exact
tagLOGNODE *LogGetComponent(tagCALLGRAPHNODE *cg)
{
    tagLOGNODE *n = cg->field_24;
    if (!n) {
        n = (tagLOGNODE *)GrAddNode((tagGRAPH *)LogGraph.value);
        n->sym = cg->field_4;
        n->component = n;
        n->field_28 = n;
        cg->field_24 = n;
        LogGraph.value->node_count++;
    }
    return n;
}
