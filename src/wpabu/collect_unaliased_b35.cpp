// WpaBUCollectTupUnaliasedGlobals (wpabu.obj): what a tuple does to the globals nobody aliases, for the bottom-up pass.
// build: ltcg
#include "tuple.h"

class ValidateNoWorkerWrite;
class ValidateNoWorkerAccess;
template <class T, class V> class AccessControlled { public: T value; };

// The front-end symbol, as the WPA code sees it.
struct tagSYMENTRY {
    char field_0[4];
    tagSYMBOL *field_4;                             // 0x04
    unsigned char kind;                             // 0x08
    char field_9[0x3b];
    unsigned char field_44;                         // 0x44
};
struct tagCALLGRAPHNODE;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0xc];
    tagSYMENTRY *field_c;                           // 0x0c
    char field_10[0x10];
    unsigned field_20;                              // 0x20
    char field_24[4];
    unsigned id;                                    // 0x28
    char field_2c[8];
    unsigned char kind;                             // 0x34
    char field_35[1];
    unsigned char field_36;                         // 0x36
    char field_37[4];
    unsigned attributes;                            // 0x3b
    char field_3f[0x19];
    tagCALLGRAPHNODE *node;                         // 0x58
};
#pragma pack(pop)

// The WPA view of a symbol: the same record.
struct tagSYM : tagSYMBOL {
};

struct tagBV;

struct CallGraphNodeInfo {
    tagBV *referenced;                              // 0x00
    tagBV *modified;                                // 0x04
};

struct tagWPARANGEPARAMINFO;
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x34];
    tagWPARANGEPARAMINFO *ranges;                   // 0x34
    char field_38[0x5e];
    CallGraphNodeInfo *info;                         // 0x96
    char field_9a[0x18];
    union {
        unsigned char field_b2;                     // 0xb2
        struct {
            unsigned char field_b2_0 : 2;
            unsigned char unknownEffects : 1;
        };
    };
    unsigned callsAlloca : 1;                       // 0xb3
    unsigned field_b3_1 : 31;
    char field_b7[0x45];
    unsigned field_fc_0 : 2;                        // 0xfc
    unsigned summarized : 1;
    unsigned field_fc_3 : 1;
    unsigned field_fc_4 : 5;
    unsigned field_fc_9 : 1;
    unsigned field_fc_10 : 22;
};
#pragma pack(pop)

struct tagSYMLIST {
    tagSYMLIST *next;           // 0x00
    tagSYMBOL *symbol;          // 0x04
};

struct tagSSRTREE {
    char field_0[4];
    tagBV *field_4;             // 0x04
};

extern AccessControlled<tagSYMLIST *, ValidateNoWorkerAccess> WpaEntryPointsBeingAddrTaken;
extern AccessControlled<tagBV *, ValidateNoWorkerAccess> WpaInitializedTrackableGlobals;
extern AccessControlled<tagBV *, ValidateNoWorkerAccess> WpaDynInitializerSideEffect;
extern AccessControlled<tagSSRTREE *, ValidateNoWorkerWrite> WpaModConservativeSummarySideEffect;
extern AccessControlled<tagSSRTREE *, ValidateNoWorkerWrite> WpaRefConservativeSummarySideEffect;

char *__fastcall getmem(unsigned pool, unsigned size);
tagCALLGRAPHNODE *__fastcall WpaChkCallCG(Tuple *t);
void __fastcall SbvOr(tagBV *dst, tagBV *src);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
int __fastcall WpaSymCanBeGlobConst(tagSYM *sym);
void __fastcall WpaSetSymIsNotGlobConst(tagSYM *sym);
void __fastcall WpaSbvOrDestructive(tagBV **dst, tagBV *src);
int __fastcall is_entrypoint_helper(tagSYMBOL *sym, int flag);
Tuple *__fastcall EhFuncletTuples(Tuple *t);

// The whole-program link inlined these two for the plain operand and called them elsewhere, knowing which registers they
// leave alone, so their bodies have to be here.
static __forceinline int IsSafe(tagSYM *sym)
{
    tagSYMBOL *base = sym->field_c->field_4;
    return base && base->kind == 1 && (base->attributes & 0x1e0) != 0x40 && !(base->field_20 & 0x2000);
}
static __forceinline int IsGlobal(tagSYM *sym)
{
    tagSYMBOL *base = sym->field_c->field_4;
    return base && (base->field_36 & 0x20);
}
static __forceinline int IsSafeGlobal(tagSYM *sym)
{
    tagSYMBOL *base = sym->field_c->field_4;
    return base && base->kind == 1 && (base->attributes & 0x1e0) != 0x40 && !(base->field_20 & 0x2000)
           && (base->field_36 & 0x20);
}
__declspec(noinline) int WpaSymIsSafe(tagSYM *sym)
{
    return IsSafe(sym);
}
__declspec(noinline) int WpaSymIsGlobal(tagSYM *sym)
{
    return IsGlobal(sym);
}

// Records an entry point whose address is taken.
static __forceinline void WpaAddEntryPoint(tagSYMBOL *symbol)
{
    tagSYMLIST *next = WpaEntryPointsBeingAddrTaken.value;
    tagSYMLIST *node = (tagSYMLIST *)getmem(0x12, sizeof(tagSYMLIST));
    node->next = next;
    node->symbol = symbol;
    WpaEntryPointsBeingAddrTaken.value = node;
}

// Notes a store to a global.
static __forceinline void WpaNoteStore(tagSYMBOL *func, tagSYM *sym, unsigned id)
{
    if (WpaSymCanBeGlobConst(sym)) {
        if (WpaInitializedTrackableGlobals.value)
            SbvSetBit(WpaInitializedTrackableGlobals.value, id);
        if ((func->field_20 & 0x400000) && WpaDynInitializerSideEffect.value)
            SbvSetBit(WpaDynInitializerSideEffect.value, id);
    }
    WpaSetSymIsNotGlobConst(sym);
}

// Collects the unaliased globals a tuple may touch into the two bit vectors, and
// notes in *flag when it cannot tell.
// @ 0x100cfc70 forced 0,1,2,3,4,6,7,8,9,10,57,58,59,60,93,5,37,38,39,40,41,56,68,69,70,72,73,74,75,77,78,79,80,81,82,83,84,86,88,89,90,91,92,11,12,14,34,35,36,85,71,76,42,44,45,46,47,48,49,55,87,50,51,52,15,43/13,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,53,54,61,62,63,64,65,66,67
void __fastcall WpaBUCollectTupUnaliasedGlobals(tagSYMBOL *func, Tuple *t, tagBV *bv1, tagBV *bv2,
                                                int *flag)
{
    switch (t->opcode) {
    case 0x545: {
        if (Tuple::GetCallFeSym(t) == func)
            return;
        tagCALLGRAPHNODE *cg = WpaChkCallCG(t);
        int special = cg ? (cg->field_b2 >> 2) & 1 : 1;
        if (special)
            *flag = 1;
        cg = WpaChkCallCG(t);
        tagBV *set = cg ? cg->info->modified : 0;
        cg = WpaChkCallCG(t);
        tagBV *ref = cg ? cg->info->referenced : 0;
        if (set && ref) {
            if (bv1)
                SbvOr(bv1, set);
            if (bv2)
                SbvOr(bv2, ref);
        } else {
            *flag = 1;
        }
        if (func->field_20 & 0x400000)
            WpaSbvOrDestructive(&WpaDynInitializerSideEffect.value, set);
        Tuple *src = t->src;
        if (src->kind == 2) {
            tagSYM *sym = src->sym;
            if (WpaSymIsSafe(sym) && WpaSymIsGlobal(sym) && bv2)
                SbvSetBit(bv2, sym->field_c->field_4->id);
        }
        return;
    }
    case 0x555:
        *flag = 1;
        return;
    case 0x579:
        for (Tuple *eh = EhFuncletTuples(t); eh; eh = eh->next)
            if (eh->flags & 1)
                WpaBUCollectTupUnaliasedGlobals(func, eh, bv1, bv2, flag);
        return;
    }
    for (int i = 0; i < 2; i++) {
        for (Tuple *op = i ? t->src : t->dst; op; op = op->next) {
            switch (op->kind) {
            case 2: {
                tagSYM *sym = op->sym;
                if (IsSafeGlobal(sym)) {
                    if (op->operandFlags & 0x100)
                        WpaSetSymIsNotGlobConst(sym);
                    unsigned id = sym->field_c->field_4->id;
                    tagBV *bv = i == 0 ? bv1 : bv2;
                    if (bv)
                        SbvSetBit(bv, id);
                    if (i == 0)
                        WpaNoteStore(func, sym, id);
                }
                break;
            }
            case 3: {
                tagSYM *sym = op->sym;
                if (WpaSymIsSafe(sym) && WpaSymIsGlobal(sym)) {
                    if (op->operandFlags & 0x100)
                        WpaSetSymIsNotGlobConst(sym);
                    unsigned id = sym->field_c->field_4->id;
                    if (bv1)
                        SbvSetBit(bv1, id);
                    if (bv2)
                        SbvSetBit(bv2, id);
                    if (WpaModConservativeSummarySideEffect.value->field_4)
                        SbvSetBit(WpaModConservativeSummarySideEffect.value->field_4, id);
                    if (WpaRefConservativeSummarySideEffect.value->field_4)
                        SbvSetBit(WpaRefConservativeSummarySideEffect.value->field_4, id);
                    if (i == 0)
                        WpaNoteStore(func, sym, id);
                }
                if (op->opcode == 0x4fd) {
                    tagSYMBOL *base = op->sym->field_c->field_4;
                    if (is_entrypoint_helper(base, 1))
                        WpaAddEntryPoint(base);
                }
                break;
            }
            case 4: {
                tagSYMBOL *base = op->sym;
                if (is_entrypoint_helper(base, 1))
                    WpaAddEntryPoint(base);
                break;
            }
            }
        }
    }
}

// The instructions that return a value.
struct tagTUPLIST {
    tagTUPLIST *next;
    Tuple *tuple;
};

struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *first;                                   // 0x1c
};
struct tagFG {
    tagBLOCK *first;
};
struct tagFUNC {
    tagSYMBOL *entry;                               // 0x00
    char field_4[4];
    tagFG *graph;                                   // 0x08
    char field_c[0xd8];
    union {
        unsigned flags;                             // 0xe4
        struct {
            unsigned flag0 : 1;
            unsigned flag1 : 1;
        };
    };
};
namespace TypeSystem { int DoTypeOptimizations(); }
namespace InterProceduralRestrictAnalysis { void SummarizeFunction(tagFUNC *func); }
namespace InterProceduralExceptionOptimization { void SummarizeFunction(tagFUNC *func); }
namespace InterProceduralCrossPointer { void SummarizeFunction(tagFUNC *func); }

extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// The thread's state at offset 8 of its block.
struct ThreadState {
    char field_0[0xdcec];
    int field_dcec;
};
__declspec(thread) struct ThreadBlock {
    char field_0[8];
    ThreadState state;
} tls_0;

static __forceinline ThreadState *getState()
{
    ThreadState *s = &tls_0.state;
    __assume(s != 0);
    return s;
}

enum WPA_PHASE { WPA_PHASE_0 };
enum tagMEMPOOL { POOL_WPA_SETS = 0x12, POOL_WPA = 0x13 };

void WpaBUEnterFunc(tagFUNC *, WPA_PHASE);
void enop_v();
void ECGAnalyzeCallInstructions(tagFUNC *);
void ECGExamineFunc(tagFUNC *, tagCALLGRAPHNODE *);
void WpaBUSetUnoptimizedCaller(tagCALLGRAPHNODE *);
void WpaBUSetCallerInitsCookie(tagCALLGRAPHNODE *);
void WpaBUPropagateAlloca(tagCALLGRAPHNODE *);
void WpaBUMarkPagedCaller(tagCALLGRAPHNODE *, tagSYMBOL *);
void WpaBUMarkCallerPrecision(tagCALLGRAPHNODE *, int);
tagBV *BvAllocPbv(tagMEMPOOL pool);
void WpaBUProcessRanges(tagFUNC *, Tuple *, tagWPARANGEPARAMINFO *);
tagWPARANGEPARAMINFO *WpaBUCompressRangeInfo(tagFUNC *, tagWPARANGEPARAMINFO *);
int MscNumFormalParameters(tagSYMBOL *);
void FgFreeExistingGraph(tagFUNC *);
void sub_100cc260(tagFUNC *);

// The head of a bit vector.
struct SetHeader {
    void *head;
    signed char pool;                               // 0x04
};

static __forceinline tagBV *newSet(tagMEMPOOL pool)
{
    tagBV *bv = BvAllocPbv(pool);
    ((SetHeader *)bv)->pool = (signed char)pool;
    return bv;
}

static __forceinline void markSummarized(tagFUNC *func)
{
    tagCALLGRAPHNODE *node = func->entry->node;
    node->field_fc_3 = 0;
    node->summarized = 1;
}

static __forceinline tagTUPLIST *addTuple(tagTUPLIST *list, Tuple *t)
{
    tagTUPLIST *item = (tagTUPLIST *)getmem(POOL_WPA, sizeof(tagTUPLIST));
    item->next = list;
    item->tuple = t;
    return item;
}

// Kinds 1 and 2 are the operands that have a symbol.
static __forceinline int hasSymbol(Tuple *t)
{
    return t->kind == 1 || t->kind == 2;
}

static __forceinline void setUnaliasedEffects(tagCALLGRAPHNODE *node, tagBV *writes, tagBV *reads, int unknown)
{
    node->info->modified = writes;
    node->info->referenced = reads;
    node->unknownEffects = unknown;
}

// The bottom-up step of whole-program analysis for one function. It takes the function's summaries, call-graph flags,
// global sets and argument ranges, and releases its flow graph. The callee above has to be in this file: only then does
// the link know that it does not keep the address of `unknown`.
// @ 0x100cf970 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,35,36,37,38,39,40,44,45,41,34/42,43; speed off; frame align pad; counts entry=1000 @105=1 @106=3 @185=3 @186=1 @73=99 @74=1 @53=1 @54=0 @205=1 @206=99 @177=1 @178=99 @65=99 @66=1 @201=1 @202=9 @101=1 @102=1 @189=99 @190=1 @49=1 @50=99 @145=1 @146=3 @117=1 @118=3 bi@61.0=0:2:0 @153=1 @154=3 @113=9 @114=1 @141=1 @142=9 @157=3 @158=1 @137=1 @138=3 @139=1 @140=9 @161=3 @162=1 bi@153.0=0:2:0 @181=99 @182=1 @29=1 @30=3 @41=0 @42=1 @61=0 @62=1 fill
void WpaBottomUpProcessFunc(tagFUNC *func)
{
    tagSYMBOL *entry = func->entry;
    tagCALLGRAPHNODE *node = entry->node;

    InterProceduralExceptionOptimization::SummarizeFunction(func);
    WpaBUEnterFunc(func, WPA_PHASE_0);
    InterProceduralRestrictAnalysis::SummarizeFunction(func);
    enop_v();
    InterProceduralCrossPointer::SummarizeFunction(func);
    markSummarized(func);
    if (TypeSystem::DoTypeOptimizations()) {
        ECGAnalyzeCallInstructions(func);
        ECGExamineFunc(func, node);
    }
    node->field_fc_9 = func->flag1;
    if (!(node->field_b2 & 0x10) && (!getState()->field_dcec || FWvmSafe.value))
        WpaBUSetUnoptimizedCaller(node);
    if (!(node->field_b2 & 0x80) && (func->flags & 4))
        WpaBUSetCallerInitsCookie(node);
    if (func->flags & 0x1000)
        node->callsAlloca = 1;
    else
        WpaBUPropagateAlloca(node);
    sub_100cc260(func);
    WpaBUMarkPagedCaller(node, 0);
    WpaBUMarkCallerPrecision(node, 0);

    int unknown = 0;
    tagTUPLIST *returns = 0;
    tagBV *writes = newSet(POOL_WPA_SETS);
    tagBV *reads = newSet(POOL_WPA_SETS);
    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        if (t->flags & 1) {
            WpaBUCollectTupUnaliasedGlobals(entry, t, writes, reads, &unknown);
            if (t->kind == 0xf && t->src)
                returns = addTuple(returns, t);
        }
    }
    setUnaliasedEffects(node, writes, reads, unknown);

    int count = MscNumFormalParameters(entry);
    tagWPARANGEPARAMINFO *ranges = (tagWPARANGEPARAMINFO *)getmem(POOL_WPA, count * 8 + 8);
    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        if (t->flags & 1) {
            Tuple *dst = t->dst;
            if (dst && hasSymbol(dst)) {
                tagSYMENTRY *sym = dst->sym->field_c;
                if (sym->field_4 && sym->kind == 5)
                    sym->field_44 |= 8;
            }
            WpaBUProcessRanges(func, t, ranges);
        }
    }
    node->ranges = WpaBUCompressRangeInfo(func, ranges);
    if ((!is_entrypoint_helper(entry, 1) && (entry->field_20 & 0x2000)) || (node->field_b2 & 3) || (func->flags & 0x800)) {
        WpaSbvOrDestructive(&WpaModConservativeSummarySideEffect.value->field_4, writes);
        WpaSbvOrDestructive(&WpaRefConservativeSummarySideEffect.value->field_4, reads);
    }
    if (tls_0.state.field_dcec && !FWvmSafe.value)
        FgFreeExistingGraph(func);
}
