// Lowers newarr: an intrinsic that allocates an array of a type and length into an object pointer register.
#include "context.h"
enum tagMEMPOOL { MEMPOOL_DEFAULT };
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
enum TyBaseType { TYBT_NONE };
enum TyFEAlign { TYFEA_NONE };
class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    unsigned bits;
    TupleType() {}
    TupleType(unsigned base, unsigned short size) { Init((TyBaseType)base, size, TYFEA_NONE); }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    unsigned Base() const { return bits >> 12 & 0x1f; }
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    union { Tuple *prev; unsigned long token; };
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    union { int field_3c; tagSYMBOL *callee; };
    unsigned char field_40;
    unsigned char flags41;
    unsigned short field_42;
    int field_44;
    unsigned short intrinNum;
    static Tuple *Copy(Tuple *, enum tagMEMPOOL);
    void set_isGcPtrRef(unsigned char);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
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
struct tagLOADSYM { Tuple *def0; int field_4; unsigned char field_8; unsigned char field_9; unsigned char flags; };
struct TLSPTR { TupleType type; };
// @ 0x101ff830 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; reg s29 ecx
Tuple *MSILNewArr(Tuple *length, Tuple *type, Tuple *where)
{
    Tuple *saved = length->prev;
    Tuple *a = Tuple::MakeTmpUnary(0x50d, type->type, type, Tuple::InsertBefore, where);
    Tuple *b = Tuple::MakeTmpUnary(0x50d, length->type, length, Tuple::InsertBefore, a);
    Tuple *tmp = Tuple::MakeTmpReg(((TLSPTR &)tlsContext.pointerType).type);
    tmp->set_isGcPtrRef(1);
    ((tagLOADSYM *)tmp->sym)->flags |= 0x40;
    tmp->sym->def = Tuple::MakeIntrinsic(0, ((TLSPTR &)tlsContext.pointerType).type, tmp, a->dst, b->dst, 0, 0, 0x17c, Tuple::InsertBefore, where);
    Tuple *copy = Tuple::Copy(tmp, MEMPOOL_DEFAULT);
    copy->prev = saved;
    return copy;
}
