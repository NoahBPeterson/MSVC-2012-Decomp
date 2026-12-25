// build: ltcg
// @ 0x1016f610 forced 0,3,4,5,10,11,7,8,9,12,17,18,19,20,21,13,15,1,2,16,28,29,23,24,25,26,27,35,36,37,38,39,41,42,43,44,45,65,47,48,49,50,51,66,67,68,69,54,71,55,56,57,60,61,62,6,14,22,70,63,64,58,59,52,53,30,31,32,33,34,40,46,72; speed off; counts entry=1000000000 fill; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; cse L58#1 off; reg _b$1#1 ecx; reg s1346 ecx; reg s1424 edx; reg s1425 ecx; reg t1008 ecx; recalcload _low$1 off; recalcload _low$2 off; reg _low$1#1 ecx; recalcload _high$2 off; reg _bit$1#1 edx; prio _bit$2 last; slot _a$1$3643 -36; slot _compared$1$3647 -40; slot _low$1$3737 -40; slot _low$2$3738 -32; slot $T3049 -32; slot $T3504 -32; slot $T3597 -32; slot _high$2$3740 -36; slot _mask$3078 -32; slot _mask$3144 -32; slot _mask$3159 -32; slot @20 -32; slot @21 -32; slot @22 -32; slot @23 -32; slot @24 -32; order 20 6 < 3
// OptSingleBitQop: (x & single-bit ? a : b) where a and b differ in one bit -
// compute the result with shifts, masks and an or.

struct tagSYM {
    char field_0[8];
    unsigned char storage;              // 0x08
};
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct tagBLOCK;

enum TyBaseType { TY_BASE_CHAR = 1, TY_BASE_INT = 2 };
enum TyFEAlign { TY_FE_ALIGN_UNKNOWN = 0 };

class TupleType {
public:
    unsigned bits;                      // size in bytes: 12 bits, then the base type: 5 bits
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    __forceinline TyBaseType BaseType() const { return (TyBaseType)((bits >> 12) & 0x1f); }
    __forceinline unsigned short Size() const { return bits & 0xfff; }
    __forceinline int IsInteger() const 
    {
        int mask = (1 << BaseType()) & 0x1e;
        if (!mask)
            return 0;
        return mask;
    }
    static bool EquivType(const TupleType &, const TupleType &);
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

class Tuple {
public:
    void *field_0;
    Tuple *next;                        // 0x04
    unsigned long opcode;               // 0x08
    unsigned char kind;                 // 0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                     // 0x10
    int field_14;
    Tuple *prev;                        // 0x18
    tagBLOCK *block;                    // 0x1c
    int line;                           // 0x20
    union { tagSYM *sym; unsigned char mark; };              // 0x24
    __int64 iconst;                     // 0x28
    Tuple *src;                         // 0x30
    Tuple *dst;                         // 0x34
    int field_38;
    unsigned char field_3c;             // 0x3c
    static __int64 FixIval(__int64, TupleType);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static void RemoveSrc(Tuple *, Tuple *);
    static Tuple *UnlinkSrc(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static void DetachInstrMemRefRegs(Tuple *);
    static void Free(Tuple *);
};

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
    if (!t->type.IsInteger())
        return 0;
    Tuple *c = t->src;
    if (c->opcode != 0x53d)
        return 0;
    const TupleType &compared = c->type;
    if (!compared.IsInteger())
        return 0;
    Tuple *a, *b;
    if (t->field_3c == 2) {
        a = NextOf(NextOf(c));
        b = NextOf(c);
    } else if (t->field_3c == 1) {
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
    type = TupleType(TY_BASE_INT, t->type.Size() > compared.Size() ? t->type.Size() : compared.Size(), TY_FE_ALIGN_UNKNOWN);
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
