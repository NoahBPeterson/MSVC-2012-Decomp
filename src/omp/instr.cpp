// OpenMP lowering: helpers that walk and rewrite the instruction list.
// Passing a TupleType by value builds the stack temporary the original shows
// (push ecx / mov [esp], eax): the copy constructor of the TupleType in tuple.h does that.
#include "symbol.h"
#include "tuple.h"




// @ 0x101d9660 exact
Tuple *__fastcall OmpFindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if (t->opcode != 0x599)
            break;
    }
    return t;
}

// OmpDoBarrier (0x101d7cc0) is in doordered_ltcg.cpp.

// @ 0x101d7b20 forced frame align on
void __fastcall OmpAddIntConstArg(Tuple *t, TupleType type, __int64 value)
{
    Tuple *tmp = Tuple::MakeTmpUnary(0x50d, type, Tuple::MakeIntConst(type, value), Tuple::InsertBefore, t);
    Tuple::InsertSrc2(t, Tuple::UseLeaf(tmp->dst));
}

// OmpDoOrdered (0x101d86d0) is in doordered_ltcg.cpp.
