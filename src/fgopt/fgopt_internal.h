// Shared declarations for the fgopt.obj routines.
#include "context.h"
#pragma once
#include "tuple.h"

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagFUNC;
struct tagBV;
struct tagARC;



struct tagBLOCK {
    tagBLOCK *next;                                 // 0x0
    void *field_4;                                  // 0x4
    void *field_8;                                  // 0x8
    void *field_c;                                  // 0xc
    char pad_10[0x1c - 0x10];
    Tuple *marker;                                  // 0x1c
    Tuple *last;                                    // 0x20
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                                // 0x0
    tagBLOCK *last;                                 // 0x4
};

struct tagFUNC {
    void *sym;                                      // 0x0
    void *field_4;                                  // 0x4
    tagFLOWGRAPH *graph;                            // 0x8
};

struct tagBV;

// fgopt.obj helpers.
void __fastcall FgRemoveAllDeadCodeAfterBranchOrReturn(tagFUNC *);
unsigned __fastcall FgRemoveDeadCodeAfterBranchOrReturn(tagFUNC *, Tuple *);
int __fastcall FgPretendToRemoveExitGoto(Tuple *);
unsigned char __fastcall FgRemoveLabelIfUnused(Tuple *);
unsigned char __fastcall FgCanRemoveLabel(Tuple *);
int __fastcall FgSafeLocation(Tuple *);
int __fastcall FgStartsExceptBlock(Tuple *);
Tuple *__fastcall FgSkipExceptBlock(Tuple *);
Tuple *__fastcall SduRemoveNoEffectDef(Tuple *);
void __fastcall MdmRemoveJumpTableCode(Tuple *);
void __fastcall WvmDeleteExpression(Tuple *, unsigned);
Tuple *__fastcall PpSsaFindDef(Tuple *, Tuple **);
int __fastcall MscIsTupCopy(Tuple *, int);
void __fastcall FgInvertAndSwapBranches(Tuple *, Tuple *);
int __fastcall FgDoCommonHeadMerge(tagFUNC *, Tuple *, Tuple *);
int __fastcall FgDoCommonTailMerge(tagFUNC *, Tuple *, Tuple *, unsigned, int *);
void __fastcall FgRemoveDeadRelocatedLabels();
void __fastcall FgCoalesceNBRefs(Tuple *, Tuple *);
int __fastcall FgCantCoalesceLabel(Tuple *);
void __fastcall FgCoalesceLabel(Tuple *, Tuple *);
int __fastcall LgTransferDest(tagARC *, Tuple *, Tuple *, tagFUNC *);
unsigned char __fastcall SbvTestBit(tagBV *, unsigned);

// Global and thread-local state.
extern int g_103e7364;
