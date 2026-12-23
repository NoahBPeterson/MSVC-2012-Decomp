// Whether a physical register is free over all of the ranges of a region.
// (Which registers a region may use is in physreguseable.cpp, the choice among them in physregchoice.cpp.)
#include "tuple.h"

// A candidate or a physical register. Registers that share bits hang on one chain from the widest of them.
struct tagSYM {
    TupleType type;                                 // the low 12 bits: its size
    char pad_4[8];
    tagSYM *widest;                                 // 0xc
    tagSYM *nextAlias;                              // 0x10
    char pad_14[0xc];
    unsigned index;                                 // 0x20
    int size;                                       // 0x24
    int offset;                                     // 0x28
    char pad_2c[8];
    tagSYM *nextPreferred;                          // 0x34
    char pad_38[0xc];
    char pad_44[0x20];
};

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    tagNCOLTUPRGN *prev;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                                    // 0x4
    char pad_8[0x30];
    tagSYM *window;                                 // 0x38, the register this lifetime has a window of its own on
};

struct AllocatorState {
    char pad_8[0xdcf4 - 8];
    int field_dcf4;
    char pad_dcf8[0xf650 - 0xdcf8];
    unsigned *blockOf;                            // 0xf650
    Tuple **tuples;
    char pad_f658[4];
    tagNCOLTUPRGN **avail;                        // one free-range link per block and register
    char pad_f660[0x30];
    unsigned blockCount;
    char pad_f694[0xc];
    tagNCOLTUPRGN **windows;                      // ranges preferred by other candidates
    char pad_f6a4[0x113f4 - 0xf6a4];
    tagSYM *physregs;
};
struct ThreadBlock {
    char pad_0[8];
    AllocatorState state;
};
extern __declspec(thread) ThreadBlock tls_0;
// The availability test uses the tuple table through the state pointer.
static __forceinline Tuple *TupleAt(unsigned position)
{
    AllocatorState *state = &tls_0.state;
    __assume(state != 0);
    return state->tuples[position];
}

int NColDetermineCovered(tagNCOLTUPRGN *, tagNCOLTUPRGN *, tagNCOLLIFETIME *, tagSYM *);
int NColPhysregInOprList(Tuple *, unsigned, tagSYM *);
int NColIsNoLoadDef(tagNCOLLIFETIME *, unsigned);

static __forceinline int CanUseAtStart(unsigned position, tagSYM *reg, tagNCOLLIFETIME *life)
{
    Tuple *t = TupleAt(position);
    if (!(t->flags & TUPLE_IS_INSTR))
        return 1;
    if (!Tuple::FindSrcSym(t, life->sym) && NColIsNoLoadDef(life, position))
        return 1;
    if (NColPhysregInOprList(t->src, position, reg))
        return 0;
    return 1;
}
static __forceinline int CanUseAtEnd(unsigned position, tagSYM *reg, tagNCOLLIFETIME *life)
{
    Tuple *t = TupleAt(position);
    if (!(t->flags & TUPLE_IS_INSTR))
        return 1;
    if (!NColPhysregInOprList(t->dst, position, reg))
        return 1;
    if (Tuple::FindDstSym(t, life->sym))
        return 0;
    return 1;
}

// Whether each of the ranges lies within one of the register's free ranges.
// life: 0 when the instructions at the ends do not matter.
static __forceinline int Covered(tagNCOLTUPRGN *range, tagNCOLTUPRGN *avail, tagNCOLLIFETIME *life, tagSYM *reg)
{
    for (; range; range = range->next) {
        unsigned start = range->start;
        unsigned end = range->end;
        for (;; avail = avail->next) {
            if (avail->start > end)
                return 0;
            if (avail->start >= start || (start >= avail->start && start <= avail->end))
                break;
        }
        for (; avail->start <= end; avail = avail->next) {
            unsigned from = avail->start;
            // Two tests, not one ||: the lower bound is checked before avail->end is loaded.
            if (start < from)
                return 0;
            unsigned to = avail->end;
            if (end > to)
                return 0;
            if (start == from && life && !CanUseAtStart(from, reg, life))
                return 0;
            if (to == end && life && !CanUseAtEnd(to, reg, life))
                return 0;
            if (to >= end)
                break;
        }
    }
    return 1;
}

// @ 0x1018f620 forced 0,27,28,30,31,1,2,3,4,5,25,7,8,9,10,11,12,13,15,16,23,26,6,17,18,19,20,21,22,14,29,24; frame align pad
int NColDetermineCovered(tagNCOLTUPRGN *range, tagNCOLTUPRGN *avail, tagNCOLLIFETIME *life, tagSYM *reg)
{
    return Covered(range, avail, life, reg);
}
