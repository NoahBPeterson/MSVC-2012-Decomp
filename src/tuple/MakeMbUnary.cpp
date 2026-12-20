// tuple.obj: a memory-block unary instruction (MbOpTuple) with two sources.
struct tagSYM;
enum tagMEMPOOL { MP_HEAP = 0 };
enum { KIND_MBOP = 0xd, TUPLE_IS_INSTR = 1, LEAF_KEEP = 0x40 };

class TupleType {
public:
    unsigned bits;
};

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
    static void *__fastcall operator new(unsigned n, tagMEMPOOL pool);
public:
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;
    char field_14[0x8];
    unsigned char field_1c_flags;                   // 0x1c: 0x40 = the leaf is kept
    char field_1d[0x13];
    Tuple *src2;                                    // 0x30
    Tuple *src1;                                    // 0x34

    Tuple(unsigned char k) : kind(k) {}
    static void Free(Tuple *t);
    static Tuple *UseLeaf(Tuple *t);
    static void CompleteInstr(Tuple *instr, Tuple *src, void (__fastcall *finish)(Tuple *, Tuple *));
    static Tuple *MakeMbUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                              void (__fastcall *finish)(Tuple *, Tuple *), Tuple *where);
};
unsigned long __fastcall MapOpcode(unsigned long op);

class MbOpTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    char field_38[8];
    MbOpTuple() : Tuple(KIND_MBOP) {}
};

// @ 0x1016e210 layout
Tuple *Tuple::MakeMbUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                          void (__fastcall *finish)(Tuple *, Tuple *), Tuple *where)
{
    MbOpTuple *t = new (MP_HEAP) MbOpTuple;
    t->flags |= TUPLE_IS_INSTR;
    t->opcode = MapOpcode(op);
    t->type = type;
    t->src1 = UseLeaf(a);
    t->src2 = UseLeaf(b);
    if (!(c->field_1c_flags & LEAF_KEEP))
        Free(c);
    CompleteInstr(where, t, finish);
    return t;
}
