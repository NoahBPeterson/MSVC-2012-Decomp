// tuple.obj: a return instruction (ReturnTuple) with one source. The first Tuple* argument is not used.
struct tagSYM;
enum tagMEMPOOL { MP_HEAP = 0 };
enum { KIND_RETURN = 0xf, TUPLE_IS_INSTR = 1 };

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
    static void AppendSrcInstrMemRefRegs(Tuple *t);
    static Tuple *MakeReturn(unsigned long op, TupleType type, Tuple *unused, Tuple *src,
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
public:
    unsigned field_24, field_28, field_2c;
    Tuple *src, *dst;
    OpTuple(unsigned char k) : TypedTuple(k) {}
};
class ReturnTuple : public OpTuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    char field_38[8];
    ReturnTuple() : OpTuple(KIND_RETURN) {}
};

extern __declspec(thread) unsigned short tls_dcbc;   // the thread data at +0xdcbc: the current source line

// @ 0x101813a0 layout
Tuple *Tuple::MakeReturn(unsigned long op, TupleType type, Tuple *unused, Tuple *src,
                         void (__fastcall *finish)(Tuple *, Tuple *), Tuple *where)
{
    ReturnTuple *t = new (MP_HEAP) ReturnTuple;
    t->flags |= TUPLE_IS_INSTR;
    t->opcode = MapOpcode(op);
    t->type = type;
    if (src)
        t->src = UseLeaf(src);
    AppendSrcInstrMemRefRegs(t);
    if (finish)
        finish(where, t);
    t->line = tls_dcbc;
    return t;
}
