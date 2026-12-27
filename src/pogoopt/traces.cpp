// Preparing the flow graph for trace formation.
#include "tuple.h"
#include "context.h"

struct tagARC {
    tagARC *nextSucc;
    tagARC *nextPred;
    tagBLOCK *source;
    tagBLOCK *dest;
};
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *preds;
    tagARC *succs;
    char pad_10[0x18 - 0x10];
    unsigned flags;                 // bit 0: not to be put into a trace; bit 20: see below
    Tuple *first;
    Tuple *last;
    char pad_24[0xb8 - 0x24];
    int number;
};
struct tagFLOWGRAPH { tagBLOCK *first; tagBLOCK *last; };
struct tagFUNC {
    char pad_0[8];
    tagFLOWGRAPH *graph;
    char pad_c[0xe4 - 0xc];
    unsigned flags;
    char pad_e8[0xfc - 0xe8];
    tagBLOCK *separated;            // the first block of the separated code
};

void __fastcall FgBuildFlowGraphMinimal(tagFUNC *, bool);
void __fastcall RgnPropagateRegionsThruFlowGraph(tagFUNC *);
void __fastcall RgnRethreadRegions(tagFUNC *, int);
void __fastcall PogoOptCanonFlowGraph(tagFUNC *);
void __fastcall FgFindDominatorsGraph(tagFLOWGRAPH *);

// @ 0x10215480 forced 0,1,2,3,5,4,6,7,8,10,11,9,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45; conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1; spill k0; reg _b$1#2 ecx; reg t572 ecx
void __fastcall PogoOptPrepTraceFormation(tagFUNC *func)
{
    // Move each code segment pragma behind the labels that follow it.
    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        if (t->kind == 0x16 && t->opcode == 0x59e) {
            while (t->next->kind == 0x1a)
                Tuple::MoveAfter(t->next, t);
        }
    }

    tlsContext.tls_dc54 = 1;
    FgBuildFlowGraphMinimal(func, false);
    tlsContext.tls_dc54 = 0;
    if (func->flags & 0xa00000) {
        RgnPropagateRegionsThruFlowGraph(func);
        RgnRethreadRegions(func, 1);
    } else if (func->flags & 0x4000000) {
        RgnPropagateRegionsThruFlowGraph(func);
        RgnRethreadRegions(func, 0);
    }
    tlsContext.tls_dc54 = 1;
    FgBuildFlowGraphMinimal(func, false);
    tlsContext.tls_dc54 = 0;
    if (!tlsContext.profileMode)
        return;

    PogoOptCanonFlowGraph(func);
    FgFindDominatorsGraph(func->graph);
    for (tagBLOCK *b = func->graph->first; b; b = b->next)
        ;
    func->graph->last->flags |= 1;
    func->graph->first->flags |= 1;
    unsigned char kind = func->graph->last->first->prev->kind;
    __assume(kind <= 0xff);                     // always true; keeps the load apart from the compare
    if (kind == 0x1a)
        func->graph->last->prev->flags |= 1;

    // The code behind the first 0x59f tuple is separated already.
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        for (Tuple *t = b->first->next; t != b->last; t = t->next) {
            if (t->opcode == 0x59f) {
                func->separated = b;
                break;
            }
        }
        if (func->separated)
            break;
    }
    tagBLOCK *b = func->separated;
    if (b) {
        for (; b != func->graph->last; b = b->next)
            b->flags |= 1;
    }

    // Mark each block with one way in and one way out that is entered from below and that the block before it jumps
    // over, to a place not behind the one it is entered from.
    for (b = func->graph->first; b; b = b->next) {
        tagARC *pred = b->preds;
        if (pred && !pred->nextPred && b->succs && !b->succs->nextSucc) {
            int from = pred->source->number;
            if (from > b->number) {
                tagARC *arc;
                for (arc = b->prev->succs; arc; arc = arc->nextSucc) {
                    if (arc->dest->number > b->number && arc->dest->number <= from)
                        break;
                }
                if (arc)
                    b->flags |= 0x100000;
            }
        }
    }
}
