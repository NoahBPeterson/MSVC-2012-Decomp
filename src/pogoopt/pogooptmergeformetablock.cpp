// Folds a block into the meta block: its edges move to the meta block, edges between the two go, and the block leaves the list.
#include "arc.h"
#include "block.h"
#include "func.h"
#include "tuple.h"
#include "context.h"
struct tagGRAPH;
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
            GrDeleteEdge((tagGRAPH *)func->graph, (tagGRAPHEDGE *)arc);
        else
            FgChangeSink(arc, meta, func);
    }
    for (tagARC *arc = b->succs; arc; arc = next) {
        next = arc->nextOut;
        if (arc->destination == meta)
            GrDeleteEdge((tagGRAPH *)func->graph, (tagGRAPHEDGE *)arc);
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
