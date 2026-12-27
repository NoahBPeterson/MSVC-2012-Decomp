// One-time initialisation of the vectoriser's per-thread state.
#include "context.h"
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0, MEMPOOL_9 = 9 };

struct tagBLOCK;
struct tagFLOWGRAPH { tagBLOCK *first; tagBLOCK *last; };
struct tagLOOP;
struct tagFUNC {
    char pad[8];
    tagFLOWGRAPH *graph;
    tagLOOP *loops;                     // 0x0c
};

struct tagBV { char pad[4]; unsigned char pool; };

void __fastcall sub_100b7390(tagFUNC *);
void __fastcall FgFindForwardPostDominators(tagFUNC *);
void __fastcall LurClearVisited(tagFUNC *);
void __fastcall GdfInitFlowGraph(tagFUNC *, int);
tagBV *__fastcall GdfCalcUserNonEquivBaseSyms(tagMEMPOOL);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void __fastcall GdfLiveVariableAnalysis(tagBLOCK *, tagBLOCK *);
tagLOOP *sub_10087490(tagFUNC *, tagLOOP *);
void sub_10087460(tagFUNC *, tagLOOP *, tagLOOP *(*callback)(tagFUNC *, tagLOOP *));
void __fastcall VNF_ConstructDoLoopGraph(tagFUNC *, unsigned char);
void __fastcall VNF_InitStmtForm(tagFUNC *);

struct VectModes { unsigned char mode[4]; };        // four one-byte switches, always set together

static __forceinline tagBV *NewBv(tagMEMPOOL pool)
{
    tagBV *bv = BvAllocPbv(pool);
    bv->pool = pool;
    return bv;
}

static __forceinline void SetModes(unsigned char v)
{
    ((VectModes &)tlsContext.tls_f5ac).mode[0] = ((VectModes &)tlsContext.tls_f5ac).mode[1] = ((VectModes &)tlsContext.tls_f5ac).mode[2] = ((VectModes &)tlsContext.tls_f5ac).mode[3] = v;
}

// @ 0x10164c60 forced frame align pad; conv ?GdfCalcUserNonEquivBaseSyms@@YIPAUtagBV@@W4tagMEMPOOL@@@Z dead=0; order 0 7 < 8
void __fastcall VNF_Init(tagFUNC *func)
{
    SetModes(1);
    tlsContext.doLoopNumber = 0;
    sub_100b7390(func);
    FgFindForwardPostDominators(func);
    LurClearVisited(func);
    GdfInitFlowGraph(func, 1);
    tlsContext.tls_dd74 = GdfCalcUserNonEquivBaseSyms(MEMPOOL_DEFAULT);
    tlsContext.liveOut = NewBv(MEMPOOL_9);
    tlsContext.tls_de1c = NewBv(MEMPOOL_9);
    tlsContext.tls_de14 = NewBv(MEMPOOL_9);
    tlsContext.tls_de30 = NewBv(MEMPOOL_9);
    GdfLiveVariableAnalysis(func->graph->first, func->graph->last);
    sub_10087460(func, func->loops, sub_10087490);
    sub_100b7390(func);
    VNF_ConstructDoLoopGraph(func, 1);
    SetModes(0);
    VNF_InitStmtForm(func);
}
