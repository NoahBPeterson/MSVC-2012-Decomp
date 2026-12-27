// Structures the loop unroller (lur.obj) reads. Offsets are from the code of 17.00.61030.
#pragma once
#include "tuple.h"
#include "access.h"

// Tuple::kind values seen in lur.obj beyond tuple.h.
enum {
    KIND_SSA_DEF = 0x17,       // a definition in the SSA graph
    KIND_SSA_REF = 0x19,
};

struct tagBLOCK;
struct tagLOOP;
struct tagLUR;
struct tagBV;
struct tagSYM;
struct tagSYMBOL;
struct tagTERM;

// The loop's list of exit edges.
struct LurExit {
    tagBLOCK *block;
    LurExit *next;
};

// A node in the per-block nesting chain (reached via block+0xc).
struct BlockNest {
    BlockNest *next;                               // 0x0
    char field_4[8];                               // 0x4
    BlockNest *nested;                             // 0xc
    char field_10[0x9c];                           // 0x10
    tagLOOP *owner;                                // 0xac
};

struct tagBLOCK {
    char field_0[4];
    tagBLOCK *next;                                // 0x4
    Tuple *field_8;                                // 0x8
    BlockNest *nests;                              // 0xc
    char field_10[0xc];                            // 0x10
    Tuple *field_1c;                               // 0x1c
    Tuple *field_20;                               // 0x20
    char field_24[0x78];                           // 0x24
    void *domBits;                                 // 0x9c
    char field_a0[0x18];                           // 0xa0
    int number;                                    // 0xb8
};

struct tagLOOP {
    tagLOOP *next;                                 // 0x0
    tagLOOP *nested;                               // 0x4
    char field_8[8];
    void *field_10;                                // 0x10
    tagBLOCK *header;                              // 0x14
    tagBLOCK *latch;                               // 0x18
    char field_1c[8];
    LurExit *exits;                                // 0x24
    char field_28[0x18];
    tagLUR *lur;                                   // 0x40
    void *field_44;                                // 0x44
    void *field_48;                                // 0x48
    unsigned char flags_4c;                        // 0x4c
};

struct tagLUR {
    char field_0[0x38];
    Tuple *field_38;                               // 0x38
    Tuple *field_40;                               // 0x40
    Tuple *field_44;                               // 0x44
};

// One product of a disambiguated address: multiplier (a symbol, a constant or both) * sym.
struct tagTERM {
    tagSYM *multiplierSym;                         // 0
    int field_4;
    __int64 multiplier;                            // 8
    tagSYM *sym;                                   // 0x10
    int field_14;
    __int64 offset;                                // 0x18
    Tuple *base;                                   // 0x20
    int field_24;
};

// Generic singly-linked chain node used for nested-pointer walks.
struct ChainNode {
    void *field_0;
    ChainNode *next;                               // 0x4
    char field_8[0x28];                            // 0x8
    void *field_30;                                // 0x30
};

unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit);
tagSYMBOL *__fastcall newlabel();
int __fastcall LurContainedInNests(tagLOOP *inner, tagLOOP *outer);
int __fastcall LurContainedInLoop(tagLOOP *loop, Tuple *t);
int __fastcall LgIsParentLoop(tagLOOP *child, tagLOOP *parent);

// Globals addressed by their address when they have no usable public name.
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;                         // NoCodeGenPass
extern "C" const unsigned char g_10001a40[];       // RegAttrib
extern TupleType g_103e7fc4;
extern TupleType g_103e7fc8;
