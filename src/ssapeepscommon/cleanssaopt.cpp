// build: ltcg /GS
// CleanSSA's walk that rewrites the uses of the tracked registers: in each block the instructions take the values that
// their operands have there, and the block's own definitions replace those that reached its start.
#include <intrin.h>
#include "accessors.h"

#pragma intrinsic(_BitScanForward)

// The 32 registers that CleanSSA tracks, and the flags register.
enum { TRACKED_REGS = 33, REG_COUNT = 0x160 };

// Tuple::kind
enum { KIND_REG = 1, KIND_SYM = 2, KIND_CONST = 7, KIND_REGSET = 0x0a, KIND_CALL = 0x14 };

struct tagSYM {
    char pad_0[8];
    unsigned char kind;             // 0x08
    char pad_9[3];
    tagSYM *root;                   // 0x0c: the register that contains this one
    char pad_10[0x20 - 0x10];       // 0x10
    unsigned number;                // 0x20
    char pad_24[0x64 - 0x24];       // 0x24
};

struct tagBV;

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d: 1 for an instruction
    char pad_e[0x14 - 0x0e];        // 0x0e
    unsigned field_14;              // 0x14: the SSA definition number from bit 2 on
    Tuple *prev;                    // 0x18: of an operand, its instruction
    char pad_1c[0x24 - 0x1c];       // 0x1c
    tagBV *regSet;                  // 0x24
    tagSYM *reg;                    // 0x28
    char pad_2c[0x30 - 0x2c];       // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

// A set of register numbers: a sorted list of 64-bit words, or a flat array.
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;         // 0x00
    union {
        unsigned __int64 bits;      // 0x04
        unsigned long halves[2];
    };
    tagSBV *next;                   // 0x0c
};

// A walk over a list: the word it is in, and the bits of it that are still to come.
struct tagSBVNEXTPOS {
    tagSBV *node;                   // 0x00
    union {
        unsigned __int64 remaining; // 0x04
        unsigned long halves[2];
    };
};
#pragma pack(pop)

struct tagBV {
    unsigned __int64 *words;        // 0x00
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    char pad_4[0x1c - 0x04];        // 0x04
    Tuple *first;                   // 0x1c: tuple list head (a sentinel)
    Tuple *last;                    // 0x20: last tuple
    char pad_24[0xb8 - 0x24];       // 0x24
    unsigned number;                // 0xb8
};

struct BlockList { tagBLOCK *first; };

struct tagFUNC {
    char pad_0[8];                  // 0x00
    BlockList *blocks;              // 0x08
};

// The thread's state from offset 8 on.
struct ThreadState8 {
    char pad_8[0x113f4 - 0x08];
    tagSYM *registers;              // 0x113f4
    char pad_113f8[0x11ccc - 0x113f8];
    tagBV *trackedRegs;             // 0x11ccc
    char pad_11cd0[4];              // 0x11cd0
    int trackedIndex[REG_COUNT];    // 0x11cd4: index of a tracked register
    unsigned *made[TRACKED_REGS];   // 0x12254: per block, the definition made in it
    unsigned *atStart[TRACKED_REGS];    // 0x122d8: per block, the one that reaches its start
};

struct ThreadBlock {
    int field_0;
    int field_4;
    ThreadState8 state;             // 0x08
};
__declspec(thread) ThreadBlock tls_0;

extern const unsigned long RegAttrib[];
extern const unsigned __int64 BIT_masks[];
extern const unsigned __int64 BIT_clear_masks[];

CHECKED_READ(kind)
CHECKED_READ(opcode)
CHECKED_READ(reg)
CHECKED_READ(root)

static __forceinline ThreadState8 &State()
{
    ThreadState8 &state = tls_0.state;
    return state;
}

static __forceinline unsigned char TrackedBit(unsigned long bit)
{
    if (State().trackedRegs->words[bit >> 6] & BIT_masks[bit & 63])
        return 1;
    return 0;
}

static __forceinline int IsTracked(unsigned number)
{
    if (number >= REG_COUNT)
        return 0;
    unsigned char hit = TrackedBit(number);
    __assume(number < REG_COUNT);       // keeps the result apart: the caller tests it again
    return hit;
}

unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);

// SbvNextEx when the caller passes no new set: the original has this part of it inline.
static __forceinline unsigned long SbvNextRest(tagSBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        if (!pos->node || !(pos->node = pos->node->next))
            return ~0UL;
        // Both halves are read before the first is stored.
        unsigned long high = pos->node->halves[1];
        unsigned long low = pos->node->halves[0];
        pos->halves[0] = low;
        pos->halves[1] = high;
    }
    unsigned long word;
    unsigned long base;
    if ((unsigned long)pos->remaining) {
        base = 0;
        word = (unsigned long)pos->remaining;
    } else {
        base = 32;
        word = (unsigned long)(pos->remaining >> 32);
    }
    unsigned long offset;
    unsigned long bit;
    if (!_BitScanForward(&offset, word)) {
        bit = ~0UL;
    } else {
        offset += base;
        bit = pos->node->firstBit + offset;
        pos->remaining &= BIT_clear_masks[bit & 63];
    }
    return bit;
}

static __forceinline bool IsReg(Tuple *t)
{
    return Read_kind(t) == KIND_REG && Read_reg(t) && Read_kind(Read_reg(t)) == Read_kind(t);
}

static __forceinline bool IsFixedReg(Tuple *t)
{
    return Read_kind(t) == KIND_REG && Read_reg(t) && Read_reg(t)->kind == KIND_REG &&
           (RegAttrib[Read_reg(t)->number] & 4);
}

// Whether the operand (a register, a symbol, or a memory reference) has an SSA definition number.
static __forceinline bool HasSsaDefNumber(Tuple *t)
{
    return ((1 << Read_kind(t)) & 0x66) && !IsFixedReg(t) && t->prev;
}

static __forceinline bool IsSkipped(Tuple *t)
{
    switch (Read_opcode(t)) {
    case 0x529:
    case 0x52a:
    case 0x53f:
    case 0x540:
        return true;
    }
    return false;
}

// An instruction after which no register has a known value.
static __forceinline bool ClobbersAll(Tuple *t)
{
    return (t->kind == KIND_CALL && t->opcode != 0x577) || t->opcode == 0x548;
}

int __fastcall CleanSsaMdIsRedundantLoad(Tuple *, tagBLOCK *, unsigned *);
int __fastcall CleanSsaMdSubstConst(Tuple *, tagBLOCK *, Tuple *, unsigned *);
int __fastcall CleanSsaMdSubstMem(Tuple *, tagBLOCK *, Tuple *, unsigned *);

// Rewrite the uses of each block with the definitions that reach them, which start as the table's and follow the
// block's own instructions.
// @ 0x1013ebb0 forced lines docs/forced/1013ebb0.txt
void __fastcall CleanSsaOpt(tagFUNC *func)
{
    for (tagBLOCK *block = func->blocks->first; block; block = block->next) {
        unsigned current[TRACKED_REGS];
        unsigned number = block->number;
        for (int i = 0; i < TRACKED_REGS; ++i)
            current[i] = State().atStart[i][number];
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (!(t->flags & 1))
                continue;
            if (!IsSkipped(t) && !CleanSsaMdIsRedundantLoad(t, block, current)) {
                for (Tuple *src = t->src; src; src = src->next) {
                    int changed;
                    if (src->kind == KIND_CONST)
                        changed = CleanSsaMdSubstConst(t, block, src, current);
                    else if (src->kind == KIND_SYM)
                        changed = CleanSsaMdSubstMem(t, block, src, current);
                    else
                        continue;
                    if (changed)
                        break;
                }
            }
            if (ClobbersAll(t)) {
                for (int i = 0; i < TRACKED_REGS; ++i)
                    current[i] = ~0u;
                continue;
            }
            for (Tuple *op = t->dst; op; op = op->next) {
                if (IsReg(op) &&
                    IsTracked(op->reg->root->number)) {
                    int index = State().trackedIndex[Read_root(op->reg)->number];
                    if (HasSsaDefNumber(op))
                        current[index] = op->field_14 >> 2;
                    else
                        current[index] = ~0u;
                } else if (op->kind == KIND_REGSET) {
                    tagSBVNEXTPOS pos;
                    for (unsigned long reg = SbvNextEx(op->regSet, &pos); reg != ~0UL;
                         reg = SbvNextRest(&pos)) {
                        unsigned root = State().registers[reg].root->number;
                        if (IsTracked(State().registers[root].root->number))
                            current[State().trackedIndex[root]] = ~0u;
                    }
                }
            }
        }
    }
}
