// Data structures used by the profile-guided layout pass (pogolayout.obj).
// Offsets are read off the code of 17.00.61030.
#pragma once
#include "fesymbol.h"

struct tagCOMPARC;
struct tagPOGOCOMP;
struct tagCALLGRAPHNODE;
struct tagSYMBOL;
struct tagPOGODATASET;

// Which of a component's two arc lists an arc belongs to.
enum CARC_ENUM {
    CARC_FIRST = 0,
    CARC_SECOND = 1,
};

// An arc: a weighted edge between two components.
struct tagCOMPARC {
    tagPOGOCOMP *comp[2];                           // 0x00, 0x04
    int weight_lo;                                  // 0x08
    int weight_hi;                                  // 0x0c
    tagCOMPARC *next[2];                            // 0x10, 0x14
    tagCOMPARC *prev[2];                            // 0x18, 0x1c
};

void __fastcall PogoLayoutFreeArc(tagCOMPARC *arc);
void __fastcall PogoLayoutInsertArc(tagCOMPARC *arc);
void __fastcall PogoLayoutUnlinkArc(tagCOMPARC *arc);
tagCOMPARC *__fastcall PogoLayoutAllocArc(tagPOGOCOMP *a, tagPOGOCOMP *b, __int64 weight);

// A connected component of the call graph.
struct tagPOGOCOMP {
    tagPOGOCOMP *field_0;                           // 0x00
    int field_4;                                    // 0x04
    int field_8;                                    // 0x08
    tagCOMPARC *arcs;                               // 0x0c
    union { tagPOGOCOMP *prev; int field_10; };     // 0x10
    union { tagPOGOCOMP *next; int field_14; };     // 0x14
    unsigned short flags;                           // 0x18
    unsigned short field_1a;                        // 0x1a
};

// Per-node profile information, reached through a call-graph node.
struct tagPGOINFO {
    char field_0[0x18];
    int count;                                      // 0x18
    char field_1c[0x1c];
    tagSYMBOL **symbols;                            // 0x38
    tagPOGOCOMP *comp;                              // 0x3c
    char field_40[0x28];
    int field_68;                                   // 0x68
};

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x9e];
    tagPGOINFO *info;                               // 0x9e
    char field_a2[0x5c];
    unsigned char flags;                            // 0xfe
};
#pragma pack(pop)

