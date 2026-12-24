// cgintrin.obj: absolute value of an SSE float/double value.
#include "tuple.h"

struct tagSYMBOL;

#pragma warning(disable: 4483)
extern "C" tagSYMBOL *__cdecl __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantAbsDoubleMask@@@@QAEPAUtagSYMBOL@@XZ")();
extern "C" tagSYMBOL *__cdecl __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantAbsFloatMask@@@@QAEPAUtagSYMBOL@@XZ")();

__forceinline tagSYMBOL *AbsDoubleMask()
{
    return __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantAbsDoubleMask@@@@QAEPAUtagSYMBOL@@XZ")();
}

__forceinline tagSYMBOL *AbsFloatMask()
{
    return __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantAbsFloatMask@@@@QAEPAUtagSYMBOL@@XZ")();
}

tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *);
void __fastcall ItfAddPasForTmpVar(tagSYM *);
Tuple *__fastcall LoMakeTmpVarReg(TupleType);
tagSYM *__fastcall SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);

// @ 0x10150e10 open 95% schedule: this source with corder _uv$1<_t$1 forced differs only in where `t` and InsertBefore are pushed for MakeBinary (the original: before the nested calls). With MakeSym(SymMakeEquiv()) written as the argument itself (88% plain), layout 0,2,3,1, corder _op$1<_uv$1<_t$1<_unary$1 and reg _t$1#2 ebx, one instruction is left: `push [t]` for `mov ebx, [t]; push ebx`, as size still holds ebx there
Tuple *__fastcall CgiFloatAbs(Tuple *t, Tuple **out)
{
    TupleType type = t->type;
    unsigned long size = type.bits & 0xfff;
    tagSYM *uv;
    unsigned long op, unary;
    if ((unsigned short)size != 8) {
        uv = SymMakeUserVar(AbsFloatMask());
        op = 0xe;
        unary = 0x159;
    } else {
        uv = SymMakeUserVar(AbsDoubleMask());
        op = 0xd;
        unary = 0x154;
    }
    ItfAddPasForTmpVar(uv);
    Tuple *tmp = LoMakeTmpVarReg(type);
    Tuple::MakeUnary(unary, type, tmp, *out, Tuple::InsertBefore, t);
    tagSYM *eq = SymMakeEquiv(uv, type, size, 0);
    Tuple *sym = Tuple::MakeSym(0x4fd, type, eq);
    Tuple::MakeBinary(op, type, tmp, tmp, sym, Tuple::InsertBefore, t);
    return Tuple::MakeUnary(unary, type, t->dst, tmp, Tuple::InsertBefore, t);
}
