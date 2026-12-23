// build: /GS
// The global optimiser's driver for one function: SSA-based clean-ups, vectoriser and unroller first (skipped for
// huge functions), then three passes over the blocks (local, loop, local again), then copy folding and tear-down.
#include <string.h>

struct tagSYM;
struct tagBLOCK;
struct tagFUNC;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

// Only what this file calls (include/tuple.h does not declare MakeSymSimple).
class Tuple {
public:
    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *MakeExcept(unsigned long code, TupleType type);
    static Tuple *MakeSymSimple(tagSYM *sym);
    static Tuple *AppendDst(Tuple *a, Tuple *b);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void Remove(Tuple *t, int how);
};

#pragma pack(push, 1)
struct FuncInfo {
    char field_0[0xcf];
    unsigned field_cf;
    char field_d3[0x29];
    unsigned field_fc;
};
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned type : 5;
    unsigned : 27;
    char field_3f[0x19];
    FuncInfo *info;
};
// An entry of the symbol pool, 0x64 bytes.
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    char field_b;
    struct SymInfo *field_c;
    char field_10[0x1c];
    int field_2c;
    char field_30[0x34];
};
#pragma pack(pop)

struct SymInfo {
    char field_0[0x10];
    int field_10;
};
struct SymChunk {
    SymChunk *next;
    tagSYM *end;
    int field_8;
    tagSYM syms[1];
};
struct SymPool {
    char field_0[0x10];
    SymChunk *chunks;
};

struct tagLOOP {
    tagLOOP *next;
    char field_4[0x10];
    tagBLOCK *head;
    tagBLOCK *tail;
};
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *marker;
    char field_20[0x8c];
    tagLOOP *loop;
};
struct tagGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagGRAPH *graph;
    tagLOOP *loops;
    char field_10[0xd4];
    unsigned flags;
};
struct tagBV {
    int field_0;
    unsigned char pool;
};

class btopt {
    __int64 field_0;
    char field_8[0x2da0];
public:
    btopt(tagFUNC *);
};

enum tagMEMPOOL { MPOOL_9 = 9, MPOOL_22 = 0x16, MPOOL_23 = 0x17, MPOOL_24 = 0x18 };
enum LG_OPTIONS { LG_OPTIONS_6 = 6 };

extern __declspec(thread) int tls_1073c, tls_dcbc, tls_de48, tls_123f4;
extern __declspec(thread) SymPool *tls_11534;
extern __declspec(thread) tagBV *tls_de14, *tls_de1c, *tls_de20, *tls_de30;
extern __declspec(thread) unsigned char tls_de50, tls_de58, tls_de59, tls_de5b, tls_de5c, tls_de5d, tls_de5e;
extern __declspec(thread) unsigned char tls_de60, tls_de61, tls_de65, tls_de66, tls_de67, tls_f5b5;
extern __declspec(thread) unsigned char tls_de80[0x80];
extern TupleType g_103e791c;

int InDPStubProcessing();
void GoptInitFunc(tagFUNC *);
void GoptSimpleConstantFoldFunc(tagFUNC *);
void GoptCanonicalize(tagFUNC *, unsigned char);
void GoptSingleUseCopyPropRebuildCandidateList(tagFUNC *);
void GoptReverseCopyProp(tagFUNC *);
void HshInit();
void GdfInitFlowGraph(tagFUNC *, int);
void GoptDeadStores(tagFUNC *);
void GoptSingleUseCopyProp(tagFUNC *);
int GoptFuncIsHuge();
int LurWorthIt(tagFUNC *);
int WpaWorthGlobOpt(tagFUNC *);
int SsaSearchCmovs(tagFUNC *);
bool VectWorthIt(tagFUNC *);
void Vectorize_Finish(tagFUNC *);
void SsaOptimize(tagFUNC *, int, int, int, int, int, int);
void SsaOptimize(tagFUNC *, int, int, int);
void SsaOptimizeEnd(tagFUNC *);
void SsaPrunePhis(tagFUNC *);
void SsaPruneAliasedPhis(tagFUNC *);
void freemem(tagMEMPOOL);
bool MscAvoidStoreForwardStalls(tagFUNC *);
void GoptListInit();
void GoptQuickConstantFoldCompare(tagFUNC *);
void GoptListTerm();
void GCPropogateGCRefs(tagFUNC *);
void HshBuildTable(tagFUNC *);
void GdfInsertArtificialAssigns(tagFUNC *);
void GdfInsertAssertions(tagFUNC *);
void WpaRangeGlobopt(tagFUNC *);
void GoptOptimizeBlock(tagBLOCK *, tagFUNC *);
void GdfRemoveArtificialAssigns(tagFUNC *);
void GdfRemoveAssertions(tagFUNC *);
void GoptRemoveAssumes(tagFUNC *);
void GdfAvailableExpressions(tagBLOCK *, tagBLOCK *);
tagBV *BvAllocPbv(tagMEMPOOL);
void LoptInitFunc(tagFUNC *);
void LoptTermFunc(tagFUNC *);
void GoptRebuildSdsu(tagFUNC *);
void GoptLocalCopyPropagation(tagFUNC *);
void GoptCleanUp(tagFUNC *);
void GoptTermFunc(tagFUNC *);
void GoptUpdateDataFlow(tagLOOP *, tagFUNC *);
void GoptLimitCsesFromLoop(tagLOOP *);
void GoptRebuildFlowGraph(tagFUNC *, unsigned char);
void GoptOptimizeLoop(tagLOOP *, tagFUNC *);
void GoptCanonicalizeMinMaxOpquestion(tagFUNC *);
void Vectorize(tagFUNC *);
void GoptRevertMinMaxOpquestion(tagFUNC *);
void LgBuildLoopGraph(tagFUNC *, LG_OPTIONS);
void LgReexamineZtripTestFlags(tagLOOP *, tagFUNC *);
void GrInitUnvisited(tagGRAPH *);
void LurUnroll(tagFUNC *);
void GdfResetRegionConstants(tagFUNC *);
void GdfMarkRegionConstants(tagFUNC *);
void GoptSortRegionConstants(tagFUNC *);
void GoptRebuildHashTable(tagFUNC *);
void WpaGlobOpt(tagFUNC *);
void RgnPropagateRegionsThruFlowGraph(tagFUNC *);
void SsaDeriveEHWriteThroughScalars(tagFUNC *);

__forceinline tagBV *GoptNewBv()
{
    tagBV *bv = BvAllocPbv(MPOOL_9);
    bv->pool = MPOOL_9;
    return bv;
}

__forceinline void GoptRefreshFlow(tagFUNC *func)
{
    GdfInitFlowGraph(func, 1);
    GoptDeadStores(func);
    if (tls_de50) {
        GoptRebuildFlowGraph(func, 0);
        GdfInitFlowGraph(func, 1);
    }
    tls_dcbc = 0;
}

__forceinline void GoptRegionConstants(tagFUNC *func)
{
    GdfResetRegionConstants(func);
    GdfMarkRegionConstants(func);
    GoptSortRegionConstants(func);
    GdfResetRegionConstants(func);
}

__forceinline void GoptRefreshSdsu(tagFUNC *func)
{
    tls_de65 = 1;
    GoptRebuildSdsu(func);
    tls_de65 = 0;
}

// The EH case: rebuild SSA once with every plain register or memory symbol kept alive at the function's entry, to
// find the scalars that have to be written through.
__forceinline void GoptEHWriteThrough(tagFUNC *func)
{
    Tuple *entry = Tuple::FindNext(func->graph->first->marker, 0x17);
    Tuple *except = Tuple::MakeExcept(0x577, g_103e791c);
    for (SymChunk *chunk = tls_11534->chunks; chunk; chunk = chunk->next) {
        for (tagSYM *sym = chunk->syms; sym < chunk->end; sym++) {
            if (sym->kind == 0x10 || sym->field_c->field_10 != 0)
                continue;
            if (sym->kind >= 3 && sym->kind <= 6 && (!(sym->field_9 & 2) || !(sym->field_a & 0x80)))
                Tuple::AppendDst(except, Tuple::MakeSymSimple(sym));
        }
    }
    Tuple::InsertAfter(entry, except);
    SsaOptimize(func, 0, 0, 0);
    SsaPrunePhis(func);
    RgnPropagateRegionsThruFlowGraph(func);
    GdfInitFlowGraph(func, 5);
    SsaDeriveEHWriteThroughScalars(func);
    SsaOptimizeEnd(func);
    Tuple::Remove(except, 0);
}

// @ 0x1009c270 open 78% layout: rare paths (EH write-through, both-loop tests) are moved out of line in the original; its frame is 8-byte aligned and keeps the TLS base in esi; arguments the callees never read (5th of SsaOptimize, 2nd of Tuple::Remove) are filled with func and 0 here
void GlobalOptimize(tagFUNC *func)
{
    tls_de5c = 0;
    tls_dcbc = 0;
    GoptInitFunc(func);
    tls_dcbc = 0;
    tls_de48 = 0;
    GoptSimpleConstantFoldFunc(func);
    tls_dcbc = 0;
    GoptCanonicalize(func, 1);
    GoptSingleUseCopyPropRebuildCandidateList(func);
    tls_dcbc = 0;

    FuncInfo *info = func->symbol->info;
    if (tls_123f4 == 0 && !InDPStubProcessing() && (!info || info->field_cf <= 27000)) {
        if ((func->flags & 0x4000000) || ((func->flags & 0x800000) && !(func->flags & 0x20)))
            GoptEHWriteThrough(func);
    }

    tls_dcbc = 0;
    GoptReverseCopyProp(func);
    tls_dcbc = 0;
    HshInit();
    memset(tls_de80, 0, sizeof(tls_de80));
    tls_dcbc = 0;
    GdfInitFlowGraph(func, 1);
    GoptDeadStores(func);
    tls_dcbc = 0;
    GoptSingleUseCopyProp(func);
    tls_dcbc = 0;

    if (!GoptFuncIsHuge()) {
        int unroll = LurWorthIt(func);
        int wpa = WpaWorthGlobOpt(func);
        int cmovs = SsaSearchCmovs(func);
        int vectorize = VectWorthIt(func);
        if (InDPStubProcessing()) {
            vectorize = 0;
            unroll = 0;
        }
        if (vectorize) {
            GoptCanonicalizeMinMaxOpquestion(func);
            tls_dcbc = 0;
            SsaOptimize(func, 1, 1, 0, cmovs, (int)func, 1);
            SsaPrunePhis(func);
            SsaPruneAliasedPhis(func);
            tls_dcbc = 0;
            tls_dcbc = 0;
            Vectorize(func);
            SsaOptimizeEnd(func);
            Vectorize_Finish(func);
            tls_dcbc = 0;
            GoptRevertMinMaxOpquestion(func);
            tls_dcbc = 0;
            if (tls_f5b5)
                GoptSingleUseCopyPropRebuildCandidateList(func);
            LgBuildLoopGraph(func, LG_OPTIONS_6);
            LgReexamineZtripTestFlags(func->loops, func);
            SsaOptimize(func, 1, 1, 0, SsaSearchCmovs(func), (int)func, 0);
            SsaPrunePhis(func);
            GrInitUnvisited(func->graph);
        } else {
            tls_dcbc = 0;
            Vectorize_Finish(func);
            tls_dcbc = 0;
            tls_dcbc = 0;
            SsaOptimize(func, 1, 1, 0, SsaSearchCmovs(func), (int)func, 0);
        }
        tls_dcbc = 0;
        if (wpa)
            WpaGlobOpt(func);
        if (unroll) {
            tls_dcbc = 0;
            LurUnroll(func);
            tls_dcbc = 0;
        }
        SsaOptimizeEnd(func);
        freemem(MPOOL_22);
        freemem(MPOOL_23);
        freemem(MPOOL_24);
        for (SymChunk *chunk = tls_11534->chunks; chunk; chunk = chunk->next) {
            tagSYM *sym = chunk->syms;
            while (sym < chunk->end) {
                if (sym->kind != 0x10)
                    sym->field_2c = 0;
                sym++;
            }
        }
    } else {
        tls_dcbc = 0;
        Vectorize_Finish(func);
        tls_dcbc = 0;
    }
    tls_dcbc = 0;

    if (tls_123f4 == 0 && !InDPStubProcessing()) {
        tls_dcbc = 0;
        if (MscAvoidStoreForwardStalls(func))
            GoptSingleUseCopyPropRebuildCandidateList(func);
    }
    tls_dcbc = 0;
    HshInit();
    memset(tls_de80, 0, sizeof(tls_de80));
    tls_dcbc = 0;
    GdfInitFlowGraph(func, 1);
    GoptDeadStores(func);
    tls_dcbc = 0;
    GoptSingleUseCopyProp(func);
    tls_dcbc = 0;
    GoptListInit();
    GoptQuickConstantFoldCompare(func);
    GoptListTerm();
    tls_dcbc = 0;
    if (tls_de50)
        GoptRebuildFlowGraph(func, 0);
    tls_dcbc = 0;
    GdfInitFlowGraph(func, 5);
    GoptDeadStores(func);
    tls_dcbc = 0;
    if (func->loops)
        GoptRegionConstants(func);
    tls_dcbc = 0;
    GCPropogateGCRefs(func);
    tls_dcbc = 0;
    HshBuildTable(func);
    tls_de61 = 0;
    tls_dcbc = 0;
    GdfInsertArtificialAssigns(func);
    tls_dcbc = 0;
    GdfInsertAssertions(func);
    tls_dcbc = 0;
    if (!GoptFuncIsHuge()) {
        SsaOptimize(func, 0, 1, 0, 0, (int)func, 0);
        WpaRangeGlobopt(func);
        SsaOptimizeEnd(func);
    }

    // First pass over the blocks.
    GoptListInit();
    tls_dcbc = 0;
    tls_de48 = 1;
    tls_de58 = 0;
    tls_de59 = 1;
    tls_de5b = 1;
    tls_de5c = 1;
    tls_de5d = !GoptFuncIsHuge();
    tls_de60 = 1;
    tls_de5e = 0;
    tls_de67 = 0;
    tagBLOCK *block;
    tagBLOCK *next;
    for (block = func->graph->first; block; block = next) {
        next = block->next;
        if (block->loop && block->loop->head == block)
            GoptUpdateDataFlow(block->loop, func);
        GoptOptimizeBlock(block, func);
    }
    GoptListTerm();
    tls_de60 = 0;
    tls_de5d = 0;
    tls_de59 = 0;
    GdfRemoveArtificialAssigns(func);
    GdfRemoveAssertions(func);
    if (tls_de50)
        GoptRebuildFlowGraph(func, 1);
    tls_dcbc = 0;
    GoptRemoveAssumes(func);
    tls_dcbc = 0;
    GdfInitFlowGraph(func, 5);
    GoptDeadStores(func);
    tls_dcbc = 0;
    if (func->loops) {
        GoptRefreshSdsu(func);
        GoptRegionConstants(func);
        GoptRebuildHashTable(func);
    } else if (tls_de67) {
        GoptRefreshSdsu(func);
        GoptRebuildHashTable(func);
    }

    // Second pass: the loops.
    tls_dcbc = 0;
    GdfInsertArtificialAssigns(func);
    tls_dcbc = 0;
    GdfAvailableExpressions(func->graph->first, func->graph->last);
    tls_dcbc = 0;
    tls_de48 = 2;
    tls_de58 = 0;
    tls_de5b = 1;
    tls_de5c = 0;
    tls_de67 = 0;
    tls_de14 = GoptNewBv();
    tls_de20 = GoptNewBv();
    tls_de1c = GoptNewBv();
    tls_de30 = GoptNewBv();
    LoptInitFunc(func);
    for (tagLOOP *loop = func->loops; loop; loop = loop->next)
        GoptOptimizeLoop(loop, func);
    GCPropogateGCRefs(func);
    LoptTermFunc(func);
    if (tls_de67) {
        GoptDeadStores(func);
        GoptRefreshSdsu(func);
        GoptRebuildHashTable(func);
    }

    // Third pass over the blocks.
    tls_de48 = 3;
    tls_dcbc = 0;
    GdfInsertAssertions(func);
    tls_dcbc = 0;
    GdfAvailableExpressions(func->graph->first, func->graph->last);
    tls_dcbc = 0;
    GoptListInit();
    tls_de58 = 1;
    tls_de5b = 1;
    tls_de5c = 1;
    tls_de5d = !GoptFuncIsHuge();
    tls_de60 = 0;
    if (func->symbol->info && func->symbol->type != 7)
        tls_de5e = 0;
    for (block = func->graph->first; block; block = next) {
        next = block->next;
        if (block->loop && block->loop->head == block)
            GoptUpdateDataFlow(block->loop, func);
        GoptOptimizeBlock(block, func);
        if (block->loop && block->loop->tail == block)
            GoptLimitCsesFromLoop(block->loop);
    }
    tls_de58 = 0;
    if (tls_de5e)
        func->symbol->info->field_fc |= 0x80;
    if (tls_de50)
        GoptRebuildFlowGraph(func, 0);
    tls_dcbc = 0;
    GoptListTerm();
    tls_dcbc = 0;
    GdfRemoveArtificialAssigns(func);
    GdfRemoveAssertions(func);
    tls_dcbc = 0;
    tls_de66 = 0;
    GoptRefreshFlow(func);
    if (tls_de65 || tls_de66)
        GoptRefreshFlow(func);
    tls_dcbc = 0;

    if (tls_123f4 == 0 && !InDPStubProcessing() && tls_1073c != 1) {
        btopt switches(func);
    }
    tls_dcbc = 0;
    GoptRebuildSdsu(func);
    tls_dcbc = 0;
    GoptLocalCopyPropagation(func);
    tls_dcbc = 0;
    GoptCleanUp(func);
    tls_dcbc = 0;
    GoptTermFunc(func);
    tls_dcbc = 0;
    GCPropogateGCRefs(func);
}
