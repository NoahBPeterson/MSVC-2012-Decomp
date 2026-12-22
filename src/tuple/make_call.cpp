enum tagMEMPOOL { DefaultPool = 0 };
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;
    char field_35[0x17];
    unsigned char field_4c : 4;
    unsigned char attr4 : 1;
    unsigned char attr5 : 1;
};
class Tuple {
    virtual int virtual_function_to_aid_debuggability();
    static void *operator new(unsigned, tagMEMPOOL);
public:
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags;
    unsigned short field_e;
    TupleType type;
    char field_14[0x1c];
    Tuple *src, *dst;
    char field_38[8];
    Tuple(unsigned char k) : kind(k) {}
    static Tuple *UseLeaf(Tuple *);
    static tagSYMBOL *GetCallFeSym(Tuple *);
    static void CompleteInstr(Tuple *, Tuple *, void (*)(Tuple *, Tuple *));
    static Tuple *MakeCall(unsigned long, TupleType, Tuple *, Tuple *, unsigned char,
                           void (*)(Tuple *, Tuple *), Tuple *);
};
class CallTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    unsigned char convention;
    char field_41[2];
    unsigned char field_43 : 2;
    unsigned char attr5 : 1;
    unsigned char attr4 : 1;
    char field_44[12];
    CallTuple() : Tuple(0xe) {}
};
unsigned long MapOpcode(unsigned long);

// @ 0x10047c20 forced 0,1,3,5,6,7,8,4,2
Tuple *Tuple::MakeCall(unsigned long opcode, TupleType type, Tuple *dst, Tuple *callee,
                       unsigned char convention, void (*insert)(Tuple *, Tuple *), Tuple *where)
{
    CallTuple *call = new (DefaultPool) CallTuple;
    call->flags |= 1;
    call->opcode = MapOpcode(opcode);
    call->type = type;
    call->convention = convention;
    if (dst)
        call->dst = UseLeaf(dst);
    call->src = UseLeaf(callee);
    tagSYMBOL *sym = GetCallFeSym(call);
    if (sym && sym->kind == 4) {
        unsigned attr5 = sym->attr5;
        __assume(attr5 <= 1);
        call->attr5 = attr5;
        unsigned attr4 = sym->attr4;
        __assume(attr4 <= 1);
        call->attr4 = attr4;
    }
    CompleteInstr(where, call, insert);
    return call;
}
