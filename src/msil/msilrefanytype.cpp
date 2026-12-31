// Lowers refanytype: an intrinsic that reads the type handle out of a typed reference.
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
extern TupleType g_103fa184;
// @ 0x102006a0 forced frame align pad; reg s25 ecx
Tuple *MSILRefAnyType(Tuple *ref, Tuple *where)
{
    Tuple *saved = ref->prev;
    Tuple *tmp = Tuple::MakeTmpReg(((TLSPTR &)tlsContext.pointerType).type);
    unsigned short size = ref->type.Size();
    Tuple *part = Tuple::MakeTmpMbUnary(0x524, ref->type, ref, Tuple::MakeIntConst(g_103fa184, size), Tuple::InsertBefore, where);
    tmp->sym->def = Tuple::MakeIntrinsic(0, ((TLSPTR &)tlsContext.pointerType).type, tmp, part->dst, 0, 0, 0, 0xbac, Tuple::InsertBefore, where);
    Tuple *copy = Tuple::Copy(tmp, MEMPOOL_DEFAULT);
    copy->prev = saved;
    return copy;
}
