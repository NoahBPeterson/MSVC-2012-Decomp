// What the functions that split a loop for the vectoriser share: the tuples, the record of a counted loop and the
// blocks it stands in. Offsets are read off the code of 17.00.61030.
#pragma once
#include "symbol.h"

struct tagBLOCK;
struct tagSYM;
struct LoopInfo;
enum tagMEMPOOL { MEMPOOL_0 = 0, MEMPOOL_LOOP_BV = 0x21 };
enum TyBaseType { TY_2 = 2 };
enum TyFEAlign { TYFE_DEFAULT = 0 };

enum {                                  // Tuple::opcode
    OP_CODE_ADDRESS = 0x505, OP_CONVERT = 0x50d, OP_ASSIGN = 0x510, OP_ADD = 0x52c, OP_SUB = 0x52d, OP_MUL = 0x52e,
    OP_DIV = 0x535, OP_COMPARE = 0x53d, OP_CALL = 0x545, OP_BRANCH = 0x546
};


struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                     // 0x20
};
struct tagFLOWGRAPH;
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;                // 8
};


struct SymBase {
    int field_0;
    tagSYMBOL *symbol;                  // 4
    int field_8;
    int field_c;
    tagSYM *next;                       // 0x10: more than one symbol shares the storage
};


// A statement of a loop is a basic block here.
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    char field_8[0x14];
    Tuple *first;                       // 0x1c: its marker
    Tuple *last;                        // 0x20
};

struct LoopCounts {                     // what the profile says
    char field_0[0x15];
    unsigned char field_15;
    unsigned char flags;                // 0x16; 0x10: the counts are known
    char field_17[9];
    __int64 count;                      // 0x20
    __int64 entries;                    // 0x28
    char field_30[0x20];
};

// The record behind a DO loop's tuple.
struct LoopInfo {
    Tuple *lower;                       // 0
    Tuple *upper;                       // 4
    Tuple *upperDef;                    // 8
    Tuple *divisor;                     // 0xc
    Tuple *tripCount;                   // 0x10
    Tuple *field_14;
    Tuple *scalarCount;                 // 0x18
    Tuple *stride;                      // 0x1c
    Tuple *iv;                          // 0x20
    Tuple *body;                        // 0x24: the marker of the first statement
    Tuple *entry;                       // 0x28
    Tuple *exit;                        // 0x2c
    int field_30;
    int level;                          // 0x34
    bool field_38;
    unsigned char condition;            // 0x39
    char field_3a[2];
    TupleType type;                     // 0x3c
    int field_40;
    bool field_44;
    char field_45[0xf];
    Tuple *bodyEnd;                     // 0x54
    Tuple *entryEnd;                    // 0x58
    Tuple *exitEnd;                     // 0x5c
    char field_60[0xc];
    Tuple *sibling;                     // 0x6c
    Tuple *outer;                       // 0x70
    int field_74;
    Tuple *origin;                      // 0x78: where new instructions take their line and region from
    int field_7c;
    Tuple *field_80;
    int field_84;
    Tuple *field_88;
    int field_8c;
    Tuple *field_90;
    char field_94[0x24];
    LoopCounts *branchCounts;           // 0xb8
    LoopCounts *counts;                 // 0xbc
};

static __forceinline LoopInfo *InfoOf(Tuple *loop) { __assume(loop != 0); return (LoopInfo *)loop->loop; }

tagBLOCK *VNF_InsertStmtBlock(tagFUNC *func, tagBLOCK *after, Tuple *first);
Tuple *VNF_GenerateTripCount(Tuple *loop, TupleType type, bool, Tuple *where);
