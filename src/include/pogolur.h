// Profile-guided optimization of loops.
#include "context.h"
#pragma once

struct PogoBranchProb {
    char pad_0[0x20];
    __int64 prob;                               // +0x20
    __int64 count;                              // +0x28
};

struct PogoLoopInner {
    char pad_0[0x28];
    PogoBranchProb *branch;                     // +0x28
};

struct PogoLoopOuter {
    char pad_0[0x10];
    PogoLoopInner *inner;                       // +0x10
};

class Tuple {
public:
    char pad_0[0x30];
    PogoLoopOuter *outer;                       // +0x30
    char pad_34[4];
    __int64 *value;                             // +0x38
};

struct PogoInner1c {
    char pad_0[4];
    Tuple *tuple;                               // +4
};

struct PogoInner14 {
    char pad_0[0x1c];
    PogoInner1c *inner1c;                       // +0x1c
};

struct tagLOOP {
    char pad_0[0x14];
    PogoInner14 *inner14;                       // +0x14
};

struct tagPROBELABELINFO {
    __int64 value;                              // +0
};
struct tagPROBEINFO {
    char pad_0[0x10];
    int field_10;                               // +0x10
    char pad_14[0x14];
    unsigned short probFlag;                    // +0x28
};
enum POGOBRANCHTYPE { PBT_3 = 3 };

void __fastcall PogoSetBranchProb(Tuple *tuple);
void __fastcall PogoLurUpdateLoopBranch(Tuple *tuple);
void __fastcall PogoPlaceLoopScaleProbes(tagLOOP *loop);
tagPROBELABELINFO *__fastcall PogoSetLabelInfo(Tuple *t, __int64 value);
tagPROBEINFO *__fastcall PogoSetBranchInfo(Tuple *t, POGOBRANCHTYPE type, unsigned int extra);
void __fastcall PogoLurUnrollFixed(tagLOOP *loop, int count, Tuple *unused);
void __fastcall PogoLurGuardAndPeel(tagLOOP *loop, int count, Tuple *tuple);
