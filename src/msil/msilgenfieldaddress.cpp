// Makes the address of a field by an intrinsic, with an object-pointer flag that follows the object.
#include "context.h"
enum tagMEMPOOL { MEMPOOL_DEFAULT };
struct tagSYM;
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
    union { unsigned char flags; struct { unsigned char field_d : 7; unsigned char isGcPtrRef : 1; }; };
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
    int field_3c;
    int field_40;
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
struct tagLOADSYM { Tuple *def0; int field_4; unsigned char field_8; unsigned char field_9; union { unsigned char flags; struct { unsigned char field_a : 6; unsigned char isGcPtr : 1; }; }; };
struct TLSPTR { TupleType type; };
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
struct tagCILMETASCOPE;
// @ 0x101fd840 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0
Tuple *MSILGenFieldAddress(tagCILMETASCOPE *scope, Tuple *obj, Tuple *field, Tuple *where, int isStatic)
{
    Tuple *tmp = Tuple::MakeTmpReg(((TLSPTR &)tlsContext.pointerType).type);
    unsigned char kind = obj->kind;
    if (In(kind, 6) || kind == 6) {
        tmp->set_isGcPtrRef(obj->isGcPtrRef);
        tagLOADSYM *sym = (tagLOADSYM *)tmp->sym;
        sym->isGcPtr = obj->isGcPtrRef;
    } else if (kind != 3) {
        tmp->set_isGcPtrRef(1);
        tagLOADSYM *sym = (tagLOADSYM *)tmp->sym;
        sym->isGcPtr = tmp->isGcPtrRef;
    }
    Tuple *a = Tuple::MakeTmpUnary(0x50d, obj->type, obj, Tuple::InsertBefore, where);
    Tuple *b = Tuple::MakeTmpUnary(0x50d, field->type, field, Tuple::InsertBefore, where);
    tmp->sym->def = Tuple::MakeIntrinsic(0, ((TLSPTR &)tlsContext.pointerType).type, tmp, a->dst, b->dst, 0, 0, isStatic ? 0xba5 : 0xba6, Tuple::InsertBefore, where);
    return Tuple::Copy(tmp, MEMPOOL_DEFAULT);
}
