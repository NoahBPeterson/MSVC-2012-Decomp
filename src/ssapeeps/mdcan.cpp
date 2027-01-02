#include <stddef.h>
#include "context.h"
#include "func.h"
#include "tuple.h"
#include "symbol.h"

// @ 0x101a4460 forced 0,1,2,3,4,7,8,5,6
int __fastcall PpSsaMdCanDelete(Tuple *t)
{
    Tuple *dst = t->dst;
    if (!dst || dst->kind != 1)
        return 1;
    tagSYM *volatile *regSlot = &dst->reg;   // reloaded after the barrier check
    tagSYM *reg = *regSlot;
    if (!reg || reg->opcode != 1)
        return 1;
    void *q = (void *)tlsContext.func->number;
    if (q && (*regSlot)->number == (unsigned)q)
        return 0;
    return 1;
}
