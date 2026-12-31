// Stores the elements of a vector to separate addresses, with the code that fits the vector's type.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
extern const TupleType g_103fa87c;
extern TupleType g_103fa894;
void VECT_CgMdStoreNoncontiguous_f32x2(Tuple *, Tuple **, Tuple *);
void VECT_CgMdStoreNoncontiguous_f32x4(Tuple *, Tuple **, Tuple *);
void VECT_CgMdStoreNoncontiguous_f64x2(Tuple *, Tuple **, Tuple *);
void VECT_CgMdStoreNoncontiguous_i32x4(Tuple *, Tuple **, Tuple *);
void VECT_CgMdStoreNoncontiguous_i32xN(Tuple *, Tuple **, Tuple *, int);
void VECT_CgMdStoreNoncontiguous_i64xN(Tuple *, Tuple **, Tuple *, int);
template<class F> void VECT_CgMdStoreNoncontiguous256(F store, Tuple *, Tuple **, Tuple *);
// @ 0x10178c10 forced 0,1,2,3,4,5,11,12,17,18,15,22,8,9,19,20/6,16,7,10,13,14,21; conv ?VECT_CgMdStoreNoncontiguous_i64xN@@YIXPAVTuple@@PAPAV1@0H@Z dead=3
void VECT_CgMdStoreNoncontiguous(Tuple *t, Tuple **bases, Tuple *where)
{
    switch (t->type.bits) {
    case 0xc008:
        VECT_CgMdStoreNoncontiguous_f32x2(t, bases, where);
        break;
    case 0xc010:
        VECT_CgMdStoreNoncontiguous_f32x4(t, bases, where);
        break;
    case 0xd010:
        VECT_CgMdStoreNoncontiguous_f64x2(t, bases, where);
        break;
    case 0xc020:
        VECT_CgMdStoreNoncontiguous256(VECT_CgMdStoreNoncontiguous_f32x4, t, bases, where);
        break;
    case 0xd020:
        VECT_CgMdStoreNoncontiguous256(VECT_CgMdStoreNoncontiguous_f64x2, t, bases, where);
        break;
    case 0xe008:
        VECT_CgMdStoreNoncontiguous_i32xN(t, bases, where, 2);
        break;
    case 0xe010:
        if (bases[0]->type.bits == g_103fa87c.bits || bases[0]->type.bits == g_103fa894.bits)
            VECT_CgMdStoreNoncontiguous_i32xN(t, bases, where, 4);
        else
            VECT_CgMdStoreNoncontiguous_i64xN(t, bases, where, 2);
        break;
    case 0xe020:
        if (bases[0]->type.bits == g_103fa87c.bits || bases[0]->type.bits == g_103fa894.bits)
            VECT_CgMdStoreNoncontiguous256(VECT_CgMdStoreNoncontiguous_i32x4, t, bases, where);
        else
            VECT_CgMdStoreNoncontiguous_i64xN(t, bases, where, 4);
        break;
    default:
        __assume(0);
    }
}
