// VECT_CgMdStoreNoncontiguous_f32x4 from vect_cg_md.obj: stores the four lanes of a vector to four addresses. The low
// lane is stored straight from a copy; the vector is then shuffled so that the next lane comes to the bottom, three
// times, each followed by a store of the low lane.
class TupleType {
public:
    unsigned bits;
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
    static Tuple *__fastcall MakeIntrinsic(unsigned short intrinsic, TupleType type, Tuple *a, Tuple *b, Tuple *c,
        InsertFn insert, Tuple *where);
    static Tuple *__fastcall MakeIntrinsic(unsigned short intrinsic, TupleType type, Tuple *a, Tuple *b, Tuple *c, Tuple *d,
        InsertFn insert, Tuple *where);
};

extern const TupleType g_103fa874;                        // the scalar float type
extern const TupleType g_103fa87c;                        // the type of a shuffle control

// @ 0x10255160 open 74% regalloc: the original keeps the wide type, t and bases in frame slots of an 8-aligned frame (frame align on) and uses edi for short-lived values and constants, ours keeps the wide type in esi; the four-operand MakeIntrinsic pushes a dead insert function (conv dead=6)
void __fastcall VECT_CgMdStoreNoncontiguous_f32x4(Tuple *t, Tuple **bases, Tuple *where)
{
    TupleType scalar = g_103fa874;
    TupleType wide = t->type;
    Tuple *low = Tuple::MakeTmpUnary(0x50d, wide, t, Tuple::InsertBefore, where);
    Tuple::MakeIntrinsic(0x756, scalar, bases[0], low->dst, Tuple::InsertBefore, where);

    Tuple *a = Tuple::MakeTmpUnary(0x50d, wide, t, Tuple::InsertBefore, where);
    Tuple *b = Tuple::MakeTmpUnary(0x50d, wide, t, Tuple::InsertBefore, where);
    Tuple *control = Tuple::MakeTmpUnary(0x50d, g_103fa87c, Tuple::MakeIntConst(g_103fa87c, 0xe5),
        Tuple::InsertBefore, where);
    Tuple::MakeIntrinsic(0x1ea, wide, t, a->dst, b->dst, control->dst, Tuple::InsertBefore, where);
    low = Tuple::MakeTmpUnary(0x50d, wide, t, Tuple::InsertBefore, where);
    Tuple::MakeIntrinsic(0x756, scalar, bases[1], low->dst, Tuple::InsertBefore, where);

    a = Tuple::MakeTmpUnary(0x50d, wide, t, Tuple::InsertBefore, where);
    b = Tuple::MakeTmpUnary(0x50d, wide, t, Tuple::InsertBefore, where);
    Tuple::MakeIntrinsic(0x1eb, wide, t, a->dst, b->dst, Tuple::InsertBefore, where);
    low = Tuple::MakeTmpUnary(0x50d, wide, t, Tuple::InsertBefore, where);
    Tuple::MakeIntrinsic(0x756, scalar, bases[2], low->dst, Tuple::InsertBefore, where);

    a = Tuple::MakeTmpUnary(0x50d, wide, t, Tuple::InsertBefore, where);
    b = Tuple::MakeTmpUnary(0x50d, wide, t, Tuple::InsertBefore, where);
    Tuple::MakeIntrinsic(0x1eb, wide, t, a->dst, b->dst, Tuple::InsertBefore, where);
    low = Tuple::MakeTmpUnary(0x50d, wide, t, Tuple::InsertBefore, where);
    Tuple::MakeIntrinsic(0x756, scalar, bases[3], low->dst, Tuple::InsertBefore, where);
}
