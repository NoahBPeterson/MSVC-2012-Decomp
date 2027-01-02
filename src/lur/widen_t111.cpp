// Where to put the widened induction variable of a loop (lur.obj).
#include "lur.h"

// A switch, so that the opcode is compared with an immediate and the loop keeps its test at the top.
static bool IsWiden(Tuple *t)
{
    switch (t->opcode) {
    case 0x52a:
        return true;
    default:
        return false;
    }
}

// @ 0x1019bb80 forced 0,1,3,4,5,6,7,8,2
Tuple *__fastcall LurFindIvWidenInsertionPoint(tagBLOCK *block)
{
    Tuple *t = block->last->ud_link;
    while (IsWiden(t))
        t = t->ud_link;
    if ((1 << t->kind) & 0xa0000)
        t = t->ud_link;
    if ((t->flags & TUPLE_IS_INSTR) && t->opcode == 0x53d)
        t = t->ud_link;
    return t;
}
