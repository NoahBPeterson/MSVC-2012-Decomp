// Adding an arc between two blocks of a flow graph.
#include "func.h"
#include "block.h"
struct tagARC {
    tagARC *nextOut;      // +0
    tagARC *nextIn;       // +4
    void *source;         // +8
    void *destination;    // +c
    int field_10;         // +10
    char pad_14[4];
    int field_18;         // +18
    int field_1c;         // +1c
    unsigned char field_20; // +20
    char pad_21[3];
    int field_24;         // +24
};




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
    arc->field_20 = 0;
    arc->field_18 = 0;
    arc->field_1c = 0;
    arc->field_24 = -1;
    return arc;
}
