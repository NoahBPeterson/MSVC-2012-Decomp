// @ 0x10255030 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@111P6IX11@Z1@Z dead=6; frame align pad
// VECT_CgMdStoreNoncontiguous_f32x2 from vect_cg_md.obj: stores the two lanes of a vector to two addresses, the low
// lane straight from a copy, the high lane after a shuffle.
class TupleType {
public:
    unsigned bits;
    static bool EquivType(const TupleType &a, const TupleType &b);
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
    static Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src, InsertFn insert,
        Tuple *where);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall MakeIntrinsic(unsigned short intrinsic, TupleType type, Tuple *a, Tuple *b,
        InsertFn insert, Tuple *where);
    static Tuple *__fastcall MakeIntrinsic(unsigned short intrinsic, TupleType type, Tuple *a, Tuple *b, Tuple *c, Tuple *d,
        InsertFn insert, Tuple *where);
};

extern const TupleType g_103fa874;                        // the scalar float type
extern const TupleType g_103fa87c;                        // the type of a shuffle control

void __fastcall VECT_CgMdStoreNoncontiguous_f32x2(Tuple *t, Tuple **bases, Tuple *where)
{
    TupleType scalar = g_103fa874;
    TupleType wide = t->type;
    __assume(TupleType::EquivType(wide, wide));     // its address is taken, so it stays in the frame
    Tuple *low = Tuple::MakeTmpUnary(0x50d, wide, t, Tuple::InsertBefore, where);
    Tuple::MakeIntrinsic(0x756, scalar, bases[0], low->dst, Tuple::InsertBefore, where);
    Tuple *a = Tuple::MakeTmpUnary(0x50d, wide, t, Tuple::InsertBefore, where);
    Tuple *b = Tuple::MakeTmpUnary(0x50d, wide, t, Tuple::InsertBefore, where);
    Tuple *control = Tuple::MakeTmpUnary(0x50d, g_103fa87c, Tuple::MakeIntConst(g_103fa87c, 0xe5),
        Tuple::InsertBefore, where);
    Tuple::MakeIntrinsic(0x1ea, wide, t, a->dst, b->dst, control->dst, Tuple::InsertBefore, where);
    low = Tuple::MakeTmpUnary(0x50d, wide, t, Tuple::InsertBefore, where);
    Tuple::MakeIntrinsic(0x756, scalar, bases[1], low->dst, Tuple::InsertBefore, where);
}
