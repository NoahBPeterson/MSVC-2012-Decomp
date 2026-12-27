// Whether a range of instructions is worth scheduling.
#include "tuple.h"
#include "context.h"

int __fastcall SchmdBlockNeedPreSchedule(Tuple *first, Tuple *last);

// @ 0x10192d50 forced 0,3,4,9,10,5,6,7,8,12,13,11,1,2
int __fastcall SchNeedSchedule(Tuple *first, Tuple *last)
{
    int n = 0;
    if (tlsContext.beforeRegalloc != 0 && !SchmdBlockNeedPreSchedule(first, last))
        return 0;
    if (first->opcode == 0x597)
        return 0;
    for (Tuple *t = first; t != last; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR)
            ++n;
        if (n >= 2)
            return 1;
    }
    return 0;
}
