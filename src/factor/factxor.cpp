// Two masks that complement each other (factor.obj). The operands of a sum, an or or an xor are (x & c) and (y & ~c):
// their bits do not overlap, and the expression becomes ((x ^ y) & c) ^ y. A mask applied before a shift is first
// pulled out through the shift, and pushed back down when nothing came of it.
#include "accessors.h"
#include "context.h"
#include "tuple.h"

CHECKED_READ(next)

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

#define IS_LEAF(t) ((1 << KindOf(t)) & 0xffe)   // kinds 1 to 11

// The thread's state, reached through its address (docs/codegen.md, "Thread-local state").
static inline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}
#define TREE_CHANGED State()->changed

// Accessors, inline as in the original (as src/optimize/tdcanon.cpp has them): the ones in tuple.h are not inline. Read
// through IvalOf; a shift count's high half is stored, and the constants are read again after the FixIval call, as in
// the original.
static __forceinline unsigned char KindOf(Tuple *t)
{
    return t->kind;
}
static __forceinline __int64 IvalOf(Tuple *t)
{
    return t->ival;
}
unsigned char Tuple::get_kind()
{
    return kind;
}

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
        if (KindOf(ca) != 7)
            continue;
        for (Tuple *cb = b->src; cb; cb = cb->next) {
            if (KindOf(cb) != 7)
                continue;
            if ((IvalOf(ca) ^ IvalOf(cb)) != Tuple::FixIval(-1, expr->type))
                continue;
            int swap, pure;
            if ((unsigned __int64)IvalOf(ca) < (unsigned __int64)IvalOf(cb)) {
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
            if (!LeafMask(KindOf(t))) {
                Tuple::DetachInstrMemRefRegs(t);
                t->field_24_byte = 2;
            }
            t = Tuple::MakeTmpBinary(OPAND, expr->type, t, cb, 0, 0);
            if (!LeafMask(KindOf(t))) {
                Tuple::DetachInstrMemRefRegs(t);
                t->field_24_byte = 2;
            }
            Tuple *copy = OptDupPureTree(x);
            t = Tuple::MakeTmpBinary(OPXOR, expr->type, t, copy, 0, 0);
            if (!IS_LEAF(t)) {
                Tuple::DetachInstrMemRefRegs(t);
                t->field_24_byte = 2;
            }
            Tuple::AppendSrc(expr, t);
            return 1;
        }
    }
    return 0;
}

// The second argument (the parent) is not read.
// @ 0x100af650 forced 0,31,33,35,36,1,2,3,4,5,6,7,8,9,10,11,12,13,29,30,14,15,16,18,19,20,22,23,24,25,26,27,28,32,34,17,21; frame align pad; corder _expr$1$9630 < _a$1$9631; corder _swap$1$9639 < _pulledB$1$9634; order 8 2 < 1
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
    if (KindOf(count) != 7 || inner->opcode != OPAND)
        return 0;
    if (inner->src->next->next)
        return 0;
    Tuple *constant = Read_next(inner->src);
    if (KindOf(constant) != 7)
        return 0;
    *mask = IvalOf(constant);
    Tuple::UnlinkSrc(expr, count);
    Tuple::UnlinkSrc(inner, constant);
    if (expr->opcode == OPSHL)
        constant->ival = Tuple::FixIval(IvalOf(constant) << IvalOf(count), expr->type);
    else
        constant->ival = Tuple::FixIval(IvalOf(constant) >> IvalOf(count), expr->type);
    Tuple::AppendSrc(expr, constant);
    Tuple::AppendSrc(inner, count);
    inner->opcode = MapOpcode(expr->opcode);
    expr->opcode = MapOpcode(OPAND);
    return 1;
}
