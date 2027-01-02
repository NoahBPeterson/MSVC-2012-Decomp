// Types that the SSA alias analysis files share (core.cpp, alias.cpp and the two *_ltcg.cpp next to them).
// Offsets are read off the code of 17.00.61030.
#pragma once
#include "symbol.h"

enum tagMEMPOOL { MEMPOOL_NONE = 0, MEMPOOL_18 = 0x18 };
enum SSACLASS { SSACLASS_ALIASED = 1, SSACLASS_2 = 2, SSACLASS_UNALIASED = 3 };
enum SSA_CONTEXT { SSA_CONTEXT_1 = 1, SSA_CONTEXT_2 = 2 };

struct tagSYM;
struct tagBLOCK;




struct tagARC {
    tagARC *nextOut;                                // 0x00
    tagARC *nextIn;                                 // 0x04
    tagBLOCK *source;                               // 0x08
    tagBLOCK *destination;                          // 0x0c
};

struct tagBLOCK {
    tagBLOCK *next;                                 // 0x00
    tagBLOCK *prev;                                 // 0x04
    tagARC *incoming;                               // 0x08
    tagARC *outgoing;                               // 0x0c
    char pad_10[0x1c - 0x10];
    Tuple *first;                                   // 0x1c
    Tuple *last;                                    // 0x20
    char pad_24[0x84 - 0x24];
    int field_84, field_88, field_8c, field_90;     // 0x84
    char pad_94[0xb8 - 0x94];
    int number;                                     // 0xb8
    char pad_bc[0xc8 - 0xbc];
    int field_c8;                                   // 0xc8
};

struct tagSYMBOL;
struct tagFLOWGRAPH { tagBLOCK *head; tagBLOCK *tail; };
struct tagFUNC {
    tagSYMBOL *symbol;                              // 0x00
    int field_4;
    tagFLOWGRAPH *blocks;                           // 0x08
};

// One definition on a rename stack.
struct tagOPTRENAME {
    int state;                                      // 0x00
    int field_4;                                    // 0x04
    Tuple *def;                                     // 0x08
    int field_c;                                    // 0x0c
    int field_10;                                   // 0x10
    int field_14;                                   // 0x14
    tagOPTRENAME *below;                            // 0x18
    tagOPTRENAME *next;                             // 0x1c
    tagOPTRENAME *associate;                        // 0x20
};

struct tagSBV;
struct tagBV { tagSBV *head; unsigned char pool; };

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

extern const unsigned long RegAttrib[];             // bit 2: a register that is never renamed

// Whether the leaf is a fixed register that is never renamed.
static __forceinline bool IsFixedReg(Tuple *leaf)
{
    return leaf->kind == 1 && leaf->reg && leaf->reg->kind == 1 && RegAttrib[leaf->reg->number] & 4;
}

// Whether the leaf's kind is one of the set; the mask is a value of its own in the original.
static __forceinline int KindIn(Tuple *leaf, int set)
{
    int mask = (1 << leaf->kind) & set;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsTracked(Tuple *leaf)
{
    return 1 << leaf->kind & 0x66 && !IsFixedReg(leaf);
}
