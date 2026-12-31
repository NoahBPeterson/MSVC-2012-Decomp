// build: ltcg
// MscUnlinkAndFreeArgs, with Tuple::Remove's body in the file: Remove never reads its second argument, so the
// whole-program link leaves edx alone at the call (pass 10, rule R).
#include "symbol.h"
#include "tuple.h"


__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// @ 0x10152e60 forced 0,4,1,2,3,5
void MscUnlinkAndFreeArgs(Tuple *call)
{
    for (Tuple *arg = call->src; arg; arg = arg->next)
        if (arg->kind != KIND_PAS)
            Tuple::Remove(arg->sym->definition, 1);
}
