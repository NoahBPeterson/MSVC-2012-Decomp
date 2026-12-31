// Stores the two 64-bit halves of an integer vector to separate addresses.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
extern const TupleType g_103fa87c;
static __forceinline void Check(const TupleType &t) { __assume(t.bits != 0); }
static __forceinline bool Set(TupleType &t, const TupleType &f) { t.bits = f.bits; return true; }
struct Pair { TupleType type; TupleType other; };
// @ 0x10178ca0 forced conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@P6IX11@Z1@Z dead=3; frame align pad
void VECT_CgMdStoreNoncontiguous_i64xN(Tuple *t, Tuple **bases, Tuple *where, int)
{
    TupleType type = t->type;
    __assume(TupleType::EquivType(type, type));
    TupleType scalar = bases[0]->type;
    Tuple *count = Tuple::MakeIntConst(g_103fa87c, 8);
    for (int i = 0; i < 2; i++) {
        if (i) {
            Tuple *value = Tuple::MakeTmpUnary(0x50d, type, t, Tuple::InsertBefore, where);
            Tuple *shift = Tuple::MakeTmpUnary(0x50d, g_103fa87c, count, Tuple::InsertBefore, where);
            Tuple::MakeIntrinsic(0x2e6, type, t, value->dst, shift->dst, Tuple::InsertBefore, where);
        }
        Tuple *value = Tuple::MakeTmpUnary(0x50d, type, t, Tuple::InsertBefore, where);
        Tuple *half = Tuple::MakeTmpIntrinsic(0x75b, scalar, value->dst, Tuple::InsertBefore, where);
        Tuple::MakeUnary(0x510, scalar, bases[i], half->dst, Tuple::InsertBefore, where);
    }
}
