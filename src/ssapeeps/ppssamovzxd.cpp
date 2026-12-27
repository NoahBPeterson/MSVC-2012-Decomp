// Turns a move of a register to itself into a 32-bit move when the high half is known to be zero.
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
enum TyBaseType { TYPE_NONE };
enum TyFEAlign { ALIGN_NONE };
class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    unsigned bits;
    TupleType() {}
    unsigned short Size() const { return bits & 0xfff; }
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
    unsigned ssaKind : 2;
    unsigned defNo : 30;
    Tuple *prev;
    union { tagBLOCK *block; unsigned leafFlags; };
    unsigned short line;
    unsigned short field_22;
    union { tagSYM *sym; struct { unsigned char size; unsigned char state; }; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagBLOCK *phiBlock; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *ChangeLeafType(Tuple *, TupleType);
};
struct tagSYM { char field_0[8]; unsigned char kind; unsigned char bits9; unsigned char bitsA; char field_b; tagSYM *owner; tagSYM *field_10; char field_14[4]; Tuple *def; Tuple *use; unsigned number; char field_24[0x20]; unsigned char bits44; char field_45[0x1f]; };
extern const unsigned long RegAttrib[];
// Whether the leaf is a fixed register that is never renamed.
static __forceinline bool IsFixedReg(Tuple *leaf)
{
    return leaf->kind == 1 && leaf->reg && leaf->reg->kind == 1 && RegAttrib[leaf->reg->number] & 4;
}
// Whether the leaf is a machine register.
static __forceinline bool IsReg(Tuple *leaf)
{
    return leaf->kind == 1 && leaf->reg && leaf->reg->kind == 1;
}

unsigned long MapOpcode(unsigned long);
int PpSsaHigh32BitsZero(Tuple *, int, int *);
tagSYM *RegGetSubReg(tagSYM *, int, int);
// @ 0x1019f570 forced 0,1,2,3,4,5,6,11,12,7,8,9,10; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
int PpSsaMovzxd(Tuple *t, Tuple **changed)
{
    Tuple *src = t->src;
    Tuple *dst = t->dst;
    if (!IsReg(src) || !IsReg(dst) || dst->reg->owner != src->reg->owner)
        return 0;
    if (RegAttrib[src->reg->number] & 4 || !src->prev || !PpSsaHigh32BitsZero(src, 1, 0))
        return 0;
    t->opcode = MapOpcode(0x13b);
    TupleType type((TyBaseType)t->dst->type.Base(), 4, (TyFEAlign)0);
    t->type = type;
    Tuple::ChangeLeafType(t->dst, type);
    dst = t->dst;
    dst->reg = RegGetSubReg(&tlsContext.registers[dst->reg->owner->number], 0x20, 0);
    *changed = t;
    return 1;
}
