// Global data-flow: mark the constants that are live across a function's loops.
#include "context.h"
struct tagLOOP { tagLOOP *next; };
struct tagGRAPH;
struct tagFUNC {
    char pad_0[8];
    void *graph;                                // 0x8
    tagLOOP *loops;                             // 0xc
};
struct tagBV { char pad_0[4]; unsigned char field_4; };

enum tagMEMPOOL { MEMPOOL_8 = 8 };

tagBV *__fastcall GdfCalcUserSyms(tagMEMPOOL pool);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall GrInitUnvisited(tagGRAPH *graph);
void __fastcall GdfMarkRegionConstantsLoop(tagLOOP *loop);
void __fastcall SbvFreeList(tagBV *bv);
void __fastcall freemem(tagMEMPOOL pool);

#define DD70 (tlsContext.tls_dd70)
#define DD78 (tlsContext.altered)
#define DD7C (tlsContext.alteredPas)

// @ 0x100861a0 forced frame align pad
void __fastcall GdfMarkRegionConstants(tagFUNC *func)
{
    if (func->loops) {
        DD70 = GdfCalcUserSyms((tagMEMPOOL)(unsigned long)func);
        tagBV *v1 = BvAllocPbv(MEMPOOL_8);
        v1->field_4 = 8;
        DD78 = v1;
        tagBV *v2 = BvAllocPbv(MEMPOOL_8);
        v2->field_4 = 8;
        DD7C = v2;
        GrInitUnvisited((tagGRAPH *)func->graph);
        for (tagLOOP *l = func->loops; l; l = l->next) {
            GdfMarkRegionConstantsLoop(l);
            SbvFreeList(DD78);
            SbvFreeList(DD7C);
        }
        freemem(MEMPOOL_8);
    }
}
