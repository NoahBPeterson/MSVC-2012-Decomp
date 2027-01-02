// build: ltcg
// The counts of calls: how often one was made and how often it came back.
#include "flow_counts.h"
#include "context.h"

extern AccessControlled<int, ValidateNoWorkerWrite> PogoUsingSweepDataOrPGCSpaceOverflowed;
enum _pogo_probe_type { PROBE_NONE = 0, PROBE_COUNT = 1 };
enum POGOCALLPROBETYPES { CALL_ENTERED = 0, CALL_LEFT = 1 };
tagPROBEINFO *PogoAllocProbeInfoFromPool(_pogo_probe_type, int);
tagBLOCK *PogoFgI64SplitBlock(tagFUNC *, tagBLOCK *, Tuple *);
void FgChangeSource(tagARC *, tagBLOCK *, tagFUNC *);
void FgTakenNotTaken(tagBLOCK *, tagARC **, tagARC **);

// The next three are marked in other files; the linker needs to see here which registers they leave alone.
struct CountTable { __int64 counts[1]; };
struct tagPOGOCALLSITE { char field_0[0x1c]; CountTable *table; };
__declspec(noinline) int PogoGetProfileCount(unsigned index, __int64 *out)
{
    __int64 count = tlsContext.callsite->table->counts[index];
    if (count != -1) {
        *out = count;
        return 1;
    }
    return 0;
}
__declspec(noinline) int PogoIsCallProbe(unsigned index)
{
    return (((ProbeCounters *)tlsContext.callsite)->callProbes[index] >> 29) & 1;
}
__declspec(noinline) int PogoGetCallInfoCount(tagPROBEINFO *probe, POGOCALLPROBETYPES type, __int64 *out)
{
    if (!PogoGetProfileCount(probe->id + probe->call.copy * 2 + type, out))
        return 0;
    if (probe->call.flags_4a & 0x10) {
        __int64 value = probe->call.count;
        if (value == -1)
            return 0;
        *out = value;
    }
    return 1;
}

CHECKED_READ(probe)
static __forceinline int CounterOf(tagPROBEINFO *probe)
{
    int counter = probe->id + probe->call.copy * 2;
    __assume(probe != 0);
    return counter;
}

// Splits the blocks at calls that can throw, so that the arcs of the exceptions leave from the right places, and marks
// the arcs that the profile knows nothing about. Returns whether a block was split.
// @ 0x1020e9f0 exact
int PogoFgSimulateSEHFlow(tagFUNC *func)
{
    int changed = 0;
    tlsContext.tls_10884 = 0;
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        int ignoreEntries = 0;
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            switch ((unsigned long)t->opcode) {
            case 0x18: {
                tagPROBEINFO *probe = t->probe;
                if (probe && probe->call.mayThrow && !probe->call.filled) {
                    block = PogoFgI64SplitBlock(func, block, t);
                    changed = 1;
                }
                break;
            }
            case 0x549: {
                tagPROBEINFO *probe = t->probe;
                tlsContext.callsite = probe->callsite;
                probe->call.isCall = PogoIsCallProbe(probe->id);
                if (probe->call.isCall) {
                    tlsContext.tls_10884 = 1;
                    Tuple *entered = Tuple::MakeProbeWithInfo(PogoAllocProbeInfoFromPool(PROBE_COUNT, 0));
                    tagPROBEINFO *enteredProbe = Read_probe(entered);
                    enteredProbe->id = CounterOf(probe);
                    Tuple::InsertBefore(t, entered);
                    Tuple *left = Tuple::MakeProbeWithInfo(PogoAllocProbeInfoFromPool(PROBE_COUNT, 0));
                    tagPROBEINFO *leftProbe = Read_probe(left);
                    leftProbe->id = CounterOf(probe) + 1;
                    Tuple::InsertAfter(t, left);
                    block = PogoFgI64SplitBlock(func, block, t);
                    probe->call.noProbes = 1;
                    changed = 1;
                    block->preds->flags |= ARC_IGNORED;
                    FgChangeSource(FindArc(block, t->label_30->symbol->label->prev->bb), block->prev, func);
                }
                break;
            }
            case 0x54a:
            case 0x575:
                for (tagARC *arc = block->succs; arc; arc = arc->nextOut)
                    arc->flags |= ARC_IGNORED;
                break;
            case OP_JUMP_IF:
                if (!tlsContext.tls_dc54 && block->succs && block->succs->nextOut) {
                    tagARC *taken, *notTaken;
                    FgTakenNotTaken(block, &taken, &notTaken);
                    taken->flags |= ARC_IGNORED;
                }
                break;
            case 0x56f:
                continue;
            case 0x573:
                ignoreEntries = 1;
                break;
            }
        }
        if (ignoreEntries)
            for (tagARC *arc = block->preds; arc; arc = arc->nextIn)
                arc->flags |= ARC_IGNORED;
    }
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
                    FgAddArc(func, from, handler->label_30->symbol->label->bb);
                }
            }
        }
    }
    return changed;
}

static __forceinline int NeverReturns(CallGraphNode *node) { return node->summary.get_ipIsNoReturn(); }
// The original reads these fields from memory at every use; the assertion after a read keeps the value in a register.
CHECKED_READ(kind)
static __forceinline tagSYMBOL *SymbolOf(Tuple *t) { return *(tagSYMBOL *volatile *)&t->symbol; }
static __forceinline unsigned short IntrinsicOf(Tuple *t)
{
    unsigned short intrinsic = t->intrinsic;
    __assume(t != 0);
    return intrinsic;
}
static __forceinline int ClassOf(tagSYMBOL *symbol)
{
    int symbolClass = symbol->symbolClass;
    __assume(symbol != 0);
    return symbolClass;
}
static __forceinline int MayNotReturn(tagSYMBOL *symbol)
{
    int mayNotReturn = symbol->mayNotReturn;
    __assume(symbol != 0);
    return mayNotReturn;
}
static __forceinline int IsNoReturnCall(Tuple *t)
{
    if (Read_kind(t) == KIND_CALL) {
        Tuple *callee = t->label_30;
        if (Read_kind(callee) == 4 && SymbolOf(callee)) {
            tagSYMBOL *symbol = SymbolOf(callee);
            if ((symbol->flags_u8 & 0x80) || (ClassOf(symbol) == 4 && MayNotReturn(SymbolOf(callee)) &&
                                           NeverReturns((CallGraphNode *)SymbolOf(callee)->node)))
                return 1;
        }
    }
    return 0;
}

// Reads what the profile counted at `t`, a call or an intrinsic, and gives it to the block.
// @ 0x1020bd20 forced prio _number$1 first; reg t495 edx; prio _t$1 last; cjoin _mayNotReturn$15745 _returned$2$15803; prio t510 last; prio t514 last
void PogoFgGatherCallIntrinCounts(tagBLOCK *block, Tuple *t, tagPROBEINFO *probe)
{
    int number = block->number;
    __int64 left = 0;
    if (probe->call.noProbes)
        return;
    int noReturn = IsNoReturnCall(t);
    if (probe->call.filled) {
        if (!probe->call.isCall)
            return;
        if (noReturn) {
            tlsContext.tls_1086c[number] = 0;
            tlsContext.blockEntered[number] = 1;
            tlsContext.blockLeft[number] = 0;
            return;
        }
        tlsContext.tls_10878[number] += probe->branch.notTaken;
        tlsContext.tls_1086c[number] = 1;
        return;
    }
    if (!tlsContext.tls_1087c) {
        probe->call.isCall = PogoIsCallProbe(probe->id);
        if (!probe->call.isCall) {
            probe->call.filled = 1;
            return;
        }
    } else if (probe->call.flags_4a & 2) {
        return;
    }
    __int64 entered;
    if (PogoGetCallInfoCount(probe, CALL_ENTERED, &entered)) {
        if (!PogoGetCallInfoCount(probe, CALL_LEFT, &left))
            tlsContext.badCounts = 1;
        __int64 calls = entered;
        if (calls < left &&
            !(Read_kind(t) == 0x12 && (IntrinsicOf(t) == 0xdb || IntrinsicOf(t) == 0x11e || IntrinsicOf(t) == 0x14c)))
            calls = left;
        __int64 returned = left;
        if (tlsContext.blockEntered[number]) {
            if (block->count < calls && !PogoUsingSweepDataOrPGCSpaceOverflowed)
                tlsContext.badCounts = 1;
        } else {
            tlsContext.blockEntered[number] = 1;
            block->count = calls;
            block->counted = 1;
        }
        if (noReturn)
            returned = 0;
        tlsContext.blockLeft[number] = returned;
        if (!tlsContext.tls_1087c) {
            probe->branch.notTaken = calls - returned;
            probe->call.filled = 1;
        }
    }
    tlsContext.tls_10878[number] += probe->branch.notTaken;
    tlsContext.tls_1086c[number] = 1;
}
