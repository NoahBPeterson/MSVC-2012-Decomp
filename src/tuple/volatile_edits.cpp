// build: ltcg /Ob1
#include "operand_lists.h"
#include "context.h"

// @ 0x1004d0b0 forced 0,1,3,4,2; speed off; conv ?ReplaceSrcVolatile@Tuple@@SIPAV1@PAV1@0H0H@Z dead=4
Tuple *Tuple::ReplaceSrcMemOpt(Tuple *t, Tuple *old, Tuple *src)
{
    if (((int &)tlsContext.aliasSym)) {
        int wasVolatile = ReadsVolatile(old);
        int isVolatile = ReadsVolatile(src);
        if (isVolatile ^ wasVolatile)
            return ReplaceSrcVolatile(t, old, wasVolatile, src, isVolatile);
    }
    Tuple *replacement = ReplaceAndUnlinkSrc(t, old, src);
    Free(old);
    return replacement;
}
