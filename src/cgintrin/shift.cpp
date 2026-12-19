// cgintrin.obj: a shift intrinsic.

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

extern TupleType g_103fa5cc;          // the type the count of the shift is forced to

class Tuple {
public:
    char field_0[0x10];
    TupleType type;                   // 0x10
    char field_14[0x34 - 0x14];
    Tuple *dst;                       // 0x34
    static Tuple *MakeBinary(const unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *cb)(Tuple *, Tuple *), Tuple *d);
    static void InsertBefore(Tuple *where, Tuple *t);
};

Tuple *__fastcall LoForceOprToType(Tuple *t, TupleType ty, Tuple *dst);

// The shift itself, with its count forced to the type of a shift count, put in front of the instruction.
// @ 0x10155ad0 exact
Tuple *__fastcall CgiShift(Tuple *t, Tuple **args, const unsigned long opcode)
{
    return Tuple::MakeBinary(opcode, t->type, t->dst, args[0], LoForceOprToType(args[1], g_103fa5cc, t),
                             Tuple::InsertBefore, t);
}
