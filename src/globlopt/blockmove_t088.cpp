// Removing the initialization type from a block-move tuple.
#include "tuple.h"
#include "accessors.h"
#include "context.h"



CHECKED_READ(field_48)
CHECKED_READ(next)

extern TupleType g_103e790c;

// @ 0x101a4b80 forced 0,1,3,4,2~,5,6/7,8; counts entry=1000 L5#1=1000/0 L10#1=100/1000 L11#1=1000/100 bi@17.0=0:0:0 fill; speed off; reg t ebx; reg ___$ReturnUdt edi; order 2 2 < 3
TupleType __fastcall LoptRemoveBlockMoveInitType(Tuple *t, unsigned char *p)
{
    volatile unsigned kept;     // the original keeps the value on the stack over the call
    unsigned bits;
    CContext *state = &tlsContext;
    if (state->managed != 0 && Read_field_48(t) == 0xad) {
        *p = 1;
        bits = t->src->next->type.bits;
    } else {
        kept = bits = g_103e790c.bits;
        for (Tuple *x = t->src; x; x = Read_next(x)) {
            if (x->kind == 7) {
                kept = x->indirPas;
                *p = (unsigned char)((x->operandFlags >> 13) & 1);
                Tuple::RemoveSrc(t, x);
                bits = kept;
                break;
            }
        }
    }
    TupleType result;
    result.bits = bits;
    return result;
}
