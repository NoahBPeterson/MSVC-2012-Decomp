// build: ltcg
// Signed divide and remainder by a constant, as a multiply by a magic number, a shift and a sign correction.
#define IS_WORD_SIZE(size) ((size) == 4 || (size) == 8)
#include "divide_b240.h"

struct smag {
    int multiplier;
    int shift;
};
struct smag64 {
    __int64 multiplier;
    int shift;
};
smag *MsGetSignedMagic(long d);
smag64 *MsGetSignedMagic64(__int64 d);

extern TupleType g_103e81bc;                    // unsigned, 4 bytes
extern TupleType g_103e81c4;                    // signed, 8 bytes
extern TupleType g_103e81c8;                    // signed, 4 bytes
extern TupleType g_103e81cc;                    // unsigned, 8 bytes

// @ 0x10158aa0 open 93% layout: only block order, stack slots and one compare left (the profile tests size 8 before 4 with the 4 already in ecx)
void MsSignedDivide(Tuple *t)
{
    TupleType type;
    TupleType unsignedType;
    __int64 multiplier;
    int shift;
    __int64 d = t->src->next->value;
    if (t->type.Size() <= 4) {
        smag *magic = MsGetSignedMagic((long)d);
        type.bits = g_103e81c8.bits;
        unsignedType.bits = g_103e81bc.bits;
        multiplier = magic->multiplier;
        shift = magic->shift;
    } else {
        smag64 *magic = MsGetSignedMagic64(d);
        type.bits = g_103e81c4.bits;
        unsignedType.bits = g_103e81cc.bits;
        multiplier = magic->multiplier;
        shift = magic->shift;
    }

    TupleType typeInMemory(type);
    Tuple *x = CopyToTmp(type, typeInMemory, t->src, t);
    Tuple *q = MsCreateMulHi(type, 0, x, Tuple::MakeIntConst(type, multiplier), t)->dst;
    // the multiplier has the wrong sign when it does not fit
    if (d > 0 && multiplier < 0)
        q = Tuple::MakeTmpBinary(OP_ADD, type, q, x, Tuple::InsertBefore, t)->dst;
    else if (d < 0 && multiplier > 0)
        q = Tuple::MakeTmpBinary(OP_SUB, type, q, x, Tuple::InsertBefore, t)->dst;
    if (shift != 0)
        q = Tuple::MakeTmpBinary(OP_SHR, type, q, Tuple::MakeIntConst(g_103e81c8, shift), Tuple::InsertBefore, t)->dst;

    // add one to a negative quotient: q += (unsigned)q >> (bits - 1)
    Tuple *tmp = MakeTmp(type, typeInMemory);
    Tuple *copy = Tuple::MakeUnary(OP_COPY, type, tmp, q, Tuple::InsertBefore, t);
    if (q->operandFlags & OPERAND_VOLATILE)
        Tuple::Volatilize(copy, 0);
    q = copy->dst;
    Tuple *sign = Tuple::MakeTmpBinary(OP_SHR, unsignedType, q,
                                       Tuple::MakeIntConst(g_103e81c8, (int)((unsignedType.bits & 0xfff) * 8 - 1)),
                                       Tuple::InsertBefore, t);
    Tuple *result = Tuple::MakeTmpBinary(OP_ADD, type, q, sign->dst, Tuple::InsertBefore, t);
    if (t->opcode == OP_REM)
        result = RemainderOf(type, x, result, t);
    ReplaceDivide(type, result, t);
}
