// Lowers refanytype: an intrinsic that reads the type handle out of a typed reference.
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
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpMbUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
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
