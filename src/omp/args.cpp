// OpenMP lowering helpers that build an argument tuple.
// Passing a TupleType by value builds the stack temporary the original shows
// (push ecx / mov [esp], eax): the copy constructor of the TupleType in tuple.h does that.
#include "symbol.h"
#include "tuple.h"
#include "context.h"

struct tagSYMBOL;
struct SymOwner {
    int field_0;
    tagSYMBOL *field_4;
};




extern unsigned long SymExtractOpcode[];

// @ 0x101d7be0 exact
void __fastcall OmpAddSymArg(Tuple *t, tagSYM *sym)
{
    Tuple *tmp = Tuple::MakeTmpUnary(0x50d, sym->type, Tuple::MakeSymSimple(sym), Tuple::InsertBefore, t);
    Tuple::InsertSrc2(t, Tuple::UseLeaf(tmp->dst));
}

// @ 0x101d9a00 exact
void __fastcall OmpReductionDeadAssign(Tuple *t1, Tuple *t2)
{
    tagSYM *sym = t2->src->next->sym->def->src->sym;
    Tuple::MakeUnary(0x510, sym->type, Tuple::MakeTmpVar(sym->type),
                     Tuple::MakeUserVar((tagSYMBOL *)sym->owner_sym->field_4), Tuple::InsertAfter, t1);
}

