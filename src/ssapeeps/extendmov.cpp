#include "context.h"
#include "symbol.h"
enum TyBaseType { TY_UNKNOWN = 0 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0, TY_ALIGN_8 = 8 };

// A type of the given base and size, made as the two-argument constructor makes it, and returned as a copy.
static __forceinline TupleType MakeType(TyBaseType base, unsigned short size)
{
    TupleType type(base, size);
    return TupleType(type);                         // a copy, which can live in a register
}

// The record holding the register number.
struct RegInfo {
    char field_0[0x20];
    unsigned number;                // +0x20
};

unsigned long MapOpcode(unsigned long op);
tagSYM *RegGetSubReg(tagSYM *base, int bits, int offset);
Tuple *SzoRetypeLeaf(Tuple *t, TupleType type, int flag);

// The assertion after the read keeps the number a value of its own, read before the table's address.
static __forceinline unsigned NumberOf(tagSYM *reg)
{
    unsigned number = ((RegInfo *)reg->parent)->number;
    __assume(reg != 0);
    return number;
}

// The symbol of a register, by its number.
static __forceinline tagSYM *RegisterSymbol(unsigned number)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return &state->registers[number];
}

// Changes a move into an eight-byte sign or zero extension from the four-byte register.
// @ 0x101add10 forced conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; frame align pad
void PpSsaExtendMov(Tuple *t)
{
    t->opcode_u32 = MapOpcode(0x161);
    TupleType type = MakeType((TyBaseType)((t->type.bits >> 12) & 0x1f), 8);
    Tuple *dst = t->dst;
    unsigned number = NumberOf(dst->reg);
    t->type = type;
    dst->reg = RegGetSubReg(RegisterSymbol(number), 0x40, 0);
    SzoRetypeLeaf(t->dst, type, 0);
}
