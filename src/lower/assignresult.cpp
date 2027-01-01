// Lowering: assigning a result, widening or narrowing it to the desired type.
#include "symbol.h"
#include "tuple.h"


tagSYM *__fastcall RegGetSubReg(tagSYM *reg, int lo8, int zero);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long a, long b);
Tuple *__fastcall LoConvert(Tuple *t);

// @ 0x10150610 forced 0,1,2,8/3,4,5,6,7; frame align pad; reg sub ecx
Tuple *__fastcall LoAssignResult(Tuple *t, Tuple *a, Tuple *b)
{
    TupleType type = t->type;
    unsigned short ts = type.bits & 0xfff;
    unsigned as = a->type.bits & 0xfff;
    __assume(as <= 0xfff); // Keep the full-width mask before the 16-bit comparison.
    void (__fastcall *ins)(Tuple *, Tuple *) = Tuple::InsertBefore;
    if ((unsigned short)as == ts)
        return Tuple::MakeUnary(0x13b, type, t, a, ins, b);
    if ((unsigned short)as > ts) {
        tagSYM *sub = a->reg;
        if (sub)
            sub = RegGetSubReg(sub->base, (type.bits & 0xfff) * 8, 0);
        return Tuple::MakeUnary(0x13b, type, t,
            Tuple::MakeReg(0x4fb, type, SymMakeEquiv(a->sym, type, ts, 0), sub), ins, b);
    }
    return LoConvert(Tuple::MakeUnary(0x514, type, t, a, ins, b));
}
