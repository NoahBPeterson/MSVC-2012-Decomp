// Turns a test of only the sign bit into a comparison with zero, and the branches after it into sign tests.
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
enum TyBaseType { TY_2 = 2 };
enum TyFEAlign { ALIGN_NONE };
class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    unsigned bits;
    TupleType() {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align = ALIGN_NONE) { Init(base, size, align); }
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
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static __int64 FixIval(__int64, TupleType);
    static Tuple *FindDstRegInterf(Tuple *, tagSYM *);
    static Tuple *FindSrcRegInterf(Tuple *, tagSYM *);
};
struct REGTEMP {
    char field_0[0x64];
};
static __forceinline unsigned short SizeOf(Tuple *t)
{
    return t->type.bits & 0xfff;
}
static __forceinline unsigned char KindOf(Tuple *t)
{
    return *(volatile unsigned char *)&t->kind;
}
static __forceinline bool Is(unsigned char kind, int wanted)
{
    return kind == wanted;
}
static __forceinline bool Among7(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind <= 0x7f);
    return kind != 7;
}
void CCPChangeCC(Tuple *, unsigned char);
// @ 0x101a3b10 forced 0,1,2,3,18,4,11,12,5,13,14,15,17,16~,6,7,8,9,10; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; frame align on
void TrySignBitTestPeep(Tuple *t)
{
    Tuple *left = t->src;
    if (left->kind != 1)
        return;
    if (Among7(left->next))
        return;
    TupleType type;
    type = TupleType(TY_2, SizeOf(left));
    if (Tuple::FixIval(*(__int64 *)&t->src->next->field_28, type)
        != Tuple::FixIval((__int64)0x80 << (SizeOf(t->src) * 8 - 8), type))
        return;
    Tuple *user;
    for (user = t->next;; user = user->next) {
        if (!user)
            return;
        unsigned char kind = KindOf(user);
        if (kind == 0x11 || kind == 0x1a)
            break;
        if (user->flags & 1) {
            if (Tuple::FindDstRegInterf(user, (tagSYM *)(((char *&)tlsContext.registers) + 0x89e4)))
                return;
            if (Tuple::FindSrcRegInterf(user, (tagSYM *)(((char *&)tlsContext.registers) + 0x89e4)))
                return;
        }
    }
    if (!Is(KindOf(user), 0x11) || user->opcode != 0xff)
        return;
    unsigned char condition = user->condition & 0x1f;
    if (condition != 1 && condition != 2)
        return;
    Tuple::ReplaceSrc(t, t->src->next, t->src);
    CCPChangeCC(user, (user->condition & 0x1f) == 1 ? 12 : 11);
}
