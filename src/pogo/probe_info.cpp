// The probe information of branches, calls and values: creating, copying and reading it.
#include "probe_info.h"
#include "context.h"

// @ 0x10204c60 exact
unsigned long __fastcall PogoLineNumber(tagFUNC *func, Tuple *t)
{
    if (!t)
        return tlsContext.tls_10804 = LinVirtualToPhysicalLine(func->firstLine + 1) - 1;
    if (t->line == 0)
        return 0;
    return LinVirtualToPhysicalLine(t->line + func->firstLine) - tlsContext.tls_10804;
}

// @ 0x10206f10 exact
void __fastcall PogoReadPBI()
{
    tagPGDBRANCHRECORD *record = 0;
    do {
        record = PogoReadBranchData(record);
        if (record)
            PogoAddBranchStatus(tlsContext.callsite, record->id, record->site, (POGOBRANCHTYPE)record->type,
                                (POGOBRANCHSTATUS)record->status, record->flag);
    } while (record);
}

// @ 0x10206f70 forced 0,1,2,4,3,5,6,7,8,9,10,11; shrinkwrap off
int __fastcall PogoReadSimpleProbes()
{
    int found = 0;
    tlsContext.callsite->countCount = tlsContext.callsite->idCount;
    if (tlsContext.callsite->countCount != ((PGDFunctionHeader *)tlsContext.tls_10814)->countCount) {
        if (!PogoIncrementalAllowed.value)
            fatal(0x133, PogoPGDName.value);
        return -1;
    }
    tlsContext.callsite->counts = (__int64 *)getmem(0, tlsContext.callsite->countCount * 8);
    memset(tlsContext.callsite->counts, 0xff, tlsContext.callsite->countCount * 8);
    tlsContext.callsite->checksums = (int *)getmem(0, tlsContext.callsite->countCount * 4);
    tagPGDSIMPLECOUNTRECORD *value;
    tagPGDSIMPLEPROBERECORD *record = 0;
    do {
        record = PogoReadSimpleProbe(record, &value);
        if (record) {
            if (tlsContext.callsite->counts[record->id] != -1) {
                if (!PogoIncrementalAllowed.value)
                    fatal(0x133, PogoPGDName.value);
                return -1;
            }
            tlsContext.callsite->counts[record->id] = value->count;
            tlsContext.callsite->checksums[record->id] = record->checksum;
            found++;
        }
    } while (record);
    return found;
}

// @ 0x102072a0 forced frame align pad
tagPROBEINFO *__fastcall PogoSetBranchInfo(Tuple *t, POGOBRANCHTYPE type, unsigned id)
{
    tagPROBEINFO *probe = PogoAllocProbeInfoFromPool(PROBE_INFO_BRANCH, 0);
    ProbeOf(t) = probe;
    probe->branch.type = type;
    probe->id = id;
    if (t->kind == KIND_BRANCH)
        probe->branch.condition = t->condition & 0x1f;
    else
        probe->branch.condition = 0;
    probe->branch.hasCounts = 0;
    return probe;
}

// @ 0x10202320 forced frame align pad
void __fastcall PogoAnnotateValueBranch(Tuple *t, __int64 taken, __int64 notTaken)
{
    tagPROBEINFO *probe = PogoSetBranchInfo(t, PBT_VALUE, 0);
    probe->branch.taken = taken;
    probe->branch.notTaken = notTaken;
    if (tlsContext.tls_1075c && taken + notTaken)
        probe->branch.ratio = taken * 100000000 / (taken + notTaken);
    probe->branch.hasCounts = 1;
}

// @ 0x102023a0 forced frame align pad
tagPROBEINFO *__fastcall PogoAnnotateValueOpFromPool(Tuple *t, __int64 total, unsigned count, int pool)
{
    tagPROBEINFO *probe = t ? ProbeOf(t) : 0;
    if (!probe) {
        probe = PogoAllocProbeInfoFromPool(PROBE_INFO_VALUEOP, pool);
        if (t && t->kind == KIND_VALUEOP)
            ProbeOf(t) = probe;
    }
    probe->value.count = (unsigned *)getmem(pool, count * sizeof(unsigned));
    if (tlsContext.profileMode == 2) {
        probe->value.values = (__int64 **)getmem(pool, count * sizeof(__int64 *));
        probe->value.counts = (__int64 **)getmem(pool, count * sizeof(__int64 *));
        probe->value.totals = (__int64 *)getmem(pool, count * sizeof(__int64));
    }
    probe->value.kind = 4;
    if (t && t->kind == KIND_VALUEOP && tlsContext.profileMode == 2)
        probe->value.defaultCount = total;
    return probe;
}

// Whether one side of a branch is taken in at least `bias` percent of the runs.
// @ 0x10202470 exact
int __fastcall PogoBiasedBranch(Tuple *t, int bias)
{
    tagPROBEINFO *probe = ProbeOf(t);
    __int64 taken = probe->branch.taken;
    __int64 total = taken + probe->branch.notTaken;
    if (!total)
        return 0;
    int percent = (int)(taken * 100 / total);
    return percent >= bias || 100 - percent >= bias;
}

// @ 0x10203970 exact
void __fastcall PogoDuplicateBranch(Tuple *from, Tuple *to, int noCounts)
{
    noCounts = tlsContext.tls_107d0 ? 0 : noCounts;
    tagPROBEINFO *old = ProbeOf(from);
    ProbeOf(to) = 0;
    tlsContext.callsite = old->callsite;
    tagPROBEINFO *copy = PogoSetBranchInfo(to, old->branch.type, old->id);
    if (!noCounts) {
        copy->branch.hasCounts = old->branch.hasCounts;
        copy->branch.taken = old->branch.taken;
        copy->branch.notTaken = old->branch.notTaken;
    }
}

static __forceinline int SkipsCounts(int noCounts)
{
    int skips = tlsContext.tls_107d0 ? 0 : noCounts;
    if (!skips)
        return 0;
    return skips;
}

// @ 0x102039f0 forced frame align pad
void __fastcall PogoDuplicateCallIntrin(Tuple *from, Tuple *to, int noCounts)
{
    tagPROBEINFO *old = ProbeOf(from);
    tlsContext.callsite = old->callsite;
    unsigned id = old->id;
    ProbeOf(to) = 0;
    tagPROBEINFO *copy = PogoSetCallIntrInfo(to, id);
    copy->call.callSiteId = old->call.callSiteId;
    copy->call.flag_4 = old->call.flag_4;
    if (tlsContext.profileMode == 1) {
        unsigned char kind = from->kind;
        __assume(kind < 0x20);
        if (kind == KIND_INTRINSIC) {
            copy->call.noProbes = 1;
            old->call.noProbes = 1;
        }
    } else {
        if (!SkipsCounts(noCounts)) {
            copy->call.flag_1 = old->call.flag_1;
            copy->call.flag_2 = old->call.flag_2;
            copy->call.nonReturn = old->call.nonReturn;
            copy->call.noProbes = old->call.noProbes;
        }
    }
}

// @ 0x10204420 exact
void __fastcall PogoHandleLateIntrinsicBranch(Tuple *t, int taken)
{
    tagPROBEINFO *probe = PogoSetBranchInfo(t, PBT_INTRINSIC, 0);
    if (State()->profileMode == 2) {
        tagBLOCK *block = *(tagBLOCK **)&Tuple::FindPrev(t, KIND_BLOCK)->field_28;
        if (taken) {
            probe->branch.notTaken = 0;
            probe->branch.taken = block->count;
        } else {
            probe->branch.taken = 0;
            probe->branch.notTaken = block->count;
        }
        probe->branch.hasCounts = 1;
    }
}

// @ 0x10202fa0 forced frame align pad
void __fastcall PogoCheckBranches(tagFUNC *func)
{
    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        if (t->kind == KIND_BRANCH && IsRealBranch(t) && t->opcode != OP_BRANCH) {
            tagPROBEINFO *probe = ProbeOf(t);
            if (probe->branch.type < PBT_LAST_REAL && PogoBranchInverted(t))
                PogoSetBranchStatusDammit(probe, PBS_INVERTED);
        }
    }
}

static __forceinline unsigned CounterOf(tagPROBEINFO *probe) { return probe->id + probe->branch.copy * 2; }

static __forceinline CContext *Block()
{
    CContext *block = &tlsContext;
    __assume(block != 0);
    return block;
}

// The branch `t` becomes a jump, or goes away when `taken` is 0: keeps what the profile says about it.
// @ 0x10207720 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; prio _t$1 first; reg _t$1 edi; reg _probe$1 ebx
void __fastcall PogoTupCondToUncondBranch(Tuple *t, int taken)
{
    tagPROBEINFO *probe = ProbeOf(t);
    if (probe->branch.type <= PBT_LAST_REAL) {
        Block()->callsite = probe->callsite;
        tagPOGOBRANCHINFO *info = PogoLookupBranchInfo(probe);
        if (info) {
            int inverted = info->status == PBS_INVERTED;
            if (inverted ^ PogoBranchInverted(t))
                taken = !taken;
        }
        if (Block()->profileMode == 1) {
            PogoSetBranchStatusDammit(probe, taken ? PBS_ALWAYS : PBS_NEVER);
        } else if (Block()->profileMode == 2 && !Block()->countsOnly) {
            __int64 count;
            int arc = !taken;
            if (PogoGetProfileCount(CounterOf(probe) + arc, &count)) {
                Tuple *p = Tuple::MakeProbeWithInfo(PogoAllocProbeInfoFromPool(PROBE_COUNT, 0));
                ProbeOf(p)->placed.count = count;
                Tuple::InsertBefore(t, p);
            }
        }
        PogoRemoveLoopBranchReferences(t);
        if (Block()->profileMode == 1 && probe->branch.probe)
            Tuple::Remove(probe->branch.probe, 0);
    }
    ProbeOf(t) = 0;
}

// Calls that name the branch `t` as their loop's branch, in the block it ends, no longer do.
// @ 0x10207180 exact
void __fastcall PogoRemoveLoopBranchReferences(Tuple *t)
{
    if (t->kind == KIND_BRANCH && !IsRealBranch(t))
        return;
    for (Tuple *p = t->prev; p; p = p->prev) {
        if (p->kind == KIND_BLOCK || p->kind == KIND_LABEL)
            break;
        if (p->kind == KIND_CALL) {
            tagPROBEINFO *probe = ProbeOf(p);
            if (probe && probe->call.loopBranch == t)
                probe->call.loopBranch = 0;
        }
    }
}
