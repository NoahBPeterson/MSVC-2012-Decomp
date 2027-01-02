// Adding an arc between two blocks of a flow graph.
#include "arc.h"
#include "func.h"
#include "block.h"
char *__fastcall getmem(unsigned pool, unsigned size);

// @ 0x10106bd0 forced 0,2,3,1; frame align pad
tagARC *__fastcall FgAddArc(tagFUNC *func, tagBLOCK *source, tagBLOCK *dest)
{
    tagFUNC *f = func;
    tagFLOWGRAPH *graph = f->graph;
    tagARC *arc = graph->freeArc;
    if (!arc)
        arc = (tagARC *)getmem(graph->pool_int, graph->size);
    else
        graph->freeArc = arc->nextOut;
    arc->nextOut = source->outgoing;
    arc->nextIn = dest->incoming;
    arc->source = source;
    arc->destination = dest;
    source->outgoing = arc;
    dest->incoming = arc;
    arc->field_10 = 0;
    arc->counted = 0;
    arc->count = 0;
    arc->countHi = 0;
    arc->number = -1;
    return arc;
}
