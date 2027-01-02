// Converting a tuple's source to a wanted type (vectoriser).
#include "tuple.h"

// @ 0x10164450 forced 0,4,1,2,3
Tuple *__fastcall VNF_ConvertSrc(Tuple *t, TupleType type, Tuple *b)
{
    if (!TupleType::EquivType(t->type, type)) {
        if ((((unsigned short)t->type.bits ^ (unsigned short)type.bits) & 0xfff) == 0)
            t = Tuple::ChangeLeafType(t, type);
        else
            t = Tuple::MakeTmpUnary(0x514, type, t, Tuple::InsertBefore, b)->dst;
    }
    return t;
}
