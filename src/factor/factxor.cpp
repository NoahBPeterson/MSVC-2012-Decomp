// Two masks that complement each other (factor.obj). The operands of a sum, an or or an xor are (x & c) and (y & ~c):
// their bits do not overlap, and the expression becomes ((x ^ y) & c) ^ y. A mask applied before a shift is first
// pulled out through the shift, and pushed back down when nothing came of it.
#include "accessors.h"

CHECKED_READ(next)

class TupleType {
public:
    unsigned bits;                  // bits 12..16: the base type (2: unsigned integer)
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // +0x04
    unsigned long opcode;           // +0x08
    unsigned char kind;             // +0x0c: 7 for an integer constant
    char field_d[3];
    TupleType type;                 // +0x10
    char field_14[0x10];
    unsigned char field_24;         // +0x24 of an instruction
    char field_25[3];
    __int64 ival;                   // +0x28 of an integer constant
    Tuple *src;                     // +0x30

    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static void DetachInstrMemRefRegs(Tuple *t);
    static __int64 FixIval(__int64 value, TupleType type);
    static void Free(Tuple *t);
    // Accessors, inline as in the original (as src/optimize/tdcanon.cpp has them): read through get_ival, a shift
    // count's high half is stored, and the constants are read again after the FixIval call, as in the original.
    unsigned char get_kind() { return kind; }
    __int64 get_ival() { return ival; }
};

unsigned long MapOpcode(unsigned long opcode);
Tuple *OptPeeps(Tuple *t, Tuple *parent);
int OptIsPureTree(Tuple *t);
Tuple *OptDupPureTree(Tuple *t);
void FactPushDownMask(Tuple *expr, __int64 mask);
int FactPullMaskUp(Tuple *expr, __int64 *mask);

enum {
    OPSHL = 0x530,
    OPAND = 0x531,
    OPXOR = 0x533,
    OPSHR = 0x537,
};

#define IS_LEAF(t) ((1 << (t)->get_kind()) & 0xffe)   // kinds 1 to 11

extern __declspec(thread) char tls_8[];

// The thread's state, reached through its address (docs/codegen.md, "Thread-local state").
static inline char *State()
{
    char *state = tls_8;
    __assume(state != 0);
    return state;
}
#define TREE_CHANGED (*(int *)(State() + 0xf6e4))     // tls_f6ec: a rewrite changed the tree

static __forceinline int LeafMask(unsigned char kind)
{
    int mask = (1 << kind) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}

// FactXor's search and rewrite: a constant of a and one of b whose xor is all ones in expr's type. The smaller mask
// (unsigned) is kept; the value under the other one is used twice, so its operand has to be pure. Returns 1 when expr
// was rewritten. A function of its own only so that a failed purity test leaves both loops at once (no goto here);
// inlined, it gives the original's single body.
static __forceinline int MergeMasks(Tuple *expr, Tuple *a, Tuple *b)
{
    for (Tuple *ca = a->src; ca; ca = ca->next) {
        if (ca->get_kind() != 7)
            continue;
        for (Tuple *cb = b->src; cb; cb = cb->next) {
            if (cb->get_kind() != 7)
                continue;
            if ((ca->get_ival() ^ cb->get_ival()) != Tuple::FixIval(-1, expr->type))
                continue;
            int swap, pure;
            if ((unsigned __int64)ca->get_ival() < (unsigned __int64)cb->get_ival()) {
                swap = 1;
                pure = OptIsPureTree(b);
            } else {
                swap = 0;
                pure = OptIsPureTree(a);
            }
            if (!pure)
                return 0;
            TREE_CHANGED = 1;
            Tuple::UnlinkSrc(a, ca);
            Tuple *x = OptPeeps(a, expr);
            Tuple::UnlinkSrc(expr, x);
            Tuple::UnlinkSrc(b, cb);
            Tuple *y = OptPeeps(b, expr);
            Tuple::UnlinkSrc(expr, y);
            if (swap) {
                Tuple *t = ca;
                ca = cb;
                cb = t;
                t = x;
                x = y;
                y = t;
            }
            Tuple::Free(ca);
            Tuple *t = Tuple::MakeTmpBinary(OPXOR, expr->type, x, y, 0, 0);
            if (!LeafMask(t->get_kind())) {
                Tuple::DetachInstrMemRefRegs(t);
                t->field_24 = 2;
            }
            t = Tuple::MakeTmpBinary(OPAND, expr->type, t, cb, 0, 0);
            if (!LeafMask(t->get_kind())) {
                Tuple::DetachInstrMemRefRegs(t);
                t->field_24 = 2;
            }
            Tuple *copy = OptDupPureTree(x);
            t = Tuple::MakeTmpBinary(OPXOR, expr->type, t, copy, 0, 0);
            if (!IS_LEAF(t)) {
                Tuple::DetachInstrMemRefRegs(t);
                t->field_24 = 2;
            }
            Tuple::AppendSrc(expr, t);
            return 1;
        }
    }
    return 0;
}

// The second argument (the parent) is not read.
// @ 0x100af650 open 95% other: two of its three leaf tests use and where ours use test; with frame align pad and the block order 0,31,33,35,36,1,2,3,4,5,6,7,8,9,10,11,12,13,29,30,14,15,16,18,19,20,22,23,24,25,26,27,28,32,34,17,21 forced, two pairs of stack slots are swapped (expr and a, pulledB and swap) and two reloads come in the other order
int FactXor(Tuple *expr, Tuple *)
{
    Tuple *a = expr->src;
    Tuple *b = a->next;
    __int64 maskA, maskB;
    int pulledA = FactPullMaskUp(a, &maskA);
    int pulledB = FactPullMaskUp(b, &maskB);
    if (a->opcode == OPAND && b && b->opcode == OPAND && MergeMasks(expr, a, b))
        return 1;
    if (pulledA)
        FactPushDownMask(a, maskA);
    if (pulledB)
        FactPushDownMask(b, maskB);
    return 0;
}

// (z & m) << k becomes (z << k) & (m << k), and (z & m) >> k in an unsigned type (z >> k) & (m >> k): the shift
// moves inside, the shifted mask (fitted to expr's type) outside. *mask gets m, for FactPushDownMask to undo it.
// Returns 1 when it did.
// The checked read of next keeps the step to the constant a value of its own (mov ebx, eax), as in the original.
// @ 0x100af8f0 forced 0,1,11,12,2,3,4,5,6,7,9,10,8; frame align pad
int FactPullMaskUp(Tuple *expr, __int64 *mask)
{
    if (expr->opcode != OPSHL && (expr->opcode != OPSHR || (expr->type.bits & 0x1f000) != 0x2000))
        return 0;
    Tuple *inner = expr->src;
    Tuple *count = inner->next;
    if (count->get_kind() != 7 || inner->opcode != OPAND)
        return 0;
    if (inner->src->next->next)
        return 0;
    Tuple *constant = Read_next(inner->src);
    if (constant->get_kind() != 7)
        return 0;
    *mask = constant->get_ival();
    Tuple::UnlinkSrc(expr, count);
    Tuple::UnlinkSrc(inner, constant);
    if (expr->opcode == OPSHL)
        constant->ival = Tuple::FixIval(constant->get_ival() << count->get_ival(), expr->type);
    else
        constant->ival = Tuple::FixIval(constant->get_ival() >> count->get_ival(), expr->type);
    Tuple::AppendSrc(expr, constant);
    Tuple::AppendSrc(inner, count);
    inner->opcode = MapOpcode(expr->opcode);
    expr->opcode = MapOpcode(OPAND);
    return 1;
}
