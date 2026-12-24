// Vector code generation, x64 machine description.
// The helpers below are the Tuple static methods that build the replacement instruction list.
#include "fleet/tuple_s077.h"

struct s_realt { float value; };
enum ISA_AVAILABILITY { ISA_ANY = 0x1c1 };

typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);

// Declarations only: the real definitions live in tuple.obj and the code generator.
extern Tuple *MakeIntConst(const TupleType, __int64);
extern Tuple *MakeFloatConst(const TupleType, s_realt *);
extern Tuple *MakeTmpUnary(const TupleType, Tuple *, InsertFn, Tuple *);
extern Tuple *MakeTmpIntrinsic(unsigned short, const TupleType, Tuple *, Tuple *);
extern Tuple *MakeIntrinsic(unsigned short, const TupleType, Tuple *, Tuple *);
extern Tuple *MakeUnary(const TupleType, Tuple *, Tuple *);
extern Tuple *MakeTmpVar(const TupleType);
extern Tuple *UnlinkSrc(Tuple *, Tuple *);
extern Tuple *UnlinkDst(Tuple *, Tuple *);
extern Tuple *AppendSrc(Tuple *, Tuple *);
extern Tuple *AppendDst(Tuple *, Tuple *);
extern void InsertAfter(Tuple *, Tuple *);
extern void SymSetSyDef(void *, Tuple *);
extern unsigned short match(const TupleType, unsigned, unsigned short);
extern void VECT_CgUnvectorizeType(TupleType &, TupleType &);

extern TupleType g_103fa874;
extern TupleType g_103fa87c;
extern float Flthree;
extern float Flnegzeropointfive;

// A stub: the 256-bit form of this translate is the one that is used.
// @ 0x10255760 exact
Tuple *VECT_CgMdTranslateSet64(Tuple *)
{
    __debugbreak();
    __assume(0);
}

// @ 0x10254d70 exact
unsigned short VECT_CgMdGetPermuteIntrinsic(TupleType t)
{
    switch (t.bits) {
    case 0xc020: return 0x7f5;
    case 0xd020: return 0x7f6;
    default: return 0x7f7;
    }
}

void VECT_CgMdStoreNoncontiguous_i32xN(Tuple *, Tuple **, Tuple *, int);

// @ 0x102553d0 forced frame align pad
void VECT_CgMdStoreNoncontiguous_i32x4(Tuple *t, Tuple **bases, Tuple *dst)
{
    VECT_CgMdStoreNoncontiguous_i32xN(t, bases, dst, 4);
}

void VECT_CgMdStoreNoncontiguous_i32xN(Tuple *t, Tuple **bases, Tuple *dst, int n);
// @ 0x10255160 open other: not yet reconstructed; four-lane version of the f32x2 store
void VECT_CgMdStoreNoncontiguous_f32x4(Tuple *t, Tuple **bases, Tuple *dst)
{
    TupleType scalar = g_103fa874;
    TupleType wide = t->type;
    Tuple *a = MakeTmpUnary(wide, t, Tuple::InsertBefore, t);
    Tuple *extract = MakeIntrinsic(0x756, scalar, a, a);
    Tuple *b = MakeTmpUnary(wide, dst, Tuple::InsertBefore, t);
    Tuple *c = MakeTmpUnary(wide, dst, Tuple::InsertBefore, t);
    Tuple *index = MakeIntConst(g_103fa87c, 0xe5);
    Tuple *gather = MakeIntrinsic(0x1ea, wide, b, c);
    MakeIntrinsic(0x756, scalar, a, bases[0]);
    MakeIntrinsic(0x1eb, wide, b, bases[1]);
    MakeIntrinsic(0x756, scalar, c, bases[2]);
    MakeIntrinsic(0x1eb, wide, a, bases[3]);
    (void)extract;
    (void)index;
    (void)gather;
}

// @ 0x10255510 open other: not yet reconstructed; the horizontal reduction uses shuffles and intrinsics
Tuple *VECT_CgMdTranslateReduce_f32x4(Tuple *t, Tuple *insert)
{
    TupleType wide = t->type;
    Tuple *a = MakeTmpUnary(wide, t, Tuple::InsertBefore, insert);
    Tuple *b = MakeTmpUnary(wide, insert, Tuple::InsertBefore, insert);
    Tuple *shuffle = MakeTmpIntrinsic(0x215, wide, a, b);
    MakeTmpIntrinsic(0x1b7, wide, shuffle, MakeTmpVar(wide));
    TupleType ct; ct.bits = 0x2004;
    Tuple *c = MakeIntConst(ct, 0xf5);
    MakeTmpIntrinsic(0x1ea, wide, a, c);
    MakeTmpIntrinsic(0x1b6, wide, b, c);
    return insert;
}

// @ 0x102548b0 open other: not yet reconstructed; the error term is built from matched patterns
void VECT_CgMdGenErrorTerm(Tuple *t, Tuple *insert, ISA_AVAILABILITY isa)
{
    TupleType scalar = g_103fa874;
    TupleType wide = t->type;
    Tuple *a = MakeTmpVar(wide);
    Tuple *b = MakeTmpVar(wide);
    Tuple *src = t->src;
    UnlinkSrc(src, a);
    AppendSrc(src, MakeUnary(wide, a, t));
    UnlinkDst(t, b);
    AppendDst(t, MakeUnary(wide, b, t));
    (void)scalar;
    (void)isa;
}

// The two 256-bit helpers are templates on the store/reduction function; their instantiation names are not reconstructed.
// @ 0x102545b0 open other: template instantiation not yet reconstructed
void sub_102545b0() {}

// @ 0x10254700 open other: template instantiation not yet reconstructed
void sub_10254700() {}
