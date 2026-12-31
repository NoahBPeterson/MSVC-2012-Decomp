// Makes a typed reference: an eight-byte register built by an intrinsic from a pointer and a type handle.
#include "tuple.h"
enum tagMEMPOOL { MEMPOOL_DEFAULT };
struct tagSYM;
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
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};
// @ 0x101ff4d0 forced conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; frame align pad
Tuple *MSILMakeRefAny(Tuple *ptr, Tuple *handle, Tuple *where)
{
    TupleType type;
    type = TupleType((TyBaseType)6, 8);
    Tuple *saved = ptr->prev;
    Tuple *tmp = Tuple::MakeTmpReg(type);
    Tuple *a = Tuple::MakeTmpUnary(0x50d, ptr->type, ptr, Tuple::InsertBefore, where);
    Tuple *b = Tuple::MakeTmpUnary(0x50d, handle->type, handle, Tuple::InsertBefore, where);
    tmp->sym->def = Tuple::MakeIntrinsic(0, type, tmp, a->dst, b->dst, 0, 0, 0xbab, Tuple::InsertBefore, where);
    Tuple *copy = Tuple::Copy(tmp, MEMPOOL_DEFAULT);
    copy->prev = saved;
    return copy;
}
