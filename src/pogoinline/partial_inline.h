// The structures that the partial inliner and the inline decisions of pogoinline.obj read. Offsets are read off the code
// of 17.00.61030.
#pragma once
#include "symbol.h"
#include "accessors.h"

struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagFLOWGRAPH;
struct tagCALLGRAPHNODE;
enum tagMEMPOOL;
enum { POOL_LOCAL = 9, POOL_POGO = 0x14 };              // tagMEMPOOL values

enum { KIND_CALL = 0x0e, KIND_BRANCH = 0x11, KIND_ENTRY = 0x17 };
enum { OP_ASSIGN = 0x50d, OP_CONVERT = 0x524, OP_BRANCH = 0x54d };

struct tagBV {
    void *words;
    unsigned char pool;
};
struct tagSBVNEXTPOS { int field_0[3]; };


struct SymbolOwner {
    char field_0[0xb];
    unsigned char field_b : 5;                          // 0xb
    unsigned char isParameter : 1;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[4];
    unsigned long id;                                   // 0x4
    struct tagMOD *module;                              // 0x8
    char field_c[0x14];
    unsigned field_20;                                  // 0x20
    char field_24[0x17];
    unsigned bits;                                      // 0x3b
    char field_3f[0x19];
    tagCALLGRAPHNODE *node;                             // 0x58
    unsigned field_5c;                                  // 0x5c
    char field_60[0x2e];
    int field_8e;                                       // 0x8e
    char field_92[0x1c];
    unsigned field_ae;                                  // 0xae  bits 0x60: how the source asks for inlining
    unsigned char field_b2;                             // 0xb2
    unsigned field_b3;                                  // 0xb3
};
#pragma pack(pop)
enum { INLINE_ASKED = 0x60, INLINE_ALWAYS = 0x20, INLINE_NEVER = 0x40 };        // in tagSYMBOL::field_ae

struct tagPOGOBRANCHINFO {
    char field_0[0xc];
    int status;                                         // 0xc
};
enum POGOBRANCHSTATUS { PBS_NONE = 0, PBS_INVERTED = 1 };
struct ValueCounts {
    unsigned *size;                                     // 0x10
    __int64 **keys;                                     // 0x14
    __int64 **counts;                                   // 0x18
};
struct tagPROBEINFO {
    char field_0[8];
    unsigned id;                                        // 0x8
    int field_c;
    union {
        unsigned callSiteId;                            // 0x10  of a call
        ValueCounts values;                             //       of an operation whose value is profiled
        struct {
            int type;
            unsigned char site;                         // 0x14  of a branch: added twice to the id for the counter
        } branch;
    };
};

struct tagARC {
    tagARC *nextSucc;                                   // 0x0
    tagARC *nextPred;                                   // 0x4
    tagBLOCK *source;                                   // 0x8
    tagBLOCK *sink;                                     // 0xc
    int field_10[2];
    __int64 count;                                      // 0x18
};
struct BlockEnd {
    unsigned short tuples;                              // 0x0  in the block
    char field_2[6];
    tagPROBEINFO *branch;                               // 0x8
    char field_c[0xc];
    int kind;                                           // 0x18  0: a conditional branch, 4: the end of the function
};
struct tagBLOCK {
    tagBLOCK *next;                                     // 0x0
    tagBLOCK *prev;                                     // 0x4
    tagARC *preds;                                      // 0x8
    tagARC *succs;                                      // 0xc
    int field_10[2];
    union {
        unsigned flags;                                 // 0x18
        struct {
            unsigned isInlined : 1;
            unsigned isRemainder : 1;
        };
    };
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
    BlockEnd *end;                                      // 0x24
    char field_28[0x7c];
    tagBV *dominated;                                   // 0xa4
    tagBV *dominators;                                  // 0xa8
    char field_ac[0xc];
    unsigned long number;                               // 0xb8
    char field_bc[0x14];
    __int64 count;                                      // 0xd0
};
enum { BLOCK_INLINED = 1, BLOCK_REMAINDER = 2 };        // in tagBLOCK::flags
struct tagGRAPH {};
struct tagFLOWGRAPH : tagGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    tagSYMBOL *sym;
    tagSYMBOL *result;
    tagFLOWGRAPH *blocks;
};
struct tagBLOCKLIST {
    tagBLOCK *block;
    tagBLOCKLIST *next;
    int weight;
};

union tagPGDVALUECOUNTRECORD { __int64 count; };
struct tagPGDSIMPLECOUNTRECORD { tagPGDVALUECOUNTRECORD counts[1]; };
// The counts of a function in one call context.
struct tagPOGODATASET {
    tagPOGODATASET *next;                               // 0x0
    tagCALLGRAPHNODE *node;                             // 0x4
    unsigned long id;                                   // 0x8
    int field_c;
    __int64 calls;                                      // 0x10
    __int64 *paramCounts;                               // 0x18
    __int64 *counts;                                    // 0x1c  per call site
    int size;                                           // 0x20
    int field_24;
    __int64 executed;                                   // 0x28
    int field_30;
    tagPROBEINFO *targets;                              // 0x34
    tagPGDSIMPLECOUNTRECORD *record;                    // 0x38
    unsigned short *alwaysInlined;                      // 0x3c  the call sites, ended by a 0
    tagBV *partial;                                     // 0x40
    union {
        tagPOGODATASET *remainder;                      // 0x44  of a partly inlined function: the part that stays
        tagBV *sites;                                   //       of a remainder: its call sites
    };
    tagBV *params;                                      // 0x48
    int *remainders;                                    // 0x4c
    unsigned short field_50;
    unsigned char flags;                                // 0x52
};
struct PogoNodeData {
    char field_0[8];
    tagPOGODATASET *first;                              // 0x8
    int field_c;
    tagPOGODATASET *current;                            // 0x10
    int field_14;
    unsigned callees;                                   // 0x18
    tagBV *indirect;                                    // 0x1c
    tagBV *sites_20;                                    // 0x20
    tagBV *sites_24;                                    // 0x24
    tagBV *sites_28;                                    // 0x28
    unsigned paramCounts;                               // 0x2c
    int field_30;
    unsigned short valueCounts;                         // 0x34  where they start in the record
    unsigned short values;                              // 0x36
    tagSYMBOL **symbols;                                // 0x38
    char field_3c[4];
    int field_40;                                       // 0x40
    int field_44;                                       // 0x44
    tagBV **substituted;                                // 0x48  per call site
    tagBV ***paramSubstituted;                          // 0x4c  per parameter and call site
    char field_50[8];
    tagFLOWGRAPH *graph;                                // 0x58
    unsigned size;                                      // 0x5c
    char field_60[0xc];
    unsigned short flags;                               // 0x6c
};
struct FoldedParam {
    short field_0;
    short field_2;
    short field_4;
    short field_6;
};
// What a call site saves when it is inlined.
struct CallSiteSavings {
    int size;                                           // 0x0
    unsigned params;                                    // 0x4
    int field_8;
    union {
        FoldedParam param[1];                           // 0xc  read here by the benefit, over the fields below
        struct {
            int field_c[2];
            unsigned field_14;                          // 0x14
            unsigned field_18;
            unsigned field_1c;
            unsigned field_20;
        };
    };
};
struct tagCALLGRAPHCALLSITE {
    tagCALLGRAPHCALLSITE *next;                         // 0x0
    CallSiteSavings *savings;                           // 0x4
    unsigned id;                                        // 0x8
    unsigned short number;                              // 0xc
};
struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;                             // 0x0
    char field_4[8];
    tagCALLGRAPHNODE *callee;                           // 0xc
    tagCALLGRAPHCALLSITE *sites;                        // 0x10
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;                             // 0x0
    tagSYMBOL *symbol;                                  // 0x4
    char field_8[4];
    tagCALLGRAPHEDGE *callees;                          // 0xc
    char field_10[0x8e];
    PogoNodeData *data;                                 // 0x9e
    char field_a2[0x10];
    unsigned char field_b2;                             // 0xb2
    unsigned field_b3;                                  // 0xb3
    char field_b7[0x10];
    unsigned long id;                                   // 0xc7
    char field_cb[8];
    int depth;                                          // 0xd3
    unsigned field_d7;                                  // 0xd7
    char field_db[0x21];
    union {
        unsigned flags;                                 // 0xfc
        struct { unsigned char field_fc, field_fd, field_fe; };
    };
};
#pragma pack(pop)

char *getmem(unsigned, unsigned);
tagBV *BvAllocPbv(tagMEMPOOL);
void BvFreePbv(tagBV *);
tagBV *FbvCreate(tagMEMPOOL, unsigned long);
void FbvAnd(tagBV *, tagBV *);
void FbvCopy(tagBV *, tagBV *);
unsigned char FbvIsEmpty(tagBV *);
void FbvSetBit(tagBV *, unsigned long);
unsigned char FbvTestBit(tagBV *, unsigned long);
void SbvCopy(tagBV *, tagBV *);
void SbvFree(tagBV *);
void SbvFreeList(tagBV *);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
void SbvOr(tagBV *, tagBV *);
void SbvSetBit(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);

static __forceinline tagBV *NewSet(int pool)
{
    tagBV *set = BvAllocPbv((tagMEMPOOL)pool);
    set->pool = pool;
    return set;
}
static __forceinline int Bit(unsigned flags, int at)
{
    int found = flags >> at & 1;
    if (found)
        found = 1;
    return found;
}

// The call sites of a node are numbered from 1.
static __forceinline int IndexOf(int number)
{
    __assume(number != 0x7fffffff);
    return number - 1;
}
static __forceinline tagSYMBOL *Called(PogoNodeData *data, int number)
{
    if (IndexOf(number) >= 0 && (unsigned)IndexOf(number) < data->callees)
        return data->symbols[IndexOf(number)];
    return 0;
}
static __forceinline __int64 SiteCount(tagPOGODATASET *data, int number)
{
    if (IndexOf(number) >= 0 && (unsigned)IndexOf(number) < data->node->data->callees)
        return data->counts[IndexOf(number)];
    return 0;
}
