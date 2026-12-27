// The last real tuple of a block, past any bookkeeping tuples at its tail.
#include "fleet/flowblocks_t192.h"
#include "context.h"

// @ 0x101c1f30 exact
Tuple *__fastcall FgGetLastTuple(tagBLOCK *b)
{
    Tuple *orig = b->last->prev;
    Tuple *t = orig;
    if (tlsContext.inlining)
        return orig;
    for (;;) {
        if ((t->kind == 0x16 && t->opcode != 0x59f) || t->opcode == 0x16a)
            t = t->prev;
        else
            break;
    }
    if (t->kind == 0xf)
        return t;
    return orig;
}
