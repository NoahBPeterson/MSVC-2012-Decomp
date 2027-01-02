#pragma once
#include "symbol.h"
#include "tuple.h"

struct tagBV;
struct tagNATURALLOOP;
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker, *last;
    char field_24[0x14];
    tagBV *field_38, *field_3c;
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;
    char field_c[8];
    tagNATURALLOOP *loops;
    char field_18[0x30];
    unsigned long lineBase;
};

class BottomUpInformation {
public:
    bool get_ipIsNoReturn();
};
struct FunctionInfo {
    char field_0[0x50];
    BottomUpInformation bottomUp;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned char flags;
    char field_21[0x13];
    unsigned char kind, field_35;
    char field_36[5];
    unsigned attributes;
    unsigned char flags_3f;
    char field_40[0x18];
    FunctionInfo *info;
};
#pragma pack(pop)

static __forceinline bool overlaps(tagSYM *a, tagSYM *b)
{
    return b == a || (b->offset < a->size + a->offset && a->offset < b->size + b->offset);
}
