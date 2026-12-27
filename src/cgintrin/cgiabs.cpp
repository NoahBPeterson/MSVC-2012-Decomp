// Lowers the integer abs intrinsic to a sign mask, an xor and a subtract.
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
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeReg(unsigned long, TupleType, tagSYM *, tagSYM *);
    static void InsertListAfter(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
struct tagSYM { char field_0[0x64]; };
extern TupleType g_103fa5bc;
extern TupleType g_103fa5c4;
extern TupleType g_103fa5c8;
extern TupleType g_103fa5cc;
Tuple *LoMakeTmpVarReg(TupleType);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
// @ 0x101ad480 forced 0,1,2,4,7,8,10,5/3,6,9; frame align pad
Tuple *CgiAbs(Tuple *t, Tuple **src)
{
    TupleType type;
    switch (t->intrinNum) {
    case 0xd:
        type = g_103fa5cc;
        break;
    case 0xe:
        type = g_103fa5c8;
        break;
    case 0xf:
        type = g_103fa5c4;
        break;
    default:
        type = g_103fa5bc;
        break;
    }
    unsigned short size = type.bits & 0xfff;
    Tuple *sign;
    Tuple *mask;
    Tuple *first;
    if (size > 1) {
        sign = LoMakeTmpVarReg(type);
        mask = LoMakeTmpVarReg(type);
        unsigned long op = size != 2 ? 0x1a : 0x70;
        first = Tuple::MakeUnary(op, type, sign, *src, Tuple::InsertBefore, t);
        Tuple::AppendDst(first, mask);
    } else {
        Tuple *wide = LoMakeTmpVarReg(g_103fa5c8);
        wide->reg = &tlsContext.registers[33];
        first = Tuple::MakeUnary(0x19, g_103fa5c8, wide, *src, Tuple::InsertBefore, t);
        mask = LoMakeTmpVarReg(g_103fa5cc);
        Tuple::MakeUnary(0x13b, g_103fa5cc, mask, Tuple::MakeReg(0x4fb, g_103fa5cc, SymMakeEquiv(wide->sym, g_103fa5cc, 1, 1), &tlsContext.registers[65]), Tuple::InsertBefore, t);
        sign = Tuple::MakeReg(0x4fb, g_103fa5cc, SymMakeEquiv(wide->sym, g_103fa5cc, 1, 0), &tlsContext.registers[49]);
    }
    Tuple::MakeBinary(0x2b5, type, sign, sign, mask, Tuple::InsertBefore, t);
    Tuple::MakeBinary(0x29e, type, sign, sign, mask, Tuple::InsertBefore, t);
    Tuple::MakeUnary(0x13b, type, t->dst, sign, Tuple::InsertBefore, t);
    return first;
}
