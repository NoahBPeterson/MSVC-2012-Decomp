// Makes the assumption block that bounds an inner loop's variable by its limit.
#include "tuple.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMBOL;
struct tagSYM { TupleType type; };
extern TupleType g_103e81dc;
// @ 0x101d9920 forced conv ?MakeTmpQuestion@Tuple@@SIPAV1@KVTupleType@@PAV1@11EP6IX11@Z1@Z dead=0; frame align on
Tuple *__fastcall OmpMakeInnerLoopAssume(unsigned char kind, tagSYM *var, tagSYM *limit)
{
    Tuple *except = Tuple::MakeExcept(0x58d, g_103e81dc);
    Tuple *block = Tuple::MakeBlock();
    except->field_3c = (int)block;
    Tuple *test = Tuple::MakeTmpCompare(0x53d, var->type, Tuple::MakeSymSimple(var), Tuple::MakeSymSimple(limit), Tuple::InsertListAfter, block);
    Tuple *question = Tuple::MakeTmpQuestion(0x50d, g_103e81dc, test->dst, Tuple::MakeIntConst(g_103e81dc, 1), Tuple::MakeIntConst(g_103e81dc, 0),
                                             kind != 4 ? 6 : 5, Tuple::InsertListAfter, test);
    Tuple *assume = Tuple::MakeExcept(0x58e, g_103e81dc);
    Tuple::AppendSrc(assume, question->dst);
    Tuple::InsertListAfter(question, assume, 0);
    return except;
}
