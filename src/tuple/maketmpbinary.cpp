// Makes a binary instruction into a new temporary register and gives the register's symbol its definition.
struct tagSYM;
enum tagMEMPOOL { MP_HEAP = 0 };
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
    virtual int virtual_function_to_aid_debuggability();
    static void *operator new(unsigned, tagMEMPOOL);
    friend class RegTuple *NewTmpReg(class TupleType);
    friend class OpTuple *NewOp(unsigned long, class TupleType);
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, allocationFlags, condition;
    TupleType type;
    unsigned field_14;
    Tuple *prev;
    unsigned operandFlags;
    unsigned short line, field_22;
    Tuple(unsigned char k) : kind(k) {}
    static Tuple *UseLeaf(Tuple *);
    static void AppendSrcInstrMemRefRegs(Tuple *);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
};
class RegTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYM *sym, *reg;
    RegTuple() : Tuple(1) {}
};
class OpTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    unsigned field_24, field_28, field_2c;
    Tuple *src, *dst;
    unsigned field_38, field_3c;
    OpTuple() : Tuple(12) {}
};
struct tagSYM {
    char field_0[0x18];
    Tuple *def;
};
tagSYM *SymMakeTmpReg(TupleType);
unsigned long MapOpcode(unsigned long);
extern __declspec(thread) unsigned short tls_dcbc;
// A register tuple for a new temporary of the type.
static __forceinline RegTuple *NewTmpReg(TupleType type)
{
    tagSYM *sym = SymMakeTmpReg(type);
    RegTuple *reg = new(MP_HEAP) RegTuple;
    reg->opcode = MapOpcode(0x4fb);
    reg->type = type;
    reg->sym = sym;
    reg->reg = sym;
    return reg;
}
static __forceinline OpTuple *NewOp(unsigned long op, TupleType type)
{
    OpTuple *t = new(MP_HEAP) OpTuple;
    t->flags |= 1;
    t->opcode = MapOpcode(op);
    t->type = type;
    return t;
}
// @ 0x100bf6e0 forced 0,1,3,4,6,7,8,2,5; frame align pad; reg t326 esi
Tuple *Tuple::MakeTmpBinary(unsigned long op, TupleType type, Tuple *left, Tuple *right, Insert insert, Tuple *where)
{
    RegTuple *reg = NewTmpReg(type);
    OpTuple *t = NewOp(op, type);
    t->dst = UseLeaf(reg);
    t->src = UseLeaf(left);
    t->src->next = UseLeaf(right);
    AppendSrcInstrMemRefRegs(t);
    if (insert)
        insert(where, t);
    t->line = tls_dcbc;
    reg->sym->def = t;
    return t;
}
