#include "tuple.h"
struct tagSYM {
    char field_0[0x18];
    Tuple *def;
};

// The number of an argument of a call, from 1.
// @ 0x100cf8e0 forced 0,1,3,4,5,6,8,11,9,10,2,7~
int WpaGetActualParamPos(Tuple *call, Tuple *argument)
{
    Tuple *p;
    if (call->kind == 0xe)
        p = call->src->next;
    else
        p = call->src;
    int position = 1;
    for (;;) {
        if ((1 << p->kind) & 6) {
            Tuple *def = p->sym->def;
            if (def && (def->opcode == 0x50d || def->opcode == 0x524)) {
                if (p == argument)
                    break;
                position++;
            }
        }
        p = p->next;
    }
    return position;
}
