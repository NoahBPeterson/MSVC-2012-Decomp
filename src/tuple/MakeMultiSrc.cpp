// tuple.obj: an operation instruction (OpTuple) with a chain of three sources. The last two Tuple* arguments
// and the finish callback are not used: the instruction is always inserted with Tuple::InsertBefore.
struct tagSYM;
enum tagMEMPOOL { MP_HEAP = 0 };
enum { KIND_OP = 0xc, TUPLE_IS_INSTR = 1 };

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
    static void *__fastcall operator new(unsigned n, tagMEMPOOL pool);
public:
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, field_e, condition;
    Tuple(unsigned char k) : kind(k) {}
    static Tuple *UseLeaf(Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void CompleteInstr(Tuple *instr, Tuple *src, void (__fastcall *finish)(Tuple *, Tuple *));
    static Tuple *MakeMultiSrc(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c, Tuple *d, Tuple *e,
                               void (__fastcall *finish)(Tuple *, Tuple *), Tuple *where);
};
unsigned long __fastcall MapOpcode(unsigned long op);

class TypedTuple : public Tuple {
public:
    TupleType type;
    unsigned field_14;
    Tuple *prev;
    unsigned field_1c;
    unsigned short line, field_22;
    TypedTuple(unsigned char k) : Tuple(k) {}
};
class OpTuple : public TypedTuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    unsigned field_24, field_28, field_2c;
    Tuple *src, *dst;
    char field_38[8];
    OpTuple() : TypedTuple(KIND_OP) {}
};

// @ 0x10044d70 layout
Tuple *Tuple::MakeMultiSrc(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c, Tuple *d, Tuple *e,
                           void (__fastcall *finish)(Tuple *, Tuple *), Tuple *where)
{
    OpTuple *t = new (MP_HEAP) OpTuple;
    t->flags |= TUPLE_IS_INSTR;
    t->opcode = MapOpcode(op);
    t->type = type;
    if (a) {
        Tuple *la = UseLeaf(a);
        t->src = la;
        if (b) {
            Tuple *lb = UseLeaf(b);
            la->next = lb;
            if (c)
                lb->next = UseLeaf(c);
        }
    }
    CompleteInstr(where, t, InsertBefore);
    return t;
}
