// Builds a store operand tuple (either an indirect memory reference or an equivalent symbol).
#include "tuple.h"
struct tagSYM;



tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long n, long off);

// @ 0x1016e290 forced 0,3,5,6/1,4,2
Tuple *__fastcall MscMakeStoreInstOpr(Tuple *t, TupleType type, int a3, unsigned int a4, unsigned char a5)
{
    (void)a3;
    // 1,2 are the two store-indirect forms.
    unsigned long forms = (1u << t->kind) & 6;
    if (forms)
        return Tuple::MakeIndir(0x4fe, type, 0, 0, t, 0, a4, a5);
    if (t->kind == 7) {
        __int64 address = t->value;
        return Tuple::MakeIndir(0x504, type, 0, (long)address, 0, 0, a4, a5);
    }
    tagSYM *eq = SymMakeEquiv(t->sym, type, 0, 0);
    return Tuple::MakeSym(t->opcode_u32, type, eq);
}
