// build: ltcg
// VECT_CgMdTranslateReduce256 from vect_cg_md.obj: a 256-bit horizontal reduction done as two 128-bit reductions,
// the low half straight from a copy, the high half after a lane permute, and the two results combined with the
// add that fits the element type. VECT_CgMdGetPermuteIntrinsic and VECT_CgUnvectorizeType are calls of their own
// (noinline) in this whole-program file.
enum TyBaseType { TY_UNKNOWN = 0 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };

class TupleType {
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);

public:
    unsigned bits;
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    TupleType() {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple;
typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                 // +0x10
    char field_14[0x1c];
    Tuple *src;                                     // +0x30
    Tuple *dst;                                     // +0x34

    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static Tuple *__fastcall MakeTmpVar(TupleType type);
    static Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src, InsertFn insert,
        Tuple *where);
    static Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src, InsertFn insert,
        Tuple *where);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall MakeTmpIntrinsic(unsigned short intrinsic, TupleType type, Tuple *a, Tuple *b,
        InsertFn insert, Tuple *where);
    static Tuple *__fastcall MakeTmpIntrinsic(unsigned short intrinsic, TupleType type, Tuple *a, Tuple *b, Tuple *c,
        InsertFn insert, Tuple *where);
};

extern const TupleType g_103fa87c;                        // the type of a shuffle control

enum ISA_AVAILABILITY { ISA_NONE };
class VectorOpcodeTable {
public:
    unsigned short match(unsigned long opcode, TupleType type, int width, ISA_AVAILABILITY isa) const;
};
extern const VectorOpcodeTable vectorOpcodeTable;

extern TupleType g_103f38dc;
extern TupleType g_103f38e0;
extern TupleType g_103f38e4;

// The scalar type behind a vector type (vect_cg.obj), here for the whole-program build.
__declspec(noinline) TupleType __fastcall VECT_CgUnvectorizeType(TupleType type)
{
    switch ((type.bits >> 12) & 0x1f) {
    case 13:
        return g_103f38dc;
    case 12:
        return g_103f38e0;
    default:
        return g_103f38e4;
    }
}

// Its body (md.cpp) is here so that the whole-program build knows which registers the call leaves alone.
__declspec(noinline) unsigned short __fastcall VECT_CgMdGetPermuteIntrinsic(TupleType t)
{
    switch (t.bits) {
    case 0xc020: return 0x7f5;
    case 0xd020: return 0x7f6;
    default: return 0x7f7;
    }
}

template<class ReduceFn>
Tuple *__fastcall VECT_CgMdTranslateReduce256(Tuple *t, Tuple *where, ReduceFn reduce)
{
    TupleType wide = t->type;
    TupleType half;
    {   // made in a scope of its own and copied: the original keeps the half type in a register, not in Init's slot
        TupleType made((TyBaseType)wide.BaseType(), 16, TY_ALIGN_DEFAULT);
        half = made;
    }

    Tuple *low = Tuple::MakeTmpVar(half);
    Tuple::MakeUnary(0x514, half, low, t, Tuple::InsertBefore, where);
    Tuple *lowSum = reduce(low, where);

    Tuple *a = Tuple::MakeTmpUnary(0x50d, wide, t, Tuple::InsertBefore, where);
    Tuple *b = Tuple::MakeTmpUnary(0x50d, wide, t, Tuple::InsertBefore, where);
    Tuple *control = Tuple::MakeTmpUnary(0x50d, g_103fa87c, Tuple::MakeIntConst(g_103fa87c, 1),
        Tuple::InsertBefore, where);
    Tuple *permuted = Tuple::MakeTmpIntrinsic(VECT_CgMdGetPermuteIntrinsic(wide), wide, a->dst, b->dst,
        control->dst, Tuple::InsertBefore, where);

    Tuple *high = Tuple::MakeTmpVar(half);
    Tuple::MakeUnary(0x514, half, high, permuted->dst, Tuple::InsertBefore, where);
    Tuple *highSum = reduce(high, where);

    TupleType element = VECT_CgUnvectorizeType(half);
    Tuple *x = Tuple::MakeTmpUnary(0x50d, half, lowSum->dst, Tuple::InsertBefore, where);
    Tuple *y = Tuple::MakeTmpUnary(0x50d, half, highSum->dst, Tuple::InsertBefore, where);
    unsigned short add = vectorOpcodeTable.match(0x52c, element, half.Size() * 8, ISA_NONE);
    return Tuple::MakeTmpIntrinsic(add, half, x->dst, y->dst, Tuple::InsertBefore, where);
}

// @ 0x10254700 forced conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@11P6IX11@Z1@Z dead=5; conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@1P6IX11@Z1@Z dead=4; conv ?match@VectorOpcodeTable@@QBEGKVTupleType@@HW4ISA_AVAILABILITY@@@Z dead=0,4; order 0 2 < 5
template Tuple *__fastcall VECT_CgMdTranslateReduce256<Tuple *(__fastcall *)(Tuple *, Tuple *)>(Tuple *, Tuple *,
    Tuple *(__fastcall *)(Tuple *, Tuple *));
