// Local declarations for the globdf.obj functions.  These mirror the public
// names in data/functions.csv so the comparison resolves every call address.
#pragma once
#include "tuple.h"

struct tagBV;
struct tagSBV;
struct tagSBVNEXTPOS;
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagLOOP;
struct tagFUNC;
struct tagPAS;
struct tagMEMPOOL_placeholder;

enum tagMEMPOOL { GdfPool = 0 };


#pragma pack(push, 1)
#pragma pack(pop)

// bit vectors
void __fastcall SbvFreeList(tagBV *);
void __fastcall SbvFreeNode(tagBV *);
void __fastcall SbvFree(tagBV *);
tagSBV *__fastcall SbvGetOrAddNode(tagBV *, unsigned long);
tagSBV *__fastcall SbvAlloc(tagBV *);
unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
unsigned char __fastcall SbvTestAndSetBit(tagBV *, unsigned long);
void __fastcall SbvSetBit(tagBV *, unsigned long);
void __fastcall SbvClrBit(tagBV *, unsigned long);
void __fastcall SbvCopy(tagBV *, tagBV *);
void __fastcall SbvAnd(tagBV *, tagBV *);
void __fastcall SbvMinus(tagBV *, tagBV *);
void __fastcall SbvOr(tagBV *, tagBV *);
unsigned long __fastcall SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void *__fastcall getmem(unsigned);

// symbols and tuples
void __fastcall GdfKillSym(tagSYM *);
int __fastcall GdfShouldIgnoreSymInAliveVarAnalysis(tagSYM *);
void __fastcall GdfGenAliases(unsigned);
int __fastcall WvmIsMBSpecialOverlap(tagSYM *, tagSYM *);
tagPAS *__fastcall ItfGetPas(unsigned);
tagSYM *__fastcall SymKeyToSym(unsigned long);
tagSYM *__fastcall HshEnterAssign(Tuple *, unsigned char);
tagSYM *__fastcall HshEnterAssertion(unsigned long, TupleType, Tuple *, Tuple *);
tagSYM *__fastcall HshEnterLocal(unsigned long, TupleType);
void __fastcall HshMakeSrcList(unsigned long, ...);
void __fastcall HshUpdateKillLists(tagSYM *);
unsigned long __fastcall HshGetAssertionOpcode(unsigned char);
unsigned long __fastcall MapOpcode(unsigned long);

// glue
void __fastcall GdfCalcLiveDead(tagBLOCK *, tagBLOCK *);
void __fastcall GdfMarkRegionConstantsLoop(tagLOOP *);
void __fastcall GdfKillSymList(tagSYM *);
tagBLOCK *__fastcall FgFindBackArcDest(tagBLOCK *);
void __fastcall GoptCalcLoopLiveOut(tagLOOP *, tagBV *);
Tuple *__fastcall GoptFindTreeTop(Tuple *);
unsigned char __fastcall GoptCoveredBySideEffect(Tuple *, Tuple *);
unsigned long __fastcall GdfGetNaNSafeFloatAssertion(unsigned long, int);
