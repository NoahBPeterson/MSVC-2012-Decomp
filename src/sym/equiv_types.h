#pragma once
#include "fesymbol.h"
#include "tuple.h"
#include "context.h"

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
