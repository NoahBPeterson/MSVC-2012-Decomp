// Structures and helpers used by the SEH/SSA passes (ssa_seh.obj).
#include "blocklists.h"
#pragma once

struct tagREGION;
struct tagBV;
struct Tuple;
struct tagBLOCK;
struct tagFUNC;

// A linked list of regions (used for children, handlers, etc.).

struct tagREGION {
    int field_0;
    int kind;                          // +4: REGIONKIND
    Tuple *field_8;
    tagREGIONLIST *regions;            // +0xc: list of regions
    tagREGION *parent;                 // +0x10
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    int field_48;
    int field_4c;
    int field_50;
    int field_54;
    int field_58;
    tagBV *writeThru;                  // +0x5c
};

tagREGION *__fastcall RgnFindContainingHandler(tagREGION *r);
tagREGION *__fastcall RgnFindParentKind(tagREGION *r, int kind);
int __fastcall RgnIs1DominatedBy2(tagREGION *a, tagREGION *b);
int __fastcall SsaDefIsTryWithExcept(tagREGION *r, tagREGION **out);
int __fastcall SsaDefIsTryWithFinally(tagREGION *r, tagREGION **out);
tagREGION *__fastcall SsaFindContainingSehTry(Tuple *t);
int __fastcall SsaReachesThroughHandler(tagREGION *a, tagREGION *b, tagREGION *c);
int __fastcall SsaTryRegionLCA(Tuple *a, Tuple *b, Tuple *c);
int __fastcall SsaDefReachesAsynchronously(Tuple *a, Tuple *b, Tuple *c);
void __fastcall SsaSehMarkWriteThru(unsigned long bit, tagREGION *r);
