#include "tuple.h"
struct tagSYM;
struct tagSYM {
    char field_0[0x18];
    Tuple *def;
};

// Counts the parameters of a call: leaves defined by one of the two parameter-passing instructions.
// @ 0x10107080 forced 0,7,1,2,3,5,6,8,4~
int MscNumActualParameters(Tuple *call)
{
    int count = 0;
    for (Tuple *arg = call->src->next; arg; arg = arg->next)
        if ((1 << arg->kind) & 6) {
            Tuple *def = arg->sym->def;
            if (def && (def->opcode == 0x50d || def->opcode == 0x524))
                count++;
        }
    return count;
}
