// build: ltcg
// @ 0x1016f610 open 88% regalloc: the same calls and tests; not byte-exact with any lines tried. `conv Init dead=3; speed off; counts entry=1000000000 fill` gives most of the original's instructions; on top of that some cse sites off and registers for t (ebx), c (edx), x (ebx), left (esi) and the constant 1 (edi) bring the start close. Left: x->next and left->next are read again at each use, a and b are kept and their `and` computed twice, the constant 0x180 and the type in registers, and the block order
// OptSingleBitQop: (x & single-bit ? a : b) where a and b differ in one bit -
// compute the result with shifts, masks and an or.

struct tagSYM {
    char field_0[8];
    unsigned char storage;              // 0x08
};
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
    int mask = (1 << t->kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int IsLeaf(Tuple *t) { return KindIn(t, 0xffe); }

static __forceinline int IsConst(Tuple *t) { return KindIn(t, 0x180); }
// Read again at each use in the original: by value, with the assertion after the read.
static __forceinline __int64 Value(Tuple *t) { __int64 value = t->iconst; __assume(t != 0); return value; }
static __forceinline Tuple *NextOf(Tuple *t) { Tuple *next = t->next; __assume(t != 0); return next; }
static __forceinline bool IsZero(Tuple *t) { return IsConst(t) && t->iconst == 0; }
static __forceinline bool IsSingleBit(__int64 value) { return value > 0 && (value & (value - 1)) == 0; }
static __forceinline bool IsBitConst(Tuple *t) { return Value(t) > 0 && (Value(t) & (Value(t) - 1)) == 0; }
static __forceinline Tuple *MakeBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b)
{
    Tuple *t = Tuple::MakeTmpBinary(op, type, a, b, 0, 0);
    if (!IsLeaf(t)) {
        Tuple::DetachInstrMemRefRegs(t);
        t->mark = 2;
    }
    return t;
}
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
        b = c->next;
        a = b->next;
    } else if (t->field_3c == 1) {
        a = c->next;
        b = a->next;
    } else {
        return 0;
    }
    if (!IsConst(b) || !IsConst(a))
        return 0;
    __int64 diff = a->iconst ^ b->iconst;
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
    if (a->iconst > b->iconst)
        x = MakeBinary(0x533, x->type, x, Tuple::MakeIntConst(x->type, bit));
    TupleType type;
    type = TupleType(TY_BASE_INT, t->type.Size() > compared.Size() ? t->type.Size() : compared.Size(), TY_FE_ALIGN_UNKNOWN);
    if (!TupleType::EquivType(type, compared))
        x = OptInsertConvert(x, 0, type);
    if (diff > bit)
        x = MakeBinary(0x530, type, x, Tuple::MakeIntConst(type, OptLog2(diff) - OptLog2(bit)));
    else if (diff < bit)
        x = MakeBinary(0x537, type, x, Tuple::MakeIntConst(type, OptLog2(bit) - OptLog2(diff)));
    type = t->type;
    if (!TupleType::EquivType(x->type, type))
        x = OptInsertConvert(x, 0, type);
    if (a->iconst & b->iconst)
        x = MakeBinary(0x532, type, x, Tuple::MakeIntConst(type, a->iconst & b->iconst));
    if (parent)
        Tuple::ReplaceSrc(parent, t, x);
    else
        Tuple::Free(t);
    return x;
}
