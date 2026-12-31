// Moving user labels before a tuple in the fg DAG.
#include "tuple.h"

// @ 0x1019dd20 forced 0,1,2,7,10,3,4,5,6,8,9
int __fastcall FgDagMoveUserLabels(Tuple *t, Tuple *where, Tuple **out)
{
    int found = 0;
    if (t) {
        do {
            if (t->flags & 1)
                break;
            if (t->kind == 0x1a)
                break;
            Tuple *prev = t->prev;
            if (t->opcode == 0x59e) {
                Tuple::MoveBefore(where, t);
                where = t;
                found = 1;
            }
            t = prev;
        } while (t);
    }
    if (found) {
        if (out)
            *out = where;
    }
    return found;
}
