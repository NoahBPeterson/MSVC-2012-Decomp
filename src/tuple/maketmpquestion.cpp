// build: ltcg
// tuple.obj: a temporary register and the conditional instruction that defines it.

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM;

class Tuple {
    char field_0[0x10];
    TupleType type;                                // 0x10
    char field_14[0x24 - 0x14];
    union { int field_24; tagSYM *sym; };          // 0x24: the symbol a temporary stands for
public:
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *MakeQuestion(unsigned long op, TupleType type, Tuple *reg, Tuple *a, Tuple *b, Tuple *cond,
                               unsigned char flag, void (__fastcall *fill)(Tuple *, Tuple *), Tuple *arg);
    static Tuple *MakeTmpQuestion(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *cond,
                                  unsigned char flag, void (__fastcall *fill)(Tuple *, Tuple *), Tuple *arg);
    static void *operator new(unsigned size, unsigned pool);   // only declared: the stub of the link
};

// The symbol as the tuple makers read it.
struct tagSYM {
    char field_0[0x18];
    Tuple *field_18;                               // 0x18: heads the list of tuples that define the symbol
};

struct tagSYM;
extern tagSYM *__fastcall SymAlloc(unsigned char kind);   // only declared: the stubs keep the registers unknown

// Stand-ins with the callees' meaning (the originals are not matched): a new temporary of the type with a
// symbol of its own, and the new conditional instruction on the operands, remembered here. The question reads
// no first argument, as the original does not: the whole-program link then leaves it out of the call. noinline
// keeps them calls, and the volatile pointer keeps the temporary unknown to the caller.
static Tuple g_tmp_reg;
static Tuple *volatile g_tmp_reg_ptr = &g_tmp_reg;
static unsigned volatile g_question_type;
static Tuple *volatile g_question_args[6];
static unsigned char volatile g_question_flag;

__declspec(noinline) Tuple *Tuple::MakeTmpReg(TupleType type)
{
    g_tmp_reg.type = type;
    g_tmp_reg.sym = SymAlloc(3);
    return g_tmp_reg_ptr;
}

__declspec(noinline) Tuple *Tuple::MakeQuestion(unsigned long, TupleType type, Tuple *reg, Tuple *a, Tuple *b,
                                                Tuple *cond, unsigned char flag, void (__fastcall *fill)(Tuple *, Tuple *),
                                                Tuple *arg)
{
    g_question_type = type.bits;
    g_question_args[0] = reg;
    g_question_args[1] = a;
    g_question_args[2] = b;
    g_question_args[3] = cond;
    g_question_args[4] = (Tuple *)fill;
    g_question_args[5] = arg;
    g_question_flag = flag;
    return (Tuple *)operator new(0x40, 0);
}

// Makes a temporary of the type, then the instruction that defines it conditionally, puts the instruction at
// the head of the temporary's list, and hands back the instruction.
// @ 0x10163030 exact
Tuple *Tuple::MakeTmpQuestion(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *cond, unsigned char flag,
                              void (__fastcall *fill)(Tuple *, Tuple *), Tuple *arg)
{
    Tuple *tmp = MakeTmpReg(type);
    Tuple *instr = MakeQuestion(op, type, tmp, a, b, cond, flag, fill, arg);
    tmp->sym->field_18 = instr;
    return instr;
}
