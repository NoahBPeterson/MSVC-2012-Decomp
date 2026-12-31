// Gives an intrinsic a mask operand: a new user variable of the intrinsic's type, appended as a source and returned.
#include "symbol.h"
#include "tuple.h"
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
tagSYM *SymMakeUserVar(tagSYMBOL *);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
// @ 0x10248dc0 forced frame align pad; reg s17 eax
void CgiAddMask(Tuple *t, tagSYMBOL *sym, Tuple **args)
{
    tagSYM *var = SymMakeUserVar(sym);
    var->field_b |= 0x10;
    TupleType type = t->type;
    Tuple *mask = Tuple::MakeSym(0x4fd, type, SymMakeEquiv(var, type, type.bits & 0xfff, 0));
    Tuple::AppendSrc(t, mask);
    args[1] = mask;
}
