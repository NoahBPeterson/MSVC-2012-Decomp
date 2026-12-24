// Find the indirect-register definition that feeds one of an instruction's operands.
#include "tuple.h"

// @ 0x100e7160 forced 0,1,5,10,2,3,11,12,6,15,7,16,17,4,9,13,14~,18,8; counts entry=1000 bi@1.0=0:0:0 bi@13.0=0:0:0 fill
Tuple *__fastcall SchmdFindIndir(Tuple *instr, tagSYM *sym)
{
    Tuple *t;
    for (t = instr->src; t; t = t->next)
        if (t->kind == 6)
            break;
    if (!t) {
        for (t = instr->dst; t; t = t->next)
            if (t->kind == 6)
                break;
    }
    if (t) {
        Tuple *candidate = t->dst;
        if (candidate && candidate->kind == KIND_REG && candidate->reg == sym)
            return t;
        candidate = t->src;
        if (!candidate || candidate->kind != KIND_REG || candidate->reg != sym)
            return 0;
    }
    return t;
}
