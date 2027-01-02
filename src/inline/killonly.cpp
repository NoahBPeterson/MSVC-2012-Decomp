// Whether an instruction in a range kills a value.
#include "tuple.h"

int __fastcall InstrKills(Tuple *a, Tuple *b);

// @ 0x100bb090 forced 0,5,6,1,2,3,4,8,9,7
int __fastcall KilledBetween(Tuple *a, Tuple *b, Tuple *end)
{
    Tuple *t = b->next;
    while (t != end) {
        if ((t->flags & TUPLE_IS_INSTR) && t->opcode != 0x50d && InstrKills(t, a))
            return 1;
        t = t->next;
    }
    return 0;
}
