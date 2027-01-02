#pragma once
#include "fesymbol.h"
#include "func.h"
#include "tuple.h"
struct CatchEntry {
    CatchEntry *next;
    char field_4[0xc];
    tagSYMBOL *symbol;
};
struct TryInfo {
    char field_0[0x10];
    int firstState, field_14, lastState, field_1c;
    CatchEntry *catches;
};
struct RegionInfo {
    char field_0[8];
    int state, field_c;
    TryInfo *tryInfo;
};
struct tagREGION {
    int id, kind;
    Tuple *start;
    int field_c;
    tagREGION *parent;
    char field_14[0x10];
    union { int tryKind, catchIndex; };
    int count;
    tagREGION **catches;
    char field_30[8];
    int firstState, field_3c, lastState;
    unsigned flags;
};
static __forceinline RegionInfo *infoOf(Tuple *t)
{
    return (RegionInfo *)t->field_3c;
}
