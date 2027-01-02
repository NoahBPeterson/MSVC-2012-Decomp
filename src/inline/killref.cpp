// Whether an instruction in a range kills or refers to a value.
#include "tuple.h"

int __fastcall InstrKillsOrRefs(Tuple *a, Tuple *b);

// @ 0x10197db0 forced 0,4,5,7,8,1,3,2,6
int __fastcall KilledOrRefdBetween(Tuple *a, Tuple *b, Tuple *end)
{
    Tuple *t = b->next;
    while (t != end) {
        if ((t->flags & TUPLE_IS_INSTR) && InstrKillsOrRefs(t, a))
            return 1;
        t = t->next;
    }
    return 0;
}
