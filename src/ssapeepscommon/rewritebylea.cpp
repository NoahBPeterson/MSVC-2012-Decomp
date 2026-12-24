// Turns an add, subtract, increment or decrement into a lea.
#include "immediates_b263.h"

static __forceinline bool HasPhysReg(Tuple *t)
{
    return t->reg && t->reg->kind == 1;
}

// @ 0x100e7fc0 open 94% other: new
int PpSsaRewriteByLea(Tuple *t)
{
    Tuple *flags = FlagsOf(t);
    if (UseCount(flags))
        return 0;
    __int64 offset = 0;
    unsigned op = t->opcode;
    if (op == 3) {
        Tuple *src = t->src;
        if (IsIntConst(NextOf(src)))
            offset = ValueOf(NextOf(src));
        else if (KindOf(NextOf(src)) != 1 || !HasPhysReg(NextOf(src)))
            return 0;
        if (tls_0.field_115ac && IsReg(src) && !IsIntConst(NextOf(src))) {
            unsigned a = src->reg->number;
            unsigned b = NextOf(src)->reg->number;
            if (a != b && (a == 6 || a == 0x16 || a == 0xe || a == 0x1e) &&
                (b == 6 || b == 0x16 || b == 0xe || b == 0x1e))
                return 0;
        }
        if (offset < (int)0x80000000)
            return 0;
        if (offset > 0x7fffffff)
            return 0;
    } else if (op == 0xf7) {
        offset = 1;
    } else if (op == 0x75) {
        offset = -1;
    } else if (op == 0x29e) {
        Tuple *src = t->src;
        if (!IsIntConst(NextOf(src)))
            return 0;
        offset = -ValueOf(NextOf(src));
        if (offset < (int)0x80000000)
            return 0;
        if (offset > 0x7fffffff)
            return 0;
    }
    TupleType type = t->type;
    if (type.Size() < 8)
        type = TupleType(type.Base(), 8);
    PpSsaRetypeReg(t->src, type);
    if (t->src->next && IsReg(NextOf(t->src)))
        PpSsaRetypeReg(t->src->next, type);
    type = t->type;
    if (type.Size() < 4)
        type = TupleType(type.Base(), 4);
    Tuple *ea;
    if (t->src->next && !IsIntConst(NextOf(t->src))) {
        ea = Tuple::MakeEa(0x4ff, type, 0, (long)offset, t->src->next, t->src);
        ea->src->ssaKind = 0;
        ea->src->set_ssa_DefNo(0);
        ea->src->def = t->src->next->def;
        ea->dst->ssaKind = 0;
        ea->dst->set_ssa_DefNo(0);
        ea->dst->def = t->src->def;
    } else {
        ea = Tuple::MakeEa(0x4fe, type, 0, (long)offset, t->src, 0);
        ea->src->ssaKind = 0;
        ea->src->set_ssa_DefNo(0);
        ea->src->def = t->src->def;
    }
    SsaRemoveAllUses(t);
    Tuple::RemoveDst(t, flags);
    Tuple *second = t->src->next;
    if (second)
        Tuple::RemoveSrc(t, second);
    Tuple::ReplaceSrc(t, t->src, ea);
    SsaAddAllUses(t);
    t->opcode = MapOpcode(0x114);
    PpSsaRetypeReg(t->dst, type);
    t->type = type;
    return 1;
}
