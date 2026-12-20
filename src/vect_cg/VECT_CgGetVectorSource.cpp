// The tuple that stands for the vector source: the tuple itself when its type is one of the vector types
// (or a small 12..14 kind), else the tuple found by following the symbol's chain.
#include "tuple.h"

extern const TupleType g_103e7370, g_103e736c, g_103e7368;

// The chain behind Tuple::field_24, offsets read off the code.

// @ 0x101755b0 layout
Tuple *__fastcall VECT_CgGetVectorSource(Tuple *t)
{
    if (TupleType::EquivType(t->type, g_103e7370) || TupleType::EquivType(t->type, g_103e736c) ||
        TupleType::EquivType(t->type, g_103e7368))
        return t;
    unsigned kind = t->type.BaseType();
    if ((kind == 12 && (unsigned short)(t->type.bits & 0xfff) <= 16) ||
        (kind == 13 && (unsigned short)(t->type.bits & 0xfff) <= 16) ||
        (kind == 14 && (unsigned short)(t->type.bits & 0xfff) <= 16))
        return t;
    return *(Tuple **)((char *)(*(char **)(*(char **)((char *)t->field_24 + 0x18) + 0x18)) + 0x34);
}
