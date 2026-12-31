// Lowering: force an operand to a type, converting or renaming it in front of its use.
#include "tuple.h"
#include "accessors.h"

struct tagSYM;

CHECKED_READ(kind)
CHECKED_READ(sym)



Tuple *__fastcall LoMakeTmpVarReg(TupleType type);
Tuple *__fastcall LoConvert(Tuple *t);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);

// @ 0x10153fe0 forced 0,2,3,1,7,4,5,6; frame align on
Tuple *__fastcall LoForceOprToType(Tuple *opr, TupleType type, Tuple *where)
{
    TupleType old = opr->type;
    if (old.Size() == type.Size())
        return opr;
    if (Read_kind(opr) == 7) {
        opr->type = type;
        opr->ival = Tuple::FixIval(opr->ival, type);
        return opr;
    }
    if (old.Size() >= type.Size()) {
        Tuple *tmp = LoMakeTmpVarReg(old);
        Tuple::MakeUnary(0x13b, old, tmp, opr, Tuple::InsertBefore, where);
        return Tuple::MakeReg(0x4fb, type, SymMakeEquiv(Read_sym(tmp), type, type.Size(), 0), 0);
    }
    Tuple *tmp = LoMakeTmpVarReg(type);
    return LoConvert(Tuple::MakeUnary(0x514, type, tmp, opr, Tuple::InsertBefore, where))->dst;
}
