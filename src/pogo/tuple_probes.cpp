// build: ltcg
// The probes of single tuples: which tuples need one, placing the probes of a call, and keeping the counts of a tuple
// that goes away. The small functions without a marker are here because the code relies on the registers they leave
// alone; their own files have them too.
#include "probe_info.h"

CHECKED_READ(node)


static const tagMEMPOOL ProbePool = (tagMEMPOOL)9;

enum { OP_CALL_INTRINSIC = 0x549 };
enum { LOCAL_UNWIND = 0xb94 };                          // an intrinsic number
enum { OP_LOOP_BEGIN = 0x50d, OP_LOOP_BEGIN_2 = 0x524 };
enum { KIND_IS_LEAF = 6 };                              // a mask of tuple kinds

enum { TYPE_IS_INTEGER = 0x1e };                         // a mask of type classes
void __fastcall PogoDuplicateBranch(Tuple *from, Tuple *to, int noCounts);
void __fastcall PogoDuplicateCallIntrin(Tuple *from, Tuple *to, int noCounts);

struct tagSYM {
    char field_0[0x18];
    Tuple *def;                                         // 0x18  the tuple that sets it
    int field_1c;
    unsigned long number;                               // 0x20
};
struct tagBV { void *first; unsigned char pool; };
struct tagCALLGRAPHNODE;
struct tagCALLGRAPHEDGE;
struct tagCALLGRAPHCALLSITE { int field_0[2]; int entryCounter; };
tagCALLGRAPHEDGE *__fastcall PogoCgFindCallGraphCallee(tagCALLGRAPHNODE *, tagSYMBOL *);
tagCALLGRAPHCALLSITE *__fastcall PogoCgFindCallGraphCallSite(tagCALLGRAPHEDGE *, unsigned id);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void __fastcall SbvFree(tagBV *);
void __fastcall SbvSetBit(tagBV *, unsigned long);
unsigned char __fastcall SbvTestAndClrBit(tagBV *, unsigned long);
int __fastcall CgiIntrinProducesFlow(unsigned short number);
int __fastcall PogoMdIntrinIsCall(unsigned short number);
int __fastcall PogoLabelNeedsExceptProbe(Tuple *);
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;

// The compiler's thread-local state up to what is used here. A definition: the link with the callees below places it.
struct ThreadBlock {
    char field_0[0xdccc];
    tagFUNC *func;                                      // 0xdccc  the function being compiled
    char field_dcd0[0xdd24 - 0xdcd0];
    tagSYMBOL *funcSymbol;                              // 0xdd24
    char field_dd28[0x1073c - 0xdd28];
    int mode;                                           // 0x1073c  1: instrument, 2: optimise with a profile
    int field_10740;
    int field_10744;
    int field_10748[2];
    int field_10750;
    char field_10754[0x107c0 - 0x10754];
    tagPOGOCALLSITE *callsite;                          // 0x107c0
};
__declspec(thread) ThreadBlock tls_0;

static __forceinline tagPROBEINFO *ProbeAt(Tuple *t)
{
    __assume(t != 0);
    return ProbeOf(t);
}
static __forceinline tagPROBEINFO *Probe(Tuple *t)
{
    tagPROBEINFO *info = ProbeOf(t);
    __assume(info != 0);
    return info;
}
static __forceinline ThreadBlock *Block()
{
    ThreadBlock *block = &tls_0;
    __assume(block != 0);
    return block;
}
static __forceinline int Mode() { return Block()->mode; }
static __forceinline Tuple *DefOf(tagSYM *sym)
{
    __assume(sym != 0);
    return sym->def;
}
static __forceinline unsigned long NumberOf(tagSYM *sym)
{
    __assume(sym != 0);
    return sym->number;
}
static __forceinline int IsUnwind(unsigned short intrinsic)
{
    __assume(intrinsic < 0x4000);
    return intrinsic == LOCAL_UNWIND;
}
static __forceinline int IsFlow(unsigned short intrinsic)
{
    return PogoMdIntrinIsCall(intrinsic) || CgiIntrinProducesFlow(intrinsic);
}
static __forceinline int IsLoopBegin(Tuple *t)
{
    return t->opcode == OP_LOOP_BEGIN || t->opcode == OP_LOOP_BEGIN_2;
}
static __forceinline int IsKindIn(unsigned char kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}
// The number of the counter before (0) or after (1) a call.
static __forceinline unsigned CallCounter(tagPROBEINFO *info, int which) { return info->id + info->call.site * 2 + which; }

static __forceinline Tuple *MakeProbe(_pogo_probe_type type)
{
    return Tuple::MakeProbeWithInfo(PogoAllocProbeInfoFromPool(type, 0));
}

__declspec(noinline) Tuple *__fastcall Tuple::FindNext(Tuple *t, unsigned char kind)
{
    for (t = t->next; t && t->kind != kind; t = t->next)
        ;
    return t;
}
__declspec(noinline) Tuple *__fastcall Tuple::FindPrev(Tuple *t, unsigned char kind)
{
    for (t = t->prev; t && t->kind != kind; t = t->prev)
        ;
    return t;
}
__declspec(noinline) int __fastcall PogoIsLocalUnwind(Tuple *t)
{
    if (t->kind == KIND_INTRINSIC) {
        if (t->intrinsic == LOCAL_UNWIND)
            return 1;
    } else if (t->kind == KIND_CALL && ProbeOf(t) && ProbeOf(t)->kind == PROBE_EXCEPT && (ProbeOf(t)->placed.flags & 8)) {
        return 1;
    }
    return 0;
}
__declspec(noinline) int __fastcall PogoMdIntrinIsCall(unsigned short number)
{
    int n = number;
    return n == 0xd8 || n == 0xdb || n == 0x11e || n == 0x12b || (n > 0x150 && n <= 0x152);
}
__declspec(noinline) int __fastcall PogoMdValueProfileOpcode(Tuple *t)
{
    unsigned opcode = t->opcode;
    return opcode >= 0x534 && opcode <= 0x536;
}
__declspec(noinline) int __fastcall CgiIntrinProducesFlow(unsigned short number)
{
    int n = number;
    return (n >= 0xa3 && n <= 0xa7) || n == 0xaa || n == 0xd8 || (n >= 0x34b && n <= 0x34f);
}

// Two callers of FindPrev and FindNext, so that the link does not make the kind a constant of the callee.
int __fastcall PogoAlwaysInline(tagSYMBOL *);
int __fastcall PogoShouldAbortInline(tagFUNC *func)
{
    if (!PogoAlwaysInline(func->symbol))
        return 0;
    return Tuple::FindNext(func->graph->first->first, KIND_CALL) != 0;
}
void __fastcall PogoHandleLateIntrinsicBranch(Tuple *t, int taken)
{
    tagPROBEINFO *info = PogoSetBranchInfo(t, PBT_INTRINSIC, 0);
    if (tls_0.mode == 2) {
        tagBLOCK *block = BlockOf(Tuple::FindPrev(t, KIND_BLOCK));
        info->branch.taken = taken ? block->count : 0;
        info->branch.notTaken = taken ? 0 : block->count;
        info->branch.hasCounts = 1;
    }
}

// @ 0x102024e0 forced conv ?PogoPlaceMultiProbeAssignments@@YIXPAUtagLOOP@@PAVTuple@@11@Z dead=0
void __fastcall PogoBindCallProbe(tagBLOCK *, Tuple *call)
{
    tagPROBEINFO *info = ProbeOf(call);
    if (!info)
        return;
    Tuple *loopBranch = info->call.loopBranch;
    if (!loopBranch || !ProbeOf(loopBranch)->branch.isLoopBranch || !PogoCallNeedsProbes(call))
        return;
    Tuple *before = Tuple::FindPrev(call, KIND_PRAGMA);
    Tuple *after = Tuple::FindNext(call, KIND_PRAGMA);
    ProbeOf(before)->kind = PROBE_ASSIGNED_AFTER;
    ProbeOf(before)->placed.path.field_18 = (int)info->call.counters.before;
    ProbeAt(before)->placed.path.number = info->id + 2;
    ProbeOf(after)->kind = PROBE_ASSIGNED_AFTER;
    ProbeOf(after)->placed.path.field_18 = (int)info->call.counters.after;
    ProbeAt(after)->placed.path.number = info->id + 3;
    Tuple *where = PogoMdFallThroughProbeLoc(loopBranch);
    PogoPlaceMultiProbeAssignments(0, where, loopBranch, before);
    PogoPlaceMultiProbeAssignments(0, where, loopBranch, after);
}

// @ 0x10202e80 exact
int __fastcall PogoCallNeedsProbes(Tuple *call)
{
    tagPROBEINFO *info = ProbeOf(call);
    if (!info)
        return 0;
    if (PogoIsLocalUnwind(call))
        return 0;
    if (info->call.noProbes)
        return 0;
    if (!(tls_0.func->flags & 0x4a00000)) {
        tagSYMBOL *callee = Tuple::GetCallFeSym(call);
        // One return for each test: with a single condition esi is saved after the early returns.
        if (info->call.field_14)
            return 1;
        if (!callee)
            return 1;
        if (!(callee->field_3b & 0x8000))
            return 1;
        if (!Read_node(callee)->bui.get_ipPogoWillReturn())
            return 1;
        if (callee == tls_0.funcSymbol)
            return 1;
        if (PogoMasterFlag.value == 1 && callee->thunkTarget == tls_0.funcSymbol)
            return 1;
        return 0;
    }
    return 1;
}

// @ 0x102060b0 exact
void __fastcall PogoProbeCall(tagBLOCK *, Tuple *call)
{
    tagPROBEINFO *info = ProbeOf(call);
    Tuple *probe;
    if (info->call.field_14) {
        probe = MakeProbe(PROBE_INDIRECT_CALL);
        ProbeOf(probe)->id = info->call.field_14;
        ProbeOf(probe)->placed.flags = 9;
        Tuple::AppendSrc(probe, call->src);
    } else {
        probe = MakeProbe(PROBE_CALL_AFTER);
        Probe(probe)->id = CallCounter(info, 0);
    }
    Tuple *where = call->prev;
    if (IsProbe(where) && ProbeOf(where)->kind == PROBE_PATH)
        where = where->prev;
    Tuple::InsertAfter(PogoMdCallProbeLoc(call, where, PCP_BEFORE), probe);
    probe = MakeProbe(PROBE_CALL_AFTER);
    Probe(probe)->id = CallCounter(info, 1);
    Tuple::InsertAfter(PogoMdCallProbeLoc(call, call, PCP_AFTER), probe);
}

// @ 0x10206760 forced 0,15,1,2,3,4,5,6,7,8,9,10,11,12,13,14,16; frame align pad; recalc k1293 on
Tuple *__fastcall PogoProbeIntrinsicFuncPre(Tuple *t, tagPROBEINFO **info)
{
    if (PogoIsLocalUnwind(t))
        return 0;
    *info = ProbeOf(t);
    if (!*info || (*info)->kind == PROBE_INFO_11)
        return 0;
    Tuple *probe = MakeProbe(PROBE_INTRINSIC_END);
    tagPROBEINFO *record = *info;
    record->call.end = probe;
    ProbeOf(probe)->id = record->id;
    Tuple::InsertAfter(t, probe);
    tagBV *open = BvAllocPbv(ProbePool);
    open->pool = ProbePool;
    for (Tuple *src = t->src; src; src = src->next)
        if (IsKindIn(src->kind, KIND_IS_LEAF) && src->sym->def && IsLoopBegin(DefOf(src->sym)))
            SbvSetBit(open, NumberOf((tagSYM *)src->field_28));
    while (open->first) {
        do
            t = Tuple::FindPrevOpcode(t, OP_LOOP_BEGIN);
        while (!SbvTestAndClrBit(open, NumberOf((tagSYM *)t->dst->field_28)));
    }
    SbvFree(open);
    return t->prev;
}

// @ 0x102078f0 forced 0,1,2,3,4,5,6,7,8,9,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,10,28; reg t255 bl; reg t258 edx; shrinkwrap off
int __fastcall PogoTupNeedsSimpleProbe(Tuple *t)
{
    if (t->kind == KIND_BRANCH && IsRealBranch(t) && t->opcode != OP_BRANCH)
        return 1;
    if (t->opcode == 0x56f)
        return 1;
    if (t->kind == KIND_PRAGMA && (t->opcode == 0x573 || t->opcode == 0x56e || t->opcode == 0x571 || t->opcode == 0x57e))
        return 1;
    if (t->opcode == OP_CATCHRET)
        return 1;
    if (t->kind == KIND_CALL && !PogoIgnoreCallTuple(t))
        return 1;
    if (t->opcode == OP_CALL_INTRINSIC)
        return 1;
    if (t->kind == KIND_INTRINSIC && (IsUnwind(t->intrinsic) || IsFlow(t->intrinsic)))
        return 1;
    if (t->kind == KIND_LABEL && PogoLabelNeedsExceptProbe(t))
        return 1;
    return 0;
}

// @ 0x10207830 exact
void __fastcall PogoTupCopy(Tuple *from, Tuple *to, int noCounts)
{
    tagPROBEINFO *info = ProbeOf(from);
    if (!info)
        return;
    switch (info->kind) {
    case PROBE_INFO_CALL:
        PogoDuplicateCallIntrin(from, to, noCounts);
        break;
    case PROBE_INFO_BRANCH:
        PogoDuplicateBranch(from, to, noCounts);
        break;
    case PROBE_INFO_VALUE:
        if (tls_0.mode == 1 && PogoMdValueProfileOpcode(to)) {
            ProbeOf(from) = 0;
            ProbeOf(to) = 0;
        }
        break;
    }
}

// @ 0x102079e0 exact
int __fastcall PogoTupNeedsValueProbe(Tuple *t)
{
    int needs = 1;
    if (t->kind != KIND_VALUEOP
        && !(PogoMdValueProfileOpcode(t) && ((1 << (t->type.bits >> 12 & 0x1f)) & TYPE_IS_INTEGER) && (unsigned short)(t->type.bits & 0xfff) <= 8)
        && (t->kind != KIND_CALL || PogoIgnoreCallTuple(t) || Tuple::GetCallFeSym(t)))
        needs = 0;
    return needs;
}

// The real body is in counts.cpp; here the link sees that it does not keep the address it gets.
struct CountTable { __int64 counts[1]; };
struct SiteCounts { char field_0[0x1c]; CountTable *table; };
__declspec(noinline) int __fastcall PogoGetProfileCount(unsigned index, __int64 *out)
{
    __int64 count = ((SiteCounts *)tls_0.callsite)->table->counts[index];
    if (count != -1) {
        *out = count;
        return 1;
    }
    return 0;
}

// @ 0x10207a90 forced frame align pad
void __fastcall PogoTupRemoveBranch(Tuple *t)
{
    tagPROBEINFO *info = ProbeOf(t);
    if (Mode() == 1 && info->id) {
        PogoSetBranchStatusDammit(info, PBS_REMOVED);
    } else if (Mode() == 2 && !tls_0.field_10744 && !tls_0.field_10750 && t->kind == KIND_BRANCH
        && (info->branch.type < PBT_LAST_REAL || (info->branch.type == PBT_VALUE && info->branch.hasCounts))) {
        __int64 taken;
        __int64 notTaken;
        tls_0.callsite = info->callsite;
        if (info->branch.type < PBT_LAST_REAL) {
            unsigned id = info->id + info->branch.site * 2;
            if (!PogoGetProfileCount(id, &taken) || !PogoGetProfileCount(id + 1, &notTaken))
                return;
        } else {
            taken = info->branch.taken;
            notTaken = info->branch.notTaken;
        }
        Tuple *probe = MakeProbe(PROBE_COUNT);
        ProbeOf(probe)->placed.count = notTaken + taken;
        Tuple::InsertAfter(t->prev, probe);
    }
    PogoRemoveLoopBranchReferences(t);
}

// @ 0x10207bb0 forced frame align pad
void __fastcall PogoTupRemoveCall(Tuple *t)
{
    tagPROBEINFO *info = ProbeOf(t);
    if (t->kind != KIND_CALL)
        return;
    if (tls_0.mode == 1) {
        tagSYMBOL *callee = Tuple::GetCallFeSym(t);
        if (!callee)
            return;
        tagCALLGRAPHEDGE *edge = PogoCgFindCallGraphCallee((tagCALLGRAPHNODE *)tls_0.funcSymbol->node, callee);
        if (!edge)
            return;
        tagCALLGRAPHCALLSITE *site = PogoCgFindCallGraphCallSite(edge, info->call.callSiteId);
        if (site && !NoCodeGenPass.value)
            site->entryCounter = -1;
        return;
    }
    if (tls_0.field_10744 || tls_0.field_10750)
        return;
    __int64 before;
    __int64 after;
    tls_0.callsite = info->callsite;
    if (!PogoGetCallInfoCount(info, PCP_BEFORE, &before))
        return;
    PogoGetCallInfoCount(info, PCP_AFTER, &after);
    Tuple *probe = MakeProbe(PROBE_CALL);
    Probe(probe)->id = CallCounter(info, 0);
    Tuple::InsertAfter(t->prev, probe);
    if (before != after) {
        probe = MakeProbe(PROBE_CALL);
        ProbeOf(probe)->id = info->id + (info->call.site * 2 + 1);
        Tuple::InsertBefore(t->next, probe);
    }
}
