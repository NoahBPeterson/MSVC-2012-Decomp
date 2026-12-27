// The old (2005/2008) register allocator as its main passes see it: choosing a register, the colouring loop and the
// spill costs. The offsets are read off the code of 17.00.61030.
#pragma once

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

class TupleType {
public:
    unsigned bits;                                      // 0x00
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    static unsigned char __fastcall EquivType(const TupleType &a, const TupleType &b);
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
struct tagSYM {
    int field_0;                                        // 0x00
    tagSYM *variable;                                    // 0x04  the variable it stands for; its first word is the type
    unsigned char kind;                                 // 0x08
    unsigned char flags;                                // 0x09  GlobregFlags
    unsigned char marks;                                // 0x0a  GlobregMarks
    unsigned char field_b;                              // 0x0b
    tagSYM *base;                                       // 0x0c  the register or variable this one is a part of
    int priority;                                       // 0x10  the order of colouring: the highest first
    tagSYM *phys;                                       // 0x14  the register chosen, or 0
    tagSYM *nextList;                                   // 0x18
    union {
        tagSYM *prevList;                               // 0x1c  while on the ordered list
        int blockWeight;                                // 0x1c  before that: what Spillcosts adds to the priority
    };
    unsigned long regno;                                // 0x20
    tagBV *available;                                   // 0x24  the physical registers it may still get
    int field_28;                                       // 0x28
    tagBLOCK *firstBlock;                               // 0x2c
    tagBLOCK *lastBlock;                                // 0x30
    tagSYM *classNext;                                  // 0x34
    union {
        unsigned char storeCount;                       // 0x38  globreg: how many stores
        unsigned long *pogoBit;                         // 0x38  variable: its bit in the block's set
    };
    tagPref *prefs;                                     // 0x3c
    Tuple *def;                                         // 0x40
    int benefit;                                        // 0x44
    char pad_48[0x1c];                                  // 0x48..0x63

    void CountStore() { unsigned char &count = storeCount; count++; }
};

class Tuple {
public:
    int field_0;                                        // 0x00
    Tuple *next;                                        // 0x04
    int opcode;                                         // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d  1: an instruction
    unsigned short field_e;                             // 0x0e
    TupleType type;                                     // 0x10
    int field_14;                                       // 0x14
    Tuple *prev;                                        // 0x18
    unsigned flags2;                                    // 0x1c
    int field_20;                                       // 0x20
    union {
        tagSYM *sym;                                    // 0x24  operand: the variable
        tagBV *killed;                                  // 0x24  operand of kind 10: the registers it destroys
        unsigned char condition;                        // 0x24  instruction
    };
    tagSYM *reg;                                        // 0x28
    int field_2c;                                       // 0x2c
    union {
        Tuple *src;                                     // 0x30  instruction
        Tuple *index;                                   // 0x30  operand of kind 5
    };
    Tuple *dst;                                         // 0x34

    static int __fastcall CmpInstrs(Tuple *a, Tuple *b);
    static void __fastcall Free(Tuple *t);
};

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

// The allocator's part of the thread's state. The struct starts at offset 8 of the thread's block.
struct CContext {
    char pad_8[0xca00];
    void *freeBlockLists;                               // 0xca08
    void *freeDefLists;                                 // 0xca0c
    void *freeGlobLists;                                // 0xca10
    void *freeComponents;                               // 0xca14
    int blockCount;                                     // 0xca18
    tagBV *newSplits;                                   // 0xca1c  split by InsertSplitPoints, still to be processed
    tagSYM *globregs[0x400];                            // 0xca20  hash table by number
    tagSYM *uncoloured;                                 // 0xda20  what is left to colour, highest priority first
    int nothingToColour;                                // 0xda24
    tagBV *wantSameReg;                                 // 0xda28  the values that want the register chosen next
    tagDEFLIST *lastUseCopies;                          // 0xda2c  copies that end a value there
    char pad_da30[0x2d8];
    int favorSpeed;                                     // 0xdd08  compile for speed, not for size
    char pad_dd0c[0x1f4];
    tagBV *globregsOfClass[8];                          // 0xdf00  the values to colour
    char pad_df20[0x281c];
    int pogoMode;                                       // 0x1073c  2: block counts come from the profile
    char pad_10740[0xcb4];
    tagSYM *regTable;                                   // 0x113f4  the physical registers
    char pad_113f8[0x1e8];
    tagBV *regSet[8];                                   // 0x115e0  by class: its registers
    char pad_11600[0x4c];
    int regCount[8];                                    // 0x1164c  by class: how many it has
    unsigned long *regOrder[8];                         // 0x1166c  by class: its registers in order of preference, 0 at the end
};
extern __declspec(thread) CContext tlsContext;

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
