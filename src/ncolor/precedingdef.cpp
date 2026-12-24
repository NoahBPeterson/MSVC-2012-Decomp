// Skip non-instructions while searching backwards to the block boundary.
#include "tuple.h"

struct tagSYM {
    char pad_0[0xc];
    tagSYM *home;                                   // 0xc
};

// @ 0x101a5640 forced 0,4,5,1,2,3,6,8,7
int NColSymHasPrecedingDefInSameBlock(tagSYM *sym, Tuple *t)
{
    tagSYM *defined = sym->home;
    for (t = t->prev; t->kind != KIND_BLOCK; t = t->prev) {
        if ((t->flags & TUPLE_IS_INSTR) && Tuple::FindDstSym(t, defined))
            return 1;
    }
    return 0;
}
