#pragma once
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
struct tagSYMBOL {
    tagSYMBOL *nextL2;
    char field_4[4];
    tagMOD *module;
    char field_c[8];
    unsigned long key;
    char field_18[0x10];
    unsigned long id;
    unsigned field_2c;
    tagRICHTYPE *type;
    unsigned char kind;
    char field_35[6];
    union {
        unsigned flags;
        struct {
            unsigned field_0 : 15;
            unsigned external : 1;
        } linkage;
    };
    char field_3f[0x19];
    tagCALLGRAPHNODE *node;
};
#pragma pack(pop)
class Tuple;
struct tagFUNC {
    tagSYMBOL *symbol;
    unsigned field_4;
    struct Blocks {
        struct Block { char field_0[0x1c]; Tuple *first; } *entry;
    } *blocks;
};
