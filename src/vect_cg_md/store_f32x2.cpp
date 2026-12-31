// @ 0x10255030 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@111P6IX11@Z1@Z dead=6; frame align pad
// VECT_CgMdStoreNoncontiguous_f32x2 from vect_cg_md.obj: stores the two lanes of a vector to two addresses, the low
// lane straight from a copy, the high lane after a shuffle.
#include "tuple.h"

typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);


extern const TupleType g_103fa874;                        // the scalar float type
extern const TupleType g_103fa87c;                        // the type of a shuffle control

void __fastcall VECT_CgMdStoreNoncontiguous_f32x2(Tuple *t, Tuple **bases, Tuple *where)
{
    TupleType scalar = g_103fa874;
    TupleType wide = t->type;
    __assume(TupleType::EquivType(wide, wide));     // its address is taken, so it stays in the frame
    Tuple *low = Tuple::MakeTmpUnary(0x50d, wide, t, Tuple::InsertBefore, where);
    Tuple::MakeIntrinsic(0x756, scalar, bases[0], low->dst, Tuple::InsertBefore, where);
    Tuple *a = Tuple::MakeTmpUnary(0x50d, wide, t, Tuple::InsertBefore, where);
    Tuple *b = Tuple::MakeTmpUnary(0x50d, wide, t, Tuple::InsertBefore, where);
    Tuple *control = Tuple::MakeTmpUnary(0x50d, g_103fa87c, Tuple::MakeIntConst(g_103fa87c, 0xe5),
        Tuple::InsertBefore, where);
    Tuple::MakeIntrinsic(0x1ea, wide, t, a->dst, b->dst, control->dst, Tuple::InsertBefore, where);
    low = Tuple::MakeTmpUnary(0x50d, wide, t, Tuple::InsertBefore, where);
    Tuple::MakeIntrinsic(0x756, scalar, bases[1], low->dst, Tuple::InsertBefore, where);
}
