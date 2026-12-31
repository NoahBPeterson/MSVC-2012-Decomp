// build: ltcg
// Folding the comparison of two tuples to a constant (globlopt.obj): `(a op b) ? 1 : 0` is built on the calculation
// list and folded there.
#include "tuple.h"
#include "context.h"
struct tagBLOCK;
struct tagFUNC;
struct tagSYM;
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };



struct tagSYM {
    unsigned char field_0[0x18];
    Tuple *definition;              // 0x18
};

void LoptCalcClear();
TupleType type_aryth(TupleType a, TupleType b);
Tuple *GoptConstantFold(Tuple *t, tagBLOCK *block, tagFUNC *func);

extern TupleType g_103e7908;        // the type of an int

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
    Tuple *end = tlsContext.calcList;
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
    Tuple *end = tlsContext.calcList;
    Tuple *compare = Tuple::MakeTmpCompare(0x53d, type_aryth(a->type, b->type), a, b, Tuple::InsertBefore, end);
    Tuple::MakeTmpQuestion(0x53e, g_103e7908, compare->dst, Tuple::MakeIntConst(g_103e7908, 1),
                           Tuple::MakeIntConst(g_103e7908, 0), condition, Tuple::InsertBefore, end);
    GoptConstantFold(compare, 0, 0);
    Tuple *result = 0;
    if (LastCalculated()->opcode_u32 == 0x510)
        result = Tuple::Copy(LastCalculated()->src, MEMPOOL_DEFAULT);
    return result;
}
