// src/pogoinline/pogoinline.h as fleet session s056 wrote it; its files build with this one
// PGO-driven inlining decisions (pogoinline.obj).
// Structures reconstructed from field offsets; packed so offsets are exact.
#pragma once
#include "fesymbol.h"
#include "func.h"
#include "block.h"
#include "symbol.h"
#include "tuple.h"
#include "access.h"

#pragma pack(push, 1)

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagBLOCKLIST;
struct tagBV;
struct tagFUNC;
struct tagCALLGRAPHNODE;
struct tagCALLGRAPHCALLSITE;
struct tagPOGODATASET;
struct tagPGDPARTIALINLINEESRECORD;
struct tagFLOWGRAPH;
struct tagPOGOINLINEE;
struct tagPROBEINFO;


struct tagBLOCKLIST {
    tagBLOCK *block;                                // +0
    tagBLOCKLIST *next;                             // +4
    int count;                                      // +8
};

enum tagMEMPOOL { MEMPOOL_20 = 0x14 };

struct tagBV {
    int words;                                      // +0
    unsigned *bits;                                 // +4
};

struct tagPGD {
    char pad0[0x10];
    int num_callsites;                              // +0x10
    char pad14[4];
    int num_entries;                                // +0x18
    void *entry_array;                              // +0x1c
    void *field_20;
    void *callsites;                                // +0x24
    void *field_28;
    int field_2c;
    int *field_30;
    char pad34[4];
    void *field_38;
    char pad3c[4];
    int field_40;                                   // +0x40
    int field_44;                                   // +0x44
    void *field_48;                                 // +0x48
    void *field_4c;                                 // +0x4c
    char pad50[8];
    int field_58;                                   // +0x58
    char pad5c[4];
    int field_5c;                                   // +0x5c
};

struct tagCALLGRAPHNODE {
    char pad0[0x58];
    tagSYMBOL *sym;                                 // +0x58
    char pad5c[0x42];
    tagPGD *pgd;                                    // +0x9e
    char pad_a2[0x25];
    unsigned char field_c7;                         // +0xc7
    char pad_c8[0xb];
    int field_d3;                                   // +0xd3
    char pad_d7[1];
    int field_d8;                                   // +0xd8
    char pad_dc[0x20];
    unsigned flags;                                 // +0xfc
    unsigned char field_fe;                         // +0xfe
};

struct tagPOGODATASET {
    tagPOGODATASET *next_free;                      // +0 (free-list link)
    char pad4[4];
    int field_8;                                    // +8
    char pad_c[4];
    int field_10;                                   // +0x10
    char pad14[0xc];
    int field_20;                                   // +0x20
    int field_24;                                   // +0x24
    char pad28[0xc];
    void *field_34;                                 // +0x34
    void *field_38;                                 // +0x38
    char pad3c[4];
    int field_40;                                   // +0x40
    tagBV *field_44;                                // +0x44
    tagBV *field_48;                                // +0x48
    int field_4c;                                   // +0x4c
    char pad50[2];
    unsigned char flag_52;                          // +0x52
};





struct tagCALLGRAPHCALLSITE {
    int field_0;
    int field_4;
    __int64 count;                                  // +8
};

#pragma pack(pop)

unsigned char SbvAnyCommon(tagBV *a, tagBV *b);
void SbvClrBit(tagBV *bv, int bit);
void SbvFree(tagBV *bv);
void PogoPrepAddDataSet(tagPOGODATASET *ds);
void PogoInlineMarkPtInlSuccs(tagBLOCK *b);
void PogoInlineUndoPartialInlineDS(tagCALLGRAPHNODE *node, tagPOGODATASET *ds);


extern AccessControlled<tagBLOCKLIST *, ValidateNoWorkerWrite> g_103fa220;
extern AccessControlled<int, ValidateNoWorkerWrite> WpaBUPass;
extern AccessControlled<tagPOGODATASET *, ValidateNoWorkerWrite> PogoDataSetsFreeList;

// Imported PogoDb functions (called through the import table).
extern "C" __declspec(dllimport) void *__stdcall PogoDbLookupId(int id, int flags, void *db);
extern "C" __declspec(dllimport) void *__stdcall PogoDbReadPartialInlinees(void *h);
char *__fastcall getmem(unsigned int size, unsigned int align);
extern bool __fastcall SSSetEEAlwaysPartialInline(tagSYMBOL *sym, bool f);
extern void __fastcall PogoPrepAddDataSet(tagCALLGRAPHNODE *node, tagPOGODATASET *a, tagPOGODATASET *b);
extern unsigned char __fastcall FbvTestAndSetBit(tagBV *bv, unsigned long bit);
extern tagBV *__fastcall BvAllocPbv(tagMEMPOOL n);
extern void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
extern void __fastcall BvFreePbv(tagBV *bv);
extern tagPOGODATASET *__fastcall PogoPrepAllocateDataSet(tagCALLGRAPHNODE *node, unsigned int n);
extern void __fastcall FbvMinus(tagBV *a, tagBV *b);
extern unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned int bit);
extern void __fastcall SbvFreeList(tagBV *bv);
struct FBVNEXTPOS { int field_0; int field_4; char pad[4]; };
extern unsigned long __fastcall FbvNextEx(tagBV *bv, FBVNEXTPOS *pos);
extern tagBLOCK *__fastcall FgFindBlock2(unsigned long bit, tagBLOCK *b);
extern tagBLOCK *__fastcall FgFindBlockInGraph(tagFLOWGRAPH *fg, unsigned long bit);
extern void __fastcall assert(const char *msg, int line);
extern tagBV *__fastcall FbvCreate(tagMEMPOOL n);
extern __int64 __fastcall PogoGetProfileCount(int *sym, int flags);

int PogoInlineGetParamNumber(Tuple *a, Tuple *b, tagSYM *c);
int PogoInlineGetSymParamNumber(Tuple *a, tagSYM *b, tagSYM *c);
int PogoInlineCantDirectSubstParams(tagPOGODATASET *ds, tagBV *bv);
int PogoInlineOverhead(tagCALLGRAPHNODE *a, tagCALLGRAPHNODE *b);
void PogoInlineMarkPtInlSuccs(tagBLOCK *b);
tagBLOCK *PogoInlinePickFromWorklist(tagBLOCKLIST **list);
tagBLOCKLIST *MscListNewBLOCKLIST(int n, tagBLOCKLIST **p);
int PogoInlineBusyTest(__int64 a, __int64 b, double c);
unsigned PogoInlineFoldableNum(tagCALLGRAPHNODE *node, short a, short b);
int PogoInlineBadRmdrBlock(tagBLOCK *b);
tagPGDPARTIALINLINEESRECORD *PogoInlineReadPartialInlinee(tagSYMBOL *sym, unsigned long id);
void PogoInlinePtInlTest(tagSYMBOL *sym);
void PogoInlineUndoPartialInlineDS(tagCALLGRAPHNODE *node, tagPOGODATASET *ds);
void PogoInlineUndoPartialInlinee(tagSYMBOL *sym);
void PogoInlinePruneArcsFromShape(tagBLOCK *b, tagBV *bv);
tagBLOCKLIST *PogoInlineAddEntryBlock(tagBLOCKLIST *a, tagBV *bv, tagBLOCK *blk, long n, unsigned long *p);
void PogoInlineMarkDataAddrParam(tagCALLGRAPHNODE *node, unsigned long a, unsigned long b);
int PogoInlineRmdrPathTooShort(tagFLOWGRAPH *fg, tagBLOCK *b, int n);
void PogoInlineSetParamMapping(tagCALLGRAPHNODE *node, unsigned long a, unsigned long b, unsigned long c, unsigned long d);
void PogoInlineCombineRmdrDS(tagCALLGRAPHNODE *node, tagPOGODATASET *ds);
tagBLOCKLIST *PogoInlinePruneRmdr(tagFLOWGRAPH *fg, tagBV *bv1, tagBV *bv2, tagBLOCKLIST *list);
int PogoInlineMarkPtInlBlocks(tagFLOWGRAPH *fg, tagBLOCK *b, __int64 a, short s, tagBV *bv, int *p);
tagBLOCK *PogoInlineEntryBlockFromBranchNum(tagBLOCK *a, tagBLOCK *b, unsigned int n);
void PogoInlineDecodeAllEntries(tagFUNC *f, tagBLOCKLIST **out, unsigned long *p);
void PogoInlinePruneBadPICallSites();
void PogoInlineMarkDirectSubstParams(tagFUNC *f, tagPOGODATASET *ds, tagBV *bv);
void PogoInlineDecisions(tagCALLGRAPHNODE *node);
void PogoInlineProcessCallSite(tagPOGODATASET *ds, tagCALLGRAPHNODE *a, tagCALLGRAPHNODE *b, tagSYMBOL *sym, tagCALLGRAPHCALLSITE *site, unsigned int n, tagPOGOINLINEE **out, short s, int *p);
void PogoInlineMarkSubstParamsBlock(tagBLOCK *b, tagSYM *sym, Tuple *t, tagBV *bv1, tagBV *bv2, int n);
void PogoInlinePruneCallSites();
int PogoInlineDecodeInlineeShape(tagFUNC *f, tagPROBEINFO *pi, tagBLOCKLIST **out, unsigned int *p);
tagBLOCKLIST *PogoInlineFindRmdrEntries(tagFLOWGRAPH *fg, tagPOGODATASET *ds, tagBV *bv1, tagBV *bv2);
int PogoInlineFindPartialInlinee(tagFUNC *f, tagPOGODATASET *ds);
void PogoInlineSplitDataSet(tagCALLGRAPHNODE *node, tagPOGODATASET *ds, tagBV *bv, tagBLOCKLIST *list);
void PogoInlineTryDirectSubstParams(tagFUNC *f);
int PogoInlineThwartedPath(tagFUNC *f, tagBLOCK *b, tagBV *bv1, tagBV *bv2);
__int64 PogoInlineBenefit(tagPOGODATASET *ds, tagCALLGRAPHNODE *a, tagSYMBOL *sym, tagCALLGRAPHCALLSITE *site, tagCALLGRAPHNODE *b, unsigned int n, short s);
void PogoInlineSplitCountsBlock(tagBLOCK *b, tagPOGODATASET *ds1, tagPOGODATASET *ds2, __int64 n);
int PogoInlineDecisionsFunc(tagCALLGRAPHNODE *a, tagCALLGRAPHNODE *b, tagPOGODATASET *ds1, tagPOGODATASET *ds2, int i1, int i2, tagBV *bv);
