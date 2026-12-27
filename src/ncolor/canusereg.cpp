// Whether a physical register can still be used where a region starts. It can not when the tuple there is an instruction
// that needs the value (its sources mention the lifetime's symbol, or it is not a no-load definition) and one of its
// sources is already in that register.
#include "tuple.h"
#include "context.h"

struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                                    // 0x4
};

int NColIsNoLoadDef(tagNCOLLIFETIME *life, unsigned pos);
int NColPhysregInOprList(Tuple *list, unsigned pos, tagSYM *reg);

// @ 0x1005e8b0 forced 0,1,2,3,5,6,4; frame align pad
int __fastcall NColCanUsePhysregAtStartPoint(unsigned pos, tagSYM *reg, tagNCOLLIFETIME *life)
{
    CContext *state = &tlsContext;
    __assume(state != 0);                           // keeps the original's `add eax, 8`
    Tuple *t = state->tuples[pos];
    if ((t->flags & TUPLE_IS_INSTR) &&
        (Tuple::FindSrcSym(t, life->sym) || !NColIsNoLoadDef(life, pos)) &&
        NColPhysregInOprList(t->src, pos, reg))
        return 0;
    return 1;
}
