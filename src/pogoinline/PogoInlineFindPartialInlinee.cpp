// PGO inlining analysis: find the partial inlinee of a function.
// build: /Oy
#include "fleet/pogoinline_s056.h"

// The thread's state.
struct ThreadState {
    char pad_0[0xdc50];
    int field_dc50;                                 // 0xdc50 of the thread's block
};
extern __declspec(thread) ThreadState tls_0;

struct tagGRAPH;
void __fastcall GrInitUnvisited(tagGRAPH *g);
void __fastcall GrInitUnvisited2(tagGRAPH *g);
tagBV *__fastcall FbvCreate(tagMEMPOOL pool, unsigned long bits);
// The real fifth parameter is an int (the header declares a short).
int __fastcall PogoInlineMarkPtInlBlocks(tagFLOWGRAPH *fg, tagBLOCK *b, __int64 a, int s, tagBV *bv, int *p);

// The fields of the call graph node this function reads, at their real offsets.
#pragma pack(push, 1)
struct PogoFuncNode {
    char pad0[0x58];
    PogoFuncNode *callee;                           // +0x58
    char pad5c[0x42];
    struct PogoFuncPgd *pgd;                        // +0x9e
    char pada2[0xc];
    unsigned flags;                                 // +0xae
    char padb2[0x21];
    int field_d3;                                   // +0xd3
};
struct PogoFuncPgd {
    char pad0[0x58];
    tagFLOWGRAPH *graph;                            // +0x58
};
#pragma pack(pop)

// @ 0x10210700 open 95% frame: /Oy and the 8-aligned count give the and esp, -8 frame, but 8 bytes bigger (0x24 vs 0x1c); the original passes a dead ecx as SplitDataSet's list (an ltcg-dropped argument) where this spills list, and the tls block load is ordered differently
int __fastcall PogoInlineFindPartialInlinee(tagFUNC *f, tagPOGODATASET *ds)
{
    PogoFuncNode *node = *(PogoFuncNode **)f;
    PogoFuncNode *callee = node->callee;
    tagFLOWGRAPH *fg = callee->pgd->graph;

    tagBV *bv = BvAllocPbv((tagMEMPOOL)0x14);
    *(unsigned char *)&bv->bits = 0x14;
    *(tagBV **)&ds->field_40 = bv;

    if ((node->flags & 0x60) == 0x20)
        return 0;
    if (*(__int64 *)&fg->first->weight_lo == 0)
        return 0;

    GrInitUnvisited((tagGRAPH *)fg);
    GrInitUnvisited2((tagGRAPH *)fg);

    __declspec(align(8)) int count = 0;              // 8-aligned: gives the original's and esp, -8 frame
    if (!PogoInlineMarkPtInlBlocks(fg, fg->first, 0, callee->field_d3, bv, &count))
        return 0;
    if (bv->words == 0 || count == 0)
        return 0;

    int n = fg->field_4->field_b8 + 1;
    tls_0.field_dc50 = n;
    tagBV *bv2 = FbvCreate((tagMEMPOOL)9, n);
    tagBLOCKLIST *list = PogoInlineFindRmdrEntries(fg, ds, bv, bv2);
    if (!list)
        return 0;
    list = PogoInlinePruneRmdr(fg, bv, bv2, list);
    if (!list)
        return 0;

    GrInitUnvisited((tagGRAPH *)f->field_8);
    tagBV *bv3 = FbvCreate((tagMEMPOOL)9, ((tagFLOWGRAPH *)f->field_8)->field_4->field_b8 + 1);
    if (PogoInlineThwartedPath(f, ((tagFLOWGRAPH *)f->field_8)->first, bv, bv3))
        return 0;

    PogoInlineSplitDataSet((tagCALLGRAPHNODE *)callee, ds, bv2, list);
    PogoInlineMarkDirectSubstParams(f, ds, bv3);
    tls_0.field_dc50 = fg->field_4->field_b8 + 1;
    BvFreePbv(bv3);
    return 1;
}
