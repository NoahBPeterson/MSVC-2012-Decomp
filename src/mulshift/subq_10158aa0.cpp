// build: ltcg
// Signed divide and remainder by a constant, as a multiply by a magic number, a shift and a sign correction.
#define TUPLETYPE_COPY __forceinline    // the copy is in line in rarely run code too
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

// @ 0x10158aa0 forced 0,1,2,3,4,6,7,8,9,10,11,12,13,14,15,16,17,18,19,21,22,23,24,25,29,30,31,34,26,32,43,41,42,33,36,35,37,38,39,40/27,5,28,20,44,45,46; counts entry=1000 fill L7#1=600/400 L25#1=100/900 L25#2=900/100 L27#1=900/100 L27#2=500/500 L29#1=100/900 L42#1=900/100 L47#1=10/990 L47#2=1/99; speed off; reg s1108 ecx; reg t896 ecx; slot _typeInMemory$10356 -16; slot _x$1$11000 -20; slot $T11009 -20; slot _d$1$11038 -24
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
    // move the result into the destination of the divide and drop the divide
    Tuple *dst = t->dst;
    Tuple *def;
    if (dst->type.Size() == 4 || dst->type.Size() == 8)
        def = Tuple::MakeUnary(OP_COPY, type, dst, result->dst, Tuple::InsertBefore, t);
    else if (MdmPutShorteningConverts())
        def = Tuple::MakeUnary(OP_CONVERT, dst->type, dst, result->dst, Tuple::InsertBefore, t);
    else
        def = Tuple::MakeUnary(OP_COPY, dst->type, dst, SzoRetypeLeaf(Tuple::Copy(result->dst, MEMPOOL_0), dst->type, 0),
                               Tuple::InsertBefore, t);
    SetDefinition(dst, def);
    Tuple::Remove(t, 0);
}
