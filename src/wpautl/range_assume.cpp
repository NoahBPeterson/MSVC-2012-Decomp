#include "tuple.h"
extern TupleType g_103f9880;

// @ 0x101b0880 forced conv ?MakeTmpQuestion@Tuple@@SIPAV1@KVTupleType@@PAV1@11EP6IX11@Z1@Z dead=0
Tuple *WpaGenRangeAssume(Tuple *left, Tuple *right, TupleType type, unsigned char condition)
{
    Tuple *begin = Tuple::MakeExcept(0x58d, g_103f9880);
    begin->condSetterList = Tuple::MakeBlock();
    Tuple *compare = Tuple::MakeTmpCompare(0x53d, type, left, right, Tuple::InsertListAfter, begin->condSetterList);
    Tuple *question = Tuple::MakeTmpQuestion(0x552, g_103f9880, compare->dst,
        Tuple::MakeIntConst(g_103f9880, 1), Tuple::MakeIntConst(g_103f9880, 0),
        condition, Tuple::InsertListAfter, compare);
    Tuple *end = Tuple::MakeExcept(0x58e, g_103f9880);
    Tuple::AppendSrc(end, question->dst);
    Tuple::InsertListAfter(question, end, 0);
    return begin;
}
