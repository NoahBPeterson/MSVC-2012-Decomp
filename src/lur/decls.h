// Local declarations for the loop-unroller decision functions. Layout offsets are read off 17.00.61030.
#include "context.h"
#pragma once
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

struct tagBLOCK {
    void *field_0;                  // 0
    tagBLOCK *next;                 // 4
    Tuple *field_8;                 // 8
    BlockNest *nests;               // 0xc
    char field_10[0xc];             // 0x10
    Tuple *field_1c;                // 0x1c
    Tuple *field_20;                // 0x20
    char field_24[0x78];            // 0x24
    void *domBits;                  // 0x9c
    char field_a0[0xc];             // 0xa0
    int field_ac;                   // 0xac
    char field_b0[8];               // 0xb0
    int number;                     // 0xb8
    char field_bc[2];               // 0xbc
    unsigned short field_be;        // 0xbe
    unsigned short field_c0;        // 0xc0
};

struct tagLOOP {
    tagLOOP *next;                  // 0
    tagLOOP *nested;                // 4
    char field_8[8];                // 8
    void *field_10;                 // 0x10
    tagBLOCK *header;               // 0x14
    tagBLOCK *latch;                // 0x18
    char field_1c[8];               // 0x1c
    LurExit *exits;                 // 0x24
    char field_28[0x18];            // 0x28
    tagLUR *lur;                    // 0x40
    void *field_44;                 // 0x44
    void *field_48;                 // 0x48
    unsigned char flags_4c;         // 0x4c
};

struct tagLUR {
    char field_0[0x10];             // 0
    int field_10;                   // 0x10
    int field_14;                   // 0x14
    char field_18[0x20];            // 0x18
    Tuple *field_38;                // 0x38
    char field_3c[4];               // 0x3c
    Tuple *field_40;                // 0x40
    Tuple *field_44;                // 0x44
    void *field_48;                 // 0x48
    Tuple *field_4c;                // 0x4c
    char field_50[8];               // 0x50
    ReductionExit *field_58;        // 0x58
    void *field_5c;                 // 0x5c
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
