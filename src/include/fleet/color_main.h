// src/include/color.h as main has it; files written against that version build with this one
// The old (2005/2008) register allocator, kept in c2.dll 17.00.
#pragma once
#include "symbol.h"
#include "tuple.h"
#include "context.h"

struct tagBV;
struct tagSYM;
struct tagFUNC;
struct tagBLOCK;
struct tagLOOP;
struct tagCOBLOCKLIST;
struct tagDEFLIST;

enum GLOBREGLASS_ENUM { GLOBREGLASS_I = 0, GLOBREGLASS_F = 1 };
enum tagMEMPOOL { MEMPOOL_9 = 9 };

// A symbol's colouring state: the byte at +8 of the block it points to.
struct tagSYMBLOCK {
    char filler_0[8];
    unsigned char field_8;
};


struct tagBV {
    int field_0;                      // 0x0
    unsigned char field_4;            // 0x4
    char filler_5[0x1b];              // 0x5..0x1f
    tagBV *field_20;                  // 0x20
};

unsigned __fastcall SbvNext(tagBV *bv);
void __fastcall SbvClrBit(tagBV *bv, unsigned bit);
void __fastcall SbvFree(tagBV *bv);
tagSYM *__fastcall ColGetGlobreg(unsigned bit);
int __fastcall BetterToDefer(tagSYM *sym);
int __fastcall CanRecalc(Tuple *t);
void __fastcall TryToRecalc(tagSYM *sym);
void __fastcall InsertAdditionalSplits(tagFUNC *func, tagBV *a, tagBV *b);

tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvSetBit(tagBV *bv, unsigned long bit);
int RestrictToReg(tagSYM *sym);
tagSYM *InsertByBenefit(tagSYM *a, tagSYM *b);
void ColSpill(tagFUNC *func, tagSYM *sym);
void CorrectDeadBits(tagFUNC *func, GLOBREGLASS_ENUM regclass);
void ForceNoAirlocks(tagSYM *sym);
void ForceSingleBlockLives(tagSYM *sym);
