// Rebuild the static/dynamic summary used by the global optimiser after restoring WVM state.
#include "context.h"
struct tagFUNC;
struct tagBLOCK;
struct tagBV;

struct tagFLOWGRAPH {
    tagBLOCK *first;                        // 0
    tagBLOCK *last;                         // 4
};
struct tagFUNC {
    char pad_0[8];
    tagFLOWGRAPH *graph;                    // 8
};

enum tagMEMPOOL { POOL_G = 0 };
tagBV *__fastcall GdfCalcUserNonEquivBaseSyms(tagMEMPOOL pool);
void __fastcall GdfWvmRestoreSdsu(tagFUNC *fn);
void __fastcall GdfLiveVariableAnalysis(tagBLOCK *first, tagBLOCK *last);
void __fastcall GdfBuildSdsu(tagFUNC *fn, tagBLOCK *first, tagBLOCK *last);
void __fastcall SbvFree(tagBV *bv);

// @ 0x1009b970 exact
void __fastcall GoptRebuildSdsu(tagFUNC *fn)
{
    tagFLOWGRAPH *g = fn->graph;
    tlsContext.skipFour = 0;
    // The original build dropped this callee's dead pool argument, leaving fn in ecx; passing the live
    // value here reproduces that register state without an extra instruction.
    tlsContext.tls_dd74 = GdfCalcUserNonEquivBaseSyms((tagMEMPOOL)(unsigned)fn);
    GdfWvmRestoreSdsu(fn);
    GdfLiveVariableAnalysis(g->first, g->last);
    GdfBuildSdsu(fn, g->first, g->last);
    SbvFree(tlsContext.tls_dd74);
    tlsContext.tls_de61 = 1;
}
