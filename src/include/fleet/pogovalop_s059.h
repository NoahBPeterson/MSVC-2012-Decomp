// src/include/pogovalop.h as fleet session s059 wrote it; its files build with this one
// Pogo value-profile optimisation (pogovalop.obj).
#pragma once
#include "fleet/tuple_s059.h"
#include "context.h"

struct tagPOGOVALUEPROBE;
struct tagPROBEINFO;

struct ValueRange {
    int low;
    int high;
};

struct tagPROBEINFO {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    unsigned *count;                                // 0x10
    ValueRange **ranges1;                           // 0x14
    ValueRange **ranges2;                           // 0x18
};

// A case in a switch, as a node of a doubly linked list.
union tagDelta {
    __int64 value;
    struct { int low; int high; } parts;
};

struct casenode_st {
    casenode_st *prev;
    casenode_st *next;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    __int64 field_20;                               // 0x20
    tagDelta delta;                                 // 0x28
    __int64 field_30;                               // 0x30
    __int64 field_38;                               // 0x38
};

struct tagPOGOVALUEPROBE {
    tagPOGOVALUEPROBE *next;                        // 0x0
    Tuple *tuple;                                   // 0x4
    int field_8;
    unsigned value;                                 // 0xc
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
};

