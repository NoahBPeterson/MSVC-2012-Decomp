// Structures the loop unroller (lur.obj) reads. Offsets are from the code of 17.00.61030.
#pragma once
#include "block.h"
#include "loop.h"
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
