// Symbols and the bit vectors carried by them.
#pragma once
#include "tuple.h"

struct tagBV;
struct tagFUNC;

struct tagSYM {
    TupleType field_0;                              // the symbol's type
    char field_4[8];
    tagSYM *field_c;
    union {
        char field_10[0x10];
        struct {
            char field_10[8];
            Tuple *definition;
        } sdsu;
    };
    unsigned long field_20;
    tagSYM *field_24;
    long field_28;
    char field_2c[8];
    unsigned char kind;
    char field_35[2];
#pragma pack(push, 1)
    struct LabelData {
        Tuple *target;
    } label;
#pragma pack(pop)
    char field_3b[5];
    tagSYM *field_40;
};

struct tagSYMWALKDATA {
    tagSYM *field_0;                                // the slot the walk visits
};


unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
tagSYM *__fastcall SymMakeEquiv(tagSYM *a, tagSYM *b, TupleType type, unsigned long, long);
void __fastcall SymWalkFunction(tagFUNC *func, void *callback, int);
