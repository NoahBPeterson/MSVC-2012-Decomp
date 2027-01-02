#include "context.h"
#pragma once
#include "symbol.h"
class Tuple;
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;
};
struct tagFLOWGRAPH { tagBLOCK *first; };
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    char *name;
    char field_8[0x10];
    int slot, field_1c;
    unsigned attributes;
    int field_24;
    char field_28[0xe];
    unsigned char flags;
    char field_37[4];
    unsigned typeFlags;
    char field_3f[5];
    unsigned long returnSize;
    char field_48[0x4a];
    tagSYMBOL *target, *cookie, *nativeEntry;
    int field_9e;
};
#pragma pack(pop)
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;
    char field_c[0xd8];
    unsigned flags, flags2;
};
struct WvmOptions {
    char field_0[0x394];
    unsigned flags;
    unsigned char mode;
};
void WvmAttachTypeSigSym(tagSYMBOL *);
