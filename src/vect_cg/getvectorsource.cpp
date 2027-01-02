#include "symbol.h"
struct Definition {
    char field_0[0x18];
    Tuple *instr;
};
extern const TupleType g_103e7368;
extern const TupleType g_103e736c;
extern const TupleType g_103e7370;

// Finds the vector a scalar was taken from, or the operand itself when it is already a vector.
// @ 0x101755b0 forced 0,1,2,3,5,7,9,11,8,10,6,4
Tuple *VECT_CgGetVectorSource(Tuple *t)
{
    if (TupleType::EquivType(t->type, g_103e7370) || TupleType::EquivType(t->type, g_103e736c)
        || TupleType::EquivType(t->type, g_103e7368) || (t->type.BaseType() == 0xc && t->type.Size() <= 16)
        || (t->type.BaseType() == 0xd && t->type.Size() <= 16) || (t->type.BaseType() == 0xe && t->type.Size() <= 16))
        return t;
    return ((Definition *)t->sym)->instr->source->dst;
}
