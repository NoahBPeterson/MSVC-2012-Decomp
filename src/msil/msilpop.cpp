// Pops a value off the MSIL stack, dropping the definition that produced it when it has no other effect.
#include "symbol.h"
#include "tuple.h"
Tuple *SduRemoveNoEffectDef(Tuple *);
// @ 0x101ff9a0 forced frame align pad
Tuple *MSILPop(Tuple *t, Tuple *where)
{
    if (t->kind == 2 && (t->sym->field_38 & 2)) {
        Tuple *instr = Tuple::FindPrevInstr(where);
        Tuple::RemoveDst(instr, instr->dst);
    } else if ((1 << t->kind & 6) && t->sym->def)
        SduRemoveNoEffectDef(t);
    else if (t->kind == 6) {
        Tuple *src = t->src;
        if ((1 << src->kind & 6) && src->sym->def)
            SduRemoveNoEffectDef(src);
    }
    Tuple *result = t->prev;
    Tuple::Free(t);
    return result;
}
