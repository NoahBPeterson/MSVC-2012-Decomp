// Saving a register to a temporary and restoring it: an integer register by a move, any other by its XMM register.
#include "symbol.h"
#include "tuple.h"
#include "context.h"

// An entry of the register table.
extern TupleType g_103fa808;
extern TupleType g_103fa818;
tagSYM *MscGetCorrespondingXMMRegister(tagSYM *reg, int);
static __forceinline char IsIntC(tagSYM *t) { return (1 << t->type.BaseType()) & 0x1e; }
static __forceinline bool IsInt(tagSYM *t) { return ((1 << t->type.BaseType()) & 0x1e) != 0; }
static __forceinline tagSYM *Reg(int n) { tagSYM *r = ((tagSYM * volatile&)tlsContext.registers); __assume(r != 0); return r + n; }

// @ 0x10086410 forced 0,2,4,1,3; frame align pad
Tuple *MdmGenRegSave(tagFUNC *func, int reg, Tuple *where)
{
    unsigned long op = IsIntC(Reg(reg)) ? 0x7e : 0x141;
    const TupleType *type = IsInt(Reg(reg)) ? &g_103fa808 : &g_103fa818;
    TupleType t = *type;
    if (!IsInt(Reg(reg)))
        reg = MscGetCorrespondingXMMRegister(&((tagSYM * volatile&)tlsContext.registers)[reg], 1)->number_int;
    tlsContext.tls_116d8[reg] = Tuple::MakeTmpVar(t);
    return Tuple::MakeUnary(op, t, tlsContext.tls_116d8[reg], Tuple::MakePhysReg(reg, t), Tuple::InsertAfter, where);
}

// @ 0x100864f0 forced 0,2,4,5,1,3; frame align pad
Tuple *MdmGenRegRestore(tagFUNC *func, int reg, Tuple *where)
{
    unsigned long op = IsIntC(Reg(reg)) ? 0x7e : 0x141;
    const TupleType *type = IsInt(Reg(reg)) ? &g_103fa808 : &g_103fa818;
    TupleType t = *type;
    if (!IsInt(Reg(reg)))
        reg = MscGetCorrespondingXMMRegister(&((tagSYM * volatile&)tlsContext.registers)[reg], 1)->number_int;
    return Tuple::MakeUnary(op, t, Tuple::MakePhysReg(reg, t), tlsContext.tls_116d8[reg], Tuple::InsertAfter, where);
}
