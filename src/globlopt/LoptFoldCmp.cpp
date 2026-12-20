// build: ltcg
// Fold a comparison of two operands: build the compare, a question that selects 1 or 0 from it, constant fold,
// and when the fold left a plain copy (0x510) at the end of the scratch list, hand back a copy of its source.
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagBLOCK;
struct tagFUNC;

class Tuple {
public:
    char field_0[8];
    int opcode;                 // 0x08
    char field_c[4];
    TupleType type;             // 0x10
    char field_14[4];
    Tuple *prev;                // 0x18
    char field_1c[0x14];
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    static Tuple *__fastcall MakeTmpQuestion(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, unsigned char,
                                             void (__fastcall *)(Tuple *, Tuple *), Tuple *);
};

// The standalone LTCG link places this part of the thread block at +0x10 (as loptscratchclear_1015bbb0_ltcg.cpp).
// scratchList is volatile: the original reloads the list head after the fold.
struct LoptFoldTls {
    char field_10[0xdde8 - 0x10];
    Tuple *volatile scratchList;    // 0xdde8
};
extern __declspec(thread) LoptFoldTls tls_10;
extern TupleType g_103e7908;

void __fastcall LoptCalcClear();
TupleType type_aryth(TupleType, TupleType);
void __fastcall InsertBefore(Tuple *, Tuple *);
Tuple *__fastcall MakeTmpCompare(unsigned long, Tuple *, TupleType, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall MakeIntConst(TupleType, __int64);
Tuple *__fastcall GoptConstantFold(Tuple *, tagBLOCK *, tagFUNC *);
Tuple *__fastcall Copy(Tuple *, int);

// Stand-in for the callee (the real one is matched in tuple/maketmpquestion.cpp). It reads no first argument, as the
// original does not, so the whole-program link leaves "op" out of the call. noinline keeps it a call.
static Tuple *volatile g_question_args[4];
static unsigned char volatile g_question_flag;
static void (__fastcall *volatile g_question_fill)(Tuple *, Tuple *);
static unsigned volatile g_question_type;
__declspec(noinline) Tuple *__fastcall Tuple::MakeTmpQuestion(unsigned long, TupleType type, Tuple *a, Tuple *b,
                                                              Tuple *cond, unsigned char flag,
                                                              void (__fastcall *fill)(Tuple *, Tuple *), Tuple *arg)
{
    g_question_args[0] = a;
    g_question_args[1] = b;
    g_question_args[2] = cond;
    g_question_args[3] = arg;
    g_question_flag = flag;
    g_question_fill = fill;
    g_question_type = type.bits;
    return g_question_args[0];
}

// A second caller of the question with another callback: the whole-program link would otherwise see that every
// caller passes InsertBefore and leave the callback out of the call.
Tuple *LoptFoldCmpOtherCaller(Tuple *a, Tuple *b, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where)
{
    return Tuple::MakeTmpQuestion(0x53e, g_103e7908, a, b, a, 0, insert, where);
}

// @ 0x10162820 open 90% frame: the original reserves a second unused stack slot (push ecx) and loads the Copy argument through eax; the build has one slot and uses ecx. A stand-in MakeTmpQuestion with a second caller (ltcg) drops the unread op as the original does.
Tuple *__fastcall LoptFoldCmp(Tuple *a, Tuple *b, unsigned char flag)
{
    LoptCalcClear();
    Tuple *where = tls_10.scratchList;
    Tuple *cmp = MakeTmpCompare(0x53d, a, type_aryth(a->type, b->type), b, InsertBefore, where);
    Tuple::MakeTmpQuestion(0x53e, g_103e7908, cmp->dst, MakeIntConst(g_103e7908, 1), MakeIntConst(g_103e7908, 0), flag,
                           InsertBefore, where);
    GoptConstantFold(cmp, 0, 0);
    Tuple *result = 0;
    if (tls_10.scratchList->prev->opcode == 0x510)
        result = Copy(tls_10.scratchList->prev->src, 0);
    return result;
}
