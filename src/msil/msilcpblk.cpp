// Lowers cpblk: an intrinsic that copies a block of memory, with the pending alignment prefix twice.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
enum TyBaseType { TYBT_NONE };
enum TyFEAlign { TYFEA_NONE };
Tuple *MSILUntangleExprs(Tuple *, Tuple *);
extern TupleType g_103fa180;
extern TupleType g_103fa184;
// @ 0x101fc860 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; reg s428 edx
Tuple *MSILCpblk(Tuple *size, Tuple *where, unsigned char *align, int *isVolatile)
{
    Tuple *src = size->prev;
    Tuple *a = Tuple::MakeTmpUnary(0x50d, size->type, size, Tuple::InsertBefore, where);
    Tuple *dst = src->prev;
    Tuple *b = Tuple::MakeTmpUnary(0x50d, src->type, src, Tuple::InsertBefore, where);
    Tuple *saved = dst->prev;
    Tuple *c = Tuple::MakeTmpUnary(0x50d, dst->type, dst, Tuple::InsertBefore, where);
    Tuple *d = Tuple::MakeTmpUnary(0x50d, g_103fa184, Tuple::MakeIntConst(g_103fa184, *align), Tuple::InsertBefore, where);
    Tuple *e = Tuple::MakeTmpUnary(0x50d, g_103fa184, Tuple::MakeIntConst(g_103fa184, *align), Tuple::InsertBefore, where);
    Tuple *copy = Tuple::MakeIntrinsic(0, g_103fa180, 0, c->dst, b->dst, a->dst, d->dst, 0xac, Tuple::InsertBefore, where);
    Tuple::AppendSrc(copy, e->dst);
    *align = 0xff;
    *isVolatile = 0;
    return MSILUntangleExprs(saved, copy);
}
