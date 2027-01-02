// build: ltcg
// @ 0x1016f610 forced 0,3,4,5,10,11,7,8,9,12,17,18,19,20,21,13,15,1,2,16,28,29,23,24,25,26,27,35,36,37,38,39,41,42,43,44,45,65,47,48,49,50,51,66,67,68,69,54,71,55,56,57,60,61,62,6,14,22,70,63,64,58,59,52,53,30,31,32,33,34,40,46,72; speed off; counts entry=1000000000 fill; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; cse L58#1 off; reg _b$1#1 ecx; reg s1346 ecx; reg s1424 edx; reg s1425 ecx; reg t1008 ecx; recalcload _low$1 off; recalcload _low$2 off; reg _low$1#1 ecx; recalcload _high$2 off; reg _bit$1#1 edx; prio _bit$2 last; slot _a$1$10083 -36; slot _compared$1$10087 -40; slot _low$1$10177 -40; slot _low$2$10178 -32; slot $T9492 -32; slot $T9944 -32; slot $T10037 -32; slot _high$2$10180 -36; slot _mask$9522 -32; slot _mask$9587 -32; slot _mask$9602 -32; slot @20 -32; slot @21 -32; slot @22 -32; slot @23 -32; slot @24 -32; order 20 6 < 3
// OptSingleBitQop: (x & single-bit ? a : b) where a and b differ in one bit -
// compute the result with shifts, masks and an or.

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct tagBLOCK;

// The original copies a type in line.
#define TUPLETYPE_COPY __forceinline
#include "symbol.h"

enum TyBaseType { TY_BASE_CHAR = 1, TY_BASE_INT = 2 };
enum TyFEAlign { TY_FE_ALIGN_UNKNOWN = 0 };

static __forceinline TyBaseType BaseTypeOf(const TupleType *type) { return (TyBaseType)((type->bits >> 12) & 0x1f); }
static __forceinline unsigned short SizeOf(const TupleType *type) { return type->bits & 0xfff; }
static __forceinline int IsIntegerType(const TupleType *type)
{
    int mask = (1 << BaseTypeOf(type)) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

Tuple *OptInsertConvert(Tuple *, Tuple *, TupleType);
__int64 OptLog2(unsigned __int64);

// The mask is kept in a local and returned by value: that keeps the `and` (docs/codegen.md).
static __forceinline int KindIn(Tuple *t, int kinds)
{
    unsigned char kind = t->kind;
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int IsLeaf(Tuple *t) { return KindIn(t, 0xffe); }

static __forceinline int IsConst(Tuple *t) { return KindIn(t, 0x180); }
// Read again at each use in the original: through an address of its own that is asserted not to be null.
static __forceinline __int64 Value(Tuple *t) { const __int64 *value = &t->iconst; __assume(value != 0); return *value; }
static __forceinline Tuple *NextOf(Tuple *t) { Tuple *const *next = &t->next; __assume(next != 0); return *next; }
static __forceinline bool IsZero(Tuple *t) { return IsConst(t) && t->iconst == 0; }
static __forceinline bool IsSingleBit(__int64 value) { return value > 0 && (value & (value - 1)) == 0; }
static __forceinline bool IsBitConst(Tuple *t) { return Value(t) > 0 && (Value(t) & (Value(t) - 1)) == 0; }
static __forceinline Tuple *MakeBinary(unsigned long op, const TupleType &type, Tuple *a, Tuple *b)
{
    Tuple *t = Tuple::MakeTmpBinary(op, type, a, b, 0, 0);
    if (!IsLeaf(t)) {
        Tuple::DetachInstrMemRefRegs(t);
        t->mark = 2;
    }
    return t;
}
// The type is copied for the call: the original keeps it in a register over it.
static __forceinline bool SameType(TupleType type, const TupleType &other) { return TupleType::EquivType(type, other); }
static __forceinline bool IsOfType(const TupleType &other, TupleType type) { return TupleType::EquivType(other, type); }

Tuple *OptSingleBitQop(Tuple *t, Tuple *parent)
{
    if (!IsIntegerType(&t->type))
        return 0;
    Tuple *c = t->src;
    if (c->opcode != 0x53d)
        return 0;
    const TupleType &compared = c->type;
    if (!IsIntegerType(&compared))
        return 0;
    Tuple *a, *b;
    if (t->field_3c_u8 == 2) {
        a = NextOf(NextOf(c));
        b = NextOf(c);
    } else if (t->field_3c_u8 == 1) {
        b = NextOf(NextOf(c));
        a = NextOf(c);
    } else {
        return 0;
    }
    if (!IsConst(b) || !IsConst(a))
        return 0;
    __int64 diff = Value(b) ^ Value(a);
    if (diff != 0 && !IsSingleBit(diff))
        return 0;
    Tuple *x = c->src;
    if (IsZero(x))
        x = x->next;
    else if (!IsConst(NextOf(x)) || NextOf(x)->iconst != 0)
        return 0;
    if (x->opcode != 0x531)
        return 0;
    __int64 bit;
    Tuple *left = x->src;
    if (IsConst(left) && IsBitConst(left))
        bit = Value(left);
    else if (IsConst(NextOf(left)) && IsBitConst(NextOf(left)))
        bit = Value(NextOf(left));
    else
        return 0;
    if (bit == 0)
        return 0;
    Tuple::UnlinkSrc(t->src, x);
    if (Value(a) > Value(b))
        x = MakeBinary(0x533, x->type, x, Tuple::MakeIntConst(x->type, bit));
    TupleType type;
    type = TupleType(TY_BASE_INT, SizeOf(&t->type) > SizeOf(&compared) ? SizeOf(&t->type) : SizeOf(&compared), TY_FE_ALIGN_UNKNOWN);
    if (!SameType(type, compared))
        x = OptInsertConvert(x, 0, type);
    if (diff > bit)
        x = MakeBinary(0x530, type, x, Tuple::MakeIntConst(type, OptLog2(diff) - OptLog2(bit)));
    else if (diff < bit)
        x = MakeBinary(0x537, type, x, Tuple::MakeIntConst(type, OptLog2(bit) - OptLog2(diff)));
    type = t->type;
    if (!IsOfType(x->type, type))
        x = OptInsertConvert(x, 0, type);
    __int64 low = Value(b), high = Value(a);
    if (high & low) {
        Tuple *common = Tuple::MakeIntConst(type, high & low);
        x = Tuple::MakeTmpBinary(0x532, type, x, common, 0, 0);
        if (!((1 << x->kind) & 0xffe)) {        // not IsLeaf: the original has a `test` here
            Tuple::DetachInstrMemRefRegs(x);
            x->mark = 2;
        }
    }
    if (parent)
        Tuple::ReplaceSrc(parent, t, x);
    else
        Tuple::Free(t);
    return x;
}
