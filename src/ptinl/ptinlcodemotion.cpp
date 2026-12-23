// Moves or copies invariant expressions out of the remainder's entry blocks into their successors after inlining.
#include "tuple.h"
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x14];
    unsigned flags;
    Tuple *first;
    Tuple *last;
};
struct tagBLOCKLIST {
    tagBLOCK *block;
    tagBLOCKLIST *next;
    int field_8;
};
struct FlowGraph {
    tagBLOCK *first;
};
struct tagFUNC {
    char field_0[8];
    FlowGraph *graph;
};
struct tagBV {
    int field_0;
    unsigned char pool;
};
enum tagMEMPOOL { POOL_9 = 9 };
void PtInlCreateUniqueEntries(tagFUNC *, tagBLOCKLIST **, unsigned long *);
void PtInlComputeReachingAddresses(tagFUNC *);
tagBV *BvAllocPbv(tagMEMPOOL);
int PtInlBlockNotRealRmdrEntry(tagBLOCK *);
tagBLOCK *PtInlUniqueEntryPred(tagBLOCK *);
int PtInlUnsafeSuccessors(tagBLOCK *);
void SbvFreeList(tagBV *);
tagBLOCK *PtInlCodeMotionPred(tagBLOCK *);
int PtInlCodeMotionCand(Tuple *);
void PtInlGetInstrEffect(Tuple *, tagBV *, tagBV *);
void PtInlPropAssertion(Tuple *, tagBV *, tagBLOCK *, tagBLOCK *);
int PtInlMovableExpr(Tuple *, tagBV *, tagBV *);
Tuple *PtInlMoveExprToAllSuccs(Tuple *, tagBLOCK *, tagBLOCK *);
int PtInlIsConstantExpr(Tuple *);
int PtInlRedefdExpr(Tuple *, tagBV *);
void PtInlCopyExprToAllSuccs(Tuple *, tagBLOCK *, tagBLOCK *);
void PtInlCollapseEntryPoints(tagFUNC *, tagBLOCKLIST **, unsigned long *);
void PtInlCodeMotionEnd(tagFUNC *, tagBLOCKLIST *);
void SbvFree(tagBV *);
// @ 0x1017d0d0 forced 0,2,3,1,4,5,6,7,8,9,10,12,19,20,21,22,23,24,25,26,27,11,13,14,15,16,18,17; conv ?PtInlPropAssertion@@YIXPAVTuple@@PAUtagBV@@PAUtagBLOCK@@2@Z dead=3; conv ?PtInlCodeMotionEnd@@YIXPAUtagFUNC@@PAUtagBLOCKLIST@@@Z dead=1; frame align pad
void PtInlCodeMotion(tagFUNC *func, tagBLOCKLIST **entries, unsigned long *count)
{
    PtInlCreateUniqueEntries(func, entries, count);
    PtInlComputeReachingAddresses(func);
    for (tagBLOCK *b = func->graph->first; b; b = b->next)
        if (b->flags & 1)
            b->flags &= ~4;
    tagBV *kill = BvAllocPbv(POOL_9);
    kill->pool = 9;
    tagBV *gen = BvAllocPbv(POOL_9);
    gen->pool = 9;
    for (tagBLOCKLIST *entry = *entries; entry; entry = entry->next) {
        if (PtInlBlockNotRealRmdrEntry(entry->block))
            continue;
        tagBLOCK *pred = PtInlUniqueEntryPred(entry->block);
        if (PtInlUnsafeSuccessors(pred))
            continue;
        SbvFreeList(kill);
        SbvFreeList(gen);
        tagBLOCK *next;
        for (tagBLOCK *b = pred; b; b = next) {
            unsigned flags = b->flags;
            if (flags & 4)
                break;
            next = PtInlCodeMotionPred(b);
            b->flags = flags | 4;
            for (Tuple *t = b->last->prev; t != b->first; t = t->prev) {
                if (t->opcode == 0x53d)
                    PtInlPropAssertion(t, kill, b, 0);
                if (!PtInlCodeMotionCand(t))
                    PtInlGetInstrEffect(t, kill, gen);
                else if (PtInlMovableExpr(t, kill, gen))
                    t = PtInlMoveExprToAllSuccs(t, b, pred);
                else if (PtInlIsConstantExpr(t) && !PtInlRedefdExpr(t, kill)) {
                    PtInlGetInstrEffect(t, kill, gen);
                    PtInlCopyExprToAllSuccs(t, b, pred);
                } else
                    PtInlGetInstrEffect(t, kill, gen);
            }
        }
    }
    PtInlCollapseEntryPoints(func, entries, count);
    PtInlCodeMotionEnd(func, 0);
    SbvFree(gen);
    SbvFree(kill);
}
