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

// @ 0x10150e10 forced 0,2,3,1; reg _t$1#2 ebx
Tuple *__fastcall CgiFloatAbs(Tuple *t, Tuple **out)
{
    TupleType type = t->type;
    unsigned short size = type.bits & 0xfff;
    tagSYM *uv;
    unsigned long op, unary;
    if (size != 8) {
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
    unsigned long maskSize = size;                  // widened before the pushes for MakeBinary
    Tuple::MakeBinary(op, type, tmp, tmp, Tuple::MakeSym(0x4fd, type, SymMakeEquiv(uv, type, maskSize, 0)), Tuple::InsertBefore, t);
    return Tuple::MakeUnary(unary, type, t->dst, tmp, Tuple::InsertBefore, t);
}
