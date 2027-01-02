// Miscellaneous bgi.obj helpers.
#include "fleet/bgi_s028.h"

// @ 0x101c6c30 forced 0,2,1,3
Tuple *FirstInstruction(tagFUNC *func)
{
    Tuple *t = func->blocks->first->first;
    while (!(t->flags & TUPLE_IS_INSTR))
        t = t->next;
    return t;
}

// @ 0x101c6dd0 exact
int HasEmptyBody(tagFUNC *func)
{
    for (Tuple *t = func->blocks->first->first; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR)
            return 0;
    }
    return 1;
}

// @ 0x101c8700 exact
int IsBlockBoundary(Tuple *t)
{
    return t->kind == 0x19 || t->kind == 0x11 || t->kind == 0x1a || t->kind == 0xf;
}

// NumZeroBits (0x101c8a60) is in bgi/numzerobits_ltcg.cpp: it needs the whole-program link.

