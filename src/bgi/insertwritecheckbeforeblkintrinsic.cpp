// Inserts a write check for the destination and byte count of a block intrinsic.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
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
    Tuple *prev;
    tagBLOCK *block;
    unsigned short line;
    unsigned short field_22;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    union { int field_40; unsigned short width; };
    int field_44;
    unsigned short intrinNum;
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static void Free(Tuple *);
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
struct tagFUNC { char field_0[0x48]; int lineBase; };
struct ThreadState {
    char field_0[0xdcb0 - 0x0];
    unsigned field_dcb0;
    char field_dcb4[0xdcbc - 0xdcb4];
    unsigned field_dcbc;
};
extern __declspec(thread) ThreadState tls_0;
extern TupleType g_103e79ac;
Tuple *BreakIntrinsicSDSU(Tuple *);
void InsertWriteCheck(tagFUNC *, Tuple *, Tuple *, Tuple *);
#include "accessors.h"
CHECKED_READ(line)
CHECKED_READ(width)
// The references and their __assumes are invented. Each leaves empty places in the instruction list between the walk to
// `count` and the use of `unit`, and that distance decides which load of the walk gets ecx.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char &kind = t->kind;
    __assume(&kind != 0);
    return kind;
}
static __forceinline __int64 Mul(__int64 a, const __int64 &b)
{
    __assume(&b != 0);
    return a * b;
}
// @ 0x101c7e80 exact
void InsertWriteCheckBeforeBLKIntrinsic(tagFUNC *fn, Tuple *t)
{
    tls_0.field_dcbc = Read_line(t);
    if (Read_line(t))
        tls_0.field_dcb0 = Read_line(t) + fn->lineBase;
    int unit = (short)Read_width(t);
    BreakIntrinsicSDSU(t);
    Tuple *dest = t->src->sym->def->src;
    Tuple *count = t->src->next->next->sym->def->src;
    Tuple *size;
    if (KindOf(count) == 7)
        size = Tuple::MakeIntConst(g_103e79ac, Mul(unit, *(__int64 *)&count->field_28));
    else
        size = Tuple::MakeTmpBinary(0x52e, g_103e79ac, count, Tuple::MakeIntConst(g_103e79ac, unit), Tuple::InsertBefore, t)->dst;
    InsertWriteCheck(fn, t, dest, size);
    if (!(*(unsigned char *)&size->block & 0x40))
        Tuple::Free(size);
}
