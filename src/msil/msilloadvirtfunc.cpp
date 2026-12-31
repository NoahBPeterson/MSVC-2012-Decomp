// Lowers ldvirtftn: an intrinsic that finds a virtual method's address from the object and the method token.
#include "symbol.h"
#include "tuple.h"
#include "context.h"
enum tagMEMPOOL { MEMPOOL_DEFAULT };
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
enum TyBaseType { TYBT_NONE };
enum TyFEAlign { TYFEA_NONE };
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct TLSPTR { TupleType type; };
// @ 0x101fef60 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; frame align pad; reg s29 ecx
Tuple *MSILLoadVirtFunc(Tuple *obj, Tuple *method, Tuple *where)
{
    Tuple *saved = obj->prev;
    Tuple *tmp = Tuple::MakeTmpReg(((TLSPTR &)tlsContext.pointerType).type);
    Tuple *a = Tuple::MakeTmpUnary(0x50d, obj->type, obj, Tuple::InsertBefore, where);
    Tuple *b = Tuple::MakeTmpUnary(0x50d, method->type, method, Tuple::InsertBefore, where);
    tmp->sym->def = Tuple::MakeIntrinsic(0, ((TLSPTR &)tlsContext.pointerType).type, tmp, a->dst, b->dst, 0, 0, 0xbaa, Tuple::InsertBefore, where);
    Tuple *copy = Tuple::Copy(tmp, MEMPOOL_DEFAULT);
    copy->prev = saved;
    return copy;
}
