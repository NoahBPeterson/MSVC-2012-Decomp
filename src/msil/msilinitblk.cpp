#include "tuple.h"
#include "accessors.h"
CHECKED_READ(dst)
// Lowers initblk: an intrinsic that fills a block of memory, with the pending alignment prefix as its last operand.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
enum TyBaseType { TYBT_NONE };
enum TyFEAlign { TYFEA_NONE };
Tuple *MSILUntangleExprs(Tuple *, Tuple *);
extern TupleType g_103fa180;
extern TupleType g_103fa184;
// @ 0x101fe430 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; reg s393 edx
Tuple *MSILInitblk(Tuple *size, Tuple *where, unsigned char *align, int *isVolatile)
{
    Tuple *value = size->prev;
    Tuple *a = Tuple::MakeTmpUnary(0x50d, size->type, size, Tuple::InsertBefore, where);
    Tuple *addr = value->prev;
    Tuple *b = Tuple::MakeTmpUnary(0x50d, value->type, value, Tuple::InsertBefore, where);
    Tuple *saved = addr->prev;
    Tuple *c = Tuple::MakeTmpUnary(0x50d, addr->type, addr, Tuple::InsertBefore, where);
    Tuple *d = Tuple::MakeTmpUnary(0x50d, g_103fa184, Tuple::MakeIntConst(g_103fa184, *align), Tuple::InsertBefore, where);
    Tuple *fill = Tuple::MakeIntrinsic(0, g_103fa180, 0, Read_dst(c), Read_dst(b), Read_dst(a), Read_dst(d), 0xad, Tuple::InsertBefore, where);
    *align = 0xff;
    *isVolatile = 0;
    return MSILUntangleExprs(saved, fill);
}
