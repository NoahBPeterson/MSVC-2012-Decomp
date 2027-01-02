#pragma once
#include "fesymbol.h"
#include "func.h"
#include "block.h"
#include "tuple.h"

struct tagFUNC;
struct tagFUNCLOC;
struct RegionList {
    tagREGION *region;
    RegionList *next;
};
struct StateEntry {
    int state;
    tagREGION *region;
};
struct tagSTATETABLE {
    int count;
    StateEntry *entries;
};
struct tagREGION {
    int field_0, kind, field_8;
    RegionList *children;
    tagREGION *parent;
    char field_14[0x10];
    int handlerKind;
    union {
        tagSTATETABLE states;
        struct { int field_28; tagFUNCLOC *location; };
    };
    tagSYMBOL *funcInfo, *helper;
    char field_38[0x10];
    tagFUNC *funclet;
    tagSTATETABLE funcletStates;
    int field_54;
    unsigned flags;
    Tuple *start;
};
struct Boundary {
    tagFUNCLOC *first, *last;
    tagREGION *region;
    Boundary *next;
};
enum tagMEMPOOL { functionPool = 0, namePool = 4 };
typedef void (*RegionCallback)(Tuple *, tagREGION *);
void RgnWalkRegionBoundaries(tagFUNC *, RegionCallback, RegionCallback, int, int, int);
Tuple *RgnMdInsertNopAfter(Tuple *, int, tagREGION *);
