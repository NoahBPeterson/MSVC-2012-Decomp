#include "context.h"
struct tagGRAPHEDGE {
    tagGRAPHEDGE *next;
    int field_4;
    struct tagBLOCK *source, *destination;
    char field_10[8];
    __int64 count;
};
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[8];
    tagGRAPHEDGE *outgoing;
};
struct tagGRAPH { tagBLOCK *first; };
struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;
};
void GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);

// @ 0x10081fc0 forced 0,1,2,3,4,14,15,16,17,18,5,6,7,8,9,13/10,11,12
void FgRemoveDuplicateArcs(tagFUNC *func)
{
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        tagGRAPHEDGE *next;
        for (tagGRAPHEDGE *edge = b->outgoing; edge; edge = next) {
            next = edge->next;
            for (tagGRAPHEDGE *other = next; other; other = other->next) {
                if (other->destination == edge->destination) {
                    if (tlsContext.profileMode == 2 && tlsContext.countsOnly && !tlsContext.rebuilding)
                        other->count += edge->count;
                    GrDeleteEdge(func->graph, edge);
                    break;
                }
            }
        }
    }
}
