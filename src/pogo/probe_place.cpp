// Placing probes in a function and taking them out again.
#include "probe_info.h"
#include "context.h"

static __forceinline Tuple *MakeProbe(_pogo_probe_type kind)
{
    return Tuple::MakeProbeWithInfo(PogoAllocProbeInfoFromPool(kind, 0));
}

// @ 0x10201a60 exact
int __fastcall PogoAlwaysInline(tagSYMBOL *sym)
{
    if (PogoInlineSpeedSizeRatio.value <= -5)
        return 0;
    if (NoCodeGenPass.value)
        return 0;
    CallGraphNodeData *node = (CallGraphNodeData *)sym->node;
    if (node && (sym->flags_ae & 0x60) == 0x20 && !(sym->flags_ae & 1)
        && node->instrCount - MscNumFormalParameters(sym) - 1 <= 10 && !(sym->flags_u8 & 0x80)) {
        if (sym->field_34 == 4 && (sym->field_3b & 0x8000)) {
            // Holding the node in a local before the member call keeps `lea ecx, [ecx + 0x50]`.
            CallGraphNodeData *data = (CallGraphNodeData *)sym->node;
            if (data->bui.get_ipIsNoReturn())
                return 0;
        }
        return 1;
    }
    return 0;
}

static __forceinline Tuple *BranchOf(Tuple *reference)
{
    Tuple *branch = *(Tuple **)&reference->type;
    if (branch->kind == KIND_CODEADDR)
        branch = (Tuple *)branch->block;
    return branch;
}

// Gives the label a catch returns to a probe. The returns get a label of their own when other branches use it too.
// @ 0x10201cf0 forced reg _branch$1 edx; reg _ref$1 ecx; frame align pad
void __fastcall PogoAnnotateCatchRet(Tuple *t)
{
    Tuple *label = ((tagSYMBOL *)t->src->sym)->label;
    for (Tuple *ref = label->src; ref; ref = ref->next) {
        if (BranchOf(ref)->opcode != OP_CATCHRET) {
            Tuple *own = Tuple::MakeLabel(newlabel());
            Tuple::InsertBefore(label, own);
            for (Tuple *p = label->src, *next; p; p = next) {
                next = p->next;
                Tuple *branch = BranchOf(p);
                if (branch->opcode == OP_CATCHRET)
                    Tuple::ReplaceBranchTarget(branch, own, 0);
            }
            label = own;
            break;
        }
    }
    Tuple *next = label->next;
    if (!(IsProbe(next) && ProbeOf(next)->kind == PROBE_EXCEPT)) {
        Tuple *probe = MakeProbe(PROBE_EXCEPT);
        tagPROBEINFO *info = ProbeOf(probe);
        info->id = PogoAllocIDs(1);
        Tuple::InsertAfter(label, probe);
    }
}

// @ 0x10202f20 forced conv ?LgCanMakeLandingPad@@YIHPAUtagLOOP@@PAUtagFUNC@@@Z dead=1
int __fastcall PogoCanBindProbesInLoops(tagLOOP *loop, tagFUNC *func)
{
    while (loop) {
        if (!PogoCanBindProbesInLoops(loop->inner, func)
            || (tlsContext.optimizing && !FWvmSafe.value && !LgCanMakeLandingPad(loop, func))
            || !FbvTestBit(loop->latch->dominators_a8, loop->header->number))
            return 0;
        loop = loop->next;
    }
    return 1;
}

// @ 0x10203c80 forced conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1; frame align pad
void __fastcall PogoEngageProbabilityMode(tagFUNC *func, int on)
{
    if (on)
        FgBuildFlowGraphMinimal(func, false);
    if (tlsContext.profileMode) {
        GrInitDFOWalk((tagGRAPH *)func->graph);
        for (tagBLOCK *block = func->graph->first; block; block = block->next)
            block->number = -1;
        FgNumberBlocksDFO(func);
        PogoFgGenProbabilities(func);
    }
    if (!on)
        FgNumberBlocksHelper(func->graph, func->symbol, 1);
}

// @ 0x10204260 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; conv ?PogoMdLowerPathProbe@@YIXPAUtagFUNC@@PAVTuple@@@Z dead=0; reg t218 edx; reg t221 edx; reg t222 edx; reg t213 eax; reg t220 esi
void __fastcall PogoGenerateThunk(tagFUNC *func)
{
    tagSYMBOL *target = func->symbol->thunk;
    func->flags |= 0x10000;
    Tuple *entry = Tuple::MakeEntry(func);
    Tuple::InsertAfter(func->graph->first->first, entry);
    Tuple *exit = Tuple::MakeExit(func);
    Tuple::InsertBefore(func->graph->last->last, exit);
    Tuple *address = Tuple::MakeCodeAddr(0x505, target);
    Tuple *probe = MakeProbe(PROBE_PATH);
    ProbeOf(probe)->placed.path.isEntry = 1;
    ProbeOf(probe)->placed.path.functionId = ((CallGraphNodeData *)target->node)->pogoFunctionId;
    ProbeOf(probe)->placed.path.field_20 = 0;
    Tuple::InsertAfter(entry, probe);
    PogoMdLowerPathProbe(func, probe);
    Tuple::Remove(probe, 0);
    Tuple::MakeBranch(0x103, 0, address, 0, 0, Tuple::InsertBefore, exit);
}

// Marks the arcs of a cycle that needs no probe of its own.
// @ 0x102044b0 exact
void __fastcall PogoHandleTrivialCycle(tagARC *arc, POGOARCPROBE_ENUM *probes)
{
    tagBLOCK *block = arc->source;
    Tuple *last = block->last;
    Tuple *t = last->prev;
    if (t->kind == KIND_BRANCH && IsRealBranch(t) && t->opcode != OP_BRANCH) {
        tagPROBEINFO *probe = ProbeOf(t);
        if (probe->branch.type == PBT_VALUE)
            return;
        if (probe->branch.type != PBT_INTRINSIC) {
            probes[arc->index] = PAP_BRANCH;
            return;
        }
    }
    if (t->kind == KIND_SWITCH)
        return;
    for (Tuple *p = block->first->next; p != last; p = p->next)
        if (IsProbe(p))
            return;
    for (tagARC *a = block->preds; a; a = a->nextPred)
        PogoHandleTrivialCycle(a, probes);
}

// @ 0x102045f0 forced frame align pad
int __fastcall PogoInsertCallProbe(Tuple *where, Tuple *call, POGOCALLPROBETYPES type)
{
    tagPROBEINFO *probe = ProbeOf(call);
    if (probe && !probe->call.isLocalUnwind && !probe->call.noProbes) {
        __int64 count;
        State()->callsite = probe->callsite;
        if (PogoGetCallInfoCount(probe, PCP_BEFORE, &count)) {
            Tuple *p = MakeProbe(PROBE_CALL);
            ProbeOf(p)->id = probe->id + probe->call.site * 2 + type;
            Tuple::InsertBefore(where, p);
            if (type == PCP_AFTER)
                ProbeOf(p)->placed.flags |= 2;
            return 1;
        }
    }
    return 0;
}

// @ 0x10204d30 forced conv ?PogoFgCheckZeroTripTestsAndCalls@@YIHPAUtagFUNC@@H@Z dead=1; shrinkwrap off; order 0 10 < 3 < 11 < 4
void __fastcall PogoLoopRecogDone(tagFUNC *func)
{
    tlsContext.tls_10778 = 1;
    tlsContext.tls_107c4 = 1;
    tlsContext.countsOnly = 1;
    if (!PogoFgCheckZeroTripTestsAndCalls(func, 0)) {
        PogoProbedTupleMismatch(func);
        return;
    }
    int annotated = PogoFgAnnotateFlowGraph(func);
    tlsContext.tls_107c4 = 0;
    PogoRemoveProbes(func);
    if (annotated)
        PogoFixOPEXITGOTOs(func);
}

// @ 0x10205bd0 forced frame align pad
void __fastcall PogoPlaceScaleProbes(Tuple *begin, Tuple *end)
{
    if (tlsContext.tls_1075c)
        tlsContext.tls_107e0 = 1;
    if (IsProbe(begin) && ProbeOf(begin)->kind == PROBE_SCALE_BEGIN)
        return;
    Tuple *probe = MakeProbe(PROBE_SCALE_BEGIN);
    ProbeOf(probe)->id = ++tlsContext.tls_107e4;
    Tuple::InsertAfter(begin, probe);
    probe = MakeProbe(PROBE_SCALE_END);
    ProbeOf(probe)->id = tlsContext.tls_107e4;
    Tuple::InsertAfter(end, probe);
}

// @ 0x10205c70 forced frame align pad
void __fastcall PogoPreLower(tagFUNC *func)
{
    if (tlsContext.profileMode == 2 && tlsContext.graphChanges) {
        PogoSetDontExpandIntrin(func);
        PogoEngageProbabilityMode(func, 1);
    }
    if (tlsContext.profileMode == 1)
        PogoLowerValueProbes(func);
}

// @ 0x10206280 forced conv ?PogoProbeExceptEntry@@YIXPAUtagFUNC@@PAVTuple@@@Z dead=0; frame align pad
void __fastcall PogoProbeExcept(tagFUNC *func, tagBLOCK *block, Tuple *t)
{
    Tuple *probe = MakeProbe(PROBE_EXCEPT);
    ProbeOf(probe)->id = ProbeOf(t)->id;
    probe->set_region(Tuple::GetRegion(t));
    Tuple::InsertAfter(PogoMdExceptProbeLoc(t), probe);
    ProbeOf(probe)->placed.flags |= 1;
    if (t->opcode == 0x56d || t->opcode == 0x56f || t->opcode == 0x571 || t->opcode == 0x573
        || (unsigned)(t->opcode - 0x57d) <= 1)
        PogoProbeExceptEntry(func, probe);
}

// @ 0x10206310 forced frame align pad
void __fastcall PogoProbeExceptEntry(tagFUNC *func, Tuple *t)
{
    Tuple *probe = MakeProbe(PROBE_EXCEPT_ENTRY);
    ProbeOf(probe)->id = 0;
    Tuple::InsertBefore(t, probe);
    if ((1 << t->kind) & 0xaffff000)
        probe->set_region(Tuple::GetRegion(t));
}

// @ 0x10207090 forced frame align on; conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1
void __fastcall PogoRecordDynInstr(tagFUNC *func)
{
    if (PogoCollectStatistics()) {
        int saved = tlsContext.flakyCounts;
        tlsContext.flakyCounts = 1;
        FgBuildFlowGraphMinimal(func, false);
        __int64 count = PogoFgDynamicInstrCount(func);
        tlsContext.tls_10768 = count;
        PogoWriteLog("CNT:\tDynamic instruction count: %I64d\n", count);
        FgFreeExistingGraph(func);
        tlsContext.flakyCounts = saved;
    }
}

// @ 0x102071f0 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align pad
void __fastcall PogoRemoveProbes(tagFUNC *func)
{
    tlsContext.tls_107d4 = 1;
    Tuple *end = func->graph->last->last;
    for (Tuple *t = func->graph->first->first->next, *next; t != end; t = next) {
        next = t->next;
        if (t->flags & TUPLE_IS_INSTR) {
            if (IsProbe(t) && (tlsContext.profileMode == 0 || (ProbeOf(t)->kind != PROBE_EXCEPT && ProbeOf(t)->kind != 6)))
                Tuple::Remove(t, 0);
            else if (tlsContext.profileMode == 0)
                ProbeOf(t) = 0;
        }
    }
}

// A probe that several counters share goes away: none of its uses may name it any more.
// @ 0x10207d20 exact
// The __assume keeps the assignment a value of its own, read before the test of the mode as in the original.
void __fastcall PogoTupRemoveProbe(Tuple *t)
{
    if (tlsContext.tls_107d4)
        return;
    tagPROBEINFO *probe = ProbeOf(t);
    if (probe->kind != PROBE_MULTI)
        return;
    ProbeAssignment *assignment = probe->placed.assignment;
    __assume(assignment != 0);
    if (tlsContext.profileMode != 1)
        return;
    ProbeUse *use = assignment->uses;
    for (;;) {
        while (use && use->probe != t)
            use = use->next;
        if (!use)
            return;
        use->probe = 0;
    }
}
