// build: ltcg /Ob1
#include "block.h"
#include "tuple.h"


// Keep the callee visible so LTCG can drop the unused second argument.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// @ 0x10044ac0 forced 0,1,2,4,5,3; shrinkwrap off
void PtInlDeleteBlockStartEnd(tagBLOCK *block)
{
    Tuple *end = block->end;
    for (Tuple *t = block->first->next; t != end; ) {
        Tuple *next = t->next;
        if (t->opcode == 0x599 || t->opcode == 0x598)
            Tuple::Remove(t, 0);
        t = next;
    }
}
