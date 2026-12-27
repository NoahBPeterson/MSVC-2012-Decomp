// Structures shared by the global data-flow functions in globdf.obj.
#pragma once
#include "globopt.h"
#include "context.h"

struct tagBV {
    unsigned *bits;
    unsigned cBit;
};

enum tagMEMPOOL {
    MEMPOOL_GLOBAL = 9,
};

void __fastcall freemem(tagMEMPOOL pool);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvOr(tagBV *a, tagBV *b);
void __fastcall SbvAnd(tagBV *a, tagBV *b);
void __fastcall SbvMinus(tagBV *a, tagBV *b);
void __fastcall SbvFreeList(tagBV *bv);
void __fastcall SbvCalcDataFlow(tagBV *a, tagBV *b, tagBV *c, tagBV *d,
                                unsigned char *changed);

struct tagFUNC {
    char field_0[8];
    void *field_8;
};

struct tagLOOP {
    void *field_0;
    void *field_4;
    char pad_8[8];
    void *field_10;
    char pad_14[8];
    void *field_1c;
};

struct GdfFlowNode {
    GdfFlowNode *next;
};
