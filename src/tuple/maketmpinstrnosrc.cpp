// tuple.obj: a temporary instruction that has no source of its own.

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM;

class Tuple {
    char field_0[0x24];
    union { int field_24; tagSYM *sym; };          // 0x24: the symbol a temporary stands for
public:
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *MakeInstrNoSrc(unsigned long op, TupleType type, Tuple *reg,
                                 void (__fastcall *fill)(Tuple *, Tuple *), Tuple *extra);
    static Tuple *MakeTmpInstrNoSrc(unsigned long op, TupleType type, void (__fastcall *fill)(Tuple *, Tuple *),
                                    Tuple *extra);
};

// The symbol as the tuple makers read it.
struct tagSYM {
    char field_0[0x18];
    Tuple *field_18;                               // 0x18: heads the list of tuples that define the symbol
};

// Makes a temporary of the type, then the instruction that defines it, and puts the instruction at the head
// of the temporary's list.
// @ 0x1014d2c0 open 93% frame: the original keeps a 4-byte slot it never uses, where the fourth saved register
// would go (push ecx before push ebx, pop ecx after it); this build saves three registers and has no slot
Tuple *Tuple::MakeTmpInstrNoSrc(unsigned long op, TupleType type, void (__fastcall *fill)(Tuple *, Tuple *), Tuple *extra)
{
    Tuple *reg = MakeTmpReg(type);
    Tuple *instr = MakeInstrNoSrc(op, type, reg, fill, extra);
    reg->sym->field_18 = instr;
    return instr;
}
