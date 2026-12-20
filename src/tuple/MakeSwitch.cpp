// tuple.obj: a switch instruction.
struct tagSYMBOL;
enum tagMEMPOOL { MP_HEAP = 0, MP_OP = 27 };

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
    static void *operator new(unsigned, tagMEMPOOL);
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, field_e, condition;
    Tuple(unsigned char k) : kind(k) {}

    static Tuple *MakeSwitch(unsigned long opcode, TupleType type, Tuple *src, Tuple *target,
                             Tuple *extra, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *UseLeaf(Tuple *t);
    static Tuple *AddToBranchList(Tuple *a, Tuple *b);
    static void CompleteInstr(Tuple *instr, Tuple *src, void (__fastcall *finish)(Tuple *, Tuple *));
};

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
    unsigned field_38;
    Tuple *target;
    OpTuple(unsigned char k) : TypedTuple(k) {}
};
class SwitchTuple : public OpTuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *cases;
    unsigned field_44[4];
    SwitchTuple() : OpTuple(0x13) {}
};

unsigned long MapOpcode(unsigned long);

// @ 0x101664c0 layout
Tuple *Tuple::MakeSwitch(unsigned long opcode, TupleType type, Tuple *src, Tuple *target,
                         Tuple *extra, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where)
{
    SwitchTuple *t = new(MP_HEAP) SwitchTuple;
    t->flags |= 1;
    t->opcode = MapOpcode(opcode);
    t->type = type;
    t->cases = 0;
    t->target = target;
    if (target)
        AddToBranchList(target, t);
    if (src)
        t->src = UseLeaf(src);
    CompleteInstr(where, t, insert);
    return t;
}
