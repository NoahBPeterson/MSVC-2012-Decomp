#include "search_types.h"
#include "context.h"

// @ 0x1015d6d0 forced 0,1,2,4,5,3; conv ?ReplaceDstVolatile@Tuple@@SIPAV1@PAV1@0H0H@Z dead=2,4
Tuple *Tuple::ReplaceDstMemOpt(Tuple *instr, Tuple *old, Tuple *dst)
{
    if (((int &)tlsContext.aliasSym)) {
        int wasVolatile = ReadsVolatile(old);
        int isVolatile = ReadsVolatile(dst);
        if (wasVolatile || isVolatile)
            return ReplaceDstVolatile(instr, old, wasVolatile, dst, isVolatile);
    }
    return ReplaceDst(instr, old, dst);
}
