// Insertion of a statement block into a flow graph: the block is split before a tuple, and what left it leaves the
// new half instead.
#include "tuple.h"
#include "context.h"

struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *destination;
    int field_10;
    int field_14;
    __int64 count;              // the profile's
    unsigned char field_20;
    int field_24;
};

struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    char field_10[0x9c];
    struct tagLOOP *loop;       // 0xac
};

struct tagFLOWGRAPH {
    char field_0[0x10];
    int pool;
    int field_14;
    int arcSize;
    int field_1c;
    tagARC *freeArc;
};

struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;
};

char *__fastcall getmem(unsigned int, unsigned int);
tagBLOCK *__fastcall FgSplitBlock(tagFUNC *func, tagBLOCK *block, Tuple *t);

static __forceinline void DeleteArc(tagFLOWGRAPH *graph, tagARC *arc)
{
    tagARC **link = &arc->source->outgoing;
    while (*link && *link != arc)
        link = &(*link)->nextOut;
    *link = arc->nextOut;
    link = &arc->destination->incoming;
    while (*link && *link != arc)
        link = &(*link)->nextIn;
    *link = arc->nextIn;
    arc->nextOut = graph->freeArc;
    graph->freeArc = arc;
}

static __forceinline tagARC *AddArc(tagFUNC *func, tagBLOCK *source, tagBLOCK *dest)
{
    tagFLOWGRAPH *graph = func->graph;
    tagARC *arc = graph->freeArc;
    if (arc)
        graph->freeArc = arc->nextOut;
    else
        arc = (tagARC *)getmem(graph->pool, graph->arcSize);
    arc->nextOut = source->outgoing;
    arc->nextIn = dest->incoming;
    arc->source = source;
    arc->destination = dest;
    source->outgoing = arc;
    dest->incoming = arc;
    arc->field_10 = 0;
    arc->field_20 = 0;
    arc->count = 0;
    arc->field_24 = -1;
    return arc;
}

static __forceinline void ChangeSource(tagARC *arc, tagBLOCK *block, tagFUNC *func)
{
    int extra = arc->field_10;
    tagBLOCK *dest = arc->destination;
    __int64 count;              // both are set, and used, only with a profile
    int profile;
    if (tlsContext.profileMode == 2) {
        count = arc->count;
        profile = arc->field_20;
    }
    DeleteArc(func->graph, arc);
    tagARC *added = AddArc(func, block, dest);
    added->field_10 = extra;
    if (tlsContext.profileMode == 2) {
        added->count = count;
        added->field_20 = (unsigned char)profile;
    }
}

// @ 0x10106730 forced 0,1,2,4,7,5,8,11,9,12,13,15,17,18,19,21,22,10,20,6/3,14,16; reg t426 eax; reg t427 eax; reg t431 eax; reg t432 eax; reg arc edx
tagBLOCK *__fastcall VNF_InsertStmtBlock(tagFUNC *func, tagBLOCK *b, Tuple *t)
{
    tagBLOCK *split = FgSplitBlock(func, b, t);
    split->loop = b->loop;
    for (tagARC *arc = b->outgoing; arc; ) {
        tagARC *next = arc->nextOut;
        ChangeSource(arc, split, func);
        arc = next;
    }
    AddArc(func, b, split);
    b->next = split;
    split->prev = b;
    return split;
}
