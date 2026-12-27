// build: ltcg
// Finds the part of a function worth inlining and records its shape and bottom-up information.
#include "tuple.h"
#include "context.h"
struct tagBV { int field_0; unsigned char pool; };
struct tagARC { tagARC *nextOut; tagARC *nextIn; tagBLOCK *source; tagBLOCK *sink; };
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    int field_10, field_14;
    unsigned flags;
    Tuple *marker;
    Tuple *last;
    int field_24, field_28;
    tagBV *field_2c, *field_30, *field_34;
    int field_38;
    tagBV *field_3c, *field_40, *field_44, *field_48;
    char field_4c[0x50];
    tagBV *field_9c;
    char field_a0[8];
    tagBV *field_a8;
    char field_ac[0xc];
    int number;
    int field_bc;
    short field_c0;
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC { tagSYMBOL *symbol; int field_4; tagFLOWGRAPH *graph; char field_c[0x3c]; int field_48; };
enum tagMEMPOOL { POOL_5 = 5, POOL_9 = 9 };
tagBV *BvAllocPbv(tagMEMPOOL);
static __forceinline tagBV *NewSet()
{
    tagBV *set = BvAllocPbv(POOL_9);
    set->pool = 9;
    return set;
}
struct tagBLOCKLIST;
struct tagFUNCINFO {
    char field_0[0x40];
    tagBV *shape;
    char field_44[0x6e];
    unsigned char flags_b2;
    char field_b3[0x49];
    unsigned field_fc : 8;
    unsigned alwaysPartial : 1;
};
struct tagSYMBOL { char field_0[0x58]; tagFUNCINFO *info; };
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
struct tagCALLGRAPHNODE;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;

// The accessor from p2symtab-accessors/attributes.cpp, whose body leaves ecx alone.
__declspec(noinline) bool SSGetEEAlwaysPartialInline(tagSYMBOL *sym)
{
    if (CGnodes.value && !tlsContext.tls_dd00 && sym->info)
        return sym->info->alwaysPartial;
    return false;
}
bool SSSetEEAlwaysPartialInline(tagSYMBOL *, bool);
int PtInlRemoveExitGotos(tagFUNC *);
void FgBuildFlowGraphMinimal(tagFUNC *, bool);
void FgRemoveDuplicateArcs(tagFUNC *);
int FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
void FgFindDominatorsGraph(tagFLOWGRAPH *);
void LgFindReachableGraph(tagFLOWGRAPH *);
int PtInlFindInitialPartialInlinee(tagFUNC *, int *);
tagBLOCKLIST *PtInlEnumRmdrEntries(tagFUNC *);
void SbvFreeList(tagBV *);
void PtInlMarkInlinedCallees(tagFUNC *);
void PtInlEncodeDecodeShape(tagFUNC *, tagBLOCKLIST **, unsigned long *);
void PtInlCollectBUInfo(tagFUNC *, tagBLOCKLIST *, int);
void LgFreeReachInfoGraph(tagFLOWGRAPH *);
void FgFreeDomInfoGraph(tagFLOWGRAPH *);
void FgFreeExistingGraph(tagFUNC *);
void PtInlReplaceExitGotos(tagFUNC *);
static __forceinline tagBV *NewShape()
{
    tagBV *set = BvAllocPbv(POOL_5);
    set->pool = 5;
    return set;
}
// The state pointer is never null; the original keeps its address in a register.
static __forceinline int IsPogo(CContext *state)
{
    __assume(state != 0);
    return state->tls_dd00;
}
// @ 0x1017f9b0 forced 0,3,4,5,7,8,2,6,10,13,12,9,14,11/1; shrinkwrap off; counts entry=1000 fill; speed off; conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1
void PtInlGetPartialInlineeShape(tagFUNC *func)
{
    if (!CGnodes.value || IsPogo(&tlsContext) || PogoMasterFlag.value) {
        SSSetEEAlwaysPartialInline(func->symbol, false);
        func->symbol->info->shape = NewShape();
        return;
    }
    int removed = PtInlRemoveExitGotos(func);
    FgBuildFlowGraphMinimal(func, false);
    FgRemoveDuplicateArcs(func);
    FgNumberBlocksHelper(func->graph, func->symbol, 1);
    FgFindDominatorsGraph(func->graph);
    LgFindReachableGraph(func->graph);
    func->symbol->info->shape = NewShape();
    int size;
    tagBLOCKLIST *entries;
    if (PtInlFindInitialPartialInlinee(func, &size) && (entries = PtInlEnumRmdrEntries(func))) {
        if (!SSGetEEAlwaysPartialInline(func->symbol))
            SbvFreeList(func->symbol->info->shape);
        else if (func->symbol->info->flags_b2 & 2)
            PtInlMarkInlinedCallees(func);
        PtInlEncodeDecodeShape(func, 0, 0);
        PtInlCollectBUInfo(func, entries, size);
    } else
        SSSetEEAlwaysPartialInline(func->symbol, false);
    LgFreeReachInfoGraph(func->graph);
    FgFreeDomInfoGraph(func->graph);
    FgFreeExistingGraph(func);
    if (removed)
        PtInlReplaceExitGotos(func);
}
