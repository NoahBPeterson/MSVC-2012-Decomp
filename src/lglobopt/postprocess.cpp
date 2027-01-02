// Converting a floating-point tuple's register operand after global optimisation.
#include "symbol.h"
#include "tuple.h"
struct tagBLOCK;

tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *, int);
extern TupleType g_103fa2bc, g_103fa2b8;

// The symbol of a register operand. The assertion is invented: with it, the operand is loaded into the original's
// register.
static __forceinline tagSYM *RegOf(Tuple *t)
{
    tagSYM *reg = (tagSYM *)t->field_28;
    __assume(reg != 0);
    return reg;
}

// @ 0x1019ee90 exact
void __fastcall LgoPostProcess(Tuple *t)
{
    TupleType *ptype = &g_103fa2bc;
    if (((unsigned short)t->dst->type.bits & 0xfff) != 8)
        ptype = &g_103fa2b8;
    TupleType type = *ptype;
    Tuple *phys = Tuple::MakePhysReg(
        MscGetCorrespondingXMMRegister(RegOf(t->dst), 0)->physReg_20,
        type);
    Tuple::MakeBinary(0x2b7, type, phys, phys, phys, Tuple::InsertBefore, t);
    Tuple::InsertSrc2(t, Tuple::UseLeaf(phys));
}
