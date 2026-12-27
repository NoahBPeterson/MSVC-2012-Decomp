#include "tuple.h"
#include "context.h"
unsigned MdmOprEncodeCost(Tuple *);

// @ 0x1019bc00 forced 0,1,7,9,3,14,2~,11,12,8,10/4,5,6,13; speed off
unsigned MdmDefCost(Tuple *t)
{
    if (t->opcode != 0x114) {
        Tuple *src = t->src;
        if (src->kind == 7) {
            CContext *state = &tlsContext;
            __assume(state != 0);
            if (state->favorSpeed)
                return 1;
            if (*(__int64 *)&src->field_28 == 0)
                return 2;
            return ((unsigned short)t->type.bits & 0xfff) + 1;
        }
        if ((1u << src->kind) & 0x18)
            return tlsContext.favorSpeed ? 1 : 9;
        if (tlsContext.favorSpeed)
            return 1;
        return MdmOprEncodeCost(src) + 2;
    }
    if (tlsContext.favorSpeed)
        return 1;
    return MdmOprEncodeCost(t->src) + 2;
}
