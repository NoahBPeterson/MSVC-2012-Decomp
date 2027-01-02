// Turns an add, subtract, increment or decrement into a lea.
#include "immediates_b263.h"
#include "context.h"

static __forceinline bool HasPhysReg(Tuple *t)
{
    return t->reg && t->reg->kind == 1;
}

// @ 0x100e7fc0 forced 0,2,23,25,27,28,1,3,4,8,9,10,11,12,30,31,32,33,34,35,36,38,39,43,45,46,48,49,50,51,52,37,5,6,7~,13,14,15,16,17,18,19,20,21,22,40,41,42,47,24,26,44,29; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; reg _offset$1 ebx; reg s911 ecx; reg s907 ecx; reg t761 eax
int PpSsaRewriteByLea(Tuple *t)
{
    Tuple *flags = FlagsOf(t);
    if (tlsContext.uses[flags->ssa].count)
        return 0;
    __int64 offset = 0;
    unsigned op = t->opcode;
    if (op == 3) {
        Tuple *src = t->src;
        if (IsIntConst(NextOf(src)))
            offset = ValueOf(NextOf(src));
        else if (KindOf(NextOf(src)) != 1 || !HasPhysReg(NextOf(src)))
            return 0;
        if (tlsContext.tls_115ac && IsReg(src) && !IsIntConst(NextOf(src))) {
            unsigned a = src->reg->number;
            unsigned b = NextOf(src)->reg->number;
            if (a != b && (a == 6 || a == 0x16 || a == 0xe || a == 0x1e) &&
                (b == 6 || b == 0x16 || b == 0xe || b == 0x1e))
                return 0;
        }
    } else if (op == 0xf7) {
        offset = 1;
    } else if (op == 0x75) {
        offset = -1;
    } else if (op == 0x29e) {
        Tuple *src = t->src;
        if (!IsIntConst(NextOf(src)))
            return 0;
        offset = -ValueOf(NextOf(src));
    }
    if (offset < (int)0x80000000 || offset > 0x7fffffff)
        return 0;
    TupleType type = t->type;
    if (type.Size() < 8)
        type = TupleType((TyBaseType)type.Base(), 8);
    PpSsaRetypeReg(t->src, type);
    if (t->src->next && IsReg(NextOf(t->src)))
        PpSsaRetypeReg(t->src->next, type);
    type = t->type;
    if (type.Size() < 4)
        type = TupleType((TyBaseType)type.Base(), 4);
    Tuple *ea;
    Tuple *base = t->src;
    if (base->next && !IsIntConst(NextOf(base))) {
        ea = Tuple::MakeEa(0x4ff, type, 0, (long)offset, base->next, base);
        ea->src->ssaKind = 0;
        ea->src->set_ssa_DefNo(0);
        ea->src->def = t->src->next->def;
        ea->dst->ssaKind = 0;
        ea->dst->set_ssa_DefNo(0);
        ea->dst->def = t->src->def;
    } else {
        ea = Tuple::MakeEa(0x4fe, type, 0, (long)offset, base, 0);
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
