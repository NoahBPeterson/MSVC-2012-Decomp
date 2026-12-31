// Loads an operand into a temporary that is bound to one machine register.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYM {
    unsigned char field_0[0x64];
};
Tuple *LoMakeTmpVarReg(TupleType);
Tuple *LoForceOprToType(Tuple *, TupleType, Tuple *);
unsigned long LoMOVorLEA(Tuple *);
tagSYM *RegGetSubReg(tagSYM *, int bits, int offset);
// @ 0x1024b4e0 exact
Tuple *CgiLoadPrecolored(unsigned long reg, TupleType type, Tuple *operand, Tuple *t)
{
    if ((unsigned short)(operand->type.bits ^ type.bits) & 0xfff)
        operand = LoForceOprToType(operand, type, t);
    Tuple *result = LoMakeTmpVarReg(type);
    Tuple::MakeUnary(LoMOVorLEA(operand), type, result, operand, Tuple::InsertBefore, t);
    result->reg = RegGetSubReg(&tlsContext.registers[reg], (type.bits & 0xfff) * 8, 0);
    return result;
}
