// build: ltcg
// The counts of calls: how often one was made and how often it came back.
#include "flow_counts.h"

__declspec(thread) ThreadBlock tls_0;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoUsingSweepDataOrPGCSpaceOverflowed;
enum _pogo_probe_type { PROBE_NONE = 0, PROBE_COUNT = 1 };
enum POGOCALLPROBETYPES { CALL_ENTERED = 0, CALL_LEFT = 1 };
tagPROBEINFO *PogoAllocProbeInfoFromPool(_pogo_probe_type, int);
tagBLOCK *PogoFgI64SplitBlock(tagFUNC *, tagBLOCK *, Tuple *);
void FgChangeSource(tagARC *, tagBLOCK *, tagFUNC *);
void FgTakenNotTaken(tagBLOCK *, tagARC **, tagARC **);

// The next three are marked in other files; the linker needs to see here which registers they leave alone.
struct CountTable { __int64 counts[1]; };
struct SiteCounts { char field_0[0x1c]; CountTable *table; };
extern __declspec(thread) SiteCounts *tls_107c0;
__declspec(noinline) int PogoGetProfileCount(unsigned index, __int64 *out)
{
    __int64 count = tls_107c0->table->counts[index];
    if (count != -1) {
        *out = count;
        return 1;
    }
    return 0;
}
__declspec(noinline) int PogoIsCallProbe(unsigned index)
{
    return (tls_0.state.current->callProbes[index] >> 29) & 1;
}
__declspec(noinline) int PogoGetCallInfoCount(tagPROBEINFO *probe, POGOCALLPROBETYPES type, __int64 *out)
{
    if (!PogoGetProfileCount(probe->id + probe->field_48 * 2 + type, out))
        return 0;
    if (probe->field_4a & 0x10) {
        __int64 value = probe->field_40;
        if (value == -1)
            return 0;
        *out = value;
    }
    return 1;
}

CHECKED_READ(probe)
static __forceinline int CounterOf(tagPROBEINFO *probe)
{
    int counter = probe->id + probe->field_48 * 2;
    __assume(probe != 0);
    return counter;
}

// Splits the blocks at calls that can throw, so that the arcs of the exceptions leave from the right places, and marks
// the arcs that the profile knows nothing about. Returns whether a block was split.
// @ 0x1020e9f0 exact
int PogoFgSimulateSEHFlow(tagFUNC *func)
{
    int changed = 0;
    tls_0.state.simulatedFlow = 0;
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        int ignoreEntries = 0;
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            switch (t->opcode) {
            case 0x18: {
                tagPROBEINFO *probe = t->probe;
                if (probe && probe->mayThrow && !probe->filled) {
                    block = PogoFgI64SplitBlock(func, block, t);
                    changed = 1;
                }
                break;
            }
            case 0x549: {
                tagPROBEINFO *probe = t->probe;
                tls_0.state.current = probe->counters;
                probe->isCall = PogoIsCallProbe(probe->id);
                if (probe->isCall) {
                    tls_0.state.simulatedFlow = 1;
                    Tuple *entered = Tuple::MakeProbeWithInfo(PogoAllocProbeInfoFromPool(PROBE_COUNT, 0));
                    tagPROBEINFO *enteredProbe = Read_probe(entered);
                    enteredProbe->id = CounterOf(probe);
                    Tuple::InsertBefore(t, entered);
                    Tuple *left = Tuple::MakeProbeWithInfo(PogoAllocProbeInfoFromPool(PROBE_COUNT, 0));
                    tagPROBEINFO *leftProbe = Read_probe(left);
                    leftProbe->id = CounterOf(probe) + 1;
                    Tuple::InsertAfter(t, left);
                    block = PogoFgI64SplitBlock(func, block, t);
                    probe->simulated = 1;
                    changed = 1;
                    block->preds->flags |= ARC_IGNORED;
                    FgChangeSource(FindArc(block, t->label->symbol->label->prev->block), block->prev, func);
                }
                break;
            }
            case 0x54a:
            case 0x575:
                for (tagARC *arc = block->succs; arc; arc = arc->nextSucc)
                    arc->flags |= ARC_IGNORED;
                break;
            case OP_JUMP_IF:
                if (!tls_0.state.field_dc54 && block->succs && block->succs->nextSucc) {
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
            for (tagARC *arc = block->preds; arc; arc = arc->nextPred)
                arc->flags |= ARC_IGNORED;
    }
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
                    FgAddArc(func, from, handler->label->symbol->label->block);
                }
            }
        }
    }
    return changed;
}

static __forceinline int NeverReturns(CallGraphNode *node) { return node->summary.get_ipIsNoReturn(); }
// The original reads these fields from memory at every use; the assertion after a read keeps the value in a register.
CHECKED_READ(kind)
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = *(volatile unsigned char *)&t->kind;
    __assume(t != 0);
    return kind;
}
static __forceinline tagSYMBOL *SymbolOf(Tuple *t) { return *(tagSYMBOL *volatile *)&t->symbol; }
static __forceinline unsigned short IntrinsicOf(Tuple *t)
{
    int intrinsic = *(volatile unsigned short *)&t->intrinsic;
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
        Tuple *callee = t->label;
        if (Read_kind(callee) == 4 && SymbolOf(callee)) {
            tagSYMBOL *symbol = SymbolOf(callee);
            if ((symbol->flags & 0x80) || (ClassOf(symbol) == 4 && MayNotReturn(SymbolOf(callee)) &&
                                           NeverReturns(SymbolOf(callee)->node)))
                return 1;
        }
    }
    return 0;
}

// Reads what the profile counted at `t`, a call or an intrinsic, and gives it to the block.
// @ 0x1020bd20 open 94% regalloc: with IntrinsicOf reading into an `unsigned short` without volatile (plain build 90%, so not used here) and shrinkwrap off, prio _number$1 first, reg t500 edx, reg t557#1 ebx, prio last for _returned$2, _returned$1, _t$1, t516, t518, t521 (in this order) and cjoin _mayNotReturn$3658 _returned$1$3709 all but one thing is the original's: it loads the low half of left into eax after the compare of the high halves, before the jump, and ours loads it first and compares from its slot. Assigning returned at the start of both branches of `if (calls < left)` gives that load in the plain build, but leaves a copy in the else branch that the original does not have. Tried: some 45 spellings of the compare and of returned, and spill, prio, reg and recalcload lines on returned and probe
void PogoFgGatherCallIntrinCounts(tagBLOCK *block, Tuple *t, tagPROBEINFO *probe)
{
    int number = block->number;
    __int64 left = 0;
    if (probe->simulated)
        return;
    int noReturn = IsNoReturnCall(t);
    if (probe->filled) {
        if (!probe->isCall)
            return;
        if (noReturn) {
            tls_0.state.blockHasCalls[number] = 0;
            tls_0.state.blockEntered[number] = 1;
            tls_0.state.blockLeft[number] = 0;
            return;
        }
        tls_0.state.blockLost[number] += probe->notTaken;
        tls_0.state.blockHasCalls[number] = 1;
        return;
    }
    if (!tls_0.state.secondPass) {
        probe->isCall = PogoIsCallProbe(probe->id);
        if (!probe->isCall) {
            probe->filled = 1;
            return;
        }
    } else if (probe->field_4a & 2) {
        return;
    }
    __int64 entered;
    if (PogoGetCallInfoCount(probe, CALL_ENTERED, &entered)) {
        if (!PogoGetCallInfoCount(probe, CALL_LEFT, &left))
            tls_0.state.inconsistent = 1;
        __int64 calls = entered;
        __int64 returned = left;
        if (calls < returned &&
            !(KindOf(t) == 0x12 && (IntrinsicOf(t) == 0xdb || IntrinsicOf(t) == 0x11e || IntrinsicOf(t) == 0x14c)))
            calls = left;
        if (tls_0.state.blockEntered[number]) {
            if (block->count < calls && !PogoUsingSweepDataOrPGCSpaceOverflowed)
                tls_0.state.inconsistent = 1;
        } else {
            tls_0.state.blockEntered[number] = 1;
            block->count = calls;
            block->counted = 1;
        }
        if (noReturn)
            returned = 0;
        tls_0.state.blockLeft[number] = returned;
        if (!tls_0.state.secondPass) {
            probe->notTaken = calls - returned;
            probe->filled = 1;
        }
    }
    tls_0.state.blockLost[number] += probe->notTaken;
    tls_0.state.blockHasCalls[number] = 1;
}
