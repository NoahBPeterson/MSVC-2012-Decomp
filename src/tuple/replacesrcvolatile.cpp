// Volatile source replacement in tuple.obj.
#include "operand_lists.h"
#include "context.h"

struct tagSYM;

// The callers only come here when volatility changes, so the old operand alone says whether a volatile PAS is added or
// removed; the last argument is not read.
// @ 0x101a24d0 forced 0,1,2,5,3,4
Tuple *Tuple::ReplaceSrcVolatile(Tuple *t, Tuple *old, int wasVolatile, Tuple *src, int)
{
    ReplaceSrc(t, old, src);
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (state->aliasSym) {
        if (!wasVolatile)
            AddVolatilePAS(t, 0, AppendDstSymSet);
        else if (!HasVolatile(t))
            RemoveVolatilePASes(t, 0);
    }
    return src;
}
