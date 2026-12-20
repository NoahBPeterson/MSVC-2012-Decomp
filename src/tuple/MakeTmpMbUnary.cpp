// tuple.obj: a temporary (register or variable) that receives the result of a memory-block unary instruction.
extern __declspec(thread) int tls_123f4;

enum { TYPE_SIZE_MASK = 0xfff, TYPE_KIND_SHIFT = 12, TYPE_KIND_MASK = 0x1f, TYPE_KIND_MEM = 6, TYPE_KIND_MEM2 = 7 };

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned Kind() const { return (bits >> TYPE_KIND_SHIFT) & TYPE_KIND_MASK; }
    unsigned short Size() const { return bits & TYPE_SIZE_MASK; }
};

class Tuple;
struct TmpInfo {
    char field_0[0x18];
    Tuple *def;
};

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    char field_4[0x20];
    TmpInfo *info;                                  // 0x24
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *MakeTmpVar(TupleType type);
    static Tuple *MakeMbUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                              void (__fastcall *finish)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpMbUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                                 void (__fastcall *finish)(Tuple *, Tuple *), Tuple *where);
};


// @ 0x1016e170 open 90% frame: original keeps an unused 4-byte stack slot (push ecx/pop ecx) and places the kind==7 and MakeTmpVar blocks last by the profile; body otherwise matches
Tuple *Tuple::MakeTmpMbUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                             void (__fastcall *finish)(Tuple *, Tuple *), Tuple *where)
{
    Tuple *tmp;
    if ((type.Kind() == TYPE_KIND_MEM || type.Kind() == TYPE_KIND_MEM2) &&
        type.Size() && type.Size() <= 8 && (type.Size() & (type.Size() - 1)) == 0 && !tls_123f4)
        tmp = MakeTmpReg(type);
    else
        tmp = MakeTmpVar(type);
    Tuple *instr = MakeMbUnary(op, type, tmp, a, b, finish, where);
    tmp->info->def = instr;
    return instr;
}
