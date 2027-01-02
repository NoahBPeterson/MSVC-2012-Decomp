#pragma once
#include "fesymbol.h"
#include "func.h"
#include "symbol.h"
struct tagMOD;
struct tagBV;
struct tagSYMBOL;
struct tagCALLGRAPHNODE;
struct tagRICHTYPE {
    unsigned long id;
    unsigned kind : 8;
    char field_8[8];
    tagRICHTYPE *pointee;
    union { tagRICHTYPE *base; void *vftable; };
    char field_18[0x10];
    tagBV *related;
};
struct TemporaryCallee {
    TemporaryCallee *next;
    tagCALLGRAPHNODE *node;
    tagSYMBOL *symbol;
};
struct VirtualCallSite {
    VirtualCallSite *next;
    unsigned type;
    long offset;
    tagSYMBOL *symbol;
    unsigned short site;
};
struct tagVirtualCalleeMapEntry {
    unsigned type;
    long offset;
    tagSYMBOL *symbol;
    unsigned field_c;
    TemporaryCallee *temporary;
    unsigned flags;
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0xb3];
    unsigned flags;
    char field_b7[0x3d];
    unsigned short firstSite, endSite;
    union {
        tagSYMBOL *target;
        VirtualCallSite *calls;
        tagVirtualCalleeMapEntry *sites;
    };
};
#pragma pack(pop)
class Tuple;
