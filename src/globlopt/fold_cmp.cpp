// build: ltcg
// Folding the comparison of two tuples to a constant (globlopt.obj): `(a op b) ? 1 : 0` is built on the calculation
// list and folded there.
struct tagBLOCK;
struct tagFUNC;
struct tagSYM;
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    // TupleType arguments are copy-constructed into their stack slots.
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);

    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char field_d[3];
    TupleType type;                 // 0x10
    unsigned field_14;
    Tuple *prev;                    // 0x18
    unsigned char field_1c[8];
    tagSYM *sym;                    // 0x24: the symbol a temporary stands for
    unsigned char field_28[8];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *MakeTmpCompare(unsigned long op, TupleType type, Tuple *left, Tuple *right, Insert insert,
                                 Tuple *where);
    static Tuple *MakeQuestion(unsigned long op, TupleType type, Tuple *dst, Tuple *cond, Tuple *yes, Tuple *no,
                               unsigned char condition, Insert insert, Tuple *where);
    static Tuple *MakeTmpQuestion(unsigned long op, TupleType type, Tuple *cond, Tuple *yes, Tuple *no,
                                  unsigned char condition, Insert insert, Tuple *where);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
};

struct tagSYM {
    unsigned char field_0[0x18];
    Tuple *definition;              // 0x18
};

void LoptCalcClear();
TupleType type_aryth(TupleType a, TupleType b);
Tuple *GoptConstantFold(Tuple *t, tagBLOCK *block, tagFUNC *func);

extern TupleType g_103e7908;        // the type of an int
// The thread's block from offset 0x90 on, where the link of this one file puts it.
struct LoptThreadState {
    unsigned char field_90[0xdde8 - 0x90];
    Tuple *calcEnd;                 // 0xdde8: the last block tuple of the calculation list
};
extern __declspec(thread) LoptThreadState tls_90;

// The body src/tuple/maketmpquestion.cpp matches, here for the whole-program link: it reads no opcode, so the call
// below passes none.
static Tuple *volatile g_question_args[6];
static unsigned volatile g_question_type;
static unsigned char volatile g_question_condition;

__declspec(noinline) Tuple *Tuple::MakeQuestion(unsigned long, TupleType type, Tuple *dst, Tuple *cond, Tuple *yes,
                                                Tuple *no, unsigned char condition, Insert insert, Tuple *where)
{
    g_question_type = type.bits;
    g_question_args[0] = dst;
    g_question_args[1] = cond;
    g_question_args[2] = yes;
    g_question_args[3] = no;
    g_question_args[4] = (Tuple *)insert;
    g_question_args[5] = where;
    g_question_condition = condition;
    return Copy(dst, MEMPOOL_DEFAULT);
}

__declspec(noinline) Tuple *Tuple::MakeTmpQuestion(unsigned long op, TupleType type, Tuple *cond, Tuple *yes, Tuple *no,
                                                   unsigned char condition, Insert insert, Tuple *where)
{
    Tuple *tmp = MakeTmpReg(type);
    Tuple *instr = MakeQuestion(op, type, tmp, cond, yes, no, condition, insert, where);
    tmp->sym->definition = instr;
    return instr;
}

// The last instruction of the calculation list. The assumption makes c2 read the list again at every use.
static __forceinline Tuple *LastCalculated()
{
    Tuple *end = tls_90.calcEnd;
    __assume(end != 0);
    return end->prev;
}

// Another caller, with another place to insert: without one the link knows the argument and passes none.
Tuple *AppendQuestion(TupleType type, Tuple *cond, Tuple *yes, Tuple *no, unsigned char condition, Tuple *where)
{
    return Tuple::MakeTmpQuestion(0x53e, type, cond, yes, no, condition, Tuple::InsertAfter, where);
}

// @ 0x10162820 forced frame align pad; cse L10#5 off; reg s358 eax
Tuple *LoptFoldCmp(Tuple *a, Tuple *b, unsigned char condition)
{
    LoptCalcClear();
    Tuple *end = tls_90.calcEnd;
    Tuple *compare = Tuple::MakeTmpCompare(0x53d, type_aryth(a->type, b->type), a, b, Tuple::InsertBefore, end);
    Tuple::MakeTmpQuestion(0x53e, g_103e7908, compare->dst, Tuple::MakeIntConst(g_103e7908, 1),
                           Tuple::MakeIntConst(g_103e7908, 0), condition, Tuple::InsertBefore, end);
    GoptConstantFold(compare, 0, 0);
    Tuple *result = 0;
    if (LastCalculated()->opcode == 0x510)
        result = Tuple::Copy(LastCalculated()->src, MEMPOOL_DEFAULT);
    return result;
}
