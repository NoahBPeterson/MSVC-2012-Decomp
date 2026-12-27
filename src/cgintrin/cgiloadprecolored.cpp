// Loads an operand into a temporary that is bound to one machine register.
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
};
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
