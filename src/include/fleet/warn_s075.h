// src/include/warn.h as fleet session s075 wrote it; its files build with this one
// Structures used by the warning passes (warn.obj).
#pragma once
#include "fleet/tuple_s075.h"
#include "context.h"

struct tagSYM {
    int field_0;
    int field_4;
    int field_8;
    tagSYM *classType;                              // +0xc: the class type for a class symbol
    char pad_10[0x10];
    int field_20;                                   // +0x20
    char pad_24[0x14];
    int field_38;                                   // +0x38: index into the symbol table
};
struct tagBV;
struct tagGRAPH;
struct tagFUNC {
    char pad[8];
    tagGRAPH *graph;                               // +8
};
struct tagBLOCK;
struct tagREGION;

struct tagTUPLELIST {
    Tuple *tup;
    tagTUPLELIST *next;
};

// An entry on a warning's list of symbols.
struct WRNSYMLIST {
    WRNSYMLIST *next;
    tagSYM *sym;
};

// A bit vector, allocated from a pool; the first four bytes hold a tag.
struct tagBV {
    unsigned char bits[4];                          // the pool tag/size
    unsigned char data[1];
};

char *getmem(unsigned pool, unsigned size);         // 0x10128440, memallo.obj
tagBV *BvAllocPbv(int pool);                        // 0x10126710
void SbvSetBit(tagBV *bv, unsigned long bit);
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
void SbvClearBit(tagBV *bv, unsigned long bit);
int __fastcall WrnIsEmptyClass(tagSYM *sym, TupleType type);
struct tagSBVNEXTPOS {
    int field_0;
};
unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
void __fastcall SbvFree(tagBV *bv);
struct tagGRAPH {
    char pad[4];
    tagBLOCK *firstBlock;                          // +4
};
void __fastcall GrInitUnvisited2(tagGRAPH *g);
int __fastcall RecursivelyFindUseWithoutDef(tagFUNC *f, tagBLOCK *b, unsigned long x);
