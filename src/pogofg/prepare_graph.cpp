// build: ltcg
// What the flow graph goes through before and after the counts: arcs that cannot run or say nothing, blocks split at
// probes, and the arcs that stand for exceptions.
#include "flow_counts.h"
#include "context.h"

void PogoFgMergeBlockInternal(tagFUNC *, tagBLOCK *, tagBLOCK *, int);

// These are marked in other files; the linker needs to see here which registers they leave alone.
__declspec(noinline) tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *from, tagGRAPHNODE *to)
{
    for (tagARC *arc = ((tagBLOCK *)from)->succs; arc; arc = arc->nextOut)
        if (arc->destination == (tagBLOCK *)to)
            return (tagGRAPHEDGE *)arc;
    return 0;
}
__declspec(noinline) Tuple *Tuple::FindPrevInstrBB(Tuple *t)
{
    for (t = t->prev; t; t = t->prev) {
        if (t->flags & TUPLE_IS_INSTR)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

static __forceinline bool NeverReturns(CallGraphNode *node) { return node->summary.get_ipIsNoReturn(); }

// One arc is enough from a block that cannot choose, and none leaves a block that ends with a call that never returns.
// @ 0x1020d2c0 forced reg _other$1 edx; reg _arc$1#3 edx
void PogoFgInitFlowGraph(tagFUNC *func, int)
{
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        Tuple *last = Tuple::FindPrevInstrBB(block->last);
        if (last) {
            if (last->kind != KIND_SWITCH && !IsConditional(last)) {
                for (tagARC *arc = block->succs; arc;) {
                    tagARC *other = arc->nextOut;
                    if (!other)
                        break;
                    if (arc->source == other->source && arc->destination == other->destination)
                        DeleteArc(func, other);
                    else
                        arc = other;
                }
            }
            if (last->kind == KIND_CALL) {
                tagSYMBOL *callee = Tuple::GetCallFeSym(last);
                if (callee &&
                    ((callee->flags & 0x80) || (callee->symbolClass == 4 && callee->mayNotReturn &&
                                                NeverReturns((CallGraphNode *)callee->node)))) {
                    while (tagARC *arc = block->succs)
                        DeleteArc(func, arc);
                }
            }
        }
        for (tagARC *arc = block->succs; arc; arc = arc->nextOut)
            arc->flags = 0;
    }
}

// The kind goes through an asserted value: c2 gives it a register of its own, which `t` then avoids, and folds the
// read into the compare afterwards. The assertion is invented.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind != 0);
    return kind;
}

// A block all of whose arcs in or out are ignored did not run.
// @ 0x1020d3d0 exact
void PogoFgInitIgnoredArcs(tagFUNC *func)
{
    if (!(func->flags & 0x4a00000))
        return;
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        int ignored = block->preds != 0;
        int found = 0;
        for (tagARC *arc = block->preds; arc; arc = arc->nextIn) {
            if (arc->flags & ARC_IGNORED) {
                if (!arc->counted) {
                    arc->counted = 1;
                    arc->count = 0;
                } else if (arc->count) {
                    State()->badCounts = 1;
                }
            } else {
                ignored = 0;
            }
        }
        if (ignored) {
            Tuple *t = block->first->next;
            if (KindOf(t) == KIND_LABEL && !(t->labelSymbol->flags_47 & 1))
                found = 1;
            if (!block->preds->nextIn && Tuple::FindNextOpcodeBB(block->preds->source->first, 0x54a))
                found = 1;
        }
        for (tagARC *arc = block->succs; arc; arc = arc->nextOut) {
            if (arc->flags & ARC_IGNORED) {
                if (!arc->counted) {
                    arc->counted = 1;
                    arc->count = 0;
                } else if (arc->count) {
                    tlsContext.badCounts = 1;
                }
            } else {
                ignored = 0;
            }
        }
        if (ignored || found) {
            block->counted = 1;
            block->count = 0;
        }
    }
}

// Splits the blocks at the probes that ask for it, and numbers the blocks that have something in them.
// @ 0x1020d5a0 forced frame align pad
void PogoFgPrepFinalFG(tagFUNC *func)
{
    int number = 1;
    for (tagBLOCK *next = func->graph->first; next;) {
        tagBLOCK *block = next;
        next = next->next;
        block->number = -1;
        if (State()->hasSwitches) {
            for (Tuple *t = block->first->next; t != block->last; t = t->next) {
                if (IsProbe(t, PROBE_SPLIT)) {
                    if (Tuple::FindPrevInstrBB(t)) {
                        next = FgSplitBlock(func, block, t);
                        for (tagARC *arc = block->succs; arc; arc = arc->nextOut)
                            FgAddArc(func, next, arc->destination);
                        while (block->succs)
                            DeleteArc(func, block->succs);
                        FgAddArc(func, block, next);
                    }
                    break;
                }
            }
        }
        Tuple *last = block->last->prev;
        if (!(last->opcode_u32 == 0x551 && !last->condition_3c && last->prev->opcode_u32 != 0x570) &&
            Tuple::FindNextLabelOrInstrBB(block->first))
            block->number = number++;
        else
            block->number = -3;
    }
}

// Takes out the arcs that stand for exceptions, and puts blocks together that were cut apart for them.
// @ 0x1020e120 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,23,24,25~,18,19,20,21,22,26,27,28,29,30,31,32; shrinkwrap off; reg t381 eax
int PogoFgRemoveSimulatedSEHFlow(tagFUNC *func)
{
    int changed = 0;
    if (tlsContext.tls_10884) {
        for (Scope *scope = ((Scope *&)tlsContext.tries); scope; scope = scope->next) {
            if (scope->kind != 2)
                continue;
            Tuple *handler = scope->handler;
            if (!handler)
                continue;
            for (ScopeExit *exit = scope->exits; exit; exit = exit->next) {
                if (exit->tuple) {
                    tagBLOCK *from = Tuple::FindBlock(exit->tuple);
                    DeleteArc(func, FindArc(from, handler->label_30->symbol->label->prev->bb));
                }
            }
        }
    }
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        Tuple *t = block->first->next;
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        tagPROBEINFO *probe = t->probe;
        if (!probe || !block->preds || block->preds->nextIn)
            continue;
        if (probe->kind == PROBE_CALL) {
            if (t->opcode_u32 == 0x56e || !block->prev || !block->prev->succs || block->prev->succs->nextOut)
                continue;
        } else if (probe->kind != PROBE_INTRINSIC || !probe->call.isCall || !probe->call.mayThrow) {
            continue;
        }
        if (t->opcode_u32 == 0x549) {
            Tuple *after = t->next;
            probe->call.noProbes = 0;
            Tuple::Remove(after, 0);
            Tuple::Remove(block->first->prev, 0);
            block = block->prev;
            PogoFgMergeBlockInternal(func, block, block->next, 1);
        } else {
            block = block->prev;
            PogoFgMergeBlockInternal(func, block, block->next, 0);
        }
        changed = 1;
    }
    return changed;
}

int FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
int PogoFgExpandFlow(tagFUNC *);
void PogoFgPrepForAnnotation(tagFUNC *, int);
void PogoFgRemoveRedundantExceptProbes(tagFUNC *);
int PogoFgGatherCounts(tagFUNC *);
void PogoFgPropagateCounts(tagFUNC *);
void PogoAnnotateBranches(tagFUNC *);
void PogoFgScaleCounts(tagFUNC *);
void PogoFgDisengageProbabilityMode(tagFUNC *);
void PogoFgCheckCountsAux(tagFUNC *, int);
int FuncHasScopeExitFlow(tagFUNC *);
void FgUnFixScopeGotoFlow(tagFUNC *);
void FgFreeDomInfoGraph(tagFLOWGRAPH *);
void FgFindDominatorsGraph(tagFLOWGRAPH *);
void PogoFgInconsistencyAbort(tagFUNC *);
void PogoFgThresholdComputation(tagFUNC *);

// Gives every block and branch of the function its count from the profile. Returns whether the profile had any.
// @ 0x1020a250 forced conv ?PogoFgPrepForAnnotation@@YIXPAUtagFUNC@@H@Z dead=0,1; conv ?PogoFgInitFlowGraph@@YIXPAUtagFUNC@@H@Z dead=1; prio _entry$1 first; reg _entry$1 edi
int PogoFgAnnotationPropagation(tagFUNC *func)
{
    tlsContext.tls_1087c = 0;
    FgNumberBlocksHelper(func->graph, func->symbol, 1);
    PogoFgInitFlowGraph(func, 1);
    if (PogoFgExpandFlow(func))
        FgNumberBlocksHelper(func->graph, func->symbol, 1);
    PogoFgPrepForAnnotation(func, 1);
    PogoFgRemoveRedundantExceptProbes(func);
    int counted = PogoFgGatherCounts(func);
    PogoFgInitIgnoredArcs(func);
    PogoFgPropagateCounts(func);
    if (counted) {
        PogoAnnotateBranches(func);
        PogoFgScaleCounts(func);
        tlsContext.tls_10880 = 0;
        if (tlsContext.tls_1075c)
            PogoFgPropagateCounts(func);
    }
    if (tlsContext.tls_1075c)
        PogoFgDisengageProbabilityMode(func);
    PogoFgCheckCountsAux(func, tlsContext.flakyCounts);
    tlsContext.line = 0;
    if (FuncHasScopeExitFlow(func))
        FgUnFixScopeGotoFlow(func);
    PogoAnnotateBranches(func);
    int changed = 0;
    if (func->flags & 0x4000000)
        changed = PogoFgRemoveSimulatedSEHFlow(func);
    tagBLOCK *entry = func->graph->first;
    if (changed) {
        FgNumberBlocksHelper(func->graph, func->symbol, 1);
        if (entry->dominators) {
            FgFreeDomInfoGraph(func->graph);
            FgFindDominatorsGraph(func->graph);
        }
    }
    if (tlsContext.badCounts) {
        PogoFgInconsistencyAbort(func);
        return 0;
    }
    PogoFgThresholdComputation(func);
    tlsContext.tls_107c8 = entry->count == 0;
    if (!tlsContext.tls_107c8) {
        if (entry->count)
            entry->next->count = entry->next->count > entry->count ? entry->next->count : entry->count;
        else
            entry->next->count = 1;
    }
    return counted;
}
