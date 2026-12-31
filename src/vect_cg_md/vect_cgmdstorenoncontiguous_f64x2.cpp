// Stores the two doubles of a vector to separate addresses.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
unsigned ItfNewPAS(unsigned, long, unsigned);
static __forceinline void Check(const TupleType &t) { __assume(t.bits != 0); }
static __forceinline bool Set(TupleType &t, const TupleType &f) { t.bits = f.bits; return true; }
struct Pair { TupleType type; TupleType other; };
// @ 0x10177dd0 forced frame align pad
void VECT_CgMdStoreNoncontiguous_f64x2(Tuple *t, Tuple **bases, Tuple *where)
{
    TupleType type = t->type;
    __assume(TupleType::EquivType(type, type));
    TupleType scalar = bases[0]->src->type;
    Tuple *memory = Tuple::MakeSymSet(ItfNewPAS(bases[0]->field_28, 0, type.Size()));
    Tuple *address = Tuple::MakeTmpUnary(0x50d, scalar, bases[0]->src, Tuple::InsertBefore, where);
    Tuple *value = Tuple::MakeTmpUnary(0x50d, type, t, Tuple::InsertBefore, where);
    value->src->type = type;
    Tuple::MakeIntrinsic(0x2b7, type, memory, address->dst, value->dst, Tuple::InsertBefore, where);
    address = Tuple::MakeTmpUnary(0x50d, scalar, bases[1]->src, Tuple::InsertBefore, where);
    value = Tuple::MakeTmpUnary(0x50d, type, t, Tuple::InsertBefore, where);
    value->src->type = type;
    Tuple::MakeIntrinsic(0x2b6, type, memory, address->dst, value->dst, Tuple::InsertBefore, where);
}
