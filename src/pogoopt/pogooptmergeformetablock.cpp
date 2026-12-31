// Folds a block into the meta block: its edges move to the meta block, edges between the two go, and the block leaves the list.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagREGION;
struct tagPROBEINFO;
struct tagSYMBOL;
struct tagBLOCK;
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *sink;
};
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *preds;
    tagARC *succs;
    int field_10[3];
    Tuple *first;
    Tuple *last;
    char pad_24[0xb8 - 0x24];
    int order;
    char pad_bc[0xd0 - 0xbc];
    __int64 count;
};
struct tagGRAPH;
struct tagFUNC {
    tagSYMBOL *sym;
    int field_4;
    tagGRAPH *graph;
    char pad_c[0x48 - 0xc];
    int lineBase;
    char pad_4c[0xe4 - 0x4c];
    int flags;
};
struct TRACEBLOCK {
    TRACEBLOCK *next;
    tagBLOCK *block;
};
struct tagTRACE {
    tagTRACE *next;
    TRACEBLOCK *blocks;
};
struct tagREGION {
    int field_0;
    int kind;
    int field_8[2];
    tagREGION *parent;
    char pad_14[0x5c - 0x14];
    Tuple *begin;
};
struct tagGRAPHEDGE;
void FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);
void FgChangeSource(tagARC *, tagBLOCK *, tagFUNC *);
void GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);
// @ 0x10214e00 forced 0,1,3,2,4,5,6,8,7,9,10,11,12,13,14; reg _arc$1 eax
tagBLOCK *PogoOptMergeForMetaBlock(tagFUNC *func, tagBLOCK *meta, tagBLOCK *b)
{
    tagARC *next;
    for (tagARC *arc = b->preds; arc; arc = next) {
        next = arc->nextIn;
        if (arc->source == meta)
            GrDeleteEdge(func->graph, (tagGRAPHEDGE *)arc);
        else
            FgChangeSink(arc, meta, func);
    }
    for (tagARC *arc = b->succs; arc; arc = next) {
        next = arc->nextOut;
        if (arc->sink == meta)
            GrDeleteEdge(func->graph, (tagGRAPHEDGE *)arc);
        else
            FgChangeSource(arc, meta, func);
    }
    meta->last = b->last;
    Tuple::Unlink(b->first);
    Tuple::Free(b->first);
    if (b->prev)
        b->prev->next = b->next;
    if (b->next)
        b->next->prev = b->prev;
    return meta;
}
