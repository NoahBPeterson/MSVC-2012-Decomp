// Negating an SSE float or double constant (misc.obj).
#include "fesymbol.h"
#include "symbol.h"
#include "tuple.h"



// These SingletonPtr conversions ignore their this pointer and return the negated mask symbol.
// Declared as free functions because the original calls them without setting up a this pointer.
#pragma warning(disable: 4483)
extern "C" tagSYMBOL *__cdecl __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantNegDoubleMask@@@@QAEPAUtagSYMBOL@@XZ")();
extern "C" tagSYMBOL *__cdecl __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantNegFloatMask@@@@QAEPAUtagSYMBOL@@XZ")();

__forceinline tagSYMBOL *NegDoubleMask()
{
    return __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantNegDoubleMask@@@@QAEPAUtagSYMBOL@@XZ")();
}

__forceinline tagSYMBOL *NegFloatMask()
{
    return __identifier("??B?$SingletonPtr@PAUtagSYMBOL@@$E?global_symtab_lock@@3PAVrwlock@@AVInitSSEConstantNegFloatMask@@@@QAEPAUtagSYMBOL@@XZ")();
}

tagSYM *SymMakeUserVar(tagSYMBOL *);
void ItfAddPasForTmpVar(tagSYM *);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
unsigned long MapOpcode(unsigned long);

// @ 0x1014ea10 forced 0,1,3,2; frame align pad
Tuple *MscSSEFloatNeg(Tuple *t)
{
    TupleType type = t->type;
    unsigned long size = type.bits & 0xfff;
    tagSYM *sym;
    unsigned long op;
    if ((unsigned short)size == 8) {
        sym = SymMakeUserVar(NegDoubleMask());
        op = 0x2b6;
    } else {
        sym = SymMakeUserVar(NegFloatMask());
        op = 0x2b7;
    }
    ItfAddPasForTmpVar(sym);
    sym->field_b |= 0x10;
    sym = SymMakeEquiv(sym, type, size, 0);
    Tuple *u = Tuple::MakeSym(0x4fd, type, sym);
    Tuple::InsertAfterLeaf(t, t->src, u);
    t->opcode = MapOpcode(op);
    return t;
}
