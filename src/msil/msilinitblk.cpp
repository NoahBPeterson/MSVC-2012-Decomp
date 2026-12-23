#include "accessors.h"
CHECKED_READ(dst)
// Lowers initblk: an intrinsic that fills a block of memory, with the pending alignment prefix as its last operand.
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
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
};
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
