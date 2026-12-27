// Each flow pass skips the sentinel at the opposite end of the graph.
#include "context.h"
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
struct tagBV {
    union { BitWord *words; tagBV *nextFree; };
    int pool : 8;
    unsigned bitCount : 24;
};
struct tagBLOCK;
struct tagARC {
    tagARC *nextOut, *nextIn;
    tagBLOCK *source, *destination;
};
struct tagBLOCK {
    tagBLOCK *next, *prev;
    tagARC *incoming, *outgoing;
    char field_10[8];
    unsigned char flags;
    char field_19[0x9c - 0x19];
    tagBV *dom, *postDom, *dominated;
    char field_a8[0x10];
    unsigned long number;
};
struct tagFLOWGRAPH {
    tagBLOCK *first, *last;
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;
};
struct tagGRAPH;
enum tagMEMPOOL { GraphPool = 2 };

void GrInitDFOWalk(tagGRAPH *);
void FgDeleteTuples(tagBLOCK *, unsigned char);
void FgDeleteBlockAndTuples(tagFUNC *, tagBLOCK *);
tagBV *FbvCreate(tagMEMPOOL, unsigned long);
void FbvCopy(tagBV *, tagBV *);
unsigned char FbvCmp(tagBV *, tagBV *);
void BvFreePbv(tagBV *);
void FbvAnd(tagBV *, tagBV *);
void FbvAnd2to1(tagBV *, tagBV *, tagBV *);

// @ 0x10108620 forced 0,2,6,3,5,7,8,10,11,13,4,9,12/1; reg t237 ebx; shrinkwrap off
void FgThreadDFOAndFreeDeadCode(tagFUNC *func)
{
    if (tlsContext.profileMode)
        tlsContext.tls_10750 = 1;
    GrInitDFOWalk((tagGRAPH *)func->graph);
    for (tagBLOCK *b = func->graph->first; b != func->graph->last; b = b->next) {
        if (!(b->flags & 1))
            FgDeleteTuples(b, 0);
    }
    tagBLOCK *next;
    for (tagBLOCK *b = func->graph->first; b != func->graph->last; b = next) {
        next = b->next;
        if (!(b->flags & 1))
            FgDeleteBlockAndTuples(func, b);
    }
    if (tlsContext.profileMode)
        tlsContext.tls_10750 = 0;
}

// @ 0x1006f5c0 forced 0,1,2,3,4,7,9,10,12,13,14,15,5,6,11,8; frame align pad; reg t295 esi
void FgCorrectPostDominators2(tagFUNC *func)
{
    tagBLOCK *exitBlock = func->graph->last;
    CContext *state = &tlsContext;
    __assume(state != 0);
    tagBV *work = FbvCreate(GraphPool, ((unsigned long &)state->blockCount));
    int changed;
    do {
        changed = 0;
        for (tagBLOCK *b = exitBlock->prev; b; b = b->prev) {
            if (b->number == ~0UL || !b->outgoing)
                continue;
            tagARC *arc = b->outgoing;
            if (arc->nextOut && !arc->nextOut->nextOut)
                FbvAnd2to1(work, arc->destination->postDom, arc->nextOut->destination->postDom);
            else {
                FbvCopy(work, arc->destination->postDom);
                for (arc = arc->nextOut; arc; arc = arc->nextOut)
                    FbvAnd(work, arc->destination->postDom);
            }
            work->words[b->number >> 6] |= BIT_masks[b->number & 63];
            tagBV *old = b->postDom;
            if (!FbvCmp(work, old)) {
                b->postDom = work;
                work = old;
                changed = 1;
            }
        }
    } while (changed);
    BvFreePbv(work);
}
