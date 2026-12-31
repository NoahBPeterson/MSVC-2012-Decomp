// The initial type recorded when a block move is folded back into a tuple.
#include "tuple.h"

extern TupleType g_103e790c;


// @ 0x101af820 exact
TupleType __fastcall LoptGetBlockMoveInitType(Tuple *t, unsigned char *out)
{
    TupleType result = g_103e790c;
    for (Tuple *p = t->src; p; p = p->next) {
        if (p->kind == 7) {
            result.bits = p->field_28;
            *out = (p->operandFlags >> 13) & 1;
            return result;
        }
    }
    return result;
}
