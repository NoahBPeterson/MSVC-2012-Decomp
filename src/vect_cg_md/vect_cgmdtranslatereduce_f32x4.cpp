// VECT_CgMdTranslateReduce_f32x4 from vect_cg_md.obj: adds up the four floats of a vector. The two halves are
// added after a shuffle, then the two remaining lanes after a second shuffle.
class TupleType {
public:
    unsigned bits;
    explicit TupleType(unsigned b) : bits(b) {}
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
    static Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src, InsertFn insert,
        Tuple *where);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall MakeIntrinsic(unsigned short intrinsic, TupleType type, Tuple *a, Tuple *b, Tuple *c,
        InsertFn insert, Tuple *where);
    static Tuple *__fastcall MakeTmpIntrinsic(unsigned short intrinsic, TupleType type, Tuple *a, Tuple *b,
        InsertFn insert, Tuple *where);
    static Tuple *__fastcall MakeTmpIntrinsic(unsigned short intrinsic, TupleType type, Tuple *a, Tuple *b, Tuple *c,
        InsertFn insert, Tuple *where);
};

// @ 0x10255510 open 87% regalloc: the original keeps the copy opcode 0x50d in ebx and the insert point in edi over two calls, ours the other way round; the two- and three-operand MakeTmpIntrinsic push a dead insert function (conv dead=4, dead=5)
Tuple *__fastcall VECT_CgMdTranslateReduce_f32x4(Tuple *t, Tuple *before)
{
    TupleType type = t->type;
    Tuple *a = Tuple::MakeTmpUnary(0x50d, type, t, Tuple::InsertBefore, before);
    Tuple *b = Tuple::MakeTmpUnary(0x50d, type, t, Tuple::InsertBefore, before);
    Tuple *high = Tuple::MakeTmpIntrinsic(0x215, type, a->dst, b->dst, Tuple::InsertBefore, before);
    high = Tuple::MakeTmpUnary(0x50d, type, high->dst, Tuple::InsertBefore, before);
    Tuple *low = Tuple::MakeTmpUnary(0x50d, type, t, Tuple::InsertBefore, before);
    Tuple *sum = Tuple::MakeTmpVar(type);
    Tuple::MakeIntrinsic(0x1b7, type, sum, high->dst, low->dst, Tuple::InsertBefore, before);

    Tuple *c = Tuple::MakeTmpUnary(0x50d, type, sum, Tuple::InsertBefore, before);
    Tuple *d = Tuple::MakeTmpUnary(0x50d, type, sum, Tuple::InsertBefore, before);
    Tuple *control = Tuple::MakeTmpUnary(0x50d, TupleType(0x2004), Tuple::MakeIntConst(TupleType(0x2004), 0xf5),
        Tuple::InsertBefore, before);
    Tuple *second = Tuple::MakeTmpIntrinsic(0x1ea, type, c->dst, d->dst, control->dst, Tuple::InsertBefore, before);
    Tuple *first = Tuple::MakeTmpUnary(0x50d, type, sum, Tuple::InsertBefore, before);
    second = Tuple::MakeTmpUnary(0x50d, type, second->dst, Tuple::InsertBefore, before);
    return Tuple::MakeTmpIntrinsic(0x1b6, type, first->dst, second->dst, Tuple::InsertBefore, before);
}
