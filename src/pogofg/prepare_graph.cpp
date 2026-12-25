// build: ltcg
// What the flow graph goes through before and after the counts: arcs that cannot run or say nothing, blocks split at
// probes, and the arcs that stand for exceptions.
#include "flow_counts.h"

__declspec(thread) ThreadBlock tls_0;
void PogoFgMergeBlockInternal(tagFUNC *, tagBLOCK *, tagBLOCK *, int);

// These are marked in other files; the linker needs to see here which registers they leave alone.
__declspec(noinline) tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *from, tagGRAPHNODE *to)
{
    for (tagARC *arc = ((tagBLOCK *)from)->succs; arc; arc = arc->nextSucc)
        if (arc->to == (tagBLOCK *)to)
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
                    tagARC *other = arc->nextSucc;
                    if (!other)
                        break;
                    if (arc->from == other->from && arc->to == other->to)
                        DeleteArc(func, other);
                    else
                        arc = other;
                }
            }
            if (last->kind == KIND_CALL) {
                tagSYMBOL *callee = Tuple::GetCallFeSym(last);
                if (callee &&
                    ((callee->flags & 0x80) || (callee->symbolClass == 4 && callee->mayNotReturn &&
                                                NeverReturns(callee->node)))) {
                    while (tagARC *arc = block->succs)
                        DeleteArc(func, arc);
                }
            }
        }
        for (tagARC *arc = block->succs; arc; arc = arc->nextSucc)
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
        for (tagARC *arc = block->preds; arc; arc = arc->nextPred) {
            if (arc->flags & ARC_IGNORED) {
                if (!arc->counted) {
                    arc->counted = 1;
                    arc->count = 0;
                } else if (arc->count) {
                    State()->inconsistent = 1;
                }
            } else {
                ignored = 0;
            }
        }
        if (ignored) {
            Tuple *t = block->first->next;
            if (KindOf(t) == KIND_LABEL && !(t->labelSymbol->flags_47 & 1))
                found = 1;
            if (!block->preds->nextPred && Tuple::FindNextOpcodeBB(block->preds->from->first, 0x54a))
                found = 1;
        }
        for (tagARC *arc = block->succs; arc; arc = arc->nextSucc) {
            if (arc->flags & ARC_IGNORED) {
                if (!arc->counted) {
                    arc->counted = 1;
                    arc->count = 0;
                } else if (arc->count) {
                    tls_0.state.inconsistent = 1;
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
        if (State()->splitAtProbes) {
            for (Tuple *t = block->first->next; t != block->last; t = t->next) {
                if (IsProbe(t, PROBE_SPLIT)) {
                    if (Tuple::FindPrevInstrBB(t)) {
                        next = FgSplitBlock(func, block, t);
                        for (tagARC *arc = block->succs; arc; arc = arc->nextSucc)
                            FgAddArc(func, next, arc->to);
                        while (block->succs)
                            DeleteArc(func, block->succs);
                        FgAddArc(func, block, next);
                    }
                    break;
                }
            }
        }
        Tuple *last = block->last->prev;
        if (!(last->opcode == 0x551 && !last->condition && last->prev->opcode != 0x570) &&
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
    if (tls_0.state.simulatedFlow) {
        for (Scope *scope = tls_0.state.scopes; scope; scope = scope->next) {
            if (scope->kind != 2)
                continue;
            Tuple *handler = scope->handler;
            if (!handler)
                continue;
            for (ScopeExit *exit = scope->exits; exit; exit = exit->next) {
                if (exit->tuple) {
                    tagBLOCK *from = Tuple::FindBlock(exit->tuple);
                    DeleteArc(func, FindArc(from, handler->label->symbol->label->prev->block));
                }
            }
        }
    }
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        Tuple *t = block->first->next;
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        tagPROBEINFO *probe = t->probe;
        if (!probe || !block->preds || block->preds->nextPred)
            continue;
        if (probe->kind == PROBE_CALL) {
            if (t->opcode == 0x56e || !block->prev || !block->prev->succs || block->prev->succs->nextSucc)
                continue;
        } else if (probe->kind != PROBE_INTRINSIC || !probe->isCall || !probe->mayThrow) {
            continue;
        }
        if (t->opcode == 0x549) {
            Tuple *after = t->next;
            probe->simulated = 0;
            Tuple::Remove(after);
            Tuple::Remove(block->first->prev);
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
    tls_0.state.secondPass = 0;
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
        tls_0.state.regions = 0;
        if (tls_0.state.keepRegions)
            PogoFgPropagateCounts(func);
    }
    if (tls_0.state.keepRegions)
        PogoFgDisengageProbabilityMode(func);
    PogoFgCheckCountsAux(func, tls_0.state.probabilities);
    tls_0.state.line = 0;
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
    if (tls_0.state.inconsistent) {
        PogoFgInconsistencyAbort(func);
        return 0;
    }
    PogoFgThresholdComputation(func);
    tls_0.state.entryNeverRan = entry->count == 0;
    if (!tls_0.state.entryNeverRan) {
        if (entry->count)
            entry->next->count = entry->next->count > entry->count ? entry->next->count : entry->count;
        else
            entry->next->count = 1;
    }
    return counted;
}
