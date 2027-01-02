// Probe recording and the profile's decisions, from pogo.obj.
#include "fleet/pogo_s020.h"
#include "context.h"

// The two branch statuses that mean the edge is still live.
// @ 0x10202e50 exact
int __fastcall PogoBranchStatusIsLive(POGOBRANCHSTATUS status)
{
    return status == POGOBRANCHSTATUS_NONE || status == POGOBRANCHSTATUS_FIRST;
}

// @ 0x10205700 exact
int __fastcall PogoNeedPathProfile(tagFUNC *func)
{
    return PogoProbeFlavorEntry(func->symbol) != POGO_PROBE_FLAVOR_NONE;
}

// @ 0x10202e60 exact
int __fastcall PogoBranchStatusIsUncond(POGOBRANCHSTATUS status)
{
    return status == POGOBRANCHSTATUS_SECOND || status == POGOBRANCHSTATUS_THIRD;
}

// Returning the pointer itself on the empty path keeps the zero already in eax.
// @ 0x10204ba0 exact
int __fastcall PogoIsNormalInlinee(Tuple *t)
{
    tagPROBEINFO *info = (tagPROBEINFO *)t->field_28;
    if (!info)
        return (int)info;
    return (info->field_4a >> 2) & 1;
}

// @ 0x10204cc0 exact
tagPOGOBRANCHINFO *__fastcall PogoLookupBranchInfo(tagPROBEINFO *info)
{
    // The entry point's mangled name has an unsigned third and fourth argument.
    typedef tagPOGOBRANCHINFO *(__fastcall *Fn)(tagPOGOCALLSITE *, unsigned, POGOBRANCHTYPE, unsigned);
    Fn fn = (Fn)PogoLookupBranchInfoFromData;
    return fn((tagPOGOCALLSITE *)info->function, info->value,
              (POGOBRANCHTYPE)info->field_14, info->field_10);
}

// @ 0x102074c0 exact
void __fastcall PogoSetFunctionSegment(tagSYMBOL *symbol)
{
    if (!PogoLocateFunction(symbol, 0, symbol->module))
        return;
    PogoDbCloseFunction();
}

// @ 0x10203ab0 exact
void __fastcall PogoEarlyBailout(tagFUNC *func)
{
    PogoExpandValueProbes(func);
    PogoRemoveProbes(func);
    PogoRemoveIllegalTuples(func);
}

// Both paths read probeInfo; the common load lands between the test and branch.
// @ 0x10206360 exact
POGO_PROBE_FLAVORS __fastcall PogoProbeFlavorEntry(tagSYMBOL *symbol)
{
    if (symbol->field_ae_int & 0x500) {
        (void)((volatile tagSYMBOL *)symbol)->field_58;
        return POGO_PROBE_FLAVOR_NONE;
    }
    tagPROBEINFO *info = (tagPROBEINFO *)((volatile tagSYMBOL *)symbol)->field_58;
    return (POGO_PROBE_FLAVORS)*(unsigned short *)info->flags_e7;
}

// @ 0x10201ae0 exact
void __fastcall PogoAnnotateBranch(Tuple *t, __int64 a, __int64 b)
{
    PogoAnnotateBranchInfo((tagPROBEINFO *)t->field_28, a, b);
}

// @ 0x102074a0 forced frame align pad
tagPROBEINFO *__fastcall PogoSetExceptInfo(Tuple *t, unsigned value)
{
    tagPROBEINFO *info = PogoAllocProbeInfoFromPool(POGO_PROBE_EXCEPT, 0);
    t->field_28 = (int)info;
    info->value = value;
    return info;
}

// @ 0x10207540 forced frame align pad
tagPROBEINFO *__fastcall PogoSetValueInfo(Tuple *t, unsigned value)
{
    tagPROBEINFO *info = PogoAllocProbeInfoFromPool(POGO_PROBE_VALUE, 0);
    t->field_28 = (int)info;
    info->value = value;
    return info;
}

// @ 0x10207400 forced frame align pad
tagPROBEINFO *__fastcall PogoSetCallIntrInfo(Tuple *t, unsigned value)
{
    tagPROBEINFO *info = PogoAllocProbeInfoFromPool(POGO_PROBE_CALL_INTRINSIC, 0);
    t->field_28 = (int)info;
    info->field_49 &= 0xfe;
    info->value = value;
    return info;
}

// @ 0x10207420 exact
void __fastcall PogoSetCallProbe(unsigned index)
{
    ((tagPOGOFUNCTION * volatile&)tlsContext.callsite)->callProbes[index] |= 0x20000000;
}

// @ 0x10207110 exact
void __fastcall PogoRecordSegmentSize(tagSYMBOL *symbol, long size)
{
    tagPROBEINFO *info = (tagPROBEINFO *)symbol->field_58;
    if (!info)
        return;
    if (info->flags_fe & 1)
        return;
    tagSegOwner *owner = (tagSegOwner *)info->field_24;
    if (!owner)
        return;
    owner->field_38 = (size + 15) & ~15;
}

// The ID allocator hands out the old value and then advances the counter.
// @ 0x10201560 exact
int __fastcall PogoAllocIDs(int count)
{
    int id = ((tagPOGOFUNCTION * volatile&)tlsContext.callsite)->nextID;
    ((tagPOGOFUNCTION * volatile&)tlsContext.callsite)->nextID += count;
    return id;
}

// @ 0x102015c0 exact
int __fastcall PogoAllocValueIDs(int count)
{
    int id = ((tagPOGOFUNCTION * volatile&)tlsContext.callsite)->nextValueID;
    ((tagPOGOFUNCTION * volatile&)tlsContext.callsite)->nextValueID += count;
    return id;
}

// @ 0x10204b40 exact
int __fastcall PogoIsCallProbe(unsigned index)
{
    return (((tagPOGOFUNCTION * volatile&)tlsContext.callsite)->callProbes[index] >> 29) & 1;
}

// @ 0x10207590 exact
int __fastcall PogoShouldNormalInline(tagSYMBOL *symbol, tagPROBEINFO *info, int *result)
{
    if (symbol->field_58 && (symbol->flags_5c & 0x2000)) {
        *result = 1;
        return 1;
    }
    return 0;
}

// @ 0x102074e0 exact
tagPROBELABELINFO *__fastcall PogoSetLabelInfo(Tuple *t, __int64 value)
{
    tagPROBELABELINFO *info = (tagPROBELABELINFO *)getmem(0, 8);
    t->labelInfo = info;
    *(__int64 *)info = value;
    return info;
}

// @ 0x10201b00 exact
void __fastcall PogoAnnotateBranchInfo(tagPROBEINFO *info, __int64 a, __int64 b)
{
    info->field_16 |= 0x10;
    *(__int64 *)&info->field_20 = a;
    *(__int64 *)&info->field_28 = b;
}

// @ 0x10203cf0 exact
void __fastcall PogoFixCBranch(Tuple *t, unsigned char cc)
{
    tagPROBEINFO *info = (tagPROBEINFO *)t->field_28;
    if (PogoBranchInverted(t))
        info->field_15 = TupCCInverse[cc];
    else
        info->field_15 = cc;
}

// @ 0x10204330 exact
POGOBRANCHSTATUS __fastcall PogoGetBranchStatus(tagPROBEINFO *info)
{
    if (info->field_10 == 5)
        return POGOBRANCHSTATUS_FORCED;
    if ((int)info->field_10 > 2)
        return POGOBRANCHSTATUS_NONE;
    tagPOGOBRANCHINFO *branch = PogoLookupBranchInfo(info);
    if (!branch)
        return POGOBRANCHSTATUS_UNKNOWN;
    return branch->status;
}

// @ 0x10207eb0 exact
int PogoWriteLog(const char *format, ...)
{
    if (!PogoLogFile.value)
        return -1;
    char *args = (char *)&format + sizeof format;
    return vfprintf(PogoLogFile.value, format, args);
}

// @ 0x10203e90 exact
void __fastcall PogoFunctionDone(tagFUNC *func)
{
    int flag = PogoMasterFlag.value;
    // The volatile read keeps the symbol load ahead of the flag test in the output.
    tagSYMBOL *symbol = *(tagSYMBOL *volatile *)func;
    if (flag == 1) {
        if (!(symbol->flags_ae_u8 & 0x80))
            PogoDbFinishFunction();
    } else if (flag == 2) {
        PogoDbCloseFunction();
    }
}

// @ 0x10206ee0 forced conv ?PogoValReadValueCounts@@YIHPAUtagFUNC@@@Z dead=0
int __fastcall PogoReadCounts(tagFUNC *func)
{
    int count = PogoReadSimpleProbes();
    if (count < 0)
        return 0;
    if (!PogoValReadValueCounts(func))
        return 0;
    PogoReadPBI();
    return count > 0;
}

// @ 0x10207510 exact
tagPROBEINFO *__fastcall PogoSetSwitchBranchInfo(Tuple *t)
{
    tagPROBEINFO *info = PogoAllocProbeInfoFromPool(POGO_PROBE_SWITCH, 0);
    t->field_28 = (int)info;
    info->field_10 = 4;
    unsigned char cond = t->condition & 0x1f;
    info->field_16 |= 3;
    info->field_15 = cond;
    return info;
}

// @ 0x10207560 exact
int __fastcall PogoShouldAbortInline(tagFUNC *func)
{
    if (!PogoAlwaysInline(func->symbol))
        return 0;
    return Tuple::FindNext((Tuple *)(*func->head)->block, 0xe) != 0;
}

// @ 0x10204da0 exact
void __fastcall PogoLoptBlockMoveInit(Tuple *a, Tuple *b, __int64 count, tagLOOP *loop)
{
    if (CgiIntrinProducesFlow(a->intrinNum))
        tlsContext.graphChanges = 1;
}

// @ 0x10205800 forced shrinkwrap off
void __fastcall PogoPlaceLoopScaleProbes(tagLOOP *loop)
{
    tagPogoOwner *owner = (tagPogoOwner *)loop->field_10_int;
    if (!owner)
        owner = (tagPogoOwner *)loop->field_c;
    Tuple *a = owner->field_20->field_18;
    Tuple *b = (Tuple *)((tagPogoOwner *)loop->field_18)->field_20;
    Tuple *next = b->next;
    if (next->kind == KIND_LABEL)
        b = next;
    PogoPlaceScaleProbes(a, b);
}

// @ 0x102076e0 forced prio notTaken first; reg notTaken ecx
void __fastcall PogoTakenNotTaken(tagBLOCK *block, tagARC **taken, tagARC **notTaken)
{
    tagARC *arc = block->arc;
    *taken = arc;
    tagARC *other = arc->nextOut;
    if (other) {
        // Read the target before publishing the other arc.
        tagARC **out = notTaken;
        int target = (int)((volatile tagARC *)other)->destination;
        *out = other;
        if (target != (int)block->next) {
            *taken = other;
            *out = arc;
        }
    } else {
        *notTaken = (tagARC *)0;
    }
}

// @ 0x10204b70 exact
int __fastcall PogoIsLocalUnwind(Tuple *t)
{
    unsigned char kind = t->kind;
    if (kind == 0x12) {
        if ((int)t->intrinNum == 0xb94)
            return 1;
    } else if (kind == 0xe) {
        tagPROBEINFO *info = (tagPROBEINFO *)t->field_28;
        if (info && info->type == POGO_PROBE_EXCEPT) {
            if (info->field_18[0] & 8)
                return 1;
        }
    }
    return 0;
}

// @ 0x10204bc0 exact
int __fastcall PogoIsProbeableLoopBranch(Tuple *t)
{
    tagPROBEINFO *info = (tagPROBEINFO *)t->field_28;
    int n = (int)info->field_10;
    if (n > 2)
        return 0;
    if (info->field_14)
        return 0;
    return n == 0;
}

// Put both condition codes into their unsigned form before comparing them.
// @ 0x10202e10 exact
int __fastcall PogoBranchInverted(Tuple *t)
{
    unsigned char mine = ((tagPROBEINFO *)t->field_28)->field_15;
    unsigned char theirs = t->condition & 0x1f;
    unsigned char u = TupCCUnsigned[mine];
    if (u)
        mine = u;
    u = TupCCUnsigned[theirs];
    if (u)
        theirs = u;
    return mine != theirs;
}

// The function whose counts are being read. Below it is reached through the address of the thread's state, which the
// assumption keeps in a register of its own (docs/codegen.md, "Thread-local state").
// @ 0x10204360 exact
int __fastcall PogoGetCallCount(Tuple *t, POGOCALLPROBETYPES type, __int64 *count)
{
    tagPROBEINFO *info = (tagPROBEINFO *)t->field_28;
    CContext *state = &tlsContext;
    __assume(state != 0);
    ((tagPOGOFUNCTION *&)state->callsite) = (tagPOGOFUNCTION *)info->function;
    return PogoGetCallInfoCount(info, POGOCALLPROBE_FIRST, count);
}

// @ 0x10203020 exact
int __fastcall PogoCollectStatistics()
{
    if (!PogoLogFilename.value) {
        if (!(((tagPogoStats *)tlsContext.module)->flags_394 & 2))
            return 0;
    }
    return 1;
}

// @ 0x10207270 exact
void __fastcall PogoSetBranchCount(Tuple *t, POGOARCTYPES arc, __int64 count)
{
    tagPROBEINFO *info = (tagPROBEINFO *)t->field_28;
    CContext *state = &tlsContext;
    __assume(state != 0);
    ((tagPOGOFUNCTION *&)state->callsite) = (tagPOGOFUNCTION *)info->function;
    PogoSetBranchInfoCount(info, (POGOARCTYPES)0, 0);
}

// @ 0x10204be0 exact
int __fastcall PogoIsScaledInlinee(tagPROBEINFO *info, tagSYMBOL *symbol, int param)
{
    if (symbol->flags_5c & 0x2000) {
        if (!PogoQueryMDSProbes())
            return 1;
    }
    if (!info)
        return 0;
    return (info->field_4a >> 1) & 1;
}

// @ 0x10204570 exact
int __fastcall PogoIgnoreCallTuple(Tuple *t)
{
    tagSym2 *symbol = (tagSym2 *)t->src;
    if (symbol->kind != 2)
        return 0;
    tagSymName *name = (tagSymName *)symbol->field_24;
    tagSymNameInner *inner = name->inner;
    if (!inner)
        return 0;
    return strstr(inner->text, "PogoAutoSweep") != 0;
}

// @ 0x10201590 exact
tagPROBEINFO *__fastcall PogoAllocProbeInfoFromPool(_pogo_probe_type type, int pool)
{
    tagPROBEINFO *info = (tagPROBEINFO *)getmem(pool, 0x50);
    info->type = type;
    info->function = ((tagPOGOFUNCTION * volatile&)tlsContext.callsite);
    return info;
}
