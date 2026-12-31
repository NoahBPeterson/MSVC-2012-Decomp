// Lowers ldobj: an intrinsic that loads a value type of the class's size, rounded up to four bytes.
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
struct tagCILMETASCOPE;
#pragma pack(push, 1)
struct tagMETAINFO { char field_0[0x4d]; unsigned long token; };
#pragma pack(pop)
struct tagCLASSSYM { int field_0; tagMETAINFO *info; };
unsigned IMetaGetClassSize(tagCILMETASCOPE *, unsigned long, int *);
// @ 0x101feba0 forced conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; frame align pad; reg _info$1 eax
Tuple *MSILLoadObj(tagCILMETASCOPE *scope, Tuple *addr, Tuple *cls, Tuple *where)
{
    tagMETAINFO *info = ((tagCLASSSYM *)cls->sym)->info;
    Tuple *saved = addr->prev;
    unsigned size = IMetaGetClassSize(scope, info->token, 0) + 3 & ~3;
    TupleType type;
    type = TupleType((TyBaseType)6, size);
    Tuple *tmp = Tuple::MakeTmpReg(type);
    Tuple *a = Tuple::MakeTmpUnary(0x50d, addr->type, addr, Tuple::InsertBefore, where);
    Tuple *b = Tuple::MakeTmpUnary(0x50d, cls->type, cls, Tuple::InsertBefore, where);
    tmp->sym->def = Tuple::MakeIntrinsic(0, type, tmp, a->dst, b->dst, 0, 0, 0x21b, Tuple::InsertBefore, where);
    Tuple *copy = Tuple::Copy(tmp, MEMPOOL_DEFAULT);
    copy->prev = saved;
    return copy;
}
