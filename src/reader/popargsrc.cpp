// Pops an argument source tuple from the reader stack and frees its wrapper tuple.
#include "tuple.h"
struct tagTUPSTACK;


Tuple *__fastcall RdrTupStackPop(tagTUPSTACK **stack);

// @ 0x1008c2a0 forced 0,3/1,2
Tuple *__fastcall RdrPopArgSrc(tagTUPSTACK **stack)
{
    Tuple *t = RdrTupStackPop(stack);
    if (t->opcode != 0x50d && t->opcode != 0x524)
        Tuple::Free(t->next);
    Tuple *src = t->srcs;
    t->srcs = 0;
    src->operandFlags &= ~0x40u;
    Tuple::Free(t);
    return src;
}
