// Symbols and the bit vectors carried by them.
#pragma once
#include "symbol.h"
#include "tuple.h"

struct tagBV;
struct tagFUNC;


struct tagSYMWALKDATA {
    tagSYM *field_0;                                // the slot the walk visits
};


unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
tagSYM *__fastcall SymMakeEquiv(tagSYM *a, tagSYM *b, TupleType type, unsigned long, long);
void __fastcall SymWalkFunction(tagFUNC *func, void *callback, int);
