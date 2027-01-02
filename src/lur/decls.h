// Local declarations for the loop-unroller decision functions. Layout offsets are read off 17.00.61030.
#include "context.h"
#pragma once
#include "block.h"
#include "loop.h"
#include "symbol.h"

struct tagBLOCK;
struct tagLOOP;
struct tagLUR;
struct tagSYM;
struct tagSYMBOL;
struct tagFUNC;
struct tagBV;
struct tagTUPLIST;
struct tagCONS_CELL;
struct tagSEC;
struct tagTERM;
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
enum lurClassTag { LUR_CLASS_DEFAULT = 0 };



struct LurExit {
    tagBLOCK *block;                // 0
    LurExit *next;                  // 4
};

struct ReductionExit {
    char field_0[4];                // 0
    Tuple *field_4;                 // 4
    char field_8[4];                // 8
    ReductionExit *next;            // 0xc
};

struct BlockNest {
    BlockNest *next;                // 0
    char field_4[8];                // 4
    BlockNest *nested;              // 0xc
    char field_10[0xc];             // 0x10
    Tuple *field_1c;                // 0x1c
    Tuple *field_20;                // 0x20
    char field_24[0x88];            // 0x24
    tagLOOP *owner;                 // 0xac
};




struct tagCONS_CELL;

struct IndirectSym {
    char field_0[0xc];              // 0
    int field_c;                    // 0xc
};

struct LinearCheck {
    char field_0[0x24];             // 0
    IndirectSym *field_24;          // 0x24
};

struct StrideEntry {
    void *field_0;                  // 0
    Tuple *field_4;                 // 4
    Tuple *field_8;                 // 8
    char field_c[8];                // 0xc
    StrideEntry *next;              // 0x14
};


struct tagSYMBOL;
struct tagTERM {
    __int64 low;                    // 0
    __int64 high;                   // 8
    tagSYM *sym;                    // 0x10
};

// Callees whose public names fix the signatures.
int  __fastcall LurLinearStrideOverhead(Tuple *t, tagLOOP *loop);
int  __fastcall CmpInstrs(Tuple *a, Tuple *b);
Tuple *__fastcall LurRenameReductionInstrs(Tuple *a, Tuple *b, Tuple *c);
void __fastcall LurListPush(Tuple *list, Tuple *element, tagCONS_CELL **cell);
tagSYMBOL *__fastcall newlabel();
tagBLOCK *__fastcall FgInsertBlock(tagFUNC *fn, tagBLOCK *block, Tuple *a, Tuple *b);
void __fastcall LurInsertOnePrefetch(Tuple *t, tagLOOP *loop, int n);
int  __fastcall LurClassifySecondaryLinearCycle(tagLOOP *loop, Tuple *t);
int  __fastcall LurTupIsPrimaryOrRenamableSecondary(Tuple *t, tagLOOP *loop);
int  __fastcall LurTupInModifiedList(tagTUPLIST *list, Tuple *t, int n);
int  __fastcall LurDetermineWhileUnrollAmount(tagLOOP *loop, __int64 a, int *b, int *c, int *d);
void __fastcall LurReplaceShiftsByRotates(tagLOOP *loop);
void __fastcall LurCacheUnrollInfo(tagLOOP *loop, lurClassTag tag, int a, int b, __int64 c, __int64 d, __int64 e, int f, int g, int h);
int  __fastcall LurSymsEqual(tagSYM *a, tagSYM *b);
int  __fastcall ItfPartialInterf(Tuple *a, Tuple *b);
int  __fastcall LgIsParentLoop(tagLOOP *inner, tagLOOP *outer);

extern "C" long __cdecl allmul(long, long, long, long);

// The 2005 build drops the third argument of LurRenameReductionInstrs, so at its call sites the callee is named
// by its address (it is the only way to give the linker a two-argument declaration of that code).
Tuple *__fastcall sub_101ac190(Tuple *a, Tuple *b);
