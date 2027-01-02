// Lowering: build the remainder of a division.
#include "context.h"
#include "tuple.h"
#include "symbol.h"

static __forceinline unsigned short TypeSize(const TupleType &type)
{
    unsigned short s = type.bits;
    __assume(&type != 0);
    return s & 0xfff;
}

int LoDivBody(Tuple *t, Tuple **out);
tagSYM *RegGetSubReg(tagSYM *reg, int bits, int offset);

static __forceinline tagSYM *Registers()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state->registers;
}

// @ 0x1014d410 forced 0,2,4,5,6,1/3; reg s23 eax; reg _state$1#2 ecx
Tuple *LoRem(Tuple *t)
{
    Tuple *quotient;
    TupleType type = t->type;
    if (LoDivBody(t, &quotient))
        return quotient;

    // The remainder is left in edx, for a byte in ah.
    tagSYM *reg;
    if (TypeSize(type) == 1)
        reg = &Registers()[49];
    else
        reg = RegGetSubReg(&Registers()[1], TypeSize(type) * 8, 0);
    Tuple *dst = Tuple::MakeReg(0x4fb, type, reg, reg);
    dst->next = t->dst;
    t->dst = dst;
    dst->operandFlags |= 0x40;
    return t;
}
