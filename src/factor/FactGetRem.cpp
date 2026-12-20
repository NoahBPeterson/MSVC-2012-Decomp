#include "tuple.h"

Tuple *FactRemConst(Tuple *, Tuple *, unsigned long);
Tuple *OptPeeps(Tuple *, Tuple *);

// @ 0x1004d2d0 open 91% regalloc: original keeps the input in esi as the cursor and spills it to a stack slot; we copy it into edi and spill the remainder instead
Tuple *FactGetRem(Tuple *expr, Tuple *other, unsigned long op, unsigned long wrapper)
{
    Tuple *prev = 0;
    Tuple *cur = expr;
    Tuple *rem = FactRemConst(other, expr, op);
    if (cur->opcode == wrapper) {
        prev = cur;
        cur = cur->src;
    } else if (cur->opcode == op) {
        for (;;) {
            prev = cur;
            if (op == 0x537 || op == 0x530) {
                cur = cur->src;
                if (cur->opcode == op)
                    continue;
                break;
            }
            cur = cur->src;
            while (cur->opcode == wrapper)
                cur = cur->src->next;
            break;
        }
    }
    Tuple *result = expr;
    if (prev)
        Tuple::ReplaceSrc(prev, cur, rem);
    else {
        result = rem;
        Tuple::Free(cur);
    }
    return OptPeeps(result, 0);
}
