// build: ltcg
// Instrumenting a function: the passes that place its probes and lower them, and the code at its entry. Afterwards, in
// the optimising build, marking which labels are hardly reached. The small functions without a marker are here because
// the code relies on the registers they leave alone; their own files have them too.
#include "bitvector.h"
#include "probe_info.h"
#include "context.h"

CHECKED_READ(line)

static const tagMEMPOOL PogoPool = (tagMEMPOOL)8;
enum { KIND_ENTRY = 0x17, KIND_MARK = 0x16 };
enum { OP_CALL_INTRINSIC = 0x549, OP_ENTRY_END = 0x5a5 };
enum { FUNC_80000 = 0x80000, FUNC_HAS_LOOPS = 0x4800000 };
enum { SYM_NOT_INSTRUMENTED = 0x800 };                  // in tagSYMBOL::flags

struct tagCALLGRAPHNODE;
struct tagCALLGRAPHEDGE;
struct tagCALLGRAPHCALLSITE { int field_0[2]; int entryCounter; };
tagCALLGRAPHEDGE *__fastcall PogoCgFindCallGraphCallee(tagCALLGRAPHNODE *, tagSYMBOL *);
tagCALLGRAPHCALLSITE *__fastcall PogoCgFindCallGraphCallSite(tagCALLGRAPHEDGE *, unsigned id);
tagSYMBOL *__fastcall PogoGenInternalCall(Tuple *, tagSYMBOL *);
int __fastcall LgFindLoops(tagFUNC *, int);
void __fastcall LgFindReachableGraph(tagFLOWGRAPH *);
void __fastcall RgnPropagateRegionsThruFlowGraph(tagFUNC *);
void __fastcall PogoBindProbes(tagFUNC *);
int __fastcall PogoCanBindProbesInLoops(tagLOOP *, tagFUNC *);
void __fastcall PogoCheckBranches(tagFUNC *);
void __fastcall PogoFgWriteFinalFG(tagFUNC *);
unsigned long __fastcall PogoLineNumber(tagFUNC *, Tuple *);
void __fastcall PogoLowerProbeTuples(tagFUNC *);
void __fastcall PogoMdAddProbeInterf(tagFUNC *);
void __fastcall PogoMdFunctionInit(tagFUNC *);
Tuple *__fastcall PogoMdGenAddReg(Tuple *, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall PogoMdGenLEA(Tuple *, tagSYM *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
void __fastcall PogoPlaceNonBranchProbes(tagFUNC *);
enum POGO_PROBE_FLAVORS { PPF_NONE = 0 };
extern "C" __declspec(dllimport) void __stdcall PogoDbWriteFunctionInfo(unsigned long line, unsigned countCount, unsigned,
    long entryCounter, const char *name, unsigned flags, int, unsigned, unsigned, int noGlobalMods, int noGlobalRefs, int);

// The thread's state, reached through an address of its own in some places.
static __forceinline CContext *Block()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}

static __forceinline Tuple *MakeProbe(_pogo_probe_type type)
{
    return Tuple::MakeProbeWithInfo(PogoAllocProbeInfoFromPool(type, 0));
}
static __forceinline CContext *Tls()
{
    CContext *block = &tlsContext;
    __assume(block != 0);
    return block;
}

// The probe made next gets the line of t.
static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    ((unsigned &)Tls()->line) = Read_line(t);
    if (Read_line(t))
        ((unsigned &)tlsContext.sourceLine) = Read_line(t) + func->firstLine_u;
}

__declspec(noinline) Tuple *__fastcall Tuple::FindNext(Tuple *t, unsigned char kind)
{
    for (t = t->next; t && t->kind != kind; t = t->next)
        ;
    return t;
}
__declspec(noinline) POGO_PROBE_FLAVORS __fastcall PogoProbeFlavorEntry(tagSYMBOL *sym)
{
    return (sym->flags_ae & 0x500) ? PPF_NONE : (POGO_PROBE_FLAVORS)((CallGraphNodeData *)sym->node)->flavor;
}
__declspec(noinline) int __fastcall PogoNeedPathProfile(tagFUNC *func)
{
    return PogoProbeFlavorEntry(func->symbol) != PPF_NONE;
}

// @ 0x10204170 forced conv ?PogoMdGenLEA@@YIPAVTuple@@PAV1@PAUtagSYM@@P6IX00@Z0@Z dead=2; conv ?PogoMdGenAddReg@@YIPAVTuple@@PAV1@00P6IX00@Z0@Z dead=3
void __fastcall PogoGenEntry(tagFUNC *func, Tuple *where)
{
    TupleType type = ((TupleType &)tlsContext.pointerType);
    if (!PogoNeedPathProfile(func))
        return;
    Tuple *address = Tuple::MakePhysReg(0xd, type);
    PogoMdGenLEA(address, tlsContext.tls_107e8, Tuple::InsertBefore, where);
    if (func->flags & FUNC_80000)
        return;
    Tuple *add = Tuple::MakePhysReg(0xc, type);
    Tuple *reg = Tuple::MakePhysReg(0xb, type);
    PogoMdGenAddReg(reg, add, reg, Tuple::InsertBefore, where);
    Tuple::InsertBefore(where, Tuple::MakePragma(OP_ENTRY_END));
}

// @ 0x102053a0 forced conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1; conv ?PogoMdFunctionInit@@YIXPAUtagFUNC@@@Z dead=0
void __fastcall PogoLowerProbes(tagFUNC *func)
{
    int bind = 1;
    tlsContext.tls_107d4 = 1;
    tlsContext.tls_10888 = 1;
    if (tlsContext.profileMode == 1) {
        freemem(PogoPool);
        PogoMdFunctionInit(func);
        PogoCheckBranches(func);
        PogoMdAddProbeInterf(func);
        FgBuildFlowGraphMinimal(func, false);
        if (!(func->symbol->flags_ae & SYM_NOT_INSTRUMENTED)) {
            PogoPlacePathProbes(func);
            if (func->flags & FUNC_HAS_LOOPS) {
                FgNumberBlocksHelper(func->graph, func->symbol, 1);
                FgFindDominatorsGraph(func->graph);
                LgFindLoops(func, 0);
                LgFindReachableGraph(func->graph);
                bind = PogoCanBindProbesInLoops(func->loops, func);
                if (bind)
                    for (tagBLOCK *block = func->graph->first; block; block = block->next)
                        block->number_9c = 0;
            }
        }
        PogoFgWriteFinalFG(func);
        if (!(func->symbol->flags_ae & SYM_NOT_INSTRUMENTED)) {
            FgNumberBlocksHelper(func->graph, func->symbol, 1);
            PogoPlaceNonBranchProbes(func);
            if (!bind)
                PogoProbeBranches(func);
            else
                PogoBindProbes(func);
            PogoLowerProbeTuples(func);
        } else {
            PogoWriteFunctionInfo(func, 0, 0);
        }
        FgBuildFlowGraphMinimal(func, false);
        RgnPropagateRegionsThruFlowGraph(func);
        FgFreeExistingGraph(func);
        freemem(PogoPool);
    }
    tlsContext.tls_10888 = 0;
}

// @ 0x102054f0 forced conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1; frame align pad
void __fastcall PogoMarkHotColdLabels(tagFUNC *func)
{
    if (!Block()->favorSpeed)
        return;
    FgBuildFlowGraphMinimal(func, false);
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        if (!block->profiled)
            continue;
        Tuple *t = Tuple::FindNextLabelOrInstrBB(block->first);
        if (!t || t->kind != KIND_LABEL)
            continue;
        tagSYMBOL *label = (tagSYMBOL *)t->field_2c;
        unsigned short flags = label->labelFlags;
        if (!(flags & 4) || !block->prev)
            continue;
        tagARC *arc = (tagARC *)GrFindEdge((tagGRAPHNODE *)block->prev, (tagGRAPHNODE *)block);
        __int64 fallThrough = arc ? arc->count : 0;
        if ((block->count - fallThrough) / (fallThrough + 1) < 3)
            label->labelFlags = flags | 0x10;
    }
}

// @ 0x10205ab0 forced frame align pad
void __fastcall PogoPlacePathProbes(tagFUNC *func)
{
    CallGraphNodeData *node = (CallGraphNodeData *)func->symbol->node;
    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        if (t->kind != KIND_CALL && t->opcode != OP_CALL_INTRINSIC)
            continue;
        tagPROBEINFO *info = ProbeOf(t);
        if (!info || info->kind == PROBE_EXCEPT || !info->call.hasPathProbe)
            continue;
        tagSYMBOL *callee = Tuple::GetCallFeSym(t);
        tagCALLGRAPHCALLSITE *site = PogoCgFindCallGraphCallSite(PogoCgFindCallGraphCallee((tagCALLGRAPHNODE *)node, callee), info->call.callSiteId);
        SetLine(func, t);
        tagSYMBOL *target = PogoGenInternalCall(t, callee);
        Tuple *probe = MakeProbe(PROBE_PATH);
        ProbeOf(probe)->placed.path.field_18 = (int)target;
        ProbeOf(probe)->placed.path.isEntry = !node->bit_12;
        ProbeOf(probe)->placed.path.functionId = node->pogoFunctionId;
        ProbeOf(probe)->placed.path.field_20 = site->entryCounter;
        Tuple::InsertBefore(t, probe);
    }
}

// @ 0x10205f90 forced conv ?FgBuildFlowGraph@@YIXPAUtagFUNC@@H@Z dead=1; frame align pad
void __fastcall PogoProbeBranches(tagFUNC *func)
{
    FgBuildFlowGraph(func, 0);
    FgNumberBlocksHelper(func->graph, func->symbol, 1);
    FgNumberArcs(func);
    POGOARCPROBE_ENUM *types = (POGOARCPROBE_ENUM *)getmem((unsigned)PogoPool, ((unsigned &)tlsContext.arcCount) * 4);
    PogoComputeArcProbeTypes(func, types);
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        Tuple *branch = block->last->prev;
        if (branch->kind != KIND_BRANCH || !IsRealBranch(branch) || branch->opcode == OP_BRANCH)
            continue;
        tagARC *taken;
        tagARC *notTaken;
        FgTakenNotTaken(block, &taken, &notTaken);
        if (types[taken->number] > PAP_COUNTED)
            PogoProbeArc(func, block, branch, ARC_TAKEN);
        if (types[notTaken->number] > PAP_COUNTED)
            PogoProbeArc(func, block, branch, ARC_FALLTHROUGH);
    }
    if (tlsContext.branchesSplit)
        PogoBindLateBranchProbes(func);
    freemem(PogoPool);
}

// @ 0x10206190 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align pad; reg t284 ebx
void __fastcall PogoProbeEntry(tagFUNC *func)
{
    Tuple *entry = Tuple::FindNext(func->graph->first->first, KIND_ENTRY);
    SetLine(func, entry);
    Tuple *where = Tuple::FindNext(entry, KIND_MARK);
    if (where->opcode != OP_ENTRY_END && tlsContext.profileMode == 1 && !(func->flags & FUNC_80000) && PogoNeedPathProfile(func))
        where = Tuple::FindNext(where, KIND_MARK);
    if (where->opcode == OP_ENTRY_END) {
        where = where->next;
        Tuple::Remove(where->prev, 1);
    }
    if (tlsContext.profileMode == 1) {
        Tuple *probe = MakeProbe(PROBE_ENTRY);
        ProbeOf(probe)->id = 0;
        Tuple::InsertBefore(where, probe);
    }
    Tuple *probe = MakeProbe(PROBE_CALL);
    ProbeOf(probe)->id = 0;
    Tuple::InsertBefore(where, probe);
}
