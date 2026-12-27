#pragma once
#include "tuple.h"
#include "context.h"

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[12];
    tagSYMBOL *segment;
    char field_10[8];
    long offset;
    char field_1c[0x26];
    unsigned char flags_42;
    char field_43[9];
    unsigned char segmentKind;
    char field_4d[5];
    unsigned attributes;
};
#pragma pack(pop)
struct SymbolPrefix {
    TupleType type;
    tagSYMBOL *symbol;
    unsigned char storage, flags_9, flags_a, flags_b;
    tagSYM *base, *nextEquiv;
    unsigned field_14;
    Tuple *definition;
    unsigned field_1c;
    unsigned long number;
    long size, offset, frameOffset;
    unsigned char alignment;
    char field_31[3];
};
struct tagSYM : SymbolPrefix {
    char field_34[0x30];
};
struct SymBlock {
    SymBlock *next;
    tagSYM *end;
    unsigned field_8;
    tagSYM symbols[1];
};
struct SymTable {
    char field_0[16];
    SymBlock *blocks;
    char field_14[0x2c];
    tagBV *promoted;
    unsigned field_44;
    tagBV *equivs;
};
tagSYM *SymAlloc(unsigned char);
void SbvSetBit(tagBV *, unsigned long);
