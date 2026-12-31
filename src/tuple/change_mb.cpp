#include "tuple.h"
enum TyBaseType { IntegerType = 2 };
enum TyFEAlign { DefaultAlign = 0 };
struct tagSYM { char field_0[8]; unsigned char kind; };
unsigned long MapOpcode(unsigned long);

// @ 0x10044e00 forced 0,3,4,5,7,8,1,2~,6; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; frame align pad; order 0 2 < 3
void Tuple::ChangeMbOpToOp(Tuple *t, unsigned long opcode)
{
    SetKind(t, 12);
    t->opcode_u32 = MapOpcode(opcode);
    TupleType initial(IntegerType, t->type.bits & 0xfff);
    TupleType type(initial); // Keep the value live across both ChangeLeafType calls.
    t->type = type;
    if (t->src->kind != 1 || !t->src->reg || t->src->reg->kind != 1)
        ChangeLeafType(t->src, type);
    if (t->dst->kind != 1 || !t->dst->reg || t->dst->reg->kind != 1)
        ChangeLeafType(t->dst, type);
}
