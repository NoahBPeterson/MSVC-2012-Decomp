// build: ltcg
// VECT_CgMdStoreNoncontiguous256 from vect_cg_md.obj: a 256-bit store to separate addresses done as two 128-bit
// stores, the low half straight from a copy, the high half after a lane permute. The permute intrinsic is chosen
// by VECT_CgMdGetPermuteIntrinsic, a call of its own (noinline) in this whole-program file.
enum TyBaseType { TY_UNKNOWN = 0 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };

class TupleType {
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);

public:
    unsigned bits;
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    TupleType() {}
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
    static Tuple *__fastcall MakeTmpIntrinsic(unsigned short intrinsic, TupleType type, Tuple *a, Tuple *b, Tuple *c,
        InsertFn insert, Tuple *where);
};

extern const TupleType g_103fa87c;                        // the type of a shuffle control

// Its body (md.cpp) is here so that the whole-program build knows which registers the call leaves alone.
__declspec(noinline) unsigned short __fastcall VECT_CgMdGetPermuteIntrinsic(TupleType t)
{
    switch (t.bits) {
    case 0xc020: return 0x7f5;
    case 0xd020: return 0x7f6;
    default: return 0x7f7;
    }
}

template<class StoreFn>
void __fastcall VECT_CgMdStoreNoncontiguous256(StoreFn store, Tuple *t, Tuple **bases, Tuple *where)
{
    TupleType wide = t->type;
    TupleType half;
    {   // made in a scope of its own and copied: the original keeps the half type in a register, not in Init's slot
        TupleType made((TyBaseType)wide.BaseType(), 16, TY_ALIGN_DEFAULT);
        half = made;
    }

    Tuple *low = Tuple::MakeTmpVar(half);
    Tuple::MakeUnary(0x514, half, low, t, Tuple::InsertBefore, where);
    store(low, bases, where);

    Tuple *a = Tuple::MakeTmpUnary(0x50d, wide, t, Tuple::InsertBefore, where);
    Tuple *b = Tuple::MakeTmpUnary(0x50d, wide, t, Tuple::InsertBefore, where);
    Tuple *control = Tuple::MakeTmpUnary(0x50d, g_103fa87c, Tuple::MakeIntConst(g_103fa87c, 1),
        Tuple::InsertBefore, where);
    Tuple *permuted = Tuple::MakeTmpIntrinsic(VECT_CgMdGetPermuteIntrinsic(wide), wide, a->dst, b->dst,
        control->dst, Tuple::InsertBefore, where);

    Tuple *high = Tuple::MakeTmpVar(half);
    Tuple::MakeUnary(0x514, half, high, permuted->dst, Tuple::InsertBefore, where);
    store(high, bases + half.Size() / bases[0]->type.Size(), where);
}

// @ 0x102545b0 forced conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@11P6IX11@Z1@Z dead=5; inline ??$VECT_CgMdStoreNoncontiguous256@P6IXPAVTuple@@PAPAV1@0@Z@@YIXP6IXPAVTuple@@PAPAV0@0@Z010@Z ??0TupleType@@QAE@XZ#1 no
template void __fastcall VECT_CgMdStoreNoncontiguous256<void (__fastcall *)(Tuple *, Tuple **, Tuple *)>(
    void (__fastcall *)(Tuple *, Tuple **, Tuple *), Tuple *, Tuple **, Tuple *);
