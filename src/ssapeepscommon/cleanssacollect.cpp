// build: ltcg /GS
// CleanSSA's walk that collects what each block defines: the definition made last in it for each tracked register, and
// the operand that belongs to each SSA definition number.
#include <intrin.h>
#include "accessors.h"

#pragma intrinsic(_BitScanForward)

// The 32 registers that CleanSSA tracks, and the flags register.
enum { TRACKED_REGS = 33, REG_COUNT = 0x160 };

// Tuple::kind
enum { KIND_REG = 1, KIND_REGSET = 0x0a, KIND_CALL = 0x14 };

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
    unsigned __int64 bits;          // 0x04
    tagSBV *next;                   // 0x0c
};

// A walk over a list: the word it is in, and the bits of it that are still to come.
struct tagSBVNEXTPOS {
    tagSBV *node;                   // 0x00
    unsigned __int64 remaining;     // 0x04
};
#pragma pack(pop)

struct tagBV {
    union {                         // 0x00
        unsigned __int64 *words;
        tagSBV *head;
    };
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
    Tuple **operands;               // 0x11cd0: per SSA definition, its operand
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
CHECKED_READ(reg)
CHECKED_READ(root)

static __forceinline ThreadState8 &StateRef()
{
    ThreadState8 &state = tls_0.state;
    return state;
}

static __forceinline ThreadState8 *State()
{
    ThreadState8 *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

static __forceinline unsigned char TrackedBit(ThreadState8 &state, unsigned long bit)
{
    if (state.trackedRegs->words[bit >> 6] & BIT_masks[bit & 63])
        return 1;
    return 0;
}

static __forceinline int IsTracked(ThreadState8 &state, unsigned number)
{
    if (number >= REG_COUNT)
        return 0;
    unsigned char hit = TrackedBit(state, number);
    __assume(number < REG_COUNT);       // keeps the result apart: the caller tests it again
    return hit;
}

// Stand-in with the body of SbvNextEx (bitvect.obj): the whole program's build sees that it does not keep `pos`.
__declspec(noinline) unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos)
{
    if (bv) {
        pos->node = bv->head;
        if (pos->node)
            pos->remaining = pos->node->bits;
        else
            pos->remaining = 0;
    } else if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long low = (unsigned long)pos->remaining;
    unsigned long base, word, bit;
    if (low) {
        base = 0;
        word = low;
    } else {
        base = 32;
        word = (unsigned long)(pos->remaining >> 32);
    }
    if (!_BitScanForward(&bit, word))
        return ~0UL;
    unsigned long index = pos->node->firstBit + bit + base;
    pos->remaining &= BIT_clear_masks[index & 63];
    return index;
}

// SbvNextEx when the caller passes no new set: the original has this part of it inline.
static __forceinline unsigned long SbvNextRest(tagSBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        if (!pos->node || !(pos->node = pos->node->next))
            return ~0UL;
        pos->remaining = pos->node->bits;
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

static __forceinline int IsRegister(Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsMemRef(Tuple *t)
{
    int mask = (1 << t->kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// Whether SSA numbers the operand (a register, a symbol, or a memory reference).
static __forceinline bool HasSsaDef(Tuple *t)
{
    return (IsRegister(t) || IsMemRef(t)) && !IsFixedReg(t) && t->prev;
}

// The same question, asked with one mask.
static __forceinline bool HasSsaDefNumber(Tuple *t)
{
    return ((1 << Read_kind(t)) & 0x66) && !IsFixedReg(t) && t->prev;
}

// An instruction after which no register has a known value.
static __forceinline bool ClobbersAll(Tuple *t)
{
    return (t->kind == KIND_CALL && t->opcode != 0x577) || t->opcode == 0x548;
}

void __fastcall CleanSsaMdUpdateSets(Tuple *);

// Record in the tables which definition each block makes of each tracked register: its number, or -1 when it has none.
// @ 0x100671c0 forced lines docs/forced/100671c0.txt
void __fastcall CleanSsaCollectLocalInfo(tagFUNC *func)
{
    for (tagBLOCK *block = func->blocks->first; block; block = block->next) {
        unsigned number = block->number;
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (!(t->flags & 1))
                continue;
            CleanSsaMdUpdateSets(t);
            if (ClobbersAll(t)) {
                for (int i = 0; i < TRACKED_REGS; ++i)
                    StateRef().made[i][number] = ~0u;
                continue;
            }
            for (Tuple *op = t->dst; op; op = op->next) {
                if (HasSsaDef(op))
                    State()->operands[op->field_14 >> 2] = op;
                if (IsReg(op) &&
                    IsTracked(tls_0.state, op->reg->root->number)) {
                    int index = tls_0.state.trackedIndex[Read_root(op->reg)->number];
                    if (HasSsaDefNumber(op))
                        tls_0.state.made[index][number] = op->field_14 >> 2;
                    else
                        tls_0.state.made[index][number] = ~0u;
                } else if (op->kind == KIND_REGSET) {
                    tagSBVNEXTPOS pos;
                    for (unsigned long reg = SbvNextEx(op->regSet, &pos); reg != ~0UL;
                         reg = SbvNextRest(&pos)) {
                        unsigned root = State()->registers[reg].root->number;
                        if (IsTracked(*State(), State()->registers[root].root->number))
                            State()->made[State()->trackedIndex[root]][number] = ~0u;
                    }
                }
            }
        }
    }
}
