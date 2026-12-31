// Adds up the two doubles of a vector.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
// @ 0x102556b0 forced conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@1P6IX11@Z1@Z dead=4
Tuple *VECT_CgMdTranslateReduce_f64x2(Tuple *t, Tuple *before)
{
    TupleType type = t->type;
    Tuple *first = Tuple::MakeTmpUnary(0x50d, type, t, Tuple::InsertBefore, before);
    Tuple *second = Tuple::MakeTmpUnary(0x50d, type, t, Tuple::InsertBefore, before);
    Tuple *third = Tuple::MakeTmpUnary(0x50d, type, t, Tuple::InsertBefore, before);
    Tuple *high = Tuple::MakeTmpIntrinsic(0x2a0, type, second->dst, third->dst, Tuple::InsertBefore, before);
    high = Tuple::MakeTmpUnary(0x50d, type, high->dst, Tuple::InsertBefore, before);
    return Tuple::MakeTmpIntrinsic(0x25a, type, first->dst, high->dst, Tuple::InsertBefore, before);
}
