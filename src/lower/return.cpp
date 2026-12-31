// Lowering: the return value goes into its register.
#include "tuple.h"
#include "context.h"

struct tagSYM {
    char field_0[0x20];
    unsigned long number;          // 0x20
    char field_24[0x40];
};


tagSYM *RegGetSubReg(tagSYM *reg, int bits, int offset);
unsigned long LoMOVorLEA(Tuple *t);

// The three 8-byte vector types that live in the MMX registers.
extern const TupleType g_103e8184, g_103e8188, g_103e818c;

static __forceinline tagSYM *Registers()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state->registers;
}

static __forceinline void SetReturnRegister(unsigned long number)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    ((unsigned long &)state->resultReg) = number;
}

static __forceinline bool IsXmmType(const TupleType &type)
{
    return type.BaseType() == 12 && type.Size() <= 16 || type.BaseType() == 13 && type.Size() <= 16
        || type.BaseType() == 14 && type.Size() <= 16;
}

static __forceinline bool IsMmxType(const TupleType &type)
{
    return type.bits == g_103e8184.bits || type.bits == g_103e8188.bits || type.bits == g_103e818c.bits;
}

// @ 0x1018d940 forced 0,2,4,7,8,9,10,12,15,14,17,18,19,20,24,25,21,23,13,11,16,22/1,3,5,6; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg _state$1#2 ecx; reg _state$1#1 ecx
Tuple *LoReturn(Tuple *t)
{
    TupleType type = t->type;
    unsigned long number;
    if (IsXmmType(t->type))
        number = 0x90;
    else if (IsMmxType(t->type))
        number = 0x70;
    else if (t->type.BaseType() == 15)
        number = 1;
    else if (t->type.BaseType() == 5)
        number = RegGetSubReg(&Registers()[0x140], (t->type.bits & 0xfff) * 8, 0)->number;
    else
        number = RegGetSubReg(&Registers()[1], (t->type.bits & 0xfff) * 8, 0)->number;
    SetReturnRegister(number);

    Tuple *move = Tuple::MakeUnary(LoMOVorLEA(t->src), type, Tuple::MakePhysReg(number, type), t->src,
                                   Tuple::InsertAfter, t);
    for (Tuple *dst = t->dst; dst; dst = dst->next)
        Tuple::AppendDst(move, dst);
    for (Tuple *src = t->src->next; src; src = src->next) {
        if (!(src->operandFlags & 0x80))
            Tuple::AppendSrc(move, src);
    }
    Tuple::Remove(t, 1);
    return move;
}
