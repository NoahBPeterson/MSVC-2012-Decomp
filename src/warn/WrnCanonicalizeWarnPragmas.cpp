// build: ltcg /Ob1
#include "flowblocks.h"

void WrnInsertWarnPragmas(tagFUNC *func);

// The linked caller omits Remove's unused second argument.
void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// Drop warn pragmas that nest deeper than one level (two independent pairs of push/pop opcodes).
// @ 0x10097bc0 open 91% schedule: same instructions; original keeps three separate Remove tails in profile block order, ours merges them into one
void __fastcall WrnCanonicalizeWarnPragmas(tagFUNC *func)
{
    int depthA = 0;
    int depthB = 0;
    Tuple *end = func->graph->last->last;
    Tuple *next;
    for (Tuple *t = func->graph->first->marker->next; t != end; t = next) {
        next = t->next;
        switch ((unsigned)t->opcode) {
        case 0x5a3:
            if (++depthA > 1)
                Tuple::Remove(t, 0);
            break;
        case 0x5a4:
            if (depthA > 1)
                Tuple::Remove(t, 0);
            else
                depthA--;
            break;
        case 0x5a7:
            if (++depthB > 1)
                Tuple::Remove(t, 0);
            break;
        case 0x5a8:
            if (depthB > 1)
                Tuple::Remove(t, 0);
            else
                depthB--;
            break;
        }
    }
    WrnInsertWarnPragmas(func);
}
