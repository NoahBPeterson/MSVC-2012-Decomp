// build: ltcg
// Unsigned divide and remainder by a constant, as a multiply by a magic number and a shift.
#define TUPLETYPE_COPY __forceinline    // the copy is in line in rarely run code too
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

// @ 0x10194fe0 forced 0,1,2,3,4,7,8,9,10,11,12,13,14,16,17,18,24,15,19,20,25,26,27,29,30,31,32,23,34,35,36,6,40,37/38,28,39,5,21,22,33; counts entry=1000 fill L6#1=400/600 L23#1=900/100 L33#1=900/100 L35#1=500/500 L39#1=100/900 L41#1=900/100 L46#1=600/400 L46#2=50/50; speed off; reg t959 eax; reg s1239 ecx; reg s1250 ecx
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
    if (add != 0) {
        // the multiplier is one bit too long: q = (((x - hi) >> 1) + hi) >> (shift - 1)
        x = CopyToTmp(type, typeInMemory, x, t);
        Tuple *tmp = MakeTmp(type, typeInMemory);
        Tuple *hi = MsCreateMulHi(type, tmp, x, Tuple::MakeIntConst(type, multiplier), t);
        q = Tuple::MakeTmpBinary(OP_SUB, type, x, hi->dst, Tuple::InsertBefore, t);
        q = Tuple::MakeTmpBinary(OP_SHR, type, q->dst, Tuple::MakeIntConst(g_103e81bc, 1), Tuple::InsertBefore, t);
        q = Tuple::MakeTmpBinary(OP_ADD, type, q->dst, hi->dst, Tuple::InsertBefore, t);
        shift--;
    } else {
        if (t->opcode == OP_REM)
            x = CopyToTmp(type, typeInMemory, x, t);
        else if (!TupleType::EquivType(x->type, typeInMemory))
            x = Tuple::MakeTmpUnary(OP_CONVERT, type, x, Tuple::InsertBefore, t)->dst;
        q = MsCreateMulHi(type, 0, x, Tuple::MakeIntConst(type, multiplier), t);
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
