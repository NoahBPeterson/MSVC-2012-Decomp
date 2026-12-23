// Which physical registers a region may use, and whether one of them is free over all of its ranges.
// (The choice among them, NColDeterminePhysregAvail, is in physregchoice.cpp.)
#include "tuple.h"

typedef unsigned __int64 BitWord;

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;                                   // 0x4
    tagSBV *next;                                   // 0xc
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    signed char pool;                               // 0x4
};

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
    tagBV *avoid;                                   // 0x44, registers that make a longer encoding
    char pad_48[0x1c];
};

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;                              // 0x4
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    tagNCOLTUPRGN *prev;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};
struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad_4[0xc];
    tagNCOLTUPRGN *ranges;                          // 0x10
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    tagNCOLTUPNUMLIST *uses;                        // 0x18
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                                    // 0x4
    char pad_8[0x30];
    tagSYM *window;                                 // 0x38, the register this lifetime has a window of its own on
};

struct tagREGION {
    int field_0;
    unsigned kind;                                  // 0x4
};
struct Function {
    char pad_0[0x80];
    int field_80;                                   // differs from field_84 when the frame is aligned at run time
    int field_84;
    char pad_88[0x5c];
    unsigned flags;                                 // 0xe4
};
enum { NUM_REGS = 364 };

struct AllocatorState {
    char pad_8[0xdccc - 8];
    Function *function;
    char pad_dcd0[0x24];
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

tagBV *NColMdGetInitialRegisters(TupleType);
void NColMdAddToPreferences(Tuple *, Tuple *, tagBV *);
int NColMdIsCopyInstr(Tuple *);
Tuple *NColMdLeaPref(Tuple *);
tagSYM *NColAddToPreferences(Tuple *, unsigned, tagBV *, tagSYM *, int);
tagREGION *RgnFindContainingFunclet(tagREGION *);
void SbvClrBit(tagBV *, unsigned long);
int NColDetermineCovered(tagNCOLTUPRGN *, tagNCOLTUPRGN *, tagNCOLLIFETIME *, tagSYM *);
int NColPhysregInOprList(Tuple *, unsigned, tagSYM *);
int NColIsNoLoadDef(tagNCOLLIFETIME *, unsigned);

static __forceinline int ExtentsOverlap(tagSYM *a, tagSYM *b)
{
    return a == b || (a->offset < b->size + b->offset && b->offset < a->size + a->offset);
}

// r13 holds the aligned frame in a funclet, so it is not free there in any of its widths.
static __forceinline void TrimUseable(tagBV *useable, Tuple *t)
{
    Function *f = tls_0.state.function;
    if (f->field_84 == f->field_80)
        return;
    if (!(f->flags & 0x80000)) {
        unsigned kind = RgnFindContainingFunclet((tagREGION *)t->block)->kind;
        if (kind != 5 && kind != 6 && kind != 7 && kind != 8)
            return;
    }
    SbvClrBit(useable, tls_0.state.physregs[14].index);
    SbvClrBit(useable, tls_0.state.physregs[30].index);
    SbvClrBit(useable, tls_0.state.physregs[46].index);
    SbvClrBit(useable, tls_0.state.physregs[62].index);
}
void NColMdTrimUseableRegisters(tagBV *, Tuple *, Tuple *);

// The registers of the candidate's class that every definition and use of the region allows, and a list of those it
// would best get, so that a copy at its ends goes away. *conflict: the position that leaves no register.
// @ 0x10068d50 open 93% regalloc: definition loop now holds the state pointer, but the candidate set and both repeated-operand walks still spill differently
tagBV *NColDeterminePhysregUseable(tagNCOLREGION *region, tagSYM *sym, tagSYM **preferred, unsigned *conflict)
{
    tagSYM *prefs = 0;
    tagBV *useable = NColMdGetInitialRegisters(sym->type);
    unsigned last = 0;
    Tuple *opr;
    for (tagNCOLTUPNUMLIST *def = region->defs; def; def = def->next) {
        unsigned position = def->position;
        Tuple *t = TupleAt(position);
        if (position == last) {
            // The same instruction again: its next operand for the candidate.
            do
                opr = opr->next;
            while (opr->kind != KIND_REG || opr->sym->widest != sym);
        } else {
            opr = Tuple::FindDstSym(t, sym);
        }
        NColMdTrimUseableRegisters(useable, t, opr);
        if (!useable->head) {
            *conflict = position;
            return useable;
        }
        NColMdAddToPreferences(opr, t, useable);
        last = position;
    }

    last = 0;
    for (tagNCOLTUPNUMLIST *use = region->uses; use; use = use->next) {
        unsigned position = use->position;
        Tuple *t = tls_0.state.tuples[position];
        if (position == last) {
            do
                opr = opr->next;
            while (opr->kind != KIND_REG || opr->sym->widest != sym);
        } else {
            for (opr = t->src; opr; opr = opr->next)
                if (((1u << (opr->kind & 31)) & 6) &&
                    (opr->sym == sym || (opr->sym->widest == sym->widest && ExtentsOverlap(opr->sym, sym))))
                    break;
        }
        if (opr->ud_link) {
            Tuple *user = tls_0.state.tuples[(unsigned)opr->ud_link];
            NColMdTrimUseableRegisters(useable, user, opr);
            if (!useable->head) {
                *conflict = position;
                return useable;
            }
            NColMdAddToPreferences(opr, user, useable);
        } else {
            TrimUseable(useable, t);
            if (!useable->head) {
                *conflict = position;
                return useable;
            }
            NColMdAddToPreferences(opr, t, useable);
        }
        last = position;
    }

    if (last) {
        Tuple *t = tls_0.state.tuples[last];
        int copy = NColMdIsCopyInstr(t);
        if (copy || (t->opcode == 0x114 && (t->src->opcode == 0x4fe || t->src->opcode == 0x501)))
            prefs = NColAddToPreferences(t->dst, last, useable, 0, !copy);
    }
    for (tagNCOLTUPNUMLIST *def = region->defs; def; def = def->next) {
        Tuple *t = tls_0.state.tuples[def->position];
        if (NColMdIsCopyInstr(t)) {
            prefs = NColAddToPreferences(t->src, def->position, useable, prefs, 0);
        } else {
            Tuple *lea = t->opcode == 0x114 ? NColMdLeaPref(t) : 0;
            if (lea)
                prefs = NColAddToPreferences(lea, def->position, useable, prefs, 1);
        }
    }
    *preferred = prefs;
    return useable;
}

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
