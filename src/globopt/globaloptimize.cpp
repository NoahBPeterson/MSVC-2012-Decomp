// build: ltcg /GS
// The global optimiser's driver for one function: SSA-based clean-ups, vectoriser and unroller first (skipped for
// huge functions), then three passes over the blocks (local, loop, local again), then copy folding and tear-down.
// InDPStubProcessing and LurWorthIt have their bodies here because GlobalOptimize keeps values in the registers that
// they leave alone.
#include <string.h>

struct tagSYM;
struct tagBLOCK;
struct tagFUNC;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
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

struct Module {
    char field_0[0x394];
    unsigned flags;
};
struct DpContext {
    char field_0[0x5c];
    unsigned long field_5c;
};

class btopt {
    __int64 field_0;
    char field_8[0x2da0];
    tagFUNC *func;                                 // 0x2da8
public:
    btopt(tagFUNC *);
};

enum tagMEMPOOL { MPOOL_9 = 9, MPOOL_22 = 0x16, MPOOL_23 = 0x17, MPOOL_24 = 0x18 };
enum LG_OPTIONS { LG_OPTIONS_6 = 6 };

// The compiler's per-thread state, as far as it is used here.
struct ThreadState {
    char field_0[0x850];
    Module *module;                                // 0x850: the module being compiled
    char field_854[0xdcbc - 0x854];
    int line;                                      // 0xdcbc: the source line being worked on, 0 between the passes
    char field_dcc0[0x64];
    DpContext *dpContext;                          // 0xdd24
    char field_dd28[0xec];
    tagBV *field_de14;
    char field_de18[0x4];
    tagBV *field_de1c;
    tagBV *field_de20;
    char field_de24[0xc];
    tagBV *field_de30;
    char field_de34[0x14];
    int phase;                                     // 0xde48: 0 set-up, 1 to 3 the passes over the blocks
    char field_de4c[0x4];
    unsigned char flowGraphChanged;                // 0xde50: the graph has to be built again
    char field_de51[0x7];
    unsigned char cseOn;                           // 0xde58: common subexpressions are shared
    unsigned char comparesOnly;                    // 0xde59: compares are, in the first pass
    char field_de5a;
    unsigned char field_de5b;
    unsigned char field_de5c;
    unsigned char field_de5d;
    unsigned char field_de5e;
    char field_de5f;
    unsigned char field_de60;
    unsigned char field_de61;
    char field_de62[0x3];
    unsigned char field_de65;
    unsigned char field_de66;
    unsigned char field_de67;
    char field_de68[0x18];
    unsigned char field_de80[0x80];
    char field_df00[0xef7c - 0xdf00];
    // The unroller's counters for this function.
    int field_ef7c, field_ef80, field_ef84, field_ef88, field_ef8c, field_ef90, field_ef94, field_ef98;
    int field_ef9c;
    int field_efa0, field_efa4, field_efa8, field_efac, field_efb0, field_efb4;
    char field_efb8[0xf5b5 - 0xefb8];
    unsigned char field_f5b5;
    char field_f5b6[0x1186];
    int field_1073c;
    char field_10740[0xdf4];
    SymPool *symbols;                              // 0x11534
    char field_11538[0xebc];
    int field_123f4;
};
// Defined here, not extern: the linked image then has it at offset 0, as the original has.
__declspec(thread) ThreadState tls_0;
__forceinline ThreadState *State()
{
    ThreadState *state = &tls_0;
    __assume(state != 0);
    return state;
}
extern TupleType g_103e791c;

// Is a stub for a data-parallel region being compiled? (src/p2dpc/stubprocessing.cpp)
__declspec(noinline) int InDPStubProcessing()
{
    DpContext *ctx = tls_0.dpContext;
    if (ctx && (ctx->field_5c & 0x8000000))
        return 1;
    return 0;
}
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

// Can anything be unrolled here? Resets the unroller's counters if so.
__declspec(noinline) int LurWorthIt(tagFUNC *func)
{
    if ((tls_0.module->flags & 0x40000000) || tls_0.field_1073c == 1)
        return 0;
    if (!func->loops)
        return 0;
    tls_0.field_ef7c = 0;
    tls_0.field_ef80 = 0;
    tls_0.field_ef84 = 0;
    tls_0.field_ef88 = 0;
    tls_0.field_efa4 = 1;
    tls_0.field_efac = 1;
    tls_0.field_ef98 = 1;
    tls_0.field_ef90 = 0;
    tls_0.field_efa0 = 0;
    tls_0.field_ef94 = 0;
    tls_0.field_efb0 = 1;
    tls_0.field_efa8 = 1;
    tls_0.field_ef8c = 0;
    tls_0.field_efb4 = 1;
    return 1;
}

// Which expressions are available where, for the whole function.
__forceinline void GoptAvailable(tagFUNC *func)
{
    tagBLOCK *first = func->graph->first;
    tagBLOCK *last = func->graph->last;
    GdfAvailableExpressions(first, last);
}

__forceinline void GoptClearHash()
{
    HshInit();
    memset(State()->field_de80, 0, sizeof(State()->field_de80));
}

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
    if (State()->flowGraphChanged) {
        GoptRebuildFlowGraph(func, 0);
        GdfInitFlowGraph(func, 1);
    }
    State()->line = 0;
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
    State()->field_de65 = 1;
    GoptRebuildSdsu(func);
    State()->field_de65 = 0;
}

// The EH case: rebuild SSA once with every plain register or memory symbol kept alive at the function's entry, to
// find the scalars that have to be written through.
__forceinline void GoptEHWriteThrough(tagFUNC *func)
{
    Tuple *entry = Tuple::FindNext(func->graph->first->marker, 0x17);
    Tuple *except = Tuple::MakeExcept(0x577, g_103e791c);
    for (SymChunk *chunk = State()->symbols->chunks; chunk; chunk = chunk->next) {
        for (tagSYM *sym = chunk->syms; sym < chunk->end; sym++) {
            if (sym->kind == 0x10 || sym->field_c->field_10 != 0)
                continue;
            if ((sym->kind == 3 || sym->kind == 4 || sym->kind == 5 || sym->kind == 6)
                && (!(sym->field_9 & 2) || !(sym->field_a & 0x80)))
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

// @ 0x1009c270 forced lines docs/forced/1009c270.txt
void GlobalOptimize(tagFUNC *func)
{
    State()->field_de5c = 0;
    State()->line = 0;
    GoptInitFunc(func);
    State()->line = 0;
    State()->phase = 0;
    GoptSimpleConstantFoldFunc(func);
    State()->line = 0;
    GoptCanonicalize(func, 1);
    GoptSingleUseCopyPropRebuildCandidateList(func);
    State()->line = 0;

    FuncInfo *info = func->symbol->info;
    if (State()->field_123f4 == 0 && !InDPStubProcessing() && (!info || info->field_cf <= 27000)) {
        if ((func->flags & 0x4000000) || ((func->flags & 0x800000) && !(func->flags & 0x20)))
            GoptEHWriteThrough(func);
    }

    State()->line = 0;
    GoptReverseCopyProp(func);
    State()->line = 0;
    GoptClearHash();
    State()->line = 0;
    GdfInitFlowGraph(func, 1);
    GoptDeadStores(func);
    State()->line = 0;
    GoptSingleUseCopyProp(func);
    State()->line = 0;

    // A function of 10,000 blocks or more gets no SSA round and no loop work.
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
            State()->line = 0;
            SsaOptimize(func, 1, 1, 0, cmovs, 0, 1);
            SsaPrunePhis(func);
            SsaPruneAliasedPhis(func);
            State()->line = 0;
            State()->line = 0;
            Vectorize(func);
            SsaOptimizeEnd(func);
            Vectorize_Finish(func);
            State()->line = 0;
            GoptRevertMinMaxOpquestion(func);
            State()->line = 0;
            if (State()->field_f5b5)
                GoptSingleUseCopyPropRebuildCandidateList(func);
            LgBuildLoopGraph(func, LG_OPTIONS_6);
            LgReexamineZtripTestFlags(func->loops, func);
            cmovs = SsaSearchCmovs(func);
            SsaOptimize(func, 1, 1, 0, cmovs, 0, 0);
            SsaPrunePhis(func);
            GrInitUnvisited(func->graph);
        } else {
            State()->line = 0;
            Vectorize_Finish(func);
            State()->line = 0;
            State()->line = 0;
            cmovs = SsaSearchCmovs(func);
            SsaOptimize(func, 1, 1, 0, cmovs, 0, 0);
        }
        State()->line = 0;
        if (wpa)
            WpaGlobOpt(func);
        if (unroll) {
            State()->line = 0;
            LurUnroll(func);
            State()->line = 0;
        }
        SsaOptimizeEnd(func);
        freemem(MPOOL_22);
        freemem(MPOOL_23);
        freemem(MPOOL_24);
        for (SymChunk *chunk = State()->symbols->chunks; chunk; chunk = chunk->next) {
            tagSYM *sym = chunk->syms;
            while (sym < chunk->end) {
                if (sym->kind != 0x10)
                    sym->field_2c = 0;
                sym++;
            }
        }
    } else {
        State()->line = 0;
        Vectorize_Finish(func);
        State()->line = 0;
    }
    State()->line = 0;

    if (State()->field_123f4 == 0 && !InDPStubProcessing()) {
        State()->line = 0;
        if (MscAvoidStoreForwardStalls(func))
            GoptSingleUseCopyPropRebuildCandidateList(func);
        State()->line = 0;
    }
    GoptClearHash();
    State()->line = 0;
    GdfInitFlowGraph(func, 1);
    GoptDeadStores(func);
    State()->line = 0;
    GoptSingleUseCopyProp(func);
    State()->line = 0;
    GoptListInit();
    GoptQuickConstantFoldCompare(func);
    GoptListTerm();
    State()->line = 0;
    if (State()->flowGraphChanged)
        GoptRebuildFlowGraph(func, 0);
    State()->line = 0;
    GdfInitFlowGraph(func, 5);
    GoptDeadStores(func);
    State()->line = 0;
    if (func->loops)
        GoptRegionConstants(func);
    State()->line = 0;
    GCPropogateGCRefs(func);
    State()->line = 0;
    HshBuildTable(func);
    State()->field_de61 = 0;
    State()->line = 0;
    GdfInsertArtificialAssigns(func);
    State()->line = 0;
    GdfInsertAssertions(func);
    State()->line = 0;
    if (!GoptFuncIsHuge()) {
        SsaOptimize(func, 0, 1, 0, 0, 0, 0);
        WpaRangeGlobopt(func);
        SsaOptimizeEnd(func);
    }

    // First pass over the blocks.
    GoptListInit();
    State()->line = 0;
    State()->phase = 1;
    State()->cseOn = 0;
    State()->comparesOnly = 1;
    State()->field_de5b = 1;
    State()->field_de5c = 1;
    State()->field_de5d = !GoptFuncIsHuge();
    State()->field_de60 = 1;
    State()->field_de5e = 0;
    State()->field_de67 = 0;
    tagBLOCK *block;
    tagBLOCK *next;
    for (block = func->graph->first; block; block = next) {
        next = block->next;
        if (block->loop && block->loop->head == block)
            GoptUpdateDataFlow(block->loop, func);
        GoptOptimizeBlock(block, func);
    }
    GoptListTerm();
    State()->field_de60 = 0;
    State()->field_de5d = 0;
    State()->comparesOnly = 0;
    GdfRemoveArtificialAssigns(func);
    GdfRemoveAssertions(func);
    if (State()->flowGraphChanged)
        GoptRebuildFlowGraph(func, 1);
    State()->line = 0;
    GoptRemoveAssumes(func);
    State()->line = 0;
    GdfInitFlowGraph(func, 5);
    GoptDeadStores(func);
    State()->line = 0;
    if (func->loops) {
        GoptRefreshSdsu(func);
        GoptRegionConstants(func);
        GoptRebuildHashTable(func);
    } else if (State()->field_de67) {
        GoptRefreshSdsu(func);
        GoptRebuildHashTable(func);
    }

    // Second pass: the loops.
    State()->line = 0;
    GdfInsertArtificialAssigns(func);
    State()->line = 0;
    GoptAvailable(func);
    State()->line = 0;
    State()->phase = 2;
    State()->cseOn = 0;
    State()->field_de5b = 1;
    State()->field_de5c = 0;
    State()->field_de67 = 0;
    State()->field_de14 = GoptNewBv();
    State()->field_de20 = GoptNewBv();
    State()->field_de1c = GoptNewBv();
    State()->field_de30 = GoptNewBv();
    LoptInitFunc(func);
    for (tagLOOP *loop = func->loops; loop; loop = loop->next)
        GoptOptimizeLoop(loop, func);
    GCPropogateGCRefs(func);
    LoptTermFunc(func);
    if (State()->field_de67) {
        GoptDeadStores(func);
        GoptRefreshSdsu(func);
        GoptRebuildHashTable(func);
    }

    // Third pass over the blocks.
    State()->phase = 3;
    State()->line = 0;
    GdfInsertAssertions(func);
    State()->line = 0;
    GoptAvailable(func);
    State()->line = 0;
    GoptListInit();
    State()->cseOn = 1;
    State()->field_de5b = 1;
    State()->field_de5c = 1;
    State()->field_de5d = !GoptFuncIsHuge();
    State()->field_de60 = 0;
    if (func->symbol->info && func->symbol->type != 7)
        State()->field_de5e = 0;
    for (block = func->graph->first; block; block = next) {
        next = block->next;
        if (block->loop && block->loop->head == block)
            GoptUpdateDataFlow(block->loop, func);
        GoptOptimizeBlock(block, func);
        if (block->loop && block->loop->tail == block)
            GoptLimitCsesFromLoop(block->loop);
    }
    State()->cseOn = 0;
    if (State()->field_de5e)
        func->symbol->info->field_fc |= 0x80;
    if (State()->flowGraphChanged)
        GoptRebuildFlowGraph(func, 0);
    State()->line = 0;
    GoptListTerm();
    State()->line = 0;
    GdfRemoveArtificialAssigns(func);
    GdfRemoveAssertions(func);
    State()->line = 0;
    State()->field_de66 = 0;
    GoptRefreshFlow(func);
    if (State()->field_de65 || State()->field_de66) {
        State()->line = 0;
        GoptRefreshFlow(func);
    }
    State()->line = 0;

    if (State()->field_123f4 == 0 && !InDPStubProcessing() && State()->field_1073c != 1) {
        btopt switches(func);
    }
    State()->line = 0;
    GoptRebuildSdsu(func);
    State()->line = 0;
    GoptLocalCopyPropagation(func);
    State()->line = 0;
    GoptCleanUp(func);
    State()->line = 0;
    GoptTermFunc(func);
    State()->line = 0;
    GCPropogateGCRefs(func);
}
