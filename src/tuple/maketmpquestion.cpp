// build: ltcg
// tuple.obj: a temporary register and the conditional instruction that defines it.

#include "symbol.h"

extern tagSYM *__fastcall SymAlloc(unsigned char kind);   // only declared: the stubs keep the registers unknown

// Stand-ins with the callees' meaning (the originals are not matched): a new temporary of the type with a
// symbol of its own, and the new conditional instruction on the operands, remembered here. The question reads
// no first argument, as the original does not: the whole-program link then leaves it out of the call. noinline
// keeps them calls, and the volatile pointer keeps the temporary unknown to the caller.
// (Plain storage: a static Tuple would add a constructor call at start-up.)
static int g_tmp_reg[sizeof(Tuple) / sizeof(int)];
static Tuple *volatile g_tmp_reg_ptr = (Tuple *)g_tmp_reg;
static unsigned volatile g_question_type;
static Tuple *volatile g_question_args[6];
static unsigned char volatile g_question_flag;

__declspec(noinline) Tuple *Tuple::MakeTmpReg(TupleType type)
{
    ((Tuple *)g_tmp_reg)->type = type;
    ((Tuple *)g_tmp_reg)->sym = SymAlloc(3);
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
    return (Tuple *)operator new(0x40, (tagMEMPOOL)0);
}

// Makes a temporary of the type, then the instruction that defines it conditionally, puts the instruction at
// the head of the temporary's list, and hands back the instruction.
// @ 0x10163030 exact
Tuple *Tuple::MakeTmpQuestion(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *cond, unsigned char flag,
                              void (__fastcall *fill)(Tuple *, Tuple *), Tuple *arg)
{
    Tuple *tmp = MakeTmpReg(type);
    Tuple *instr = MakeQuestion(op, type, tmp, a, b, cond, flag, fill, arg);
    tmp->sym->definition = instr;
    return instr;
}
