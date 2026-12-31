// @ 0x101b35c0 forced 0,2,4,5,6,7,8,9,10,11,12,23,18,24,27,1,19/3,13,14,15,16,17,20,21,22,25,26; frame align pad; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
// CgiUpdateScalarTuple: gives a scalar intrinsic its 16-byte type and retypes the operands it reads.
#include "tuple.h"
#include "context.h"
enum TyBaseType {};
enum TyFEAlign { TyAlignDefault = 0 };

struct tagMOD {
    char field_0[0x364];
    bool field_364;
};

extern TupleType g_103fa5b4;
extern TupleType g_103fa5b8;
int MscUpdateOpcodeForIntrinsic(Tuple *);
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);

static __forceinline bool ModuleFlag364()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    bool flag = state->module->field_364;
    __assume(state != 0);
    return flag;
}

void CgiUpdateScalarTuple(Tuple *t, int isMove)
{
    TupleType old = t->type;
    TupleType wide((TyBaseType)old.BaseType(), 16);
    int how = 0;
    TupleType type = old;
    if (ModuleFlag364())
        type = wide;
    t->type = type;
    if (isMove) {
        SzoRetypeLeaf(t->dst, type, 0);
        SzoRetypeLeaf(t->src, type, 0);
        SzoRetypeLeaf(t->src->next, old, 0);
        return;
    }
    switch (t->opcode_u32) {
    case 0x32d:
    case 0x32f:
    case 0x145:
    case 0x146:
        how = 8;
        break;
    case 0x66:
    case 0x67:
    case 0x415:
    case 0x416:
        old = t->src->type;
        break;
    case 0x65:
    case 0x68:
    case 0x414:
    case 0x417:
        old = old.bits == g_103fa5b8.bits ? g_103fa5b4 : g_103fa5b8;
        break;
    }
    SzoRetypeLeaf(t->dst, type, how);
    SzoRetypeLeaf(t->src, old, 0);
    if (MscUpdateOpcodeForIntrinsic(t)) {
        Tuple::PrependSrc(t, t->dst);
        SzoRetypeLeaf(t->src, type, 0);
    }
}
