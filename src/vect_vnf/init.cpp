// One-time initialisation of the vectoriser's per-thread state.
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0, MEMPOOL_9 = 9 };

struct tagBLOCK;
struct tagFLOWGRAPH { tagBLOCK *first; tagBLOCK *last; };
struct tagFUNC {
    char pad[8];
    tagFLOWGRAPH *graph;
    class Tuple *loops;
};

struct tagBV { char pad[4]; unsigned char pool; };

void __fastcall sub_100b7390(tagFUNC *);
void __fastcall FgFindForwardPostDominators(tagFUNC *);
void __fastcall LurClearVisited(tagFUNC *);
void __fastcall GdfInitFlowGraph(tagFUNC *, int);
tagBV *__fastcall GdfCalcUserNonEquivBaseSyms(tagMEMPOOL);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void __fastcall GdfLiveVariableAnalysis(tagBLOCK *, tagBLOCK *);
class Tuple;                                       // a counted loop is one
typedef Tuple *(__fastcall *LoopCallback)(tagFUNC *, Tuple *);
void __fastcall sub_10087460(tagFUNC *, Tuple *, LoopCallback);     // calls it for every loop
Tuple *__fastcall sub_10087490(tagFUNC *, Tuple *);
void __fastcall VNF_ConstructDoLoopGraph(tagFUNC *, unsigned char);
void __fastcall VNF_InitStmtForm(tagFUNC *);

struct VectModes { unsigned char mode[4]; };        // four one-byte switches, always set together

extern __declspec(thread) tagBV *tls_dd74;
extern __declspec(thread) tagBV *tls_de14;
extern __declspec(thread) tagBV *tls_de1c;
extern __declspec(thread) tagBV *tls_de20;
extern __declspec(thread) tagBV *tls_de30;
extern __declspec(thread) VectModes tls_f5ac;
extern __declspec(thread) unsigned tls_f5bc;

static __forceinline tagBV *NewBv(tagMEMPOOL pool)
{
    tagBV *bv = BvAllocPbv(pool);
    bv->pool = pool;
    return bv;
}

static __forceinline void SetModes(unsigned char v)
{
    tls_f5ac.mode[0] = tls_f5ac.mode[1] = tls_f5ac.mode[2] = tls_f5ac.mode[3] = v;
}

// @ 0x10164c60 forced frame align pad; conv ?GdfCalcUserNonEquivBaseSyms@@YIPAUtagBV@@W4tagMEMPOOL@@@Z dead=0; order 0 7 < 8
void __fastcall VNF_Init(tagFUNC *func)
{
    SetModes(1);
    tls_f5bc = 0;
    sub_100b7390(func);
    FgFindForwardPostDominators(func);
    LurClearVisited(func);
    GdfInitFlowGraph(func, 1);
    tls_dd74 = GdfCalcUserNonEquivBaseSyms(MEMPOOL_DEFAULT);
    tls_de20 = NewBv(MEMPOOL_9);
    tls_de1c = NewBv(MEMPOOL_9);
    tls_de14 = NewBv(MEMPOOL_9);
    tls_de30 = NewBv(MEMPOOL_9);
    GdfLiveVariableAnalysis(func->graph->first, func->graph->last);
    sub_10087460(func, func->loops, sub_10087490);
    sub_100b7390(func);
    VNF_ConstructDoLoopGraph(func, 1);
    SetModes(0);
    VNF_InitStmtForm(func);
}
