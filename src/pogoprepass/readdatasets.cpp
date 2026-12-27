// Read all profile data sets of a function: its flow graph, its probes and the counts of every path to it.
// build: ltcg /Ob1
#include "accessors.h"

struct tagFUNC;
struct tagSYM;
struct tagSYMBOL;
struct tagCALLGRAPHNODE;
struct tagFLOWGRAPH;
struct tagBLOCK;
struct tagPOGODATASET;
struct tagPGDFUNCRECORD;
struct tagPGDFLOWGRAPHINFO { int field_0; int field_4; };
struct tagPGDSIMPLECOUNTRECORD;
enum tagMEMPOOL { MP_FUNCTION = 8, MP_POGO = 0x14 };

struct tagBV {
    int field_0;
    unsigned char pool;                 // +0x04
};

class Tuple {
public:
    char field_0[0x1c];
    static Tuple *FindNext(Tuple *t, unsigned char kind);
};

// What is known of a function from its callees. The values can be read and written only at certain times.
class BottomUpInformation {
    char field_0[0x1c];
    tagBV *ipKillDerefParamsBv;         // +0x1c
    tagBV *ipRefDerefParamsBv;          // +0x20
    char field_24[0x2c - 0x24];

    bool CanWriteRealValue();
public:
    void set_ipKillDerefParamsBv(tagBV *params)
    {
        if (CanWriteRealValue())
            ipKillDerefParamsBv = params;
    }
    void set_ipRefDerefParamsBv(tagBV *params)
    {
        __assume(params != 0);
        if (CanWriteRealValue())
            ipRefDerefParamsBv = params;
    }
    bool get_ipNoGlobalStateMods();
    bool get_ipNoGlobalStateRefs();
    void set_ipNoGlobalStateMods(bool value);
    void set_ipNoGlobalStateRefs(bool value);
};

#pragma pack(push, 1)
struct tagPOGOFUNCDATA {
    char field_0[0x10];
    tagPOGODATASET *data;               // +0x10, the counts of the whole function
    tagPGDSIMPLECOUNTRECORD *counts;    // +0x14
    int blockCount;                     // +0x18
    char field_1c[0x34 - 0x1c];
    unsigned short simpleProbes;        // +0x34
    unsigned short valueProbes;         // +0x36
    char field_38[8];
    int field_40;                       // +0x40
    int field_44;                       // +0x44
    char field_48[8];
    tagPGDFUNCRECORD *record;           // +0x50
    void *lastGraph;                    // +0x54
    tagFLOWGRAPH *graph;                // +0x58
    char field_5c[0xc];
    int index;                          // +0x68
    unsigned short option1 : 1;         // +0x6c
    unsigned short option2 : 1;
    unsigned short optionA : 1;
    unsigned short returnsUDT : 1;
};
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;             // +0x00
    tagSYMBOL *symbol;                  // +0x04
    char field_8[0x50 - 8];
    BottomUpInformation bottomUp;       // +0x50
    char field_7c[0x9e - 0x7c];
    tagPOGOFUNCDATA *pogo;              // +0x9e
    char field_a2[0xfc - 0xa2];
    unsigned : 4;                       // +0xfc
    unsigned bit4 : 1;
    unsigned bit5 : 1;
    unsigned : 7;
    unsigned hasProfile : 1;            // 0x2000
    unsigned : 2;
    unsigned deleted : 1;               // 0x10000
};
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned : 15;                      // +0x3b
    unsigned isFunction : 1;
    unsigned : 16;
    char field_3f[0x58 - 0x3f];
    tagCALLGRAPHNODE *node;             // +0x58
    char field_5c[0xae - 0x5c];
    unsigned flags;                     // +0xae
};
#pragma pack(pop)

struct tagPGDFUNCRECORD {
    char field_0[8];
    unsigned short simpleProbes;        // +0x08
    unsigned short simpleCount;         // +0x0a
    unsigned short valueProbes;         // +0x0c
    unsigned short valueCount;          // +0x0e
    char field_10[4];
    unsigned short perPath : 1;         // +0x14
    unsigned short bit1 : 1;
    unsigned short bit2 : 1;
    unsigned short noGlobalStateMods : 1;
    unsigned short noGlobalStateRefs : 1;
    char field_16[0x28 - 0x16];
    int countOffset;                    // +0x28
    char field_2c[0x34 - 0x2c];
    unsigned long symbol;               // +0x34
    char field_38[4];
    unsigned short newSimpleProbes;     // +0x3c
};

// One data set as the database keeps it.
struct PgdDataSet {
    unsigned path;                      // +0x00, 0x80000000: not in use
    int countOffset;                    // +0x04
};
struct tagPOGODATASET {
    char field_0[0x38];
    char *counts;                       // +0x38
    int field_3c;
    tagBV *callers;                     // +0x40
};

struct tagARC {
    tagARC *next;
    char field_4[0x1c];
    unsigned char visited;              // +0x20
};
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[8];
    tagARC *arcs;                       // +0x0c
    char field_10[0xac];
    unsigned char visited;              // +0xbc
    char field_bd[0x13];
    __int64 count;                      // +0xd0
};
struct tagFLOWGRAPH { tagBLOCK *blocks; };
struct FuncEntry {
    int field_0[7];
    Tuple *entry;                       // +0x1c
};
struct FuncGraph { FuncEntry *first; };
struct tagFUNC {
    tagSYMBOL *symbol;                  // +0x00
    int field_4;
    FuncGraph *graph;                   // +0x08
    char field_c[0xe4 - 0xc];
    unsigned flags;                     // +0xe4
};

struct tagPogoInfo {
    char field_0[0x24];
    int simpleCount;                    // +0x24
    int valueCount;                     // +0x28
};
struct PogoPrepTlsState {
    char field_2a0[0x107c0 - 0x2a0];
    tagPogoInfo *info;                  // +0x107c0
    char field_107c4[0x1081c - 0x107c4];
    PgdDataSet *dataSet;                // +0x1081c
};
extern __declspec(thread) PogoPrepTlsState tls_2a0;

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
    T operator++(int)
    {
        return value++;
    }
};
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> PogoPrepNodeCount;
extern AccessControlled<tagCALLGRAPHNODE **, ValidateNoWorkerWrite> g_103fa260;   // the nodes, PogoPrepNodeCount of them
extern char *g_103fa258;                // the counts of the database
extern tagPGDFUNCRECORD *g_10304058;    // the function record read last: a local static of this function
extern int g_103fba30;                  // whether it has been initialised, in bit 0

extern "C" {
void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
__declspec(dllimport) void *__stdcall PogoDbGetLastFG();
__declspec(dllimport) void __stdcall PogoDbSetLastFG(void *);
__declspec(dllimport) tagPGDFUNCRECORD *__stdcall PogoDbReadFunction(tagPGDFUNCRECORD *);
__declspec(dllimport) tagPGDFLOWGRAPHINFO *__stdcall PogoDbReadFlowGraphInfo();
__declspec(dllimport) PgdDataSet *__stdcall PogoDbReadDataSet(PgdDataSet *);
}
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvFreeList(tagBV *);
void freemem(tagMEMPOOL);
tagSYM *EntryHasReturnUDT(Tuple *);
void FgBuildFlowGraphMinimal(tagFUNC *, bool);
int FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
void FgFindDominatorsGraph(tagFLOWGRAPH *);
void FgFindDominatedGraph(tagFLOWGRAPH *);
void FgFreeDomInfoGraph(tagFLOWGRAPH *);
void LgFindReachableGraph(tagFLOWGRAPH *);
void LgFreeReachInfoGraph(tagFLOWGRAPH *);
bool SSGetEEAlwaysPartialInline(tagSYMBOL *);
bool SSSetEEAlwaysPartialInline(tagSYMBOL *, bool);
void PogoAnnotateTuples(tagFUNC *);
tagSYMBOL *PogoCgMapPogoSymIdToSsr(unsigned long);
void PogoFgPrepForAnnotation(tagFUNC *, int);
int PogoGetProfileCount(unsigned, __int64 *);
int PogoInlineFindPartialInlinee(tagFUNC *, tagPOGODATASET *);
void PogoInlineTryDirectSubstParams(tagFUNC *);
void PogoPrepAbort(tagFUNC *);
void PogoPrepAdvanceFG();
tagPOGODATASET *PogoPrepAllocateDataSet(tagCALLGRAPHNODE *, unsigned long);
void PogoPrepAnalyzeCallSites(tagFUNC *);
void PogoPrepAnnotateDataSet(tagSYMBOL *, tagPOGODATASET *, tagFLOWGRAPH *);
void PogoPrepAnnotateFlowGraph(tagFLOWGRAPH *);
void PogoPrepCacheFG(tagSYMBOL *, tagPGDFUNCRECORD *);
void PogoPrepClearPGDDataSet(tagCALLGRAPHNODE *, tagPOGODATASET *);
int PogoPrepPostRead(tagFLOWGRAPH *);
int PogoPrepReadCounts(tagCALLGRAPHNODE *, tagFLOWGRAPH *);
tagFLOWGRAPH *PogoPrepReadFG();
void PogoPrepStaticInfo(tagCALLGRAPHNODE *, tagFLOWGRAPH *);

// c2's own is in lookupfg.cpp. The link sees that it doesn't keep the addresses it is given.
__declspec(noinline) int PogoPrepLookupFG(tagSYMBOL *symbol, tagFLOWGRAPH **graph, tagPGDFUNCRECORD **record,
                                          tagPGDFLOWGRAPHINFO **info)
{
    tagCALLGRAPHNODE *node = symbol->node;
    if (!node->pogo->record)
        return 0;
    void *last = PogoDbGetLastFG();
    PogoDbSetLastFG(node->pogo->lastGraph);
    *record = node->pogo->record;
    *graph = PogoPrepReadFG();
    *info = PogoDbReadFlowGraphInfo();
    PogoDbSetLastFG(last);
    return 1;
}

CHECKED_READ(node)

// The function's profile can't be used.
static __forceinline void DropProfile(tagFUNC *func)
{
    tagCALLGRAPHNODE *node = func->symbol->node;
    PogoPrepAbort(func);
    node->hasProfile = 0;
}

static __forceinline int IsFunction(tagSYMBOL *symbol)
{
    unsigned value = symbol->isFunction;
    __assume(symbol != 0);
    return value;
}

static __forceinline int ReturnsUDT(tagFUNC *func)
{
    if (EntryHasReturnUDT(Tuple::FindNext(func->graph->first->entry, 0x17)))
        return 1;
    return 0;
}

// @ 0x10219670 forced conv ?PogoFgPrepForAnnotation@@YIXPAUtagFUNC@@H@Z dead=0,1; conv ?PogoPrepReadCounts@@YIHPAUtagCALLGRAPHNODE@@PAUtagFLOWGRAPH@@@Z dead=0; conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1; conv ?CanWriteRealValue@BottomUpInformation@@AAE_NXZ dead=0; frame align pad; slot _cachedGraph$2938 -24; slot _cachedRecord$2939 -8
void PogoPrepReadDataSets(tagFUNC *func)
{
    // static tagPGDFUNCRECORD *record, initialised at the first call
    if (!(g_103fba30 & 1)) {
        g_103fba30 |= 1;
        g_10304058 = 0;
    }
    tagSYMBOL *symbol = func->symbol;
    tagCALLGRAPHNODE *node = symbol->node;
    if (node->deleted) {
        PogoPrepAbort(func);
        return;
    }
    if (!node->hasProfile) {
        DropProfile(func);
        return;
    }

    tagFLOWGRAPH *graph;
    tagPGDFUNCRECORD *record;
    tagPGDFLOWGRAPHINFO *info;
    tagFLOWGRAPH *cachedGraph;
    tagPGDFUNCRECORD *cachedRecord;
    tagPGDFLOWGRAPHINFO *cachedInfo;
    if (!PogoPrepLookupFG(symbol, &cachedGraph, &cachedRecord, &cachedInfo)) {
        for (;;) {
            g_10304058 = PogoDbReadFunction(g_10304058);
            if (g_10304058) {
                tagSYMBOL *found = PogoCgMapPogoSymIdToSsr(g_10304058->symbol);
                if (found && IsFunction(found) && found->node && !(((unsigned char *)found->node)[0xfe] & 1)) {
                    PogoPrepCacheFG(found, g_10304058);
                    if (found == symbol)
                        break;
                }
            }
            PogoPrepAdvanceFG();
        }
        graph = PogoPrepReadFG();
        info = PogoDbReadFlowGraphInfo();
        record = g_10304058;
    } else {
        info = cachedInfo;
        graph = cachedGraph;
        record = cachedRecord;
    }

    node->pogo->graph = graph;
    node->pogo->counts = (tagPGDSIMPLECOUNTRECORD *)(g_103fa258 + record->countOffset);
    if (record->perPath)
        node->pogo->simpleProbes = record->newSimpleProbes;
    else
        node->pogo->simpleProbes = record->simpleProbes;
    node->pogo->valueProbes = record->valueProbes;
    node->bit4 = record->bit1;
    node->bit5 = record->bit2;
    Read_node(symbol)->bottomUp.set_ipNoGlobalStateMods(record->noGlobalStateMods);
    if (Read_node(symbol)->bottomUp.get_ipNoGlobalStateMods()) {
        tagBV *params = BvAllocPbv(MP_POGO);
        params->pool = MP_POGO;
        Read_node(symbol)->bottomUp.set_ipKillDerefParamsBv(params);
    }
    Read_node(symbol)->bottomUp.set_ipNoGlobalStateRefs(record->noGlobalStateRefs);
    if (Read_node(symbol)->bottomUp.get_ipNoGlobalStateRefs()) {
        tagBV *params = BvAllocPbv(MP_POGO);
        params->pool = MP_POGO;
        Read_node(symbol)->bottomUp.set_ipRefDerefParamsBv(params);
    }
    node->pogo->field_40 = info->field_0;
    node->pogo->field_44 = info->field_4;
    node->pogo->index = PogoPrepNodeCount.value;
    g_103fa260.value[PogoPrepNodeCount++] = node;
    PogoPrepStaticInfo(node, graph);
    node->pogo->optionA = func->flags & 0x200000 || func->flags & 0x800000;
    node->pogo->returnsUDT = ReturnsUDT(func);
    node->pogo->option1 = func->flags >> 1;
    node->pogo->option2 = func->flags >> 2;

    if (!(symbol->flags & 0x800)) {
        PogoAnnotateTuples(func);
        FgBuildFlowGraphMinimal(func, false);   // the second argument is never read
        FgNumberBlocksHelper((tagFLOWGRAPH *)func->graph, func->symbol, 1);
        if (node->pogo->blockCount)
            PogoPrepAnalyzeCallSites(func);
        FgNumberBlocksHelper(graph, symbol, 1);
        FgFindDominatorsGraph(graph);
        FgFindDominatedGraph(graph);
        LgFindReachableGraph(graph);
        tls_2a0.info->simpleCount = record->simpleCount;
        _ReadWriteBarrier();
        tls_2a0.info->valueCount = record->valueCount;
        PogoFgPrepForAnnotation(0, 0);          // neither argument is ever read
        if (record->perPath) {
            node->pogo->data = PogoPrepAllocateDataSet(node, -1);
            PogoPrepClearPGDDataSet(node, node->pogo->data);
            for (PgdDataSet *set = PogoDbReadDataSet(0); set; set = PogoDbReadDataSet(set)) {
                if (!(set->path & 0x3fffffff) || set->path & 0x80000000)
                    continue;
                tls_2a0.dataSet = set;
                if (!PogoPrepReadCounts(node, graph)) {
                    DropProfile(func);
                    return;
                }
                for (tagBLOCK *block = graph->blocks; block; block = block->next) {
                    block->visited = 0;
                    for (tagARC *arc = block->arcs; arc; arc = arc->next)
                        arc->visited = 0;
                }
                if (!PogoGetProfileCount(0, &graph->blocks->count))
                    continue;
                graph->blocks->visited = 1;
                if (!PogoPrepPostRead(graph)) {
                    DropProfile(func);
                    return;
                }
                PogoPrepAnnotateFlowGraph(graph);
                tagPOGODATASET *data = PogoPrepAllocateDataSet(node, set->path & 0x3fffffff);
                PogoPrepAnnotateDataSet(node->symbol, data, graph);
                data->counts = g_103fa258 + set->countOffset;
                if (SSGetEEAlwaysPartialInline(node->symbol) && !PogoInlineFindPartialInlinee(func, data))
                    SbvFreeList(data->callers);
            }
            FgFreeDomInfoGraph(graph);
            LgFreeReachInfoGraph(graph);
            tls_2a0.dataSet = 0;
        } else {
            SSSetEEAlwaysPartialInline(node->symbol, false);
            if (!PogoPrepReadCounts(node, graph)) {
                DropProfile(func);
                return;
            }
            if (PogoGetProfileCount(0, &graph->blocks->count)) {
                graph->blocks->visited = 1;
                if (!PogoPrepPostRead(graph)) {
                    DropProfile(func);
                    return;
                }
                PogoPrepAnnotateFlowGraph(graph);
                tagPOGODATASET *data = PogoPrepAllocateDataSet(node, -1);
                PogoPrepAnnotateDataSet(node->symbol, data, graph);
                node->pogo->data = data;
            }
        }
        PogoInlineTryDirectSubstParams(func);
    } else {
        SSSetEEAlwaysPartialInline(node->symbol, false);
    }
    freemem(MP_FUNCTION);
}
