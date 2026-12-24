// Tie the operand positions that must be colored together.
#include "tuple.h"

struct ThreadState {
    char pad_0[0x123ec];
    int disabled;
};
extern __declspec(thread) ThreadState tls_8;
extern const __int64 Opcode_dope[];

static __forceinline void pairOperand(Tuple *op, unsigned group)
{
    op->operandFlags = (op->operandFlags & ~15u) | group;
}

static __forceinline unsigned char Kind(Tuple *op)
{
    unsigned char kind = op->kind;
    __assume(op != 0);              // keeps the read a load of its own
    return kind;
}

// The assertion keeps the two limits of a range two compares.
static __forceinline bool AtMostOpcode(unsigned op, unsigned limit)
{
    __assume(op != 0);
    return op <= limit;
}

// @ 0x100d28a0 forced 0,1,5,6,7,20,8,9,11,12,17,18,19,10,13,14,16,4/2,3,15
void CmdFlagOpeq(Tuple *t)
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    if (state->disabled)
        return;
    if (t->opcode == 0x51b && t->src->field_28 == 0xb9d) {
        pairOperand(t->dst, 2);
        pairOperand(t->src->next, 2);
        return;
    }
    unsigned op = t->opcode;        // read again: the first test must not decide the later ones
    if (!op || op >= 0x4f5 || !(Opcode_dope[op] & 0x40))
        return;

    if (op >= 0x22) {
        if (op <= 0x31) {
            pairOperand(t->dst, 1);
            pairOperand(t->src->next->next, 3);
            return;
        }
        if (op == 0x126 || (op > 0x2b1 && AtMostOpcode(op, 0x2b3))) {
            if (Kind(t->src) == KIND_REG) {
                pairOperand(t->dst, 1);
                pairOperand(t->src, 1);
            }
            pairOperand(t->dst->next, 2);
            pairOperand(t->src->next, 2);
            return;
        }
    }
    if (Kind(t->src) != KIND_REG)
        return;
    pairOperand(t->dst, 1);
    pairOperand(t->src, 1);
}
