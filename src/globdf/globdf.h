// Structures shared by the global data-flow functions in globdf.obj.
#pragma once
#include "func.h"
#include "loop.h"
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



struct GdfFlowNode {
    GdfFlowNode *next;
};
