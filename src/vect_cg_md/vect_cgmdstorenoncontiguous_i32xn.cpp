// Stores the integers of a vector to separate places, one after the other.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
extern const TupleType g_103fa87c;
// @ 0x102553f0 forced conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@P6IX11@Z1@Z dead=3; frame align on; reg s395 edx
void VECT_CgMdStoreNoncontiguous_i32xN(Tuple *t, Tuple **places, Tuple *before, int count)
{
    TupleType type = t->type;
    TupleType element = places[0]->type;
    Tuple *size = Tuple::MakeIntConst(g_103fa87c, 4);
    for (int i = 0; i < count; i++) {
        if (i) {
            Tuple *vector = Tuple::MakeTmpUnary(0x50d, type, t, Tuple::InsertBefore, before);
            Tuple *shift = Tuple::MakeTmpUnary(0x50d, g_103fa87c, size, Tuple::InsertBefore, before);
            Tuple::MakeIntrinsic(0x2e6, type, t, vector->dst, shift->dst, Tuple::InsertBefore, before);
        }
        Tuple *vector = Tuple::MakeTmpUnary(0x50d, type, t, Tuple::InsertBefore, before);
        Tuple *value = Tuple::MakeTmpIntrinsic(0x2f7, element, vector->dst, Tuple::InsertBefore, before);
        Tuple::MakeUnary(0x510, element, places[i], value->dst, Tuple::InsertBefore, before);
    }
}
