// The old (2005/2008) register allocator as its main passes see it: choosing a register, the colouring loop and the
// spill costs. The offsets are read off the code of 17.00.61030.
#pragma once
#include "symbol.h"
#include "context.h"

struct tagSYM;
struct tagBLOCK;
struct tagBLOCKLIST;
class Tuple;

enum GLOBREGLASS_ENUM { GLOBREGLASS_I = 0, GLOBREGLASS_F = 1 };
enum tagMEMPOOL { MEMPOOL_COLOR = 8, MEMPOOL_COLOR_BV = 9, MEMPOOL_15 = 15 };

// A sparse bit vector: a sorted list of 64-bit words, and the pool its nodes come from.
struct tagBV {
    void *head;                                         // 0x00  0: no bit is set
    unsigned char pool;                                 // 0x04
};


// A register that would suit a value, and how often something asked for it.
struct tagPref {
    tagPref *next;                                      // 0x00
    tagSYM *reg;                                        // 0x04
    int count;                                          // 0x08
};

enum SymKind { SYM_PHYSREG = 1, SYM_GLOBREG = 2, SYM_KIND_3 = 3, SYM_CONST = 0xd };

enum GlobregFlags {
    GLOBREG_CANDIDATE = 1,                              // not coloured yet, takes part in this round
    GLOBREG_SPLIT = 2,
    GLOBREG_HAS_REFS = 4,                               // a load or store of it has been counted
    GLOBREG_NO_RECALC = 8                               // its definitions differ: cannot be computed again
};
enum GlobregMarks {
    MARK_AIRLOCK = 1,
    MARK_IN_REF_LIST = 8,                               // on Spillcosts' list of the block's referenced values
    MARK_REFERENCED = 0x10                              // loaded or stored in the block
};

// A value the allocator colours (a globreg), or a physical register, or a variable.


struct PogoBlockSets {
    char pad_0[0x38];
    tagBV *stored;                                      // 0x38
};

struct tagBLOCK {
    tagBLOCK *next;                                     // 0x00
    int field_4;                                        // 0x04
    tagBLOCKLIST *preds;                                // 0x08
    char pad_c[0x10];                                   // 0x0c..0x1b
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
    char pad_24[0x1c];                                  // 0x24..0x3f
    tagBV *physIn;                                      // 0x40  physical registers live at the top
    tagBV *physOut;                                     // 0x44
    tagBV *liveIn;                                      // 0x48  globregs live at the top
    tagBV *liveOut;                                     // 0x4c
    tagBV *touched;                                     // 0x50  globregs live anywhere in the block
    tagBV *physTouched;                                 // 0x54
    char pad_58[0x54];                                  // 0x58..0xab
    PogoBlockSets *pogoSets;                            // 0xac
    char pad_b0[0xe];                                   // 0xb0..0xbd
    unsigned char loopDepthScale;                       // 0xbe  log2 of the static weight
    char pad_bf[0x11];                                  // 0xbf..0xcf
    __int64 count;                                      // 0xd0  the profile's execution count
};

struct tagBLOCKLIST {
    int field_0;                                        // 0x00
    tagBLOCKLIST *next;                                 // 0x04
    tagBLOCK *block;                                    // 0x08
};

struct tagFUNC {
    char pad_0[8];
    tagBLOCK **blocks;                                  // 0x08
};

struct tagDEFLIST {
    tagDEFLIST *next;                                   // 0x00
    Tuple *tuple;                                       // 0x04
};

extern const int RegClass[];                            // by base type

void __declspec(noreturn) __fastcall assert(const unsigned short *text, int line);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvFree(tagBV *bv);
void __fastcall SbvFreeList(tagBV *bv);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
unsigned long __fastcall SbvNext(tagBV *bv);            // 0: go on with the vector of the last call
unsigned long __fastcall SbvCount(tagBV *bv);
unsigned char __fastcall SbvCmp(tagBV *a, tagBV *b);
unsigned char __fastcall SbvAnyCommon(tagBV *a, tagBV *b);
void __fastcall SbvCopy(tagBV *to, tagBV *from);
void __fastcall SbvAnd(tagBV *to, tagBV *from);
void __fastcall SbvOr(tagBV *to, tagBV *from);
void __fastcall SbvMinus(tagBV *to, tagBV *from);
tagBV *__fastcall SbvCreateFrom(tagBV *from);
tagSYM *__fastcall ColGetGlobreg(unsigned long regno);
void __fastcall AddPref(tagSYM *sym, tagSYM *reg);
