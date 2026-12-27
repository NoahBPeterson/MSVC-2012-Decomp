// Static live-instruction counting of one data set: reads the function's flow graph and counts, then sums the
// instruction counts of the blocks that ran.
#include "context.h"
#include "access.h"
#include "pgdstreams.h"
struct tagFUNC;
struct tagSYMBOL;
struct tagFLOWGRAPH;

#pragma pack(push, 1)
struct tagPGDFUNCRECORD {
    char field_0[0xa];
    unsigned short field_a;
    char field_c[2];
    unsigned short field_e;
};

struct tagARC {
    tagARC *next;
    char field_4[0x1c];
    unsigned char visited;
};

struct tagBLOCK {
    tagBLOCK *next;
    char field_4[8];
    tagARC *arcs;
    char field_10[0x14];
    unsigned short *instrCount;
    char field_28[0x94];
    unsigned char visited;
    char field_bd[0x13];
    __int64 count;
};

struct tagFLOWGRAPH {
    tagBLOCK *blocks;
};

struct tagCgPgoInfo {
    char field_0[0x50];
    tagPGDFUNCRECORD *handle;
    char field_54[4];
    tagFLOWGRAPH *fg;
    int liveInstrs;
};

struct tagSYMBOL {
    char field_0[0xae];
    unsigned flags;
};

struct tagCALLGRAPHNODE {
    char field_0[4];
    tagSYMBOL *sym;
    char field_8[0x96];
    tagCgPgoInfo *pgo;
};

struct tagPOGODATASET {
    char field_0[0x10];
    __int64 count;
    char field_18[0x18];
    int liveInstrs;
    int field_34;
    int field_38;
};
#pragma pack(pop)

struct tagPogoInfo {
    char field_0[0x18];
    int *counts;
    char field_1c[8];
    int field_24;
    int field_28;
    char field_2c[8];
    unsigned short numCounts;
};

extern AccessControlled<int *, ValidateNoWorkerWrite> g_103fa254;

extern "C" {
__declspec(dllimport) void __stdcall PogoDbOpenFunction(tagPGDFUNCRECORD *);
__declspec(dllimport) void __stdcall PogoDbCloseFunction(void);
void *__cdecl memset(void *, int, unsigned int);
void _ReadWriteBarrier();
}
#pragma intrinsic(_ReadWriteBarrier)
int FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
void PogoFgPrepForAnnotation(tagFUNC *, int);
int PogoPrepReadCounts(tagCALLGRAPHNODE *, tagFLOWGRAPH *);
int PogoGetProfileCount(unsigned, __int64 *);
int PogoPrepPostRead(tagFLOWGRAPH *);
void PogoPrepAnnotateFlowGraph(tagFLOWGRAPH *);

// @ 0x10218630 forced frame align pad; conv ?PogoFgPrepForAnnotation@@YIXPAUtagFUNC@@H@Z dead=0,1; conv ?PogoPrepReadCounts@@YIHPAUtagCALLGRAPHNODE@@PAUtagFLOWGRAPH@@@Z dead=0
void PogoPrepComputeStaticLiveInstDS(tagCALLGRAPHNODE *cg, tagPOGODATASET *ds)
{
    if (ds->liveInstrs != -1)
        return;
    if (ds->count == 0) {
        ds->liveInstrs = 0;
        return;
    }
    if ((cg->sym->flags & 0x60) == 0x20) {
        ds->liveInstrs = cg->pgo->liveInstrs;
        return;
    }
    int saved = tlsContext.hasSwitches;
    tlsContext.hasSwitches = 0;
    tagPGDFUNCRECORD *handle = cg->pgo->handle;
    PogoDbOpenFunction(handle);
    tagFLOWGRAPH *fg = cg->pgo->fg;
    tlsContext.funcSymbol = cg->sym;
    FgNumberBlocksHelper(fg, cg->sym, 1);
    PogoFgPrepForAnnotation(0, 0);              // its arguments are never read; what the author passed is unknown
    ((tagPogoInfo * volatile&)tlsContext.callsite)->field_24 = handle->field_a;
    int second = handle->field_e;
    _ReadWriteBarrier();                        // keeps this read before the one of the info pointer
    ((tagPogoInfo * volatile&)tlsContext.callsite)->field_28 = second;
    tlsContext.tls_10814 = handle;
    memset(((tagPogoInfo * volatile&)tlsContext.callsite)->counts, 0, ((tagPogoInfo * volatile&)tlsContext.callsite)->numCounts * 4);
    int base = ds->field_38 ? ds->field_38 - (int)g_103fa258.counts : 0;
    g_103fa254.value = (int *)base;
    PogoPrepReadCounts(cg, fg);
    g_103fa254.value = 0;
    tagBLOCK *b = fg->blocks;
    while (b) {
        b->visited = 0;
        tagARC *a = b->arcs;
        while (a) {
            a->visited = 0;
            a = a->next;
        }
        b = b->next;
    }
    PogoGetProfileCount(0, &fg->blocks->count);
    fg->blocks->visited = 1;
    PogoPrepPostRead(fg);
    PogoPrepAnnotateFlowGraph(fg);
    PogoDbCloseFunction();
    ds->liveInstrs = 0;
    b = fg->blocks;
    while (b) {
        if (b->count)
            ds->liveInstrs += *b->instrCount;
        b = b->next;
    }
    tlsContext.hasSwitches = saved;
    tlsContext.funcSymbol = 0;
}
