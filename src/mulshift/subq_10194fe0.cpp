// build: ltcg
// Unsigned divide and remainder by a constant, as a multiply by a magic number and a shift.
#include "divide_b240.h"

struct umag {
    unsigned multiplier;
    int add;
    int shift;
};
struct umag64 {
    unsigned __int64 multiplier;
    int add;
    int shift;
};
umag *MsGetUnsignedMagic(unsigned long d);
umag64 *MsGetUnsignedMagic64(unsigned __int64 d);

extern TupleType g_103e81bc;                    // unsigned, 4 bytes
extern TupleType g_103e81cc;                    // unsigned, 8 bytes

// @ 0x10194fe0 open 94% frame: the original shares one slot between the temporaries and the dividend (0x18 against 0x1c bytes); block order
void MsUnsignedDivide(Tuple *t)
{
    TupleType type;
    unsigned __int64 multiplier;
    __int64 add;
    int shift;
    if (t->type.Size() <= 4) {
        umag *magic = MsGetUnsignedMagic((unsigned long)t->src->next->value);
        type.bits = g_103e81bc.bits;
        multiplier = magic->multiplier;
        add = magic->add;
        shift = magic->shift;
    } else {
        umag64 *magic = MsGetUnsignedMagic64(t->src->next->value);
        type.bits = g_103e81cc.bits;
        multiplier = magic->multiplier;
        add = magic->add;
        shift = magic->shift;
    }

    TupleType typeInMemory(type);
    Tuple *x = t->src;
    Tuple *q;
    if (add == 0) {
        if (t->opcode == OP_REM)
            x = CopyToTmp(type, typeInMemory, x, t);
        else if (!TupleType::EquivType(x->type, typeInMemory))
            x = Tuple::MakeTmpUnary(OP_CONVERT, type, x, Tuple::InsertBefore, t)->dst;
        q = MsCreateMulHi(type, 0, x, Tuple::MakeIntConst(type, multiplier), t);
    } else {
        // the multiplier is one bit too long: q = (((x - hi) >> 1) + hi) >> (shift - 1)
        x = CopyToTmp(type, typeInMemory, x, t);
        Tuple *tmp = MakeTmp(type, typeInMemory);
        Tuple *hi = MsCreateMulHi(type, tmp, x, Tuple::MakeIntConst(type, multiplier), t);
        q = Tuple::MakeTmpBinary(OP_SUB, type, x, hi->dst, Tuple::InsertBefore, t);
        q = Tuple::MakeTmpBinary(OP_SHR, type, q->dst, Tuple::MakeIntConst(g_103e81bc, 1), Tuple::InsertBefore, t);
        q = Tuple::MakeTmpBinary(OP_ADD, type, q->dst, hi->dst, Tuple::InsertBefore, t);
        shift--;
    }
    if (shift > 0)
        q = Tuple::MakeTmpBinary(OP_SHR, type, q->dst, Tuple::MakeIntConst(g_103e81bc, shift), Tuple::InsertBefore, t);
    if (t->opcode == OP_REM)
        q = RemainderOf(type, x, q, t);
    // move the result into the destination of the divide and drop the divide
    Tuple *dst = t->dst;
    Tuple *def;
    if (dst->type.Size() == 4 || dst->type.Size() == 8)
        def = Tuple::MakeUnary(OP_COPY, type, dst, q->dst, Tuple::InsertBefore, t);
    else if (MdmPutShorteningConverts())
        def = Tuple::MakeUnary(OP_CONVERT, dst->type, dst, q->dst, Tuple::InsertBefore, t);
    else
        def = Tuple::MakeUnary(OP_COPY, dst->type, dst, SzoRetypeLeaf(Tuple::Copy(q->dst, MEMPOOL_0), dst->type, 0),
                               Tuple::InsertBefore, t);
    SetDefinition(dst, def);
    Tuple::Remove(t, 0);
}
